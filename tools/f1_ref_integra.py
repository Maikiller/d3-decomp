#!/usr/bin/env python3
"""Funde as arestas de referência (trilha REF) e mede quanto do 'sem chamador' fica ancorado.
Uso: python3 -I tools/f1_ref_integra.py [dir-ref=work/ref] [sem-chamador.txt]
Lê: dir/edges-*.csv (funcao,referenciador,tipo,secao), dir/func-em-tabela.txt, dir/tabelas-ponteiros.csv.
Escreve: dir/ref-resumo.md e dir/ancoradas.csv (funcao,tipos,em_tabela)."""
import sys, glob, csv, os
from collections import defaultdict, Counter

D = sys.argv[1] if len(sys.argv) > 1 else "work/ref"
SC = sys.argv[2] if len(sys.argv) > 2 else None

def norm(a): return int(a, 16) if isinstance(a, str) and a.startswith("0x") else int(a, 16)

sem = set()
sc_path = SC or (os.path.join(D, "sem-chamador.txt") if os.path.exists(os.path.join(D,"sem-chamador.txt")) else None)
# reconstruir sem-chamador a partir dos shards se não houver arquivo único
if sc_path and os.path.exists(sc_path):
    sem = {int(l,16) for l in open(sc_path) if l.strip()}
else:
    for s in glob.glob(os.path.join(D, "shard-*.txt")):
        sem |= {int(l,16) for l in open(s) if l.strip()}
print(f"sem-chamador: {len(sem)}")

tipos = defaultdict(set)   # func -> {tipos}
refcount = Counter()
edge_files = sorted(glob.glob(os.path.join(D, "edges-*.csv")))
print(f"edges files: {len(edge_files)}")
for f in edge_files:
    r = csv.reader(open(f))
    header = next(r, None)
    for row in r:
        if len(row) < 3: continue
        try: fn = int(row[0], 16)
        except ValueError: continue
        tp = row[2].strip()
        tipos[fn].add(tp); refcount[tp] += 1

em_tabela = set()
ft = os.path.join(D, "func-em-tabela.txt")
if os.path.exists(ft):
    em_tabela = {int(l,16) for l in open(ft) if l.strip()}
print(f"func em tabela (datascan): {len(em_tabela)}")

# ancoradas = sem-chamador que ganharam aresta util (lea ou data) OU estão em tabela
def util(fn):
    t = tipos.get(fn, set())
    return bool(t & {"lea","data"}) or fn in em_tabela

anc = {fn for fn in sem if util(fn)}
orfas = sem - anc
# contagem por tipo entre as sem-chamador
by = Counter()
for fn in sem:
    t = tipos.get(fn, set())
    if fn in em_tabela: t = t | {"data"}
    for x in (t & {"call","lea","data","outro"}): by[x]+=1

with open(os.path.join(D, "ancoradas.csv"), "w") as out:
    out.write("funcao,tipos,em_tabela\n")
    for fn in sorted(anc):
        t = "|".join(sorted(tipos.get(fn,set())))
        out.write(f"0x{fn:x},{t},{1 if fn in em_tabela else 0}\n")

res = f"""# Trilha REF — resumo (arestas de referência)
sem-chamador: {len(sem)}
ANCORADAS (ganharam lea/data ou estão em tabela): {len(anc)} ({100*len(anc)//max(1,len(sem))}%)
órfãs de verdade (nenhuma referência útil): {len(orfas)}

Entre as sem-chamador, por tipo de referência:
  data (tabela de ponteiros): {by['data']}
  lea  (callback em código):  {by['lea']}
  call (chamada que o grafo não tinha): {by['call']}
  outro: {by['outro']}

Total de arestas por tipo (todas as referências): {dict(refcount)}
Funções em tabela de ponteiros (datascan): {len(em_tabela)}
"""
open(os.path.join(D, "ref-resumo.md"), "w").write(res)
print(res)
