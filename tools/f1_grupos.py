#!/usr/bin/env python3
"""Phase 1, track M4 — splits the game code into parts (subsystems) for Phase 3.

Only reads files (no REA). Seeds = RTTI classes and the few game source paths; the rest
is labeled by propagation over the call graph (plus a weak link between address neighbors).
What no seed reaches becomes a nameless community. Deterministic.

Usage:  python3 -I tools/f1_grupos.py [--funcoes P] [--dados DIR] [--ghidra P] [--indiretas P]
Outputs: work/grupos-jogo.csv and docs/F1-grupos.md
"""
import argparse, collections, csv, importlib.util, json, os, random, re, sys

RAIZ = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

_spec = importlib.util.spec_from_file_location("f1_mapa", os.path.join(RAIZ, "tools", "f1_mapa.py"))
f1 = importlib.util.module_from_spec(_spec)
sys.dont_write_bytecode = True
_spec.loader.exec_module(f1)

HUB = 40          # degree above this = common utility: does not transmit a label
PESO_END = 0.25   # link between consecutive functions in the executable (same .obj, likely)
VAO_END = 0x40    # maximum gap between the end of one and the start of the other
MIN_COMUNIDADE = 15

# (group, regex on the class label); the first one that matches counts
CATEGORIAS = [
    ("dados-serializacao", r"TypeDescriptor|GroupDef$|^XVar|DescribedType"),
    ("render-d3d", r"^GFX|Shader|Texture|ImageCompress|Sprite(?!.*UI)"),
    # widgets (UIListItem, UIAnimation...) are interface, even when mentioning item/animation in the name
    ("interface-ui", r"(^|::|\?\$)UI[A-Z]|CreationParams|UIElements"),
    ("movimento-fisica", r"Movement|Ragdoll|Physics|Collision"),
    ("mundo-mapas", r"Marker|Weather|World|LevelArea|Scene"),
    ("som", r"Sound|Audio|Music"),
    ("animacao-efeitos", r"Anim(?!.*GroupDef)|Particle|Effect"),
    ("itens-inventario", r"Item(?!Tag)|Inventory|Recipe|Loot"),
    ("rede-online", r"Network|Http|Checkout|Telemetry|OnlineService|Lobby|Social"),
    ("arquivos-patch", r"Patch|PoD|FileSource|Stream|LocalityHelper|LogicalLocal|^Version::"),
    ("interface-ui", r"^UI|UISprite|UIElement|CTsf|IME|Toast|Notification|Tooltip|Fanfare|RWindow"),
    ("sistema-memoria", r"Heap|Allocator|Job|Thread"),
]

# group: (verifiability 1..3, how to verify)
CONFERIR = {
    "movimento-fisica": (3, "lógica quase pura (vetores, estado do ator): compara entrada e saída no runner nativo"),
    "dados-serializacao": (3, "funções pequenas e repetitivas por tipo: mesma entrada, mesma saída; um molde cobre várias"),
    "sistema-memoria": (3, "alocador e tarefas têm contrato claro e testável sem o jogo"),
    "arquivos-patch": (2, "dá para conferir com arquivos de teste, mas depende de E/S"),
    "itens-inventario": (2, "lógica de dados, precisa montar o estado do jogo"),
    "mundo-mapas": (2, "marcadores e volumes leem dados de cena; precisa de dados reais"),
    "animacao-efeitos": (2, "matemática conferível, estado grande"),
    "interface-ui": (1, "muito acoplado; conferência é visual"),
    "render-d3d": (1, "depende do dispositivo D3D11; conferência por captura de quadro"),
    "rede-online": (1, "depende de servidor e de tempo"),
    "som": (1, "depende do FMOD em execução"),
}


def categoria(rotulo):
    return next((g for g, rx in CATEGORIAS if re.search(rx, rotulo)), None)


def le_grafo(caminho, grafo):
    """Adds the TSV edges to the directed graph {caller: {callee}}."""
    for linha in open(caminho):
        p = linha.rstrip("\n").split("\t")
        if len(p) != 2:
            continue
        a = int(p[0], 16)
        for c in p[1].split():
            grafo[a].add(int(c, 16))


def classes_por_funcao(caminho):
    d = collections.defaultdict(set)
    for nome, _vt, _n, funcs in json.load(open(caminho))["classes"]:
        grupo, rot, _ = f1.classifica_classe(nome)
        if grupo == "jogo":
            for f in funcs:
                d[int(f, 16)].add(rot)
    return d


def espalha(sementes, adj, fixos):
    """Labels in rounds: each unlabeled node takes the one with the largest weight among its neighbors.
    Synchronous (only sees the previous round) and with tie-break by name: independent of order."""
    rotulo = dict(sementes)
    origem = {}
    while True:
        novos = {}
        for f in sorted(adj):
            if f in rotulo or f in fixos:
                continue
            votos, por_chamada = collections.defaultdict(float), set()
            for v, (peso, chamada) in sorted(adj[f].items()):
                g = rotulo.get(v)
                if g and v not in fixos:
                    votos[g] += peso
                    if chamada:
                        por_chamada.add(g)
            if votos:
                g = min(votos, key=lambda k: (-votos[k], k))
                novos[f] = (g, "grafo" if g in por_chamada else "endereco")
        if not novos:
            return rotulo, origem
        for f, (g, o) in novos.items():
            rotulo[f], origem[f] = g, o


def comunidades(nos, adj):
    """Seedless label propagation, asynchronous in address order (deterministic)."""
    com = {f: f for f in nos}
    for _ in range(30):
        mudou = False
        for f in sorted(nos):
            votos = collections.defaultdict(float)
            for v, (peso, _c) in sorted(adj.get(f, {}).items()):
                if v in com:
                    votos[com[v]] += peso
            if votos:
                c = min(votos, key=lambda k: (-votos[k], k))
                if c != com[f]:
                    com[f], mudou = c, True
        if not mudou:
            break
    grupos = collections.defaultdict(list)
    for f, c in com.items():
        grupos[c].append(f)
    return sorted((sorted(g) for g in grupos.values()), key=lambda g: (-len(g), g[0]))


def mede(sementes, adj, fixos):
    """Hides 20% of the seeds (5 fixed draws) and checks the recovered label."""
    ok = err = nao = 0
    chaves = sorted(sementes)
    for s in range(5):
        fora = set(random.Random(s).sample(chaves, len(chaves) // 5))
        rot, _ = espalha({f: g for f, g in sementes.items() if f not in fora}, adj, fixos)
        for f in fora:
            g = rot.get(f)
            if g is None:
                nao += 1
            elif g == sementes[f]:
                ok += 1
            else:
                err += 1
    return ok, err, nao


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--funcoes", default=os.path.join(RAIZ, "mapa", "funcoes.csv"))
    ap.add_argument("--dados", default="work")
    ap.add_argument("--ghidra", default="work/ghidra.txt")
    ap.add_argument("--indiretas", default=None)
    a = ap.parse_args()

    tam, func = f1.carrega_catalogo(a.ghidra)
    mapa = {int(x["endereco"], 16): x for x in csv.DictReader(open(a.funcoes))}

    grafo = collections.defaultdict(set)
    le_grafo(os.path.join(a.dados, "chamadas.tsv"), grafo)
    candidatos = [a.indiretas] if a.indiretas else [
        os.path.join(d, "chamadas-indiretas.tsv") for d in (os.path.join(RAIZ, "work"), a.dados)]
    indiretas = next((p for p in candidatos if os.path.exists(p)), None)
    if a.indiretas and not indiretas:
        sys.exit(f"erro: {a.indiretas} nao existe")
    if indiretas:
        le_grafo(indiretas, grafo)

    vizinhos = collections.defaultdict(set)
    chamadores = collections.defaultdict(set)
    for c, alvos in grafo.items():
        for t in alvos:
            if c != t and c in tam and t in tam:
                vizinhos[c].add(t); vizinhos[t].add(c); chamadores[t].add(c)

    # universe: game + "nao sei" one step away (below the address limit, or only the game calls it)
    jogo = {f for f, x in mapa.items() if x["grupo"] == "jogo"}
    perto = set()
    for f in jogo:
        for v in vizinhos.get(f, ()):
            if mapa[v]["grupo"] == "nao sei" and (
                    v < f1.LIM_JOGO or (chamadores.get(v) and chamadores[v] <= jogo)):
                perto.add(v)
    universo = jogo | perto

    adj = collections.defaultdict(dict)
    for f in universo:
        for v in vizinhos.get(f, ()):
            if v in universo:
                adj[f][v] = (1.0, True)
    ordem = sorted(universo)
    for x, y in zip(ordem, ordem[1:]):
        fim = x + tam[x]
        if 0 <= y - fim <= VAO_END and y not in adj[x]:
            adj[x][y] = adj[y][x] = (PESO_END, False)

    # seeds
    classes = classes_por_funcao(os.path.join(a.dados, "rtti_vtables.json"))
    nome_classe, sementes, origem_sem = {}, {}, {}
    for f in sorted(universo):
        rots = sorted(classes.get(f, ()))
        if not rots and f in jogo and mapa[f]["nome"] not in ("", "jogo"):
            rots = [mapa[f]["nome"]]
        if not rots:
            continue
        nome_classe[f] = "|".join(rots[:3]) + (f"|+{len(rots) - 3}" if len(rots) > 3 else "")
        cats = {categoria(r) for r in rots} - {None}
        if len(cats) == 1:
            sementes[f], origem_sem[f] = cats.pop(), "rtti"
    # game source path (excluding the generated)
    caminhos = json.load(open(os.path.join(a.dados, "src_paths.json")))
    for s, refs in sorted(json.load(open(os.path.join(a.dados, "src_xrefs.json"))).items()):
        v = caminhos.get(s, "")
        if "\\X\\" in v and "TypeDescriptor" in v and not v.endswith(".pb.cc"):
            for r in refs:
                f = func(int(r, 16))
                if f in universo and f not in sementes:
                    sementes[f], origem_sem[f] = "dados-serializacao", "caminho"

    # hubs: heavily called/calling; they neither receive nor pass labels through the graph
    hubs = {f for f in universo if len(vizinhos.get(f, ())) > HUB and f not in sementes}

    rotulo, origem = espalha(sementes, adj, hubs)
    origem.update(origem_sem)
    for f in hubs:
        rotulo[f], origem[f] = "utilitarios-comuns", "hub"
    resto = universo - set(rotulo)
    n = 0
    for com in comunidades(resto, adj):
        if len(com) >= MIN_COMUNIDADE:
            n += 1
            nome, o = f"sem-nome-{n:02}", "comunidade"
        else:
            nome, o = "nao-classificado", "nenhuma"
        for f in com:
            rotulo[f], origem[f] = nome, o

    # --- CSV ---
    os.makedirs(os.path.join(RAIZ, "work"), exist_ok=True)
    with open(os.path.join(RAIZ, "work", "grupos-jogo.csv"), "w", newline="") as s:
        w = csv.writer(s, lineterminator="\n")
        w.writerow(["endereco", "grupo", "nome_classe_rtti", "tamanho", "origem"])
        for f in ordem:
            w.writerow([f"0x{f:x}", rotulo[f], nome_classe.get(f, ""), tam[f], origem[f]])

    # --- per-group metrics ---
    st = collections.defaultdict(collections.Counter)
    exemplos = collections.defaultdict(collections.Counter)
    for f in ordem:
        g = rotulo[f]
        k = st[g]
        k["n"] += 1; k["b"] += tam[f]; k[origem[f]] += 1
        k["jogo"] += f in jogo
        k["classe"] += f in nome_classe
        for r in classes.get(f, ()):
            if categoria(r) == g:
                exemplos[g][r] += 1
    for c, alvos in grafo.items():
        for t in alvos:
            if c != t and c in universo and t in universo and c not in hubs and t not in hubs:
                gc, gt = rotulo[c], rotulo[t]
                if gc == gt:
                    st[gc]["dentro"] += 1
                else:
                    st[gc]["fora"] += 1; st[gt]["fora"] += 1

    def isol(g):
        k = st[g]
        t = k["dentro"] + k["fora"]
        return k["dentro"] / t if t else 0.0

    def nota(g):
        # isolation x share with class name x verifiability (+0.1 avoids zeroing a group without edges)
        k = st[g]
        return (isol(g) + 0.1) * (k["classe"] / k["n"]) * CONFERIR[g][0]

    nomeados = sorted((g for g in st if g in CONFERIR), key=lambda g: (-nota(g), g))
    por_tam = sorted(st, key=lambda g: (-st[g]["b"], g))
    ok, err, nao = mede(sementes, adj, hubs)
    total_b = sum(st[g]["b"] for g in st)

    m = ["# Fase 1: o código do jogo por parte", "",
         "Gerado por `python3 -I tools/f1_grupos.py` (não editar à mão). Lista por função: "
         "`work/grupos-jogo.csv` (fora do git).", ""]
    if indiretas:
        m.append(f"Grafo: chamadas diretas **e indiretas** (`{indiretas}`).")
    else:
        m.append("**Atenção: feito só com o grafo de chamadas diretas.** `work/chamadas-indiretas.tsv` "
                 "ainda não existe; rodar de novo quando existir. Os números e a ordem podem mudar.")
    m += ["", f"Universo: {len(universo)} funções, {total_b:,} bytes = {len(jogo)} do jogo + "
          f"{len(perto)} \"não sei\" a um passo delas. Sementes: {len(sementes)} funções. "
          f"Grupos com nome: {len(nomeados)}; comunidades sem nome: {n}.", "",
          "## Grupos (por tamanho)", "",
          "| Grupo | Funções | Bytes | Do jogo | Com classe | RTTI/caminho | Grafo | Só endereço | Isolamento |",
          "|---|---:|---:|---:|---:|---:|---:|---:|---:|"]
    for g in por_tam:
        k = st[g]
        m.append(f"| {g} | {k['n']} | {k['b']:,} | {k['jogo']} | {k['classe']} | "
                 f"{k['rtti'] + k['caminho']} | {k['grafo']} | {k['endereco']} | {isol(g):.0%} |")
    m += ["", "Isolamento = chamadas que ficam dentro do grupo / todas as que o tocam (sem os utilitários). "
          "\"Só endereço\" é o palpite mais fraco: veio da vizinhança no executável, sem chamada.", "",
          "## Ordem sugerida para a Fase 3", "",
          "Nota = (isolamento + 0,1) × fração com classe RTTI × conferibilidade (1 a 3, julgamento fixo no script).", "",
          "| # | Grupo | Nota | Por quê | Classes de exemplo |", "|---:|---|---:|---|---|"]
    for i, g in enumerate(nomeados, 1):
        ex = ", ".join(f"`{r}`" for r, _ in sorted(exemplos[g].items(), key=lambda z: (-z[1], z[0]))[:3])
        m.append(f"| {i} | {g} | {nota(g):.2f} | {CONFERIR[g][1]} | {ex} |")
    m += ["", "Depois: comunidades `sem-nome-NN` (dar nome ao ler), `utilitarios-comuns` (decompilar quando um "
          "grupo precisar) e `nao-classificado`.", "",
          "## Erro medido", "",
          f"Escondendo 20% das sementes (5 sorteios fixos): acertou {ok}, errou {err}, não alcançou {nao}. "
          f"Entre as alcançadas, {ok / max(ok + err, 1):.0%} de acerto.", "",
          "Ressalvas: a medida usa virtuais de classe, que ficam juntas no executável, então é otimista para "
          "funções comuns. Os grupos são hipótese: \"jogo\" aqui é classe sem namespace, e \"não sei\" vizinha "
          "pode ser runtime ou biblioteca."]
    open(os.path.join(RAIZ, "docs", "F1-grupos.md"), "w").write("\n".join(m) + "\n")

    print(f"indiretas: {indiretas or 'NAO (so grafo direto)'}")
    print(f"universo {len(universo)} (jogo {len(jogo)} + nao sei {len(perto)}), sementes {len(sementes)}, "
          f"hubs {len(hubs)}")
    print(f"grupos: {len(st)} ({len(nomeados)} com nome, {n} sem nome)")
    for g in por_tam:
        print(f"  {g:20} {st[g]['n']:6} func {st[g]['b']:9} B  isol {isol(g):.0%}")
    print("ordem:", " > ".join(nomeados))
    print(f"erro: ok {ok} errou {err} nao alcancou {nao}")


if __name__ == "__main__":
    main()
