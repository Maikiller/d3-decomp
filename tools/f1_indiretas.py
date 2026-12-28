#!/usr/bin/env python3
"""Phase 1 — INDIRECT call edges (pointer and vtable) of Diablo III 2.8.0 x64.

Output: same format as chamadas.tsv (address<TAB>targets separated by space), only functions with a target.

Two sources, counted separately:
  rea      resolve_native_call_targets at each indirect call point (only references that
           Ghidra already has). inspect_native_dispatch_metadata does not help: it is for Objective-C/Swift.
  estatico per-function data flow (capstone) over the bytes read by REA:
             ponteiro  call/jmp through a function pointer stored in the image, or a register loaded
                       with a function address;
             vtable    virtual call on `this` (function that is a virtual of an RTTI class) or on
                       an object that has just received the vtable (constructor).
           They are static CANDIDATES: the subclass may override the slot at run time.

Measures the gain by repeating the measure of docs/F1-mapa.md (hide half of FMOD and protobuf).
"""
import argparse, collections, json, os, re, struct, sys
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import f1_mapa as M   # REA, catalog, RTTI, propagation (python -I does not put tools/ on the path)

VOLATEIS = ("rax", "rcx", "rdx", "r8", "r9", "r10", "r11")


# ---------------------------------------------------------------- exe image (via REA)
class Imagem:
    def __init__(self, rea):
        self.rea = rea
        h = self.le(M.IB, 0x400)          # the mapped header block only has 0x400
        pe = struct.unpack_from("<I", h, 0x3c)[0]
        nsec, opt = struct.unpack_from("<H", h, pe + 6)[0], struct.unpack_from("<H", h, pe + 20)[0]
        # directory 12 = IAT: a call through it leaves the executable
        rva, tam = struct.unpack_from("<II", h, pe + 24 + 112 + 12 * 8)
        self.iat = (M.IB + rva, M.IB + rva + tam)
        self.sec = []
        for i in range(nsec):
            o = pe + 24 + opt + 40 * i
            nome = h[o:o + 8].rstrip(b"\0").decode("ascii", "replace")
            vsize, va, raw = struct.unpack_from("<III", h, o + 8)
            if nome in (".text", ".rdata", ".data"):
                n = vsize if nome != ".data" else min(vsize, raw)   # .bss has no initial value
                self.sec.append((M.IB + va, nome, self.le(M.IB + va, n)))

    def le(self, a, n):
        buf = bytearray()
        while len(buf) < n:
            r = self.rea._call("read_bytes", {"address": hex(a + len(buf)), "length": min(1 << 20, n - len(buf))})
            novo = bytes.fromhex((r.get("normalized_result") or r)["bytes_hex"])
            if not novo:
                raise RuntimeError(f"read_bytes vazio em {a + len(buf):#x}")
            buf += novo
        return bytes(buf)

    def fatia(self, a, b):
        for ini, _, d in self.sec:
            if ini <= a < ini + len(d):
                return d[a - ini:b - ini]
        return b""

    def ptr(self, a):
        d = self.fatia(a, a + 8)
        return struct.unpack("<Q", d)[0] if len(d) == 8 else None


# ---------------------------------------------------------------- catalog / disassembly
def faixas_por_funcao(caminho):
    fx, atual = collections.defaultdict(list), None
    for l in open(caminho):
        p = l.split()
        if p and p[0] == "F":
            atual = int(p[1], 16); fx[atual]
        elif p and p[0] == "R" and atual is not None:
            fx[atual].append((int(p[1], 16), int(p[2], 16)))
    return fx


class Desmontador:
    def __init__(self):
        import capstone
        from capstone import x86
        self.x86 = x86
        self.md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
        self.md.detail = True
        g = {}
        for r in ("a", "b", "c", "d"):
            for s in (f"r{r}x", f"e{r}x", f"{r}x", f"{r}l", f"{r}h"):
                g[s] = f"r{r}x"
        for r in ("si", "di", "bp", "sp"):
            for s in (f"r{r}", f"e{r}", r, r + "l"):
                g[s] = "r" + r
        for i in range(8, 16):
            for s in ("", "d", "w", "b"):
                g[f"r{i}{s}"] = f"r{i}"
        self.pai = g

    def __call__(self, img, faixas):
        ins = []
        for a, b in faixas:
            ins.extend(self.md.disasm(img.fatia(a, b), a))
        return ins


# ---------------------------------------------------------------- data flow
# Values: ("this",) | ("c", image address) | ("vp", frozenset of vtables) | ("fn", frozenset of targets)
# State keys: 64-bit register, ("s", stack offset) and "vt" (vtable stored in this).
class Resolvedor:
    def __init__(self, img, dis, funcs, classes, max_alvos):
        self.img, self.dis, self.funcs, self.max = img, dis, funcs, max_alvos
        self.slots = {vt: fs for _, vt, fs, _ in classes}
        self.vts_de = collections.defaultdict(set)
        for _, vt, fs, _ in classes:
            for f in fs:
                self.vts_de[f].add(vt)

    def slot(self, vts, off):
        i = off // 8
        return frozenset(self.slots[v][i] for v in vts if off >= 0 and not off % 8 and i < len(self.slots[v]))

    def endereco(self, i, m):
        """Absolute address of a rip-relative memory operand, otherwise None."""
        if m.base == self.dis.x86.X86_REG_RIP and not m.index:
            return i.address + i.size + m.disp
        return None

    def carrega(self, i, m, est):
        """Value of a `mov reg, qword [mem]`."""
        a = self.endereco(i, m)
        if a is not None:
            p = self.img.ptr(a)
            return ("fn", frozenset((p,))) if p in self.funcs else None
        if m.index or not m.base:
            return None
        base = self.dis.pai.get(i.reg_name(m.base))
        if base == "rsp":
            return est.get(("s", m.disp))
        v = est.get(base)
        if not v:
            return None
        if v[0] == "this" and m.disp == 0:
            return ("vp", est["vt"]) if "vt" in est else None
        if v[0] == "vp":
            t = self.slot(v[1], m.disp)
            return ("fn", t) if t else None
        if v[0] == "c":
            p = self.img.ptr(v[1] + m.disp)
            if p in self.funcs:
                return ("fn", frozenset((p,)))
        return None

    def passo(self, i, est, achados):
        x = self.dis.x86
        mn, ops = i.mnemonic, i.operands
        if mn in ("call", "jmp") and ops and ops[0].type != x.X86_OP_IMM:
            o, v = ops[0], None
            if o.type == x.X86_OP_REG:
                v = est.get(self.dis.pai.get(i.reg_name(o.reg)))
            elif o.type == x.X86_OP_MEM:
                v = self.carrega(i, o.mem, est)
            if v and v[0] == "fn" and len(v[1]) <= self.max:
                a = self.endereco(i, o.mem) if o.type == x.X86_OP_MEM else None
                tipo = "ponteiro"
                if a is None and (o.type == x.X86_OP_MEM or v[1] & self.vts_de.keys()):
                    tipo = "vtable"
                achados.append((i.address, tipo, v[1]))
        if mn == "call":
            for r in VOLATEIS:
                est.pop(r, None)
            return
        novo, destino = None, None
        if len(ops) == 2 and ops[0].size == 8:
            d, s = ops
            if d.type == x.X86_OP_REG:
                destino = self.dis.pai.get(i.reg_name(d.reg))
                if mn == "mov" and s.type == x.X86_OP_REG:
                    novo = est.get(self.dis.pai.get(i.reg_name(s.reg)))
                elif mn == "mov" and s.type == x.X86_OP_MEM:
                    novo = self.carrega(i, s.mem, est)
                elif mn == "mov" and s.type == x.X86_OP_IMM:
                    novo = ("c", s.imm)
                elif mn == "lea" and s.type == x.X86_OP_MEM:
                    a = self.endereco(i, s.mem)
                    if a is not None:
                        novo = ("fn", frozenset((a,))) if a in self.funcs else ("c", a)
            elif d.type == x.X86_OP_MEM and mn == "mov" and d.mem.base and not d.mem.index:
                base = self.dis.pai.get(i.reg_name(d.mem.base))
                v = est.get(self.dis.pai.get(i.reg_name(s.reg))) if s.type == x.X86_OP_REG else None
                if base == "rsp":
                    est.pop(("s", d.mem.disp), None)
                    if v:
                        est[("s", d.mem.disp)] = v
                elif est.get(base) == ("this",) and d.mem.disp == 0:
                    if v and v[0] == "c" and v[1] in self.slots:
                        est["vt"] = frozenset((v[1],))
                    else:
                        est.pop("vt", None)
        _, escritos = i.regs_access()
        for r in escritos:
            r = self.dis.pai.get(i.reg_name(r))
            if r == "rsp":
                for k in [k for k in est if isinstance(k, tuple)]:
                    del est[k]
            elif r:
                est.pop(r, None)
        if destino and destino != "rsp":
            est.pop(destino, None)
            if novo:
                est[destino] = novo

    def funcao(self, f, faixas):
        """[(call site, type, targets)] and all indirect call sites outside the IAT."""
        x = self.dis.x86
        ins = self.dis(self.img, faixas)
        if not ins:
            return [], []
        pontos, lideres = [], {ins[0].address}
        for n, i in enumerate(ins):
            ops = i.operands
            if i.mnemonic == "call" and ops and ops[0].type != x.X86_OP_IMM:
                a = self.endereco(i, ops[0].mem) if ops[0].type == x.X86_OP_MEM else None
                if a is None or not self.img.iat[0] <= a < self.img.iat[1]:
                    pontos.append(i.address)
            if i.mnemonic.startswith("j"):
                if ops and ops[0].type == x.X86_OP_IMM:
                    lideres.add(ops[0].imm)
                if n + 1 < len(ins):
                    lideres.add(ins[n + 1].address)
        blocos = {}
        for i in ins:
            if i.address in lideres:
                atual = blocos[i.address] = []
            atual.append(i)
        ordem = list(blocos)
        suc = {}
        for n, b in enumerate(ordem):
            u, s = blocos[b][-1], []
            if u.mnemonic.startswith("j") and u.operands and u.operands[0].type == x.X86_OP_IMM:
                if u.operands[0].imm in blocos:
                    s.append(u.operands[0].imm)
            if u.mnemonic not in ("jmp", "ret", "int3") and n + 1 < len(ordem):
                s.append(ordem[n + 1])
            suc[b] = s
        ini = {}
        if f in self.vts_de:
            ini = {"rcx": ("this",), "vt": frozenset(self.vts_de[f])}
        elif any(i.mnemonic == "lea" and self.endereco(i, i.operands[1].mem) in self.slots for i in ins):
            ini = {"rcx": ("this",)}                  # likely constructor: the vtable comes from the write
        entrada = {ordem[0]: ini}
        fila, visitas = [ordem[0]], collections.Counter()
        while fila:                                     # fixed point; join = what is equal on both sides
            b = fila.pop()
            visitas[b] += 1
            est = dict(entrada[b])
            for i in blocos[b]:
                self.passo(i, est, [])
            for s in suc[b]:
                novo = est if s not in entrada else {k: v for k, v in entrada[s].items() if est.get(k) == v}
                if (s not in entrada or novo != entrada[s]) and visitas[s] < 20:
                    entrada[s] = dict(novo)
                    fila.append(s)
        achados = []
        for b in ordem:                                 # blocks only reached through a table: empty state
            est = dict(entrada.get(b, {}))
            for i in blocos[b]:
                self.passo(i, est, achados)
        return achados, pontos


# ---------------------------------------------------------------- REA: one call site
def resolve_rea(rea, ponto):
    try:
        r = rea._call("resolve_native_call_targets", {"address": hex(ponto)})
        r = r.get("normalized_result", r)
        return ponto, [int(t["address"], 16) for t in r["targets"] if t["address"].startswith("0x")]
    except Exception as e:      # count and report: one failure does not take down the export
        return ponto, e


# ---------------------------------------------------------------- measurement
def carrega_conf(caminho):
    """Direct evidence from the map (everything that did not come from propagation): addr -> (group, label)."""
    import csv
    with open(caminho, newline="") as s:
        return {int(l["endereco"], 16): (l["grupo"], l["nome"]) for l in csv.DictReader(s)
                if l["grupo"] != "nao sei" and not l["evidencia"].startswith("chamada ")}


def mede(titulo, tam, conf, callers):
    libgrupos = {v[1] for v in conf.values() if v[0] in ("biblioteca", "gerado")}
    grupo = {f: (v[1] if v[0] in ("biblioteca", "gerado") else v[0]) for f, v in conf.items()}
    hip = M.propaga(tam, grupo, callers, libgrupos)
    print(f"\n== {titulo} ==")
    tot = [0, 0]
    for lib, (n, ok, err, nao) in M.mede_erro(tam, conf, callers, libgrupos).items():
        tot[0] += n; tot[1] += ok
        print(f"  {lib:9} escondidas {n}: acertou {ok}, errou {err}, nao alcancou {nao}  ({100 * ok / max(n, 1):.1f}%)")
    print(f"  total     {tot[1]}/{tot[0]} = {100 * tot[1] / max(tot[0], 1):.1f}%")
    print(f"  mapa inteiro: {len(hip)} hipoteses por propagacao, {sum(tam[f] for f in hip)} bytes")


# ---------------------------------------------------------------- main
def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--ghidra", default="work/ghidra.txt")
    ap.add_argument("--chamadas", default="work/chamadas.tsv")
    ap.add_argument("--mapa", default="mapa/funcoes.csv", help="evidencia direta usada na medida")
    ap.add_argument("--saida", default="work/chamadas-indiretas.tsv")
    ap.add_argument("--url", default="http://127.0.0.1:7813")
    ap.add_argument("--cache", default="work")
    ap.add_argument("--max-alvos", type=int, default=8, help="ponto com mais candidatos que isso e descartado")
    ap.add_argument("--threads", type=int, default=4)
    ap.add_argument("--sem-rea", action="store_true", help="nao chama resolve_native_call_targets")
    a = ap.parse_args()
    rea = M.REA(a.url, a.cache, False)
    os.makedirs(os.path.dirname(a.saida) or ".", exist_ok=True)

    tam, func = M.carrega_catalogo(a.ghidra)
    funcs = set(tam)
    faixas = faixas_por_funcao(a.ghidra)
    img = Imagem(rea)
    classes = M.resolve_rtti(rea, funcs)
    print(f"RTTI: {len(classes)} vtables", file=sys.stderr)

    res = Resolvedor(img, Desmontador(), funcs, classes, a.max_alvos)
    arestas = collections.defaultdict(set)       # (source, target) -> {sources}
    dono, sites_tipo = {}, collections.Counter()
    for f in sorted(funcs):
        achados, pontos = res.funcao(f, faixas[f])
        for p in pontos:
            dono[p] = f
        for _, tipo, alvos in achados:
            sites_tipo[tipo] += 1
            for t in alvos:
                arestas[f, t].add(tipo)
    print(f"estatico: {len(dono)} chamadas indiretas fora da IAT, resolvidas {dict(sites_tipo)}", file=sys.stderr)

    if not a.sem_rea:
        falhas = []
        def consulta():
            with ThreadPoolExecutor(a.threads) as ex:
                saida = {}
                for p, r in ex.map(lambda p: resolve_rea(rea, p), dono):
                    if isinstance(r, Exception):
                        falhas.append((p, r))
                    elif r:
                        saida[hex(p)] = r
                return saida
        f_cache = os.path.join(a.cache, "indiretas-rea.json")
        if os.path.exists(f_cache):
            achados = json.load(open(f_cache))
        else:
            achados = consulta()
            if not falhas:                       # cache of complete runs only
                json.dump(achados, open(f_cache, "w"))
        n = 0
        for p, alvos in achados.items():
            alvos = [t for t in alvos if t in funcs]
            if alvos and int(p, 16) in dono and len(alvos) <= a.max_alvos:
                n += 1
                for t in alvos:
                    arestas[dono[int(p, 16)], t].add("rea")
        print(f"rea: {len(dono)} pontos consultados, {n} com alvo no executavel, {len(falhas)} falhas", file=sys.stderr)
        for p, e in falhas[:5]:
            print("falha", hex(p), e, file=sys.stderr)

    # self-call says nothing and would stall the propagation (the function would wait for itself)
    arestas = {k: v for k, v in arestas.items() if k[0] != k[1]}
    saida = collections.defaultdict(list)
    for o, t in sorted(arestas):
        saida[o].append(t)
    with open(a.saida, "w") as s:
        for o in sorted(saida):
            s.write(hex(o) + "\t" + " ".join(map(hex, saida[o])) + "\n")

    diretas = M.carrega_chamadas(a.chamadas)
    novas = {(o, t): v for (o, t), v in arestas.items() if o not in diretas.get(t, ())}
    print(f"{a.saida}: {len(arestas)} arestas, {len(saida)} funcoes-origem")
    print(f"novas (ausentes em chamadas.tsv): {len(novas)} arestas, {len({o for o, _ in novas})} funcoes-origem, "
          f"{len({t for _, t in novas})} alvos")
    print("novas por fonte:", dict(collections.Counter("+".join(sorted(v)) for v in novas.values())))

    if not os.path.exists(a.mapa):
        print(f"sem {a.mapa}: medida de alcance pulada", file=sys.stderr)
        return
    conf = carrega_conf(a.mapa)
    mede("ANTES (so diretas)", tam, conf, diretas)
    for titulo, fontes in (("diretas + indiretas de ponteiro/rea", {"ponteiro", "rea"}),
                           ("DEPOIS (diretas + todas as indiretas)", {"ponteiro", "rea", "vtable"})):
        uniao = collections.defaultdict(set, {k: set(v) for k, v in diretas.items()})
        for (o, t), v in arestas.items():
            if v & fontes:
                uniao[t].add(o)
        mede(titulo, tam, conf, uniao)


if __name__ == "__main__":
    main()
