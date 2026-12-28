#!/usr/bin/env python3
"""Phase 1, track M2: takes the runtime/library functions of D3 2.8.0 x64 out of "nao sei" (unknown).

Output: CSV `endereco,biblioteca,confianca,evidencia`, only for functions the map marks "nao sei".

Strategies, in order (the first one that reaches the function counts):
  alta   import thunk     body is a `jmp [IAT]`
  alta   Ghidra name      FID/demangler from the catalog (CRT, zlib, bzip2); FID_conflict and STL = media
  alta   internal string  the function references text that only the library code uses
  media  neighborhood     between two functions of the SAME library, with no other library in between
  media  graph            everyone who calls it (or takes its address) is from the same library
  media  wrapper/STL      small and only calls CRT from the IAT, or only raises a container error

Usage: python3 -I tools/f1_assinaturas.py [--url U] [--cache DIR] [--out CSV] [--gap N] [--refresh]
Needs capstone. The bytes come from the RE tool the 1st time and stay in --cache. Read-only.
"""
import argparse, collections, csv, os, random, re, struct, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import f1_mapa as M  # catalog and client of the RE tool

IB = M.IB
DATA_INI, DATA_TAM = 0x1413de000, 0x7dc00          # initialized .data (function pointers)
IMPORT_DIR_RVA = 0x13d8598                          # PE import directory

# ---------------------------------------------------------------- internal strings
# Only messages from INSIDE the library. "CURLOPT_x falhou" is from TACT, not from curl.
STRINGS = [
    ("zlib", r"invalid (distance too far back|literal/length code|distance code|stored block lengths"
             r"|block type|window size|bit length repeat|code lengths set|code -- missing)"
             r"|incorrect (header|data|length) check|too many length or distance"
             r"|unknown header flags set|header crc mismatch| (in|de)flate 1\.2\.11 Copyright"),
    ("bzip2", r"bzip2/libbzip2|combined CRC = |using fallback sorting|bucket sorting \.\.\."
              r"|%d work, %d block, ratio|%6d unresolved strings|reconstructing block \.\.\."
              r"|depth %6d has |pass %d: size is %d, grp uses"),
    ("PCRE", r"this version of PCRE|PCRE does not support|argument is not a compiled regular expression"
             r"|argument not compiled in \d+ bit mode|internal error: (opcode not recognized"
             r"|missing capturing bracket|unexpected repeat)"),
    ("curl", r"Connection #%|Resolving timed out after|Connection timed out after %|^schannel: "
             r"|SSPI error: %s failed|cf_socket_|connect\+handshake %s|^DoH |a DoH request is completed"
             r"|Failed to encode DoH|Too large response headers|splay node = %d"
             r"|cookie contains TAB|skipped cookie with bad tailmatch|easy handle already used"
             r"|libcurl understands %s|CURL_SSL_BACKEND|Unsupported proxy scheme for"
             r"|connect timeout after %I64d|bytes/sec transferred the last|select/poll on SSL socket"
             r"|parameter value passed via CURLOPT_SSLVERSION|public key does not match pinned"
             r"|using weak random seed|unsupported transport type %d|Failed to read remote certificate"),
    ("CASC", r"cascLRU|TACT (Task|Curl|AIO)|\b[CEP]-Key: %|[Ee]-spec|BLTE|KMT (file|data|shared)"
             r"|dynamic\.compaction|dynamic_container\.|read_file\.[a-z_]+\.|[Tt]act instance"
             r"|No NGDP |armadillo key file"),
]

# Static libraries (own objects, contiguous in the exe): neighborhood only applies to these.
# protobuf/blz/C++ runtime are left out: they are templates spread all over the game code.
CONTIGUAS = {"zlib", "bzip2", "PCRE", "curl", "CASC", "FMOD", "CRT (MS)", "cross-ssl (bgs)",
             "bgs-sdk", "bgs-sdk (gerado)", "telemetria (gerado)"}
# CRT/STL do not propagate through the graph: the runtime does not call the game, and what is inline is everywhere.
SEM_GRAFO = {"CRT (MS)", "runtime C++ (MS)", "jogo"}
# names that only exist in the CRT's static startup objects (serve as anchors)
PARTIDA = re.compile(r"^(__(scrt|GS|security|chkstk|dyn_tls|raise_security)|_onexit$|atexit$|entry$"
                     r"|capture_(current|previous)_context|_Init_thread)")

# Ghidra name -> (library, confidence)
NOMES = [
    (r"^(BZ2_|BZ2)", "bzip2", "alta"),
    (r"^(read_buf|slide_hash|bi_flush|bi_windup|pqdownheap|_tr_init)$", "zlib", "alta"),
    (r"deleting_destructor", None, ""),            # the compiler generates it for game classes too
    (r"^FID_conflict:_Change_array|^deallocate|^getTerminatedBuffer|^_Med3_unchecked|^_X|^_Random",
     "runtime C++ (MS)", "media"),
    (r"^FID_conflict:", "CRT (MS)", "media"),
    (r"^~?CAtl|^_com_error", "ATL/COM (MS)", "alta"),
    (r"^(__(scrt|GS|security|chkstk|Array|dyn_tls|raise_security|common_s|l1::)|_guard_|_onexit$|atexit$"
     r"|entry$|capture_(current|previous)_context|_Init_thread|`?eh_vector|`?vector_constructor"
     r"|tls_callback_|snprintf$|vsnprintf$|sscanf$|_snwprintf_s$)", "CRT (MS)", "alta"),
]

CRT_DLL = re.compile(r"^(api-ms-win-crt|VCRUNTIME)", re.I)


def lib_de_dll(dll):
    if CRT_DLL.match(dll):
        return "CRT (MS)"
    if dll.upper().startswith("MSVCP"):
        return "runtime C++ (MS)"
    if dll.startswith("icu"):
        return "ICU"
    return "thunk " + dll.split(".")[0].upper()


# ---------------------------------------------------------------- input
def le_faixa(rea, nome, ini, tam):
    f = os.path.join(rea.dir, nome)
    if os.path.exists(f) and not rea.refresh:
        return open(f, "rb").read()
    buf = bytearray()
    while len(buf) < tam:
        r = rea._call("read_bytes", {"address": hex(ini + len(buf)), "length": min(1 << 20, tam - len(buf))})
        buf += bytes.fromhex((r.get("normalized_result") or r.get("raw_result") or r)["bytes_hex"])
    open(f, "wb").write(buf)
    return bytes(buf)


def le_iat(rd):
    """address of the IAT slot -> (dll, symbol)."""
    def off(rva): return rva + IB - M.RDATA_INI
    def texto(rva): return rd[off(rva):rd.index(0, off(rva))].decode("ascii", "replace")
    iat, o = {}, off(IMPORT_DIR_RVA)
    while True:
        ilt, _, _, nome, first = struct.unpack_from("<IIIII", rd, o); o += 20
        if not nome:
            return iat
        dll, i = texto(nome), 0
        while True:
            v = struct.unpack_from("<Q", rd, off(ilt or first) + 8 * i)[0]
            if not v:
                break
            iat[IB + first + 8 * i] = (dll, f"ordinal {v & 0xffff}" if v >> 63 else texto(v + 2))
            i += 1


def carrega_nomes(caminho):
    nomes = {}
    for l in open(caminho):
        p = l.rstrip("\n").split(" ", 3)
        if p[0] == "F" and len(p) == 4 and not p[3].startswith(("FUN_", "thunk_FUN_")):
            nomes[int(p[1], 16)] = p[3]
    return nomes


def desmonta(catalogo, texto, inicios):
    """Per function: instructions, direct calls (call/jmp to the start of a function) and RIP refs."""
    import capstone
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    faixas, cur = collections.defaultdict(list), None
    for l in open(catalogo):
        p = l.split()
        if p and p[0] == "F":
            cur = int(p[1], 16)
        elif p and p[0] == "R" and cur is not None:
            faixas[cur].append((int(p[1], 16), int(p[2], 16)))
    rip = re.compile(r"\[rip ([+-]) (0x[0-9a-f]+|\d+)\]")
    ins, refs, calls = {}, {}, {}
    for f in inicios:
        l, r, c = [], set(), set()
        for a, b in faixas[f]:
            for end, tam, mn, op in md.disasm_lite(texto[a - M.TEXT_INI:b - M.TEXT_INI], a):
                alvo = None
                m = rip.search(op) if "rip" in op else None
                if m:
                    v = int(m[2], 0)
                    alvo = end + tam + (v if m[1] == "+" else -v)
                    r.add(alvo)
                elif (mn == "call" or mn[0] == "j") and op.startswith("0x"):
                    alvo = int(op, 16)
                    if alvo in inicios and alvo != f:
                        c.add(alvo)
                l.append((mn, op, alvo))
        ins[f], refs[f], calls[f] = l, r, c
    return ins, refs, calls


# ---------------------------------------------------------------- neighborhood and graph
def vizinhanca(ordem, lib, gap):
    """lib: function -> known library. Returns function without lib -> (lib, before, after, n)."""
    res, ant, vao = {}, None, []
    for f in ordem:
        l = lib.get(f)
        if l is None:
            vao.append(f)
            continue
        if ant and lib[ant] == l and l in CONTIGUAS and len(vao) <= gap:
            for g in vao:
                res[g] = (l, ant, f, len(vao))
        ant, vao = f, []
    return res


def grafo(funcs, lib, chamadores, ancorada):
    """Without lib and with all callers in the same library -> that one. Iterates until stable."""
    res, mudou = {}, True
    while mudou:
        mudou = False
        for f in funcs:
            if f in lib or f in res or f in ancorada or not chamadores.get(f):
                continue
            gs = {lib.get(c) or (res[c][0] if c in res else None) for c in chamadores[f]}
            if len(gs) == 1 and None not in gs and not gs & SEM_GRAFO:
                res[f] = (gs.pop(), len(chamadores[f]), min(chamadores[f]))
                mudou = True
    return res


def holdout(ordem, lib, chamadores, ancorada, gap, rng_seed=42):
    """Hides half of the known functions and measures how many each rule recovers right/wrong."""
    rng = random.Random(rng_seed)
    esconde = {f for f in sorted(lib) if rng.random() < 0.5}
    visto = {f: l for f, l in lib.items() if f not in esconde}
    saida = {}
    for nome, achado in (("vizinhanca", vizinhanca(ordem, visto, gap)),
                         ("grafo", grafo(ordem, visto, chamadores, ancorada))):
        c = collections.defaultdict(lambda: [0, 0])
        for f, v in achado.items():
            if f in esconde:
                c[v[0]][0 if v[0] == lib[f] else 1] += 1
        saida[nome] = c
    return saida


# ----------------------------------------------------------------
def main():
    raiz = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--ghidra", default="work/ghidra.txt", help="catalogo de funcoes")
    ap.add_argument("--mapa", default=os.path.join(raiz, "mapa/funcoes.csv"), help="mapa da Fase 1")
    ap.add_argument("--url", default="http://127.0.0.1:7814", help="ferramenta de RE")
    ap.add_argument("--cache", default=os.path.join(raiz, "work"), help="bytes crus (fora do git)")
    ap.add_argument("--out", default=os.path.join(raiz, "work/assinaturas-runtime.csv"))
    ap.add_argument("--gap", type=int, default=24, help="maximo de funcoes num vao de vizinhanca")
    ap.add_argument("--refresh", action="store_true", help="le os bytes de novo pela ferramenta de RE")
    a = ap.parse_args()

    tam, _ = M.carrega_catalogo(a.ghidra)
    ordem = sorted(tam)
    mapa = {int(x["endereco"], 16): x for x in csv.DictReader(open(a.mapa))}
    ns = {f for f, x in mapa.items() if x["grupo"] == "nao sei"}
    rea = M.REA(a.url, a.cache, a.refresh)
    texto = le_faixa(rea, "text.bin", M.TEXT_INI, M.TEXT_FIM - M.TEXT_INI)
    rd = rea.rdata()
    dados = le_faixa(rea, "data.bin", DATA_INI, DATA_TAM)
    iat = le_iat(rd)
    nomes = carrega_nomes(a.ghidra)
    ins, refs, calls = desmonta(a.ghidra, texto, set(tam))

    strings = {M.RDATA_INI + m.start(): m.group().decode()
               for m in re.finditer(rb"[\x20-\x7e\t\n\r]{4,}(?=\0)", rd)}

    out = {}                                  # "nao sei" function -> (lib, confidence, evidence)
    def marca(f, lib, conf, ev):
        if f in ns and f not in out:
            out[f] = (lib, conf, ev)

    # 1) import thunk; 2) thunk of thunk
    imports = {}
    for f in ordem:
        i = ins[f]
        if len(i) == 1 and i[0][0] == "jmp" and i[0][2] in iat:
            dll, s = iat[i[0][2]]
            imports[f] = (dll, s)
            marca(f, lib_de_dll(dll), "alta", f"thunk: jmp [IAT {dll}!{s}]")

    # 3) Ghidra name
    por_nome = {}
    for f, n in nomes.items():
        if f in imports:
            continue
        regra = next((r for r in NOMES if re.search(r[0], n)), None)
        if regra and regra[1]:
            curto = re.sub(r'[,"]', " ", n)[:60]
            por_nome[f] = (regra[1], regra[2])
            marca(f, regra[1], regra[2], f"nome do Ghidra: {curto}")

    # 4) internal string (anchors even the ones already classified by the map)
    por_string = {}
    for f in ordem:
        for r in sorted(refs[f]):
            s = strings.get(r)
            lib = s and next((l for l, rx in STRINGS if re.search(rx, s)), None)
            if lib:
                por_string[f] = lib
                limpa = re.sub(r"\s+", " ", s).replace('"', "'")[:70]
                marca(f, lib, "alta", f"cita 0x{r:x} '{limpa}'")
                break

    # anchors: direct evidence only (confirmed map, internal string, strong name, CRT thunk)
    lib = {}
    for f, x in mapa.items():
        if x["confianca"] == "confirmado" and x["grupo"] in ("biblioteca", "gerado"):
            lib[f] = x["nome"]
    for f, l in por_string.items():
        lib.setdefault(f, l)
    for f, (l, conf) in por_nome.items():
        if conf == "alta" and (l != "CRT (MS)" or PARTIDA.search(nomes[f])):
            lib.setdefault(f, l)
    # a CRT thunk only anchors inside a block of thunks (isolated in the middle of the game it proves nothing)
    for i, f in enumerate(ordem):
        if f in imports and CRT_DLL.match(imports[f][0]) and any(
                g in imports for g in ordem[max(i - 1, 0):i] + ordem[i + 1:i + 2]):
            lib.setdefault(f, "CRT (MS)")
    # a confirmed game class cuts the neighborhood
    for f, x in mapa.items():
        if x["grupo"] == "jogo":
            lib.setdefault(f, "jogo")

    chamadores = collections.defaultdict(set)
    for f in ordem:
        for c in calls[f]:
            chamadores[c].add(f)
        for r in refs[f]:                     # lea of a function = callback
            if r in tam and r != f:
                chamadores[r].add(f)
    # address stored in a data table (vtable/callback): there is a caller we do not see
    em_dados = set()
    for blob in (rd, dados):
        em_dados.update(v for (v,) in struct.iter_unpack("<Q", blob[:len(blob) & ~7]) if v in tam)

    medida = holdout(ordem, {f: l for f, l in lib.items() if l != "jogo"}, chamadores, em_dados, a.gap)

    # 5) neighborhood and graph, alternating until no change (only the anchors enclose gaps)
    for f, (l, ant, dep, n) in vizinhanca(ordem, lib, a.gap).items():
        marca(f, l, "media", f"entre 0x{ant:x} e 0x{dep:x} ({l}); vao de {n} sem outra lib")
    conhecido = dict(lib)
    for f, (l, _c, _e) in out.items():
        conhecido.setdefault(f, l)
    for f, (l, n, c) in grafo(ordem, conhecido, chamadores, em_dados).items():
        marca(f, l, "media", f"{n} chamador(es) todos {l}; ex. 0x{c:x}")

    # 6) CRT wrappers and STL helpers
    for f in ordem:
        if f not in ns or f in out or tam[f] > 64:
            continue
        externos = [x[2] for x in ins[f] if (x[0] in ("call", "jmp")) and x[2] in iat]
        externos += [x[2] for c in calls[f] if c in imports
                     for x in ins[c]]
        outros = [c for c in calls[f] if c not in imports]
        if not externos or outros:
            continue
        simbolos = [iat[e] for e in externos]
        if all(re.match(r"\?_X", s) for _d, s in simbolos):
            marca(f, "runtime C++ (MS)", "media", "so levanta erro de container: " + simbolos[0][1].split("@")[0][1:])
        elif tam[f] <= 32 and all(CRT_DLL.match(d) for d, _s in simbolos):
            marca(f, "CRT (MS)", "media", f"wrapper de {tam[f]} B so chama {simbolos[0][1]}")

    os.makedirs(os.path.dirname(a.out) or ".", exist_ok=True)
    with open(a.out, "w", newline="") as s:
        w = csv.writer(s, lineterminator="\n")
        w.writerow(["endereco", "biblioteca", "confianca", "evidencia"])
        for f in sorted(out):
            w.writerow([f"0x{f:x}", *out[f]])

    cont = collections.defaultdict(lambda: [0, 0, 0])
    for f, (l, conf, _e) in out.items():
        cont[l][0 if conf == "alta" else 1] += 1
        cont[l][2] += tam[f]
    print(f"{'biblioteca':28} {'alta':>6} {'media':>6} {'total':>6} {'bytes':>10}")
    for l, (al, me, b) in sorted(cont.items(), key=lambda z: -(z[1][0] + z[1][1])):
        print(f"{l:28} {al:6} {me:6} {al + me:6} {b:10}")
    al = sum(v[0] for v in cont.values()); me = sum(v[1] for v in cont.values())
    print(f"{'TOTAL':28} {al:6} {me:6} {al + me:6} {sum(v[2] for v in cont.values()):10}")
    print(f"\nde {len(ns)} 'nao sei': classificadas {len(out)}, restam {len(ns) - len(out)}")
    print(f"gravado em {a.out}")

    print(f"\n== holdout (metade das conhecidas escondida, gap={a.gap}) ==")
    for regra, c in medida.items():
        ok = sum(v[0] for v in c.values()); err = sum(v[1] for v in c.values())
        print(f"{regra}: certo {ok}, errado {err}, precisao {100 * ok / max(ok + err, 1):.1f}%")
        for l, (o, e) in sorted(c.items(), key=lambda z: -sum(z[1])):
            print(f"    {l:24} {o:5} {e:5}")


if __name__ == "__main__":
    main()
