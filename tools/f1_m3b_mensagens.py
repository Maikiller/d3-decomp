#!/usr/bin/env python3
"""F1/M3b: network opcode -> message name -> functions that handle or send it.

Reads the exe directly (read-only). Requires capstone.
Usage: f1_m3b_mensagens.py [exe] [catalogo-ghidra.txt]   (run at the repository root)
"""
import bisect, csv, struct, sys
from collections import Counter, defaultdict
import capstone
from capstone.x86 import X86_OP_IMM, X86_OP_MEM, X86_OP_REG

EXE = sys.argv[1] if len(sys.argv) > 1 else "D3_280_x64.exe"
CAT = sys.argv[2] if len(sys.argv) > 2 else "work/ghidra.txt"
IB = 0x140000000

# GetMessageInfo(ecx=opcode, rdx=&type, r8=&size, r9=&name): switch over opcode-1
INFO, INFO_BYTES, INFO_RVAS, N_OP = 0x1408a6e00, 0x1408a8c60, 0x1408a8894, 0x230
VT_XTYPE = 0x140fce828  # vtable .?AVXTypeDescriptor@@
# receive: switch over [msg+4]-2
RECV, RECV_TAB, RECV_INI, RECV_PADRAO, RECV_FIM = 0x1405b2d90, 0x1405ba910, 0x1405b2e0a, 0x1405ba5e1, 0x1405ba655
RECV_ACK = 0x1405b2e7e  # "handled, nothing to do"
ENVIOS = (0x1404a33f0, 0x1404a33d0)  # (ecx=opcode, rdx=msg, r8w=size)

d = open(EXE, "rb").read()
pe = struct.unpack_from("<I", d, 0x3c)[0]
nsec, optsz = struct.unpack_from("<H", d, pe + 6)[0], struct.unpack_from("<H", d, pe + 20)[0]
SEC = []
for i in range(nsec):
    vs, va, rs, rp = struct.unpack_from("<IIII", d, pe + 24 + optsz + 40 * i + 8)
    SEC.append((IB + va, rp, rs))


def rb(a, n):
    for va, rp, rs in SEC:
        if va <= a < va + rs:
            return d[rp + a - va:rp + a - va + n]
    return b""


def u32(a): return struct.unpack("<I", rb(a, 4))[0]
def u64(a): return struct.unpack("<Q", rb(a, 8))[0]
def cstr(a): return rb(a, 128).split(b"\0")[0].decode("ascii")


md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
md.detail = True


def ins1(a):
    return next(md.disasm(rb(a, 16), a), None)


# catalog
INICIOS, FAIXAS, atual = set(), [], None
for linha in open(CAT):
    p = linha.split()
    if p[0] == "F":
        atual = int(p[1], 16); INICIOS.add(atual)
    elif p[0] == "R":
        FAIXAS.append((int(p[1], 16), int(p[2], 16), atual))
FAIXAS.sort()
_ini = [f[0] for f in FAIXAS]


def funcao(a):
    i = bisect.bisect_right(_ini, a) - 1
    return FAIXAS[i][2] if i >= 0 and a < FAIXAS[i][1] else None


MAPA = {int(l["endereco"], 16): l for l in csv.DictReader(open("mapa/funcoes.csv"))}


def nao_sei(a):
    return "sim" if a in MAPA and MAPA[a]["grupo"] == "nao sei" else "nao"


# ---------- 1. opcode -> message ----------
def info(op):
    a = IB + u32(INFO_RVAS + 4 * rb(INFO_BYTES + op - 1, 1)[0])
    case, glob, tam = a, None, None
    for _ in range(16):
        i = ins1(a)
        if i.mnemonic == "ret":
            break
        if i.mnemonic == "jmp":
            a = i.operands[0].imm
            continue
        if i.mnemonic == "mov" and i.op_str.startswith("rax, qword ptr [rip"):
            glob = i.address + i.size + i.operands[1].mem.disp
        elif i.mnemonic == "mov" and i.op_str.startswith("dword ptr [r8],") and i.operands[1].type == X86_OP_IMM:
            tam = i.operands[1].imm
        a += i.size
    return case, glob, tam


MSG = {}
for op in range(1, N_OP + 1):
    case, glob, tam = info(op)
    if glob is None:
        MSG[op] = dict(case=case, obj=None, nome="", tam=None)
        continue
    obj = u64(glob)
    assert u64(obj) == VT_XTYPE, (op, hex(obj))
    MSG[op] = dict(case=case, obj=obj, glob=glob, nome=cstr(u64(obj + 8)), tam=tam)

# ---------- direct references (call/jmp rel32 and 64-bit pointers) ----------
tva, trp, trs = SEC[0]
texto = d[trp:trp + trs]
REFS = defaultdict(list)
for opc in (b"\xe8", b"\xe9"):
    i = texto.find(opc)
    while 0 <= i <= len(texto) - 5:
        alvo = tva + i + 5 + struct.unpack_from("<i", texto, i + 1)[0]
        if alvo in INICIOS:
            REFS[alvo].append(tva + i)
        i = texto.find(opc, i + 1)
PTR = Counter()
# lea reg,[rip+f]: a function address taken as a value also counts as another use
for pref in (b"\x48\x8d", b"\x4c\x8d"):
    i = texto.find(pref)
    while 0 <= i <= len(texto) - 7:
        if texto[i + 2] & 0xc7 == 0x05:
            alvo = tva + i + 7 + struct.unpack_from("<i", texto, i + 3)[0]
            if alvo in INICIOS:
                PTR[alvo] += 1
        i = texto.find(pref, i + 1)
for va, rp, rs in SEC[1:3]:  # .rdata and .data
    for (v,) in struct.iter_unpack("<Q", d[rp:rp + (rs & ~7)]):
        if v in INICIOS:
            PTR[v] += 1

# ---------- 2. receive ----------
ARGS = {"rcx", "ecx", "rdx", "edx", "r8", "r8d", "r9", "r9d"}


def anda(alvo):
    """Walks the CFG of a case; returns {callee: 'msg'|'campo'|'-'} and number of indirect calls."""
    chamadas, visto, pilha, indiretas = {}, set(), [(alvo, frozenset())], 0
    while pilha:
        a, args = pilha.pop()
        while RECV_INI <= a < RECV_PADRAO and a != RECV_ACK and a not in visto:
            visto.add(a)
            i = ins1(a)
            m, o = i.mnemonic, i.operands
            if m in ("mov", "lea") and o[0].type == X86_OP_REG and i.reg_name(o[0].reg) in ARGS:
                s = o[1]
                if s.type == X86_OP_REG and i.reg_name(s.reg) == "r12":
                    args |= {"msg"}
                elif s.type == X86_OP_MEM and s.mem.base and i.reg_name(s.mem.base) == "r12":
                    args |= {"campo"}
            if m == "call":
                if o[0].type == X86_OP_IMM:
                    c = o[0].imm
                    tipo = "msg" if "msg" in args else "campo" if "campo" in args else "-"
                    if ["-", "campo", "msg"].index(tipo) >= ["-", "campo", "msg"].index(chamadas.get(c, "-")):
                        chamadas[c] = tipo
                else:
                    indiretas += 1
                args = frozenset()
            elif m in ("ret", "int3"):
                break
            elif m.startswith("j"):
                if o[0].type != X86_OP_IMM:
                    break
                if m == "jmp":
                    a = o[0].imm
                    continue
                pilha.append((o[0].imm, args))
            a += i.size
    return chamadas, indiretas


CASO = {op: IB + u32(RECV_TAB + 4 * (op - 2)) for op in range(2, N_OP)}
ANDADO = {a: anda(a) for a in set(CASO.values()) if a not in (RECV_PADRAO, RECV_ACK)}
usado_por = defaultdict(set)
for op, a in CASO.items():
    for c in ANDADO.get(a, ({}, 0))[0]:
        usado_por[c].add(MSG[op]["nome"])


def fora_do_dispatcher(f):
    return sum(1 for s in REFS[f] if not RECV_INI <= s < RECV_PADRAO) + PTR[f]


OPS_DO_TIPO = Counter(m["nome"] for m in MSG.values() if m["obj"])
ops_do_callee = defaultdict(set)
for op, a in CASO.items():
    for c in ANDADO.get(a, ({}, 0))[0]:
        ops_do_callee[c].add(op)


def chama_info(f):
    """Function that queries GetMessageInfo: unpacks the embedded message, is not the final handler."""
    return any(funcao(s) == f for s in REFS[INFO])


def rotulo(nome_msg, ops):
    """Generic type (several opcodes) and single-opcode function: the opcode goes into the name."""
    return f"{nome_msg}_op{min(ops):03d}" if OPS_DO_TIPO[nome_msg] > 1 and len(ops) == 1 else nome_msg


handlers = []
for op, a in CASO.items():
    for c, arg in sorted(ANDADO.get(a, ({}, 0))[0].items()):
        nome_msg = MSG[op]["nome"]
        if len(usado_por[c]) != 1 or c not in INICIOS:
            continue  # called by cases of several messages: generic helper, does not name
        ext = fora_do_dispatcher(c)
        if arg != "-" and ext == 0:
            conf, papel = "forte", "recv"
        elif arg == "msg":
            conf, papel = "media", "recv"
        elif ext == 0:
            conf, papel = "fraca", "recv_aux"  # exclusive to the case, but without message data
        else:
            continue  # without message data and with other callers: not proof
        if chama_info(c):
            conf, papel = "media", "blob"
        handlers.append(dict(opcode=op, endereco_handler=hex(c), nome=f"{papel}_{rotulo(nome_msg, ops_do_callee[c])}", fonte="jump-table",
                             confianca=conf, arg=arg, refs_fora=ext, caso=hex(a), nao_sei=nao_sei(c)))

# ---------- 3. send ----------
def linear(f):
    for ini, fim, dono in FAIXAS_DE[f]:
        yield from md.disasm(rb(ini, fim - ini), ini)


FAIXAS_DE = defaultdict(list)
for t in FAIXAS:
    FAIXAS_DE[t[2]].append(t)

sitios = sorted({s for e in ENVIOS for s in REFS[e] if funcao(s) not in ENVIOS and funcao(s) is not None})
envios, sem_literal = [], []
for f in sorted({funcao(s) for s in sitios}):
    reg = {}
    for i in linear(f):
        m, o = i.mnemonic, i.operands
        if m in ("call", "jmp") and o and o[0].type == X86_OP_IMM and o[0].imm in ENVIOS:
            op, tam = reg.get("cx"), reg.get("r8")
            if op in MSG:
                envios.append(dict(opcode=op, endereco_funcao=f, sitio=i.address, tam_envio=tam))
            else:
                sem_literal.append(i.address)
        if m == "call":
            reg = {}
        elif o and o[0].type == X86_OP_REG:
            r = i.reg_name(o[0].reg)
            chave = "cx" if r in ("ecx", "rcx", "cx") else "r8" if r in ("r8", "r8d", "r8w") else None
            if chave and m == "mov" and o[1].type == X86_OP_IMM:
                reg[chave] = o[1].imm
            elif chave and m == "lea" and o[1].type == X86_OP_MEM and o[1].mem.base and i.reg_name(o[1].mem.base) == "rip":
                reg.pop(chave, None)
            elif chave and m not in ("cmp", "test", "push"):
                reg.pop(chave, None)

por_funcao, ops_enviados = defaultdict(set), defaultdict(set)
for e in envios:
    ops_enviados[e["endereco_funcao"]].add(e["opcode"])
    por_funcao[e["endereco_funcao"]].add(MSG[e["opcode"]]["nome"])
for e in envios:
    f, m = e["endereco_funcao"], MSG[e["opcode"]]
    tamanho_f = sum(fim - ini for ini, fim, _ in FAIXAS_DE[f])
    bate = "sim" if e["tam_envio"] == m["tam"] else "nao" if e["tam_envio"] is not None else "?"
    conf = "forte" if len(por_funcao[f]) == 1 and tamanho_f <= 0x100 and bate == "sim" else \
           "media" if len(por_funcao[f]) == 1 else "fraca"
    e.update(nome=f"envia_{rotulo(m['nome'], ops_enviados[f])}", confianca=conf, tamanho_funcao=tamanho_f, tamanho_bate=bate, nao_sei=nao_sei(f))


# ---------- outputs ----------
def grava(caminho, campos, linhas):
    with open(caminho, "w", newline="") as s:
        w = csv.DictWriter(s, campos, extrasaction="ignore", lineterminator="\n")
        w.writeheader()
        w.writerows(linhas)


def linha_classe(op):
    m = MSG[op]
    rx = "-" if op not in CASO else "padrao" if CASO[op] == RECV_PADRAO else "ack" if CASO[op] == RECV_ACK else hex(CASO[op])
    obs = f"tamanho={m['tam']:#x}; glob={m['glob']:#x}; caso_info={m['case']:#x}; caso_recv={rx}" if m["obj"] else f"opcode sem tipo; caso_recv={rx}"
    return dict(opcode=op, endereco_alvo=hex(m["obj"]) if m["obj"] else "", nome_rtti_ou_simbolo=m["nome"], obs=obs)


grava("work/m3b-opcode-classe.csv", ["opcode", "endereco_alvo", "nome_rtti_ou_simbolo", "obs"], [linha_classe(o) for o in MSG])
grava("work/m3b-dispatch-handlers.csv", ["opcode", "endereco_handler", "nome", "fonte", "confianca", "arg", "refs_fora", "caso", "nao_sei"], handlers)
grava("work/m3b-envio.csv", ["opcode", "endereco_funcao", "sitio", "nome", "confianca", "tam_envio", "tamanho_bate", "tamanho_funcao", "nao_sei"],
      [dict(e, endereco_funcao=hex(e["endereco_funcao"]), sitio=hex(e["sitio"])) for e in envios])

# ---------- numbers ----------
com = [m for m in MSG.values() if m["obj"]]
print("opcodes", len(MSG), "com tipo", len(com), "tipos distintos", len({m["obj"] for m in com}), "nomes distintos", len({m["nome"] for m in com}))
c = Counter("padrao" if a == RECV_PADRAO else "ack" if a == RECV_ACK else "codigo" for a in CASO.values())
print("recv: entradas", len(CASO), dict(c), "casos com codigo distintos", len(ANDADO), "indiretas", sum(x[1] for x in ANDADO.values()))
print("casos recv dentro de alguma funcao do catalogo", sum(1 for a in ANDADO if funcao(a)))
for rot, linhas, k in (("recv", handlers, "endereco_handler"), ("envio", envios, "endereco_funcao")):
    for conf in ("forte", "media", "fraca"):
        s = {l[k] for l in linhas if l["confianca"] == conf}
        n = {l[k] for l in linhas if l["confianca"] == conf and l["nao_sei"] == "sim"}
        print(rot, conf, "funcoes", len(s), "em nao sei", len(n))
print("envio: sitios", len(envios) + len(sem_literal), "com opcode literal", len(envios), "sem", len(sem_literal),
      "tamanho", dict(Counter(e["tamanho_bate"] for e in envios)))
addr = lambda x: int(x, 16) if isinstance(x, str) else x
boas = {addr(h["endereco_handler"]) for h in handlers if h["confianca"] != "fraca"} | {e["endereco_funcao"] for e in envios if e["confianca"] != "fraca"}
print("funcoes nomeadas (forte+media)", len(boas), "saem do nao sei", sum(nao_sei(a) == "sim" for a in boas))
fortes = {addr(h["endereco_handler"]) for h in handlers if h["confianca"] == "forte"} | {e["endereco_funcao"] for e in envios if e["confianca"] == "forte"}
print("so fortes", len(fortes), "saem do nao sei", sum(nao_sei(a) == "sim" for a in fortes))
print("nao sei no mapa", sum(1 for l in MAPA.values() if l["grupo"] == "nao sei"), "total", len(MAPA))
