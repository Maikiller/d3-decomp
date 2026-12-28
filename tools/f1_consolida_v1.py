#!/usr/bin/env python3
"""Consolidates the Phase 1 v1 map: base (mapa/funcoes.csv) + corrected M2 overlay + anchor column.
Usage: python3 -I tools/f1_consolida_v1.py
Inputs: mapa/funcoes.csv, work/cat/m2-corrigido.csv, docs/data/f1-ref-ancoradas.csv.
Output: mapa/funcoes-v1.csv (+ summary on stdout). Does not query the RE tool."""
import csv
from collections import Counter

# Corrected M2: only alta/media becomes a library/generated hypothesis; 'baixa' (false protos) stays 'nao sei'.
m2 = {}
for r in csv.DictReader(open("work/cat/m2-corrigido.csv")):
    conf = r["confianca"].strip()
    if conf in ("alta", "media"):
        m2[r["endereco"]] = (r["biblioteca"].strip(), conf, r["evidencia"].strip())

anc = {r["funcao"]: r["tipos"] for r in csv.DictReader(open("docs/data/f1-ref-ancoradas.csv"))}

def grupo_de(lib):
    return "gerado" if "gerado" in lib else "biblioteca"

rows, mudou = [], 0
for r in csv.DictReader(open("mapa/funcoes.csv")):
    a = r["endereco"]; o = dict(r)
    if r["grupo"] == "nao sei" and a in m2:
        lib, conf, ev = m2[a]
        o["grupo"] = grupo_de(lib); o["nome"] = lib
        o["confianca"] = "hipotese" if conf == "media" else "hipotese(M2-alta)"
        o["evidencia"] = "M2: " + ev; mudou += 1
    o["ancora"] = anc.get(a, "")
    rows.append(o)

cols = ["endereco", "tamanho", "grupo", "nome", "evidencia", "confianca", "ancora"]
with open("mapa/funcoes-v1.csv", "w", newline="") as f:
    w = csv.DictWriter(f, fieldnames=cols); w.writeheader()
    for r in rows:
        w.writerow({k: r.get(k, "") for k in cols})

c = Counter((r["grupo"], "" if r["grupo"] == "nao sei"
             else ("confirmado" if r["confianca"] == "confirmado" else "hipotese")) for r in rows)
naosei = sum(1 for r in rows if r["grupo"] == "nao sei")
ns_anc = sum(1 for r in rows if r["grupo"] == "nao sei" and r["ancora"])
print(f"overlay M2: {mudou} 'nao sei' reclassificadas")
for k, v in sorted(c.items(), key=lambda x: -x[1]):
    print(f"  {v:6d}  {k[0]:16} {k[1]}")
print(f"'nao sei' final: {naosei}; com ancora: {ns_anc}")
