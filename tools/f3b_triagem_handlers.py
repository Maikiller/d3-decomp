#!/usr/bin/env python3
"""Triagem dos recv handlers de rede por forma do codigo (setter_fino / thunk_forwarder / complexo).

Uso: python3 tools/f3b_triagem_handlers.py [--exe EXE] [--ghidra GHIDRA] [--dis VA]
Grava docs/data/f3b-handlers-triagem.csv. O binario e apenas lido.
"""
import argparse, collections, csv, struct, sys
from pathlib import Path

import capstone
from capstone import x86

RAIZ = Path(__file__).resolve().parent.parent
BASE = 0x140000000
MAX_INSN = 40      # acima disso nunca e setter/thunk
MAX_ESCRITAS = 8   # "poucas" escritas
ENTRADAS = ('rcx', 'rdx', 'r8', 'r9', 'xmm0', 'xmm1', 'xmm2', 'xmm3')
VOLATEIS = ('rax', 'rcx', 'rdx', 'r8', 'r9', 'r10', 'r11') + tuple(f'xmm{i}' for i in range(6))
MOVS = ('mov', 'movzx', 'movsx', 'movsxd', 'movss', 'movsd', 'movd', 'movq', 'movaps', 'movups')
EXEMPLOS = {
    0x140261860: ('setter_fino', '0x140778500', 'edx', '0x40:4'),
    0x1401c2330: ('setter_fino', '0x14073f020', 'edx', '0xd694:4'),
    0x1401ca030: ('setter_fino', '0x1401c96b0', 'ecx', '0x120:4'),
    0x140253970: ('thunk_forwarder', '0x1402535f0', '0x14162da70', ''),
}


class Pe:
    def __init__(self, caminho):
        self.d = Path(caminho).read_bytes()
        pe = struct.unpack_from('<I', self.d, 0x3c)[0]
        n = struct.unpack_from('<H', self.d, pe + 6)[0]
        opt = struct.unpack_from('<H', self.d, pe + 20)[0]
        self.secoes = [struct.unpack_from('<IIII', self.d, pe + 24 + opt + i * 40 + 8) for i in range(n)]

    def ler(self, va, tam):
        rva = va - BASE
        for _, sva, rtam, roff in self.secoes:
            if sva <= rva < sva + rtam:
                return self.d[roff + rva - sva:roff + rva - sva + tam]
        raise ValueError(f'VA fora das secoes: {va:#x}')


def limites(caminho):
    faixas, atual = collections.defaultdict(list), None
    with open(caminho) as f:
        for linha in f:
            p = linha.split()
            if p[0] == 'F':
                atual = int(p[1], 16)
            elif p[0] == 'R':
                faixas[atual].append((int(p[1], 16), int(p[2], 16)))  # fim exclusivo
    return faixas


def desmontar(md, pe, faixas):
    insns = []
    for ini, fim in faixas:
        parte = list(md.disasm(pe.ler(ini, fim - ini), ini))
        if sum(i.size for i in parte) != fim - ini:
            raise ValueError(f'desmontagem incompleta em {ini:#x}-{fim:#x}')
        insns += parte
    return insns


def analisar(md, insns, faixas):
    """Passada linear com origem de cada registrador: nome de entrada, 'imm:x', 'ret', 'msg' ou None."""
    def r64(reg):
        n = md.reg_name(reg)
        for cheio, partes in (('rax', 'eax ax al ah'), ('rbx', 'ebx bx bl bh'), ('rcx', 'ecx cx cl ch'),
                              ('rdx', 'edx dx dl dh'), ('rsi', 'esi si sil'), ('rdi', 'edi di dil'),
                              ('rbp', 'ebp bp bpl'), ('rsp', 'esp sp spl')):
            if n in partes.split():
                return cheio
        if n.startswith('r') and n[1].isdigit():
            return n.rstrip('dwb')
        return n

    orig = {r: (r, None) for r in ENTRADAS}   # reg -> (origem, nome na largura usada)
    pilha = {}
    a = dict(transf=[], indiretas=0, desvios=0, lacos=0, escritas=[], outras=[], leas=[])
    dentro = lambda va: any(i <= va < f for i, f in faixas)

    for ins in insns:
        m, ops = ins.mnemonic, ins.operands
        eh_call = ins.group(capstone.CS_GRP_CALL)
        eh_jmp = ins.group(capstone.CS_GRP_JUMP)
        if eh_call or eh_jmp:
            direto = ops[0].type == x86.X86_OP_IMM
            alvo = ops[0].imm if direto else None
            interno = eh_jmp and direto and dentro(alvo)
            if interno or (eh_jmp and m != 'jmp'):
                a['desvios'] += 1
                if direto and alvo <= ins.address and dentro(alvo):
                    a['lacos'] += 1
                continue
            if not direto:
                a['indiretas'] += 1
            a['transf'].append(('call' if eh_call else 'jmp', alvo))
            if eh_call:
                for r in VOLATEIS:
                    orig.pop(r, None)
                orig['rax'] = ('ret', None)
            continue
        if m in ('push', 'pop', 'ret', 'nop', 'int3'):
            continue
        dst = ops[0] if ops else None
        src = ops[1] if len(ops) > 1 else None
        if m == 'lea' and src.mem.base == x86.X86_REG_RIP:
            a['leas'].append(ins.address + ins.size + src.mem.disp)

        # origem do valor lido
        val = (None, None)
        if src is not None and m in MOVS:
            if src.type == x86.X86_OP_IMM:
                val = (f'imm:{src.imm & (1 << 8 * dst.size) - 1:#x}', None)
            elif src.type == x86.X86_OP_REG:
                o, nome = orig.get(r64(src.reg), (None, None))
                val = (o, nome or md.reg_name(src.reg))
            elif src.mem.base == x86.X86_REG_RSP:
                val = pilha.get(src.mem.disp, (None, None))
            elif src.mem.base and orig.get(r64(src.mem.base), ('',))[0] in ('rcx', 'rdx', 'msg'):
                val = ('msg', f'[{md.reg_name(src.mem.base)}+{src.mem.disp:#x}]')

        if dst is None:
            continue
        if dst.type == x86.X86_OP_MEM and m not in ('cmp', 'test'):
            base = r64(dst.mem.base) if dst.mem.base else ''
            if base == 'rsp':
                pilha[dst.mem.disp] = val
            elif orig.get(base, ('',))[0] == 'ret' and not dst.mem.index and m in MOVS:
                a['escritas'].append((dst.mem.disp, dst.size, val))
            else:
                a['outras'].append(f'{m} {ins.op_str}')
        elif dst.type == x86.X86_OP_REG and m not in ('cmp', 'test', 'bt'):
            reg = r64(dst.reg)
            if reg == 'rsp':
                continue
            if m == 'xor' and src.type == x86.X86_OP_REG and src.reg == dst.reg:
                orig[reg] = ('imm:0x0', None)
            elif m in MOVS:
                orig[reg] = val
            else:
                orig.pop(reg, None)
    return a


def valor_txt(val):
    o, nome = val
    if o is None:
        return '?'
    if o.startswith('imm:'):
        return o
    if o == 'msg':
        return 'msg' + nome
    return nome or o


def classificar(a, n):
    """Retorna (categoria, obs)."""
    calls = [t for t in a['transf'] if t[0] == 'call']
    esc = a['escritas']
    reto = not a['desvios'] and not a['indiretas']
    valores_ok = all(v[0] and (v[0] in ENTRADAS or v[0].startswith('imm:')) for _, _, v in esc)
    if (reto and n <= MAX_INSN and len(a['transf']) == 1 and calls and 0 < len(esc) <= MAX_ESCRITAS
            and valores_ok and not a['outras']):
        return 'setter_fino', ''
    if reto and n <= MAX_INSN and len(a['transf']) == 1 and not esc and not a['outras']:
        return 'thunk_forwarder', 'tail-jmp' if a['transf'][0][0] == 'jmp' else ''

    motivos = []
    if len(a['transf']) != 1:
        motivos.append(f"{len(a['transf'])} call/jmp")
    if a['indiretas']:
        motivos.append(f"{a['indiretas']} indireta(s)")
    if a['desvios']:
        motivos.append(f"{a['desvios']} desvio(s)" + (' com laco' if a['lacos'] else ''))
    if a['outras']:
        motivos.append(f"{len(a['outras'])} escrita(s) fora de pilha/retorno")
    if n > MAX_INSN:
        motivos.append(f'{n} instrucoes')
    if n <= MAX_INSN and esc and calls and len(a['transf']) <= 2:
        motivos.insert(0, 'QUASE_SETTER (escreve no retorno de call)')
    elif (n <= MAX_INSN and reto and len(a['transf']) == 2 and a['transf'][0][0] == 'call'
          and not esc and not a['outras']):
        motivos.insert(0, 'QUASE_THUNK (call + 1 encaminhamento)')
    return 'complexo', '; '.join(motivos)


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--exe', default='D3_280_x64.exe')
    ap.add_argument('--ghidra', default=RAIZ / 'work/cat/ghidra-v2.txt', type=Path)
    ap.add_argument('--alvos', default=RAIZ / 'docs/F3B-alvos-rede.csv', type=Path)
    ap.add_argument('--saida', default=RAIZ / 'docs/data/f3b-handlers-triagem.csv', type=Path)
    ap.add_argument('--dis', help='so desmonta a funcao neste VA')
    args = ap.parse_args()

    pe, faixas = Pe(args.exe), limites(args.ghidra)
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    md.detail = True
    if args.dis:
        for i in desmontar(md, pe, faixas[int(args.dis, 16)]):
            print(f'{i.address:x}  {i.mnemonic} {i.op_str}')
        return

    with open(args.alvos, newline='') as f:
        alvos = [x for x in csv.DictReader(f) if x['tipo_alvo'] == 'recv_handler']
    linhas = []
    for h in alvos:
        va = int(h['va'], 16)
        if va not in faixas:
            sys.exit(f"sem limites no ghidra: {h['va']}")
        insns = desmontar(md, pe, faixas[va])
        a = analisar(md, insns, faixas[va])
        cat, obs = classificar(a, len(insns))
        lin = dict.fromkeys(('singleton_va', 'campo_reg', 'escritas', 'alvo_call', 'lea_global'), '')
        lin.update({k: h[k] for k in ('va', 'nome', 'confianca', 'grupo_estado')},
                   tam_bytes=sum(f - i for i, f in faixas[va]), categoria=cat, obs=obs)
        quase = obs.startswith('QUASE')
        if cat == 'setter_fino' or quase and a['escritas']:
            lin['singleton_va'] = f"{a['transf'][0][1]:#x}" if a['transf'][0][1] else ''
            lin['campo_reg'] = ';'.join(valor_txt(v) for _, _, v in a['escritas'])
            lin['escritas'] = ';'.join(f'{o:#x}:{t}' for o, t, _ in a['escritas'])
        elif cat == 'thunk_forwarder' or quase:
            lin['alvo_call'] = f"{a['transf'][-1][1]:#x}" if a['transf'][-1][1] else 'indireto'
            lin['lea_global'] = ';'.join(f'{v:#x}' for v in a['leas'])
            if quase:
                lin['singleton_va'] = f"{a['transf'][0][1]:#x}"
        linhas.append(lin)

    por_va = {int(x['va'], 16): x for x in linhas}
    falhas = []
    for va, (cat, c1, c2, c3) in EXEMPLOS.items():
        x = por_va[va]
        campos = (('singleton_va', 'campo_reg', 'escritas') if cat == 'setter_fino'
                  else ('alvo_call', 'lea_global', 'escritas'))
        obtido = (x['categoria'],) + tuple(x[k] for k in campos)
        if obtido != (cat, c1, c2, c3):
            falhas.append(f'{va:#x}: esperado {(cat, c1, c2, c3)}, obtido {obtido}')
    if falhas:
        sys.exit('exemplos conhecidos falharam:\n' + '\n'.join(falhas))

    args.saida.parent.mkdir(parents=True, exist_ok=True)
    cols = ('va,nome,confianca,grupo_estado,tam_bytes,categoria,singleton_va,campo_reg,'
            'escritas,alvo_call,lea_global,obs').split(',')
    with open(args.saida, 'w', newline='') as f:
        w = csv.DictWriter(f, cols, lineterminator='\n')
        w.writeheader()
        w.writerows(linhas)
    print(f'{len(linhas)} handlers; {len(EXEMPLOS)} exemplos OK;',
          dict(collections.Counter(x['categoria'] for x in linhas)))


if __name__ == '__main__':
    main()
