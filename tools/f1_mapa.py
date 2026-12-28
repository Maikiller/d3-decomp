#!/usr/bin/env python3
"""Phase 1 — library map of Diablo III 2.8.0 x64.

Splits the 59,680 functions of the executable into: biblioteca (library), gerado (generated), jogo (game), compartilhada (shared), nao sei (unknown).
Redoes everything with one command. Direct evidence (source path, exclusive string, RTTI) marks
"confirmado"; propagation over the call graph marks "hipotese".

Usage:
  tools/f1_mapa.py [--ghidra P] [--chamadas P] [--url U] [--out DIR] [--cache DIR] [--refresh]

Sources:
  --ghidra     Ghidra function catalog (F/R lines)  (default work/ghidra.txt)
  --chamadas   who calls whom, TSV address<TAB>callees  (default work/chamadas.tsv)
  --url        RE tool                                          (default http://127.0.0.1:7812)
  --out        where to write funcoes.csv and classes.csv  (default mapa/)
  --cache      raw REA data (outside git)                  (default work/)

Read-only: no write to the executable.
"""
import argparse, bisect, collections, csv, json, os, re, struct, sys, urllib.request
from concurrent.futures import ThreadPoolExecutor

IB = 0x140000000
TEXT_INI, TEXT_FIM = 0x140001000, 0x140fc0a00
RDATA_INI, RDATA_FIM = 0x140fc1000, 0x1413dde00
LIM_JOGO = 0x140722400  # hypothesis of docs/F1-mapa.md: up to here game only

# ---------------------------------------------------------------- RE tool
class REA:
    def __init__(self, url, cache_dir, refresh):
        self.url, self.dir, self.refresh = url, cache_dir, refresh
        os.makedirs(cache_dir, exist_ok=True)

    def _call(self, nome, args):
        p = urllib.request.Request(self.url + "/call",
                                   json.dumps({"name": nome, "arguments": args}).encode(),
                                   {"content-type": "application/json"})
        r = json.load(urllib.request.urlopen(p, timeout=180))
        if "content" in r:
            d = json.loads(r["content"][0]["text"])
            return d.get("result", d)
        return r.get("structuredContent", r)

    def strings(self, pat, case=False):
        return self._call("search_strings", {"pattern": pat, "mode": "literal",
                                              "case_sensitive": case}).get("normalized_result", [])

    def xrefs_many(self, addrs):
        """address -> list of addresses that reference it (in parallel, max 4)."""
        def um(a):
            try:
                return a, self._call("xrefs", {"address": a}).get("normalized_result") or []
            except Exception:
                return a, []
        with ThreadPoolExecutor(4) as ex:
            return dict(ex.map(um, addrs))

    def rdata(self):
        """Reads the whole .rdata (cached in rdata.bin)."""
        f = os.path.join(self.dir, "rdata.bin")
        if os.path.exists(f) and not self.refresh:
            return open(f, "rb").read()
        buf, a = bytearray(), RDATA_INI
        while a < RDATA_FIM:
            n = min(1 << 20, RDATA_FIM - a)
            r = self._call("read_bytes", {"address": hex(a), "length": n})
            h = (r.get("normalized_result") or r)["bytes_hex"]
            buf += bytes.fromhex(h); a += n
        open(f, "wb").write(buf)
        return bytes(buf)

    def cache(self, nome, fn):
        f = os.path.join(self.dir, nome)
        if os.path.exists(f) and not self.refresh:
            return json.load(open(f))
        d = fn()
        json.dump(d, open(f, "w"))
        return d


# ---------------------------------------------------------------- catalog
def carrega_catalogo(caminho):
    faixas, tam, atual = [], {}, None
    for l in open(caminho):
        p = l.split()
        if not p:
            continue
        if p[0] == "F":
            atual = int(p[1], 16); tam.setdefault(atual, 0)
        elif p[0] == "R" and atual is not None:
            a, b = int(p[1], 16), int(p[2], 16)
            faixas.append((a, b, atual)); tam[atual] += b - a
    faixas.sort()
    ini = [f[0] for f in faixas]

    def func(a):
        i = bisect.bisect_right(ini, a) - 1
        return faixas[i][2] if i >= 0 and a < faixas[i][1] else None
    return tam, func


# ---------------------------------------------------------------- evidence: source path
# (name, group, regex on the path); the first one that matches counts. Order matters: the generated (.pb.cc)
# comes before the game's \X\, and the wrappers (zlib/ssl) before the generic bgs-sdk.
GRUPOS = [
    ("FMOD", "biblioteca", r"fmodstudio|pl2_encode|fsbvorbis|oggvorbis"),
    ("Domino", "biblioteca", r"Domino"),
    ("protobuf", "biblioteca", r"protobuf_blz"),
    ("bgs-sdk (gerado)", "gerado", r"bgs-sdk.*\.pb\.cc"),
    ("telemetria (gerado)", "gerado", r"telemetry-sdk"),
    ("protos do D3 (gerado)", "gerado", r"X\\Common\\Protobuf.*\.pb\.cc"),
    ("zlib", "biblioteca", r"compression\\impl\\zlib"),
    ("cross-ssl (bgs)", "biblioteca", r"low\\ssl\\"),
    ("bgs-sdk", "biblioteca", r"bgs-sdk"),
    ("blz", "biblioteca", r"\\blz\\"),
    ("bc (Blizzard)", "biblioteca", r"package_cache\\bc\\"),
    ("outra da Blizzard", "biblioteca", r"package_cache"),
    ("jogo", "jogo", r"\\X\\"),
]


def evidencia_caminho(rea, func):
    """Functions that cite their own source file .c/.cpp/.cc (not .h). addr -> (name,group,file)."""
    textos = {}
    for pat in (".cpp", ".cc", ".inl", ".hpp", ".c", ".h"):
        for x in rea.strings(pat):
            if re.search(r"\.(cpp|cc|c|h|hpp|inl)$", x["value"], re.I):
                textos[x["address"]] = x["value"]
    refs = rea.cache("src_xrefs.json", lambda: rea.xrefs_many(list(textos)))
    direta, cabecalho = {}, set()
    for a, rs in refs.items():
        v = textos.get(a)
        if not v:
            continue
        g = next((g for g in GRUPOS if re.search(g[2], v)), None)
        eh_cab = bool(re.search(r"\.(h|hpp|inl)$", v, re.I))
        for ad in rs:
            f = func(int(ad, 16))
            if f is None:
                continue
            if eh_cab:
                cabecalho.add(f)               # a header comes in inlined: does not prove origin
            elif g:
                direta.setdefault(f, (g[1], g[0], "cita " + v.split("\\")[-1]))
    return direta, cabecalho, textos


# ---------------------------------------------------------------- evidence: exclusive strings (C libs)
SEED_LIBS = [
    ("zlib", r"(inflate|deflate) 1\.2\.11|incorrect header check|invalid distance too far back"
             r"|invalid bit length repeat|need dictionary|incorrect data check|invalid stored block"),
    ("curl", r"libcurl|SSL connect error|CURLOPT|Failed writing body|Transfer-Encoding"),
    ("CASC", r"CASC|Casc|\.tact:|NGDP|ribbit|\.build\.info|BuildConfig"),
]
SEED_PROBES = {"inflate", "deflate", "libcurl", "curl", "CASC", "Casc", ".tact",
               "ribbit", ".build.info", "CURLOPT"}


def evidencia_string(rea, func):
    pool = {}
    for tok in SEED_PROBES:
        for x in rea.strings(tok):
            pool[x["address"]] = x["value"]
    seed = {lib: {a: v for a, v in pool.items() if re.search(rx, v)} for lib, rx in SEED_LIBS}
    refs = rea.cache("seed_xrefs.json", lambda: rea.xrefs_many([a for s in seed.values() for a in s]))
    direta = {}
    for lib, _ in SEED_LIBS:
        for a in seed[lib]:
            for ad in refs.get(a, []):
                f = func(int(ad, 16))
                if f is not None:
                    direta.setdefault(f, ("biblioteca", lib, "cita string exclusiva"))
    return direta


# ---------------------------------------------------------------- RTTI: vtables and classes
# Outermost namespace -> group. No entry here and no lib pattern => game class.
LIB_NS = {"bgs": "bgs-sdk", "BgsClient": "bgs-sdk", "bnl": "bgs-sdk", "bnet": "bgs-sdk",
          "cssl": "cross-ssl (bgs)", "cas": "CASC", "System_Mopaq": "MPQ (Blizzard)",
          "System_Streaming": "Blizzard", "NCompress": "7-zip", "NArchive": "7-zip",
          "google": "protobuf", "std": "runtime C++ (MS)", "stdext": "runtime C++ (MS)",
          "Concurrency": "runtime C++ (MS)", "ATL": "ATL (MS)", "icu_57": "ICU",
          "jpge": "jpeg", "blz": "blz", "Blizzard": "Blizzard"}
# OnlineService:: is NOT generated proto: it is hand-written online code (party/chat/guild).
# The real protos are caught by the inheritance from protobuf::Message (`msg` branch in classifica_classe).
# Shortcut removed (23/12): it labeled 626 game functions as protobuf (verified by sample, precision 29%).
GEN_NS = {}
# global classes that belong to a library (name, not namespace)
LIB_GLOBAL = re.compile(r"^(ICompress|IArchive|CInStream|COutStream|CBuf|NArchive|C7z|CLzma"
                        r"|ISequential|IOutStream|IInStream|CMyCom|ICoder)", re.I)


def ns_de(v):
    s = re.sub(r"^\.\?A[UVW]", "", v)
    s = re.sub(r"@@.*$", "", s)
    t = [x for x in s.split("@") if x]
    return (t[-1] if len(t) > 1 else "(global)"), (t[0] if t else "")


def resolve_rtti(rea, inis_set):
    """Resolves all MSVC RTTI vtables by reading .rdata. Returns a list of classes."""
    rt = rea.cache("rtti_strings.json", lambda: [
        (x["address"], x["value"]) for pat in (".?AV", ".?AU")
        for x in rea.strings(pat, case=True) if x["value"].startswith(pat)])
    td_rva_nome = {int(a, 16) - 0x10 - IB: v for a, v in rt}
    rd = rea.rdata()

    def u32(o): return struct.unpack_from("<I", rd, o)[0]
    def u64(o): return struct.unpack_from("<Q", rd, o)[0]

    # 1) Complete Object Locators: sig==1 and the pSelf field (+0x14) points to itself
    cols = {}
    for o in range(0, len(rd) - 0x18, 4):
        if u32(o) == 1 and u32(o + 0x14) == RDATA_INI + o - IB:
            td = u32(o + 0x0C)
            if td in td_rva_nome:
                cols[RDATA_INI + o] = td_rva_nome[td]
    # 2) index of 64b pointers -> offset (to find the vtable through the pointer to the COL)
    ptr_at = {}
    for o in range(0, len(rd) - 8, 8):
        ptr_at.setdefault(u64(o), []).append(o)
    def bases(col):
        """Base classes (includes itself): COL -> hierarchy (+0x10) -> array -> type descriptor."""
        h = u32(col - RDATA_INI + 0x10) + IB - RDATA_INI
        n, arr = u32(h + 8), u32(h + 12) + IB - RDATA_INI
        return [td_rva_nome.get(u32(u32(arr + 4 * i) + IB - RDATA_INI), "") for i in range(n)]

    # 3) reads the virtuals of each vtable
    classes = []
    for col, nome in cols.items():
        msg = any(MSG_PB.search(b) for b in bases(col))
        for o in ptr_at.get(col, []):
            funcs, p = [], o + 8
            while p + 8 <= len(rd):
                val = u64(p)
                if val in inis_set:
                    funcs.append(val); p += 8
                else:
                    break
            if funcs:
                classes.append((nome, RDATA_INI + o + 8, funcs, msg))
    return classes


# Inheriting from Message/MessageLite proves the class was generated from a .proto, whatever the namespace.
MSG_PB = re.compile(r"@Message(Lite)?@protobuf(_blz)?@google@@|AVMessage(Lite)?@protobuf")
# Prefixes of Blizzard/third-party global classes that are not from the game (name only: hypothesis).
LIB_PREFIXO = [(re.compile(r"^(\?\$)?_?tact|^cas[A-Z]"), "CASC"), (re.compile(r"^dm[A-Z]"), "Domino"),
               (re.compile(r"^(\?\$)?(Header|Segment)ParserTemplate"), "leitor Mach-O")]
LIB_NS_HIP = {"snowcrypt": "snowcrypt", "jpgd": "jpeg"}


def classifica_classe(nome, msg=False):
    """(group, label, confidence) for an RTTI class.
    Lib or game (D3) namespace = confirmed; global class without namespace = game hypothesis
    (belonging to a class is direct evidence, but the empty namespace does not prove it is from the game)."""
    ext, cls = ns_de(nome)
    if msg and ext != "google":
        return "gerado", ("bgs-sdk (gerado)" if ext in LIB_NS else "protos do D3 (gerado)"), "confirmado"
    if ext in LIB_NS_HIP:
        return "biblioteca", LIB_NS_HIP[ext], "hipotese"
    for rx, lib in LIB_PREFIXO:
        if rx.search(cls):
            return "biblioteca", lib, "hipotese"
    if ext in LIB_NS:
        return "biblioteca", LIB_NS[ext], "confirmado"
    if ext in GEN_NS:
        return "gerado", GEN_NS[ext], "confirmado"
    if ext == "(global)" and LIB_GLOBAL.match(cls):
        return "biblioteca", "7-zip/lib", "confirmado"
    if ext == "D3":
        return "jogo", "D3::" + cls, "confirmado"
    # global without namespace, or a namespace I don't recognize: may be game, but the name does not prove it.
    if ext == "(global)":
        return "jogo", cls, "hipotese"
    return "jogo", ext + "::" + cls, "hipotese"


# ---------------------------------------------------------------- call graph
def carrega_chamadas(caminho):
    callers = collections.defaultdict(set)
    for l in open(caminho):
        p = l.rstrip("\n").split("\t")
        if len(p) != 2:
            continue
        a = int(p[0], 16)
        for c in p[1].split():
            callers[int(c, 16)].add(a)
    return callers


def propaga(tam, grupo, callers, libgrupos):
    """Unconfirmed function called ONLY by a single library group -> hypothesis of that group.
    Called by 2+ groups -> compartilhada. No caller -> stays nao sei. Iterates until stable.
    `grupo`: addr -> label of the group (biblioteca/gerado/jogo/compartilhada) already assigned.
    `libgrupos`: set of labels that may propagate (libs and generated, not the game)."""
    hip = {}
    mudou = True
    while mudou:
        mudou = False
        for f in tam:
            if f in grupo or f in hip:
                continue
            cs = callers.get(f)
            if not cs:
                continue
            gs = set()
            for c in cs:
                g = grupo.get(c) or hip.get(c)
                if g:
                    gs.add(g)
                else:
                    gs = None; break           # caller still without a group: wait
            if not gs:
                continue
            gs_lib = gs & libgrupos
            if len(gs) == 1 and gs_lib:
                hip[f] = next(iter(gs)); mudou = True
            elif len(gs_lib) >= 2 or (gs_lib and "jogo" in gs):
                hip[f] = "compartilhada"; mudou = True
            # game only, or a mix without lib: do not claim (stays nao sei / game later)
    return hip


# ---------------------------------------------------------------- error measurement
def mede_erro(tam, conf, callers, libgrupos, alvo=("FMOD", "protobuf")):
    """Hides half of the confirmed ones of each target lib, propagates from the rest, measures."""
    import random
    rng = random.Random(42)
    res = {}
    for lib in alvo:
        todas = sorted(f for f, v in conf.items() if v[1] == lib)
        rng.shuffle(todas)
        meta = set(todas[:len(todas) // 2])        # hidden
        semente = {f: v for f, v in conf.items() if f not in meta}
        grupo = {f: (v[1] if v[0] in ("biblioteca", "gerado") else v[0]) for f, v in semente.items()}
        hip = propaga(tam, grupo, callers, libgrupos)
        ok = err = nao = 0
        for f in meta:
            g = hip.get(f)
            if g == lib:
                ok += 1
            elif g is None:
                nao += 1
            else:
                err += 1
        res[lib] = (len(meta), ok, err, nao)
    return res


# ---------------------------------------------------------------- main
def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--ghidra", default="work/ghidra.txt")
    ap.add_argument("--chamadas", default="work/chamadas.tsv")
    ap.add_argument("--url", default="http://127.0.0.1:7812")
    ap.add_argument("--out", default="mapa")
    ap.add_argument("--cache", default="work")
    ap.add_argument("--refresh", action="store_true")
    a = ap.parse_args()
    rea = REA(a.url, a.cache, a.refresh)
    os.makedirs(a.out, exist_ok=True)

    tam, func = carrega_catalogo(a.ghidra)
    inis_set = set(tam)
    print(f"catalogo: {len(tam)} funcoes, {sum(tam.values())} bytes", file=sys.stderr)

    # --- direct evidence ---  conf: addr -> (group, label, evidence, confidence)
    conf = {}
    dcam, cabecalho, _ = evidencia_caminho(rea, func)
    for f, v in dcam.items():
        conf.setdefault(f, v + ("confirmado",))
    for f, v in evidencia_string(rea, func).items():
        conf.setdefault(f, v + ("confirmado",))

    # --- RTTI: classes + vtables ---
    classes = resolve_rtti(rea, inis_set)
    print(f"RTTI: {len(classes)} vtables resolvidas", file=sys.stderr)
    vgrupo = {}                                 # addr -> set of (group, label, confidence) of the classes
    linhas_classe = []
    for nome, vt, funcs, msg in classes:
        grupo, rot, cf = classifica_classe(nome, msg)
        linhas_classe.append((nome, vt, len(funcs), grupo, rot, cf))
        for f in funcs:
            vgrupo.setdefault(f, set()).add((grupo, rot, cf))
    # applies RTTI where there is no source/string evidence yet
    for f, gs in vgrupo.items():
        if f in conf:
            continue
        grps = {g for g, _, _ in gs}
        if len(grps) == 1:
            g, r, cf = sorted(gs, key=lambda z: (z[2], z[1]))[0]   # confirmed before hypothesis; stable tie by label
            conf[f] = (g, r, "virtual de " + r + " (RTTI)", cf)
        else:                                   # virtual of classes of different groups
            conf[f] = ("compartilhada", "+".join(sorted(grps)), "virtual em varias classes (RTTI)", "confirmado")

    # --- propagation over the graph ---
    callers = carrega_chamadas(a.chamadas)
    libgrupos = {v[1] for v in conf.values() if v[0] in ("biblioteca", "gerado")}
    grupo = {f: (v[1] if v[0] in ("biblioteca", "gerado") else v[0]) for f, v in conf.items()}
    hip = propaga(tam, grupo, callers, libgrupos)
    # maps a hypothesis label back to the group
    rot2grp = {rot: gr for (gr, rot, _, _) in conf.values()}

    # --- builds the final classification of each function ---
    soma = collections.defaultdict(lambda: [0, 0])
    linhas = []
    for f in sorted(tam):
        if f in conf:
            gr, rot, ev, conff = conf[f]
        elif f in hip:
            r = hip[f]
            if r == "compartilhada":
                gr, rot, ev = "compartilhada", "", "chamada por 2+ grupos"
            else:
                gr, rot, ev = rot2grp.get(r, "biblioteca"), r, "chamada so por " + r
            conff = "hipotese"
        else:
            gr, rot, ev = "nao sei", "", ("cita so cabecalho" if f in cabecalho else "")
            conff = ""
        linhas.append((f"0x{f:x}", tam[f], gr, rot, ev, conff))
        k = soma[(gr, conff)]; k[0] += 1; k[1] += tam[f]

    # --- writes funcoes.csv ---
    with open(os.path.join(a.out, "funcoes.csv"), "w", newline="") as s:
        w = csv.writer(s, lineterminator="\n")
        w.writerow(["endereco", "tamanho", "grupo", "nome", "evidencia", "confianca"])
        w.writerows(linhas)

    # --- writes classes.csv ---
    with open(os.path.join(a.out, "classes.csv"), "w", newline="") as s:
        w = csv.writer(s, lineterminator="\n")
        w.writerow(["classe", "vtable", "n_virtuais", "grupo", "rotulo", "confianca"])
        for nome, vt, n, grupo_c, rot, cf in sorted(linhas_classe, key=lambda z: z[0]):
            w.writerow([nome, f"0x{vt:x}", n, grupo_c, rot, cf])

    # --- summary ---
    print("\n== resumo por grupo x confianca ==")
    for (gr, cf), (n, b) in sorted(soma.items(), key=lambda z: -z[1][1]):
        print(f"{n:7} func {b:11} B   {gr:14} {cf}")
    tot_n = sum(n for n, _ in soma.values()); tot_b = sum(b for _, b in soma.values())
    print(f"TOTAL {tot_n} funcoes, {tot_b} bytes")

    # --- test of hypothesis 0x140722400 ---
    antes = [f for f in tam if f < LIM_JOGO]
    cont = collections.Counter()
    for f in antes:
        g = conf[f][0] if f in conf else ("hip:" + hip[f] if f in hip else "nao sei")
        cont[g] += 1
    naolib = [f for f in antes if f in conf and conf[f][0] in ("biblioteca", "gerado")
              and conf[f][3] == "confirmado"]
    print(f"\n== teste 0x{LIM_JOGO:x}: {len(antes)} funcoes, {sum(tam[f] for f in antes)} bytes ==")
    print("  distribuicao:", dict(cont))
    print(f"  CONTRA a hipotese: {len(naolib)} funcoes de biblioteca/gerado CONFIRMADAS abaixo do limite")
    for f in sorted(naolib)[:12]:
        print(f"    0x{f:x} {conf[f][1]} ({conf[f][2]})")

    # --- error measurement ---
    print("\n== medida de erro da propagacao (esconde metade de FMOD e protobuf) ==")
    for lib, (tot, ok, err, nao) in mede_erro(tam, conf, callers, libgrupos).items():
        print(f"  {lib:9} escondidas {tot}: acertou {ok}, errou {err}, nao alcancou {nao}"
              f"  (recall {ok*100//max(tot,1)}%)")


if __name__ == "__main__":
    main()
