#!/usr/bin/env python3
"""Batch test generator (Phase 2). Reads single-source .lista files and generates files
COMMITTED to the repo (the Linux CI runs with --check and fails if they diverge; the
Windows agent has no Python).

From the main source src/win/funcoes.lista:
  src/win/generated/thunks.asm      one MASM thunk per function (MAKE_THUNK)
  src/win/generated/detours.inc     typedefs, g_*_orig/entry and the detours
  src/win/generated/rows.inc        tabela_gerada() (registry rows)
  tests/generated/runner_casos.inc  per-function routine for the native runner
  tests/generated/runner_glue.inc   roda_<nome>() + CASOS[] of tools/orig_runner.cpp
  tests/generated/catalogo.txt      name<TAB>va<TAB>purity<TAB>domain
From the test source tests/gen/funcoes_teste.lista (made-up functions that exercise
the generator's edges — null, overlap, partial output, region > 4 KiB):
  tests/generated/teste/detours.inc

Usage: python3 tools/gen.py [--check]
"""
import os
import sys

RAIZ = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CPP_RET = {"void": "void", "i32": "std::uint32_t", "f32": "float"}
FLAVOR = {"i32": 0, "f32": 1, "void": 2}
DOMINIOS = {"quat", "rotmat", "nome", "bytes", "generico"}
CPP_TIPO = {"i32": "std::uint32_t", "i64": "std::size_t", "f32": "float",
            "inptr_f32": "const float*", "outptr_f32": "float*",
            "inoutptr_f32": "float*", "inptr_bytes": "const void*",
            "inptr_cstr": "const char*"}
PTR_KINDS = {"inptr_f32", "outptr_f32", "inoutptr_f32", "inptr_bytes", "inptr_cstr"}
FLOATPTR_KINDS = {"inptr_f32", "outptr_f32", "inoutptr_f32"}
OUT_KINDS = {"outptr_f32", "inoutptr_f32"}


class Erro(SystemExit):
    pass


def parse_arg(tok, ctx):
    p = tok.split(":")
    k = p[0]
    a = {"kind": k}
    try:
        if k in ("i32", "i64", "f32"):
            a["name"] = p[1]
        elif k in ("inptr_f32", "outptr_f32", "inoutptr_f32"):
            a["n"] = int(p[1]); a["name"] = p[2]
        elif k == "inptr_bytes":
            a["sizearg"] = int(p[1][1:]); a["name"] = p[2]
        elif k == "inptr_cstr":
            a["name"] = p[1]
        else:
            raise Erro(f"{ctx}: arg de tipo desconhecido: {tok}")
    except (IndexError, ValueError):
        raise Erro(f"{ctx}: arg malformado: {tok}")
    return a


def parse(path):
    funcs, vistos_nome, vistos_va = [], set(), set()
    with open(path, encoding="utf-8") as f:
        for i, ln in enumerate(f, 1):
            ln = ln.rstrip("\n")
            if not ln or ln.startswith("#") or ln.startswith("nome\t"):
                continue
            ctx = f"{os.path.relpath(path, RAIZ)}:{i}"
            c = ln.split("\t")
            if len(c) != 9:
                raise Erro(f"{ctx}: esperadas 9 colunas, achei {len(c)}")
            nome, va, ret, args, pureza, flags, dominio, impl, prologo = c
            if not nome or nome in vistos_nome:
                raise Erro(f"{ctx}: nome vazio ou repetido: {nome!r}")
            vistos_nome.add(nome)
            if not va.startswith("0x") or va in vistos_va:
                raise Erro(f"{ctx}: endereço inválido ou repetido: {va!r}")
            try:
                int(va, 16)
            except ValueError:
                raise Erro(f"{ctx}: endereço não-hex: {va!r}")
            vistos_va.add(va)
            if ret not in CPP_RET:
                raise Erro(f"{ctx}: retorno desconhecido: {ret!r}")
            if flags != "-":
                raise Erro(f"{ctx}: flag desconhecida: {flags!r}")
            if dominio not in DOMINIOS:
                raise Erro(f"{ctx}: dominio desconhecido: {dominio!r}")
            if len(prologo) != 32 or any(ch not in "0123456789abcdefABCDEF" for ch in prologo):
                raise Erro(f"{ctx}: prologo deve ter 32 hex, achei {prologo!r}")
            arglist = [parse_arg(t, ctx) for t in args.split(";")]
            if len(arglist) > 4:
                raise Erro(f"{ctx}: {len(arglist)} args; o thunk só cobre 4 (quinto na pilha: pedir ao equipe)")
            funcs.append({"nome": nome, "va": va, "ret": ret, "args": arglist,
                          "pureza": pureza, "flags": flags, "dominio": dominio,
                          "impl": nome if impl == "-" else impl, "prologo": prologo})
    return funcs


# ------------------------------------------------------------------- thunks.asm
def gen_thunks(funcs):
    out = ["; GERADO por tools/gen.py. NAO EDITAR.", "INCLUDE thunk_macro.inc", ""]
    out += [f"EXTERN {f['nome']}_detour:PROC" for f in funcs]
    out += ["", ".code", ""]
    out += [f"MAKE_THUNK {f['nome']}_thunk, {f['nome']}_detour, {FLAVOR[f['ret']]}" for f in funcs]
    out += ["", "END", ""]
    return "\n".join(out)


# ------------------------------------------------------------------- detours.inc
def types(f):
    return ", ".join(CPP_TIPO[a["kind"]] for a in f["args"])


def arglist(f):
    return ", ".join(f"{CPP_TIPO[a['kind']]} {a['name']}" for a in f["args"])


def nbytes(a):
    return a["n"] * 4


def gen_detour(f):
    nome, impl, ret = f["nome"], f["impl"], f["ret"]
    names = [a["name"] for a in f["args"]]
    orig = f"g_{nome}_orig({', '.join(names)})"
    ptrs = [a for a in f["args"] if a["kind"] in PTR_KINDS]
    fptrs = [a for a in f["args"] if a["kind"] in FLOATPTR_KINDS]
    outs = [a for a in f["args"] if a["kind"] in OUT_KINDS]
    tem_grande = any(nbytes(a) > 4096 for a in outs)
    rr = "" if ret == "void" else "return "

    L = [f"using {nome}_Fn = {CPP_RET[ret]} (*)({types(f)});",
         f"{nome}_Fn g_{nome}_orig = nullptr;",
         f"Entry* g_{nome}_entry = nullptr;",
         "",
         f'extern "C" {CPP_RET[ret]} {nome}_detour({arglist(f)}) {{',
         f'    MarcaAtiva ativa("{nome}");',
         f"    Entry* e = g_{nome}_entry;",
         "    if (e) e->chamadas.fetch_add(1, std::memory_order_relaxed);"]
    if ret == "void":
        L.append(f"    if (e && e->modo == Mode::original && g_{nome}_orig) {{ {orig}; return; }}")
    else:
        L.append(f"    if (e && e->modo == Mode::original && g_{nome}_orig) return {orig};")
    L.append(f"    if (e && e->modo == Mode::comparar && g_{nome}_orig) {{")

    def pula(coment):
        L.append(f"        e->nao_comparadas.fetch_add(1, std::memory_order_relaxed);  // {coment}")
        if ret == "void":
            L.append(f"        {orig}; return;")
        else:
            L.append(f"        return {orig};")

    if tem_grande:
        # (#1) region > 4 KiB: does not compare or build a buffer on the stack.
        pula("saida > 4 KiB")
    else:
        L.append("        bool comparavel = true;")
        if ptrs:  # (#4) null in any pointer -> original only
            cond = " || ".join(f"!{a['name']}" for a in ptrs)
            L.append(f"        if ({cond}) comparavel = false;")
        # (#3) partial overlap between float regions
        for i in range(len(fptrs)):
            for j in range(i + 1, len(fptrs)):
                p, q = fptrs[i], fptrs[j]
                sp, sq = nbytes(p), nbytes(q)
                L.append(f"        if (comparavel && sobrepoe({p['name']}, {sp}, {q['name']}, {sq})"
                         f" && !({p['name']} == {q['name']} && {sp} == {sq})) comparavel = false;")
        L.append("        if (!comparavel) {")
        L.append("        " + ("    " + f"e->nao_comparadas.fetch_add(1, std::memory_order_relaxed);"))
        if ret == "void":
            L.append(f"            {orig}; return;")
        else:
            L.append(f"            return {orig};")
        L.append("        }")
        # snapshots of the inptr_f32/inoutptr (may be aliased by an output)
        snap = {}
        for a in fptrs:
            if a["kind"] in ("inptr_f32", "inoutptr_f32"):
                s = f"{a['name']}_s"
                L.append(f"        float {s}[{a['n']}]; std::memcpy({s}, {a['name']}, {nbytes(a)});")
                snap[a["name"]] = s
        # pure outputs: local buffer initialized with the current content (#2)
        our = {}
        for a in outs:
            if a["kind"] == "outptr_f32":
                loc = f"{a['name']}_n"
                L.append(f"        float {loc}[{a['n']}]; std::memcpy({loc}, {a['name']}, {nbytes(a)});")
                ptr = f"{a['name']}_our"
                L.append(f"        float* {ptr} = {loc};")
                for b in fptrs:
                    if b["kind"] in ("inptr_f32", "inoutptr_f32"):
                        L.append(f"        if ({a['name']} == {b['name']}) {ptr} = {snap[b['name']]};")
                our[a["name"]] = ptr
            else:  # inoutptr: ours runs over its own snapshot
                our[a["name"]] = snap[a["name"]]
        our_args = []
        for a in f["args"]:
            n = a["name"]
            if a["kind"] == "inptr_f32":
                our_args.append(snap[n])
            elif a["kind"] in OUT_KINDS:
                our_args.append(our[n])
            else:
                our_args.append(n)  # scalar / cstr / bytes (read-only): uses the real one
        our_call = f"d3priv::{impl}({', '.join(our_args)})"
        if ret == "void":
            L.append(f"        {our_call};")
            L.append(f"        {orig};")
            L.append("        bool dif = false;")
        else:
            L.append(f"        const {CPP_RET[ret]} nret = {our_call};")
            L.append(f"        const {CPP_RET[ret]} oret = {orig};")
            L.append("        bool dif = " + ("!bits_iguais(oret, nret);" if ret == "f32" else "(oret != nret);"))
        for a in outs:
            L.append(f"        if (std::memcmp({a['name']}, {our[a['name']]}, {nbytes(a)}) != 0) dif = true;")
        L.append(f'        if (dif) registra_dif(e, "{nome}");')
        L.append(f"        return{' oret' if ret != 'void' else ''};")
    L.append("    }")
    L.append(f"    {rr}d3priv::{impl}({', '.join(names)});")
    L.append("}")
    return "\n".join("    " + x if x else x for x in L)


def gen_detours(funcs):
    out = ["// GERADO por tools/gen.py. NAO EDITAR.",
           "// Incluído dentro de namespace d3priv::win (ver functions.cpp / teste).", ""]
    for f in funcs:
        out.append(gen_detour(f)); out.append("")
    return "\n".join(out)


# ------------------------------------------------------------------- rows.inc
def prologo_bytes(h):
    return ", ".join(f"0x{h[i:i+2]}" for i in range(0, 32, 2))


def gen_rows(funcs):
    out = ["// GERADO por tools/gen.py. NAO EDITAR.", "",
           "inline std::vector<Swappable> tabela_gerada() {", "    return {"]
    for f in funcs:
        out.append(f'        {{"{f["nome"]}", {f["va"]}ull,')
        out.append(f'         {{{prologo_bytes(f["prologo"])}}},')
        out.append(f'         reinterpret_cast<void*>(&{f["nome"]}_thunk),'
                   f' reinterpret_cast<void**>(&g_{f["nome"]}_orig), &g_{f["nome"]}_entry, false}},')
    out += ["    };", "}", ""]
    return "\n".join(out)


# -------------------------------------------------- runner_casos.inc / catalog
def gen_runner(funcs):
    out = ["// GERADO por tools/gen.py. NAO EDITAR. Incluído por tools/orig_runner.cpp.", ""]
    for f in funcs:
        out.append(f"CASO({f['nome']}, {f['va']}, {f['ret']}, {f['dominio']}, {f['impl']})")
    out.append("")
    return "\n".join(out)


# ------------------------------------------------------------- runner_glue.inc
def entrada_floats(dominio, var, n):
    # Generator of the COMMON inputs; in the extremes the Rng ignores the domain.
    if dominio == "quat" and n == 4:
        return f"rng.quat({var});"
    if dominio == "rotmat" and n == 9:
        return f"rng.rotmat({var});"
    return f"rng.quaisquer({var}, {n});"


def gen_roda(f):
    nome, impl, ret, dom, args = f["nome"], f["impl"], f["ret"], f["dominio"], f["args"]
    # scalar that gives the size of an inptr_bytes: arg index -> buffer name
    tamanhos = {}
    for a in args:
        if a["kind"] == "inptr_bytes":
            k = a["sizearg"]
            if k >= len(args) or args[k]["kind"] not in ("i32", "i64"):
                raise Erro(f"{nome}: tamanho de {a['name']} tem de ser um arg i32/i64, achei =:{k}")
            tamanhos.setdefault(k, []).append(a["name"])

    decl, orig_args, nossa_args, saidas = [], [], [], []
    # the scalars come first: the size needs to exist before filling the buffer
    for i, a in sorted(enumerate(args), key=lambda x: x[1]["kind"] in PTR_KINDS):
        k, v = a["kind"], "a_" + a["name"]
        if k in ("i32", "i64"):
            if i in tamanhos:
                decl.append(f"const {CPP_TIPO[k]} {v} = rng.tamanho();")
            else:
                decl.append(f"const {CPP_TIPO[k]} {v} = static_cast<{CPP_TIPO[k]}>(rng.g());")
        elif k == "f32":
            gera = "rng.escalar01()" if dom in ("quat", "rotmat") else "rng.escalar()"
            decl.append(f"const float {v} = {gera};")
        elif k == "inptr_f32":
            decl.append(f"alignas(16) float {v}[{a['n']}]; {entrada_floats(dom, v, a['n'])}")
        elif k in OUT_KINDS:
            n = a["n"]
            decl.append(f"alignas(16) float {v}_o[{n}], {v}_n[{n}];")
            if k == "outptr_f32":  # same garbage in both: a partial output shows up equal
                decl.append(f"std::memset({v}_o, 0xCD, sizeof {v}_o);")
            else:
                decl.append(entrada_floats(dom, f"{v}_o", n))
            decl.append(f"std::memcpy({v}_n, {v}_o, sizeof {v}_o);")
            saidas.append((v, n))
        elif k == "inptr_bytes":
            tam = "a_" + args[a["sizearg"]]["name"]
            decl.append(f"unsigned char {v}[kMaxBytes]; rng.bytes({v}, {tam});")
        else:  # inptr_cstr
            decl.append(f"char {v}[kMaxNome]; rng.nome({v});")
    for a in args:
        v = "a_" + a["name"]
        orig_args.append(v + "_o" if a["kind"] in OUT_KINDS else v)
        nossa_args.append(v + "_n" if a["kind"] in OUT_KINDS else v)

    nossa = f"d3priv::{impl}({', '.join(nossa_args)})"
    orig = f"orig({', '.join(orig_args)})"
    L = [f"// {nome}: original em {f['va']}",
         f"static void roda_{nome}(const Arena& ar, Stats& st, long N, Rng& rng) {{",
         f"    using Fn = {CPP_RET[ret]} (__attribute__((ms_abi)) *)({types(f)});",
         f"    const auto orig = reinterpret_cast<Fn>(ar.at({f['va']}ull));",
         "    for (long i = 0; i < N; ++i) {"]
    L += ["        " + x for x in decl]
    L.append("        Res res;")
    # ours first: inputs are const for it; the original does not dirty them before
    if ret == "void":
        L += [f"        {nossa};", f"        {orig};"]
    else:
        L += [f"        const {CPP_RET[ret]} nret = {nossa};",
              f"        const {CPP_RET[ret]} oret = {orig};"]
        L.append("        res.floats(&oret, &nret, 1);" if ret == "f32"
                 else "        res.dif |= oret != nret;")
    L += [f"        res.floats({v}_o, {v}_n, {n});" for v, n in saidas]
    L += ["        st.soma(res);", "    }", "}", ""]
    return "\n".join(L)


def gen_glue(funcs):
    out = ["// GERADO por tools/gen.py. NAO EDITAR. Incluído por tools/orig_runner.cpp.", ""]
    out += [gen_roda(f) for f in funcs]
    out.append("static const Caso CASOS[] = {")
    for f in funcs:
        floats = any(a["kind"] in FLOATPTR_KINDS or a["kind"] == "f32" for a in f["args"])
        out.append(f'    {{"{f["nome"]}", "{f["dominio"]}", &roda_{f["nome"]}, '
                   f'{"true" if floats else "false"}}},')
    out += ["};", ""]
    return "\n".join(out)


def gen_catalogo(funcs):
    return "".join(f"{f['nome']}\t{f['va']}\t{f['pureza']}\t{f['dominio']}\n" for f in funcs)


JOBS = [
    ("src/win/funcoes.lista", [
        ("src/win/generated/thunks.asm", gen_thunks),
        ("src/win/generated/detours.inc", gen_detours),
        ("src/win/generated/rows.inc", gen_rows),
        ("tests/generated/runner_casos.inc", gen_runner),
        ("tests/generated/runner_glue.inc", gen_glue),
        ("tests/generated/catalogo.txt", gen_catalogo),
    ]),
    ("tests/gen/funcoes_teste.lista", [
        ("tests/generated/teste/detours.inc", gen_detours),
    ]),
]


def main():
    check = "--check" in sys.argv
    rc = 0
    for lista_rel, alvos in JOBS:
        funcs = parse(os.path.join(RAIZ, lista_rel))
        for rel, fn in alvos:
            caminho = os.path.join(RAIZ, rel)
            novo = fn(funcs)
            if check:
                atual = open(caminho, encoding="utf-8").read() if os.path.exists(caminho) else None
                if atual != novo:
                    print(f"DESATUALIZADO: {rel} (rode tools/gen.py e commite)"); rc = 1
            else:
                os.makedirs(os.path.dirname(caminho), exist_ok=True)
                with open(caminho, "w", encoding="utf-8") as fh:
                    fh.write(novo)
                print(f"gerado {rel}")
    sys.exit(rc)


if __name__ == "__main__":
    main()
