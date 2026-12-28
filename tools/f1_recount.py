#!/usr/bin/env python3
"""Recount of the "nao sei" (unknown) of mapa/funcoes-v2.csv: what is the real manual decode target.

Classifies each "nao sei" as provavel-lib / provavel-gerado / provavel-jogo / sem-sinal.
Everything is a triage HYPOTHESIS; the map is NOT changed. Only reads the exe (no RE tool).

Usage (at the repo root):  python3 -I tools/f1_recount.py
Outputs: docs/data/recount-naosei.csv and docs/RECOUNT.md
"""
import argparse, bisect, collections, csv, random, re, struct
import capstone

IB = 0x140000000
LIM_JOGO = 0x140722400          # docs/F1-mapa.md: the game is concentrated up to here
NVAPI_QI = 0x14185E458          # docs/F1-orfas-analise.md: pointer of the NVAPI stubs
CATS = ("provavel-lib", "provavel-gerado", "provavel-jogo", "sem-sinal")

# Ranges dominated by a static library (anchors of the map itself; bignum: docs/F1-bignum-id.md).
# They only count when the function has no game signal of its own.
FAIXAS_LIB = [
    (0x140A00000, 0x140A40000, "PCRE"),
    (0x140A40000, 0x140A4BCD0, "sljit/snowcrypt/libtommath"),
    (0x140AD0000, 0x140B20000, "protobuf"),
    (0x140B20000, 0x140B70000, "bgs-sdk/checkout"),
    (0x140B70000, 0x140C30000, "CASC"),
    (0x140C30000, 0x140C70000, "libcurl"),
    (0x140C70000, 0x140D60000, "FMOD/CRT"),
    (0x140D60000, 0x140DE0000, "FreeType/zlib/codecs/ICU"),
    (0x140DE0000, 0x140E30000, "bgs-sdk"),
    (0x140E40000, 0x140E80000, "Domino"),
]

# Text cited by the function itself. Specific terms: the game also calls and logs libs.
STR_LIB = [(n, re.compile(p)) for n, p in [
    ("curl", r"libcurl|CURLOPT|SOCKS[45]|Couldn't resolve (host|proxy)|Proxy-Authorization"),
    ("zlib", r"incorrect header check|invalid distance too far|invalid stored block lengths|(in|de)flate 1\.\d"),
    ("FreeType", r"FreeType|FT_Err|cannot open resource.*font"),
    ("FMOD", r"^FMOD |FMOD_OS_|fmod_[a-z]+\.cpp"),
    ("CRT", r"api-ms-win-|mscoree\.dll|^R60\d\d"),
    ("libjpeg", r"Corrupt JPEG|Bogus marker|JPEGMEM"),
    ("libvorbis", r"Xiph|libVorbis"),
    ("expat", r"not well-formed \(invalid token\)|unclosed CDATA"),
    ("PCRE", r"missing capturing bracket|PCRE"),
    ("ICU", r"^U_[A-Z_]+_ERROR"),
]]
STR_JOGO = re.compile(r"Error_(Party|Group|Clan)_|>>> Bnet|Bnet\w+::|\bsUI[A-Z]|Root\.NormalLayer|DT_[A-Z_]{4,}|\bx1_[A-Z]|Diablo")
GRUPOS_FORA = {"nao-classificado", "utilitarios-comuns"}   # M4: they do not prove it is game


class Exe:
    def __init__(self, path):
        self.b = open(path, "rb").read()
        pe = struct.unpack_from("<I", self.b, 0x3C)[0]
        n = struct.unpack_from("<H", self.b, pe + 6)[0]
        s = pe + 24 + struct.unpack_from("<H", self.b, pe + 20)[0]
        self.sec = []
        for i in range(n):
            o = s + i * 40
            vs, va, rs, ro = struct.unpack_from("<IIII", self.b, o + 8)
            self.sec.append((self.b[o:o + 8].rstrip(b"\0").decode("latin1"), IB + va, IB + va + min(vs, rs), ro))

    def secao(self, va):
        for nome, a, z, ro in self.sec:
            if a <= va < z:
                return nome, ro + va - a, z - va
        return None, None, 0

    def ler(self, va, n):
        _, off, resto = self.secao(va)
        return b"" if off is None else self.b[off:off + min(n, resto)]

    def texto(self, va):
        nome, off, resto = self.secao(va)
        if nome != ".rdata":
            return None
        m = re.match(rb"[\x20-\x7e\t\r\n]{5,200}", self.b[off:off + min(resto, 200)])
        return m.group(0).decode() if m else None


def varre(exe, funcs):
    """Disassembles each function: cited texts, references to other functions, NVAPI stub, thunk."""
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    inicios = {f[0] for f in funcs}
    textos, sai, nvapi, thunk = {}, {}, set(), set()
    rip = re.compile(r"\[rip ([+-]) (0x[0-9a-f]+|\d+)\]")
    for va, tam in funcs:
        ts, refs, mns = [], set(), []
        for addr, size, mn, op in md.disasm_lite(exe.ler(va, tam), va):
            mns.append(mn)
            alvo = None
            if (mn == "call" or mn[0] == "j") and op.startswith("0x"):
                alvo = int(op, 16)
            else:
                m = rip.search(op)
                if m:
                    alvo = addr + size + (1 if m[1] == "+" else -1) * int(m[2], 0)
                    if alvo == NVAPI_QI:
                        nvapi.add(va)
                    t = exe.texto(alvo)
                    if t:
                        ts.append(t)
            if alvo in inicios and alvo != va:
                refs.add(alvo)
        textos[va], sai[va] = ts, refs
        if tam <= 24 and mns and mns[-1] == "jmp" and all(x in ("jmp", "lea", "mov", "sub", "add") for x in mns[:-1]) and len(mns) <= 3:
            thunk.add(va)
    return textos, sai, nvapi, thunk


class Estrutural:
    """Rules that depend only on the label of others (neighborhood and graph): the ones that can be measured."""

    def __init__(self, rotulo, ordem, sai, entra):
        self.rot, self.sai, self.entra = rotulo, sai, entra
        self.anc = sorted(a for a in ordem if a in rotulo)

    def vizinhos(self, va, vao=0x4000):
        i = bisect.bisect_left(self.anc, va)
        j = i + 1 if i < len(self.anc) and self.anc[i] == va else i
        if i == 0 or j >= len(self.anc):
            return None
        a, z = self.anc[i - 1], self.anc[j]
        if va - a > vao or z - va > vao or self.rot[a] != self.rot[z]:
            return None
        return self.rot[a]

    def classe(self, va):
        viz = self.vizinhos(va)
        if viz == "gerado" and va >= LIM_JOGO:
            return "gerado", "vizinhanca-gerado", "media"
        cham = collections.Counter(self.rot[c] for c in self.entra.get(va, ()) if c in self.rot)
        if len(cham) == 1:
            g = next(iter(cham))
            if g != "gerado":
                return g, "chamadores", "media"
        if viz == "lib":
            return "lib", "vizinhanca-lib", "baixa"
        if not cham:
            usa = {self.rot[c] for c in self.sai.get(va, ()) if c in self.rot}
            if "jogo" in usa:          # lib does not call game; the reverse proves nothing
                return "jogo", "chama-jogo", "baixa"
        if viz == "jogo" and va < LIM_JOGO:
            return "jogo", "vizinhanca-jogo", "baixa"
        return None


def mede(rotulo, ordem, sai, entra, confirmados):
    """Hides 20% of the 16 KiB blocks and checks whether the structural rules recover the label."""
    res = collections.defaultdict(collections.Counter)
    for semente in range(5):
        rnd = random.Random(20261225 + semente)
        escondidos = {b for b in sorted({a >> 14 for a in rotulo}) if rnd.random() < 0.2}
        est = Estrutural({a: g for a, g in rotulo.items() if a >> 14 not in escondidos}, ordem, sai, entra)
        for a, g in rotulo.items():
            if a >> 14 not in escondidos:
                continue
            p = est.classe(a)
            for conj in ("todos", "confirmados") if a in confirmados else ("todos",):
                res[conj, p[0] if p else "nada"][g] += 1
    return res


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--exe", default="D3_280_x64.exe")
    ap.add_argument("--work", default="work")
    a = ap.parse_args()

    mapa = list(csv.DictReader(open("mapa/funcoes-v2.csv")))
    for r in mapa:
        r["va"], r["tam"] = int(r["endereco"], 16), int(r["tamanho"])
    ordem = sorted(r["va"] for r in mapa)
    funclet = {int(l.split()[0], 16) for l in open(a.work + "/ref/func-eh4.txt") if l.strip()}
    init = {int(r["funcao"], 16) for r in csv.DictReader(open("docs/data/f1-ref-func-nomeadas-tab.csv"))
            if r["nome_sugerido"].startswith(("dyn_init_", "atexit_", "init_"))}
    m2 = {int(r["endereco"], 16): r["biblioteca"] for r in csv.DictReader(open("docs/data/f1-m2-corrigido.csv"))
          if r["confianca"] == "baixa"}
    m4 = {int(r["endereco"], 16): r["grupo"] for r in csv.DictReader(open("docs/data/f1-m4-grupos-jogo.csv"))
          if r["grupo"] not in GRUPOS_FORA and not r["grupo"].startswith("sem-nome")}

    exe = Exe(a.exe)
    textos, sai, nvapi, thunk = varre(exe, [(r["va"], r["tam"]) for r in mapa])
    for arq in ("chamadas.tsv", "chamadas-indiretas.tsv"):
        for l in open(f"{a.work}/{arq}"):
            p = l.rstrip("\n").split("\t")
            if len(p) == 2 and int(p[0], 16) in sai:
                sai[int(p[0], 16)].update(int(x, 16) for x in p[1].split())
    entra = collections.defaultdict(set)
    for o, ds in sai.items():
        if o not in funclet:
            for d in ds:
                entra[d].add(o)

    curto = {"biblioteca": "lib", "gerado": "gerado", "jogo": "jogo"}
    rotulo = {r["va"]: curto[r["grupo"]] for r in mapa if r["grupo"] in curto and r["va"] not in funclet}
    confirmados = {r["va"] for r in mapa if r["confianca"] == "confirmado"}
    est = Estrutural(rotulo, ordem, sai, entra)

    def classifica(va):
        if va in funclet:
            return "gerado", "funclet-eh", "alta", "RVA na UnwindMap FH4 (func-eh4.txt)"
        if va in nvapi:
            return "lib", "nvapi", "alta", "stub NVAPI (usa 0x14185e458)"
        for nome, rx in STR_LIB:
            for t in textos[va]:
                if rx.search(t) and (va >= LIM_JOGO or est.vizinhos(va) != "jogo"):
                    return "lib", "string-lib", "media", f"{nome}: {t[:60]!r}"
        if m2.get(va, "").startswith("libtommath"):
            return "lib", "m2-bignum", "media", "M2 rebaixada: libtommath/libtomcrypt"
        for t in textos[va]:
            if STR_JOGO.search(t) and not any(i <= va < f for i, f, _ in FAIXAS_LIB):
                return "jogo", "string-jogo", "media", repr(t[:60])
        if va in m2 and va < 0x140700000:
            return "jogo", "onlineservice", "media", "M2 rebaixada: OnlineService escrito a mao (M2-verify)"
        if va in m4:
            return "jogo", "m4-grupo", "media", "grupo M4: " + m4[va]
        if va in init:
            return "gerado", "init-estatico", "media", "CRT$XC / atexit (nomeia-tab)"
        if va in thunk:
            return "gerado", "thunk", "media", "so salta para outra funcao"
        for i, f, nome in FAIXAS_LIB:
            if i <= va < f:
                return "lib", "faixa-lib", "media", nome
        p = est.classe(va)
        if p:
            return p[0], p[1], p[2], ""
        return None, "sem-sinal", "-", ""

    nome_cat = {"lib": "provavel-lib", "gerado": "provavel-gerado", "jogo": "provavel-jogo", None: "sem-sinal"}
    saida = []
    for r in mapa:
        if r["grupo"] == "nao sei":
            c, sub, conf, ev = classifica(r["va"])
            saida.append((r, nome_cat[c], sub, conf, ev))
    with open("docs/data/recount-naosei.csv", "w", newline="") as f:
        w = csv.writer(f, lineterminator="\n")
        w.writerow(["endereco", "tamanho", "categoria", "sinal", "confianca", "evidencia"])
        for r, c, sub, conf, ev in saida:
            w.writerow([r["endereco"], r["tam"], c, sub, conf, ev])

    n, by = collections.Counter(), collections.Counter()
    ns, bs = collections.Counter(), collections.Counter()
    for r, c, sub, conf, ev in saida:
        n[c] += 1; by[c] += r["tam"]; ns[c, sub] += 1; bs[c, sub] += r["tam"]
    jogo = [r for r in mapa if r["grupo"] == "jogo"]
    jogo_fora = [r for r in jogo if r["va"] in funclet or r["va"] in thunk]
    jogo_ok = [r for r in jogo if r["va"] not in funclet and r["va"] not in thunk]
    comp = [r for r in mapa if r["grupo"] == "compartilhada"]
    pj = [r for r, c, *_ in saida if c == "provavel-jogo"]
    ss = [r for r, c, *_ in saida if c == "sem-sinal"]
    soma = lambda l: sum(r["tam"] for r in l)
    ss_baixo = [r for r in ss if r["va"] < LIM_JOGO]
    ss_alto = [r for r in ss if r["va"] >= LIM_JOGO]
    grandes = sorted(jogo_ok + pj + ss, key=lambda r: -r["tam"])[:10]
    res = mede(rotulo, ordem, sai, entra, confirmados)

    L = ["# Recontagem das \"nao sei\": o alvo real de decode manual", "",
         "Gerado por `python3 -I tools/f1_recount.py` (nao editar a mao). Lista: `docs/data/recount-naosei.csv`.",
         "Tudo e **hipotese de triagem**: `mapa/funcoes-v2.csv` nao foi alterado.", "",
         f"## As {len(saida):,} \"nao sei\"".replace(",", "."), "",
         "| Categoria | Funcoes | Bytes |", "|---|---:|---:|"]
    L += [f"| {c} | {n[c]} | {by[c]} |" for c in CATS]
    L += [f"| **total** | **{len(saida)}** | **{sum(by.values())}** |", "",
          "## Estimativa do alvo de decode manual", "",
          "| Parcela | Funcoes | Bytes |", "|---|---:|---:|",
          f"| jogo ja no mapa (4 confirmadas + resto hipotese), sem funclet/thunk | {len(jogo_ok)} | {soma(jogo_ok)} |",
          f"| provavel-jogo | {len(pj)} | {soma(pj)} |",
          f"| sem-sinal | {len(ss)} | {soma(ss)} |",
          f"| **ALVO (teto)** | **{len(jogo_ok) + len(pj) + len(ss)}** | **{soma(jogo_ok) + soma(pj) + soma(ss)}** |",
          f"| piso: so o que tem sinal de jogo | {len(jogo_ok) + len(pj)} | {soma(jogo_ok) + soma(pj)} |",
          f"| meio: piso + sem-sinal abaixo de 0x140722400 | {len(jogo_ok) + len(pj) + len(ss_baixo)} | {soma(jogo_ok) + soma(pj) + soma(ss_baixo)} |", "",
          f"- Sem-sinal abaixo de 0x140722400: {len(ss_baixo)} ({soma(ss_baixo)} bytes). Acima: {len(ss_alto)} ({soma(ss_alto)} bytes).",
          f"- Do grupo \"jogo\" do mapa sairam {len(jogo_fora)} funclets/thunks ({soma(jogo_fora)} bytes).",
          f"- Fora da conta: {len(comp)} \"compartilhada\" ({soma(comp)} bytes).", "",
          "## Por sinal (a primeira regra que casa vence)", "",
          "| Categoria | Sinal | Funcoes | Bytes |", "|---|---|---:|---:|"]
    L += [f"| {c} | {s} | {v} | {bs[c, s]} |" for (c, s), v in sorted(ns.items(), key=lambda x: (CATS.index(x[0][0]), -x[1]))]
    L += ["", "## Erro medido (so vizinhanca e grafo)", "",
          "Esconde 20% dos blocos de 16 KiB entre as ja rotuladas (5 sorteios) e compara. Rotulo \"hipotese\" tambem veio",
          "em parte de vizinhanca, entao a coluna \"todos\" e otimista.", "",
          "| Previsto | Precisao (todos) | Casos | Precisao (so confirmados) | Casos |", "|---|---:|---:|---:|---:|"]
    for g in ("lib", "gerado", "jogo"):
        cel = []
        for conj in ("todos", "confirmados"):
            c = res[conj, g]; t = sum(c.values())
            cel += [f"{100 * c[g] / t:.0f}%" if t else "-", str(t)]
        L.append(f"| {g} | " + " | ".join(cel) + " |")
    tot = sum(sum(v.values()) for (conj, _), v in res.items() if conj == "todos")
    L += ["", f"Sem previsao: {100 * sum(res['todos', 'nada'].values()) / tot:.0f}% das escondidas.",
          "Nao medidos: funclet, NVAPI, strings, M2, M4, init, thunk e faixas fixas.", "",
          "## Ressalvas", "",
          "- Ha so 4 funcoes de jogo confirmadas: a precisao de \"jogo\" nao tem gabarito forte. A linha \"jogo / so confirmados\"",
         "  nao e precisao utilizavel: quase nao ha jogo confirmado para acertar, entao so aparecem os erros.",
         f"- Bytes concentrados: as 10 maiores do alvo somam {soma(grandes)} bytes; varias sao registro repetitivo de nomes de UI",
         "  (ex.: 0x140702030, 96 KB). Contagem de funcoes mede melhor o trabalho que bytes.",
          "- Faixa fixa assume biblioteca estatica contigua; codigo de cola do jogo dentro dela seria perdido.",
          "- Funclet nao e decodado a parte, mas o `try`/destrutor sai junto da funcao-mae.",
          "- \"sem-sinal\" inclui templates/STL instanciados e runtime sem texto; o teto esta inflado por eles.",
          "- Funcoes-folha fora do catalogo (472 do cat-leaf) nao estao no mapa v2 e nao entram aqui."]
    open("docs/RECOUNT.md", "w").write("\n".join(L) + "\n")
    print("\n".join(L))


if __name__ == "__main__":
    main()
