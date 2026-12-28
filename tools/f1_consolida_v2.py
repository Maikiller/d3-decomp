#!/usr/bin/env python3
"""Mapa v2: base funcoes-v1 + camadas (reg_type/fields=gerado, p2 assinaturas, orfaos agrupados, p1 propagado).
Só sobrepõe nas funções ainda "nao sei". Uso: python3 -I tools/f1_consolida_v2.py. Sem ferramenta de RE."""
import csv
from collections import Counter

base = list(csv.DictReader(open("mapa/funcoes-v1.csv")))

# camada reg_type/fields -> gerado (máquina de descritor/reflexão, nome forte)
regtype = set()
for r in csv.DictReader(open("docs/data/f1-ref-func-nomeadas-tab.csv")):
    nm = r.get("nome_sugerido", "")
    if nm.startswith("reg_type_") or nm.startswith("fields_"):
        regtype.add(r["funcao"])

# p2 assinaturas em massa -> biblioteca/gerado
p2 = {}
for r in csv.DictReader(open("work/cat/assinaturas-massa.csv")):
    lib = r["biblioteca"].strip()
    p2[r["endereco"]] = ("gerado" if "gerado" in lib else "biblioteca", lib, r["confianca"].strip())

# orfaos agrupados
def grp_orfao(g):
    g = g.strip()
    if g.startswith("lib:"):
        return "biblioteca", g[4:]
    if g == "gerado":
        return "gerado", "gerado (órfão)"
    if g in ("indefinido", "", "indefinido-faixa-jogo"):
        return None, None
    return "jogo", g  # rede-online, interface-ui, jogo, etc.
orf = {}
for r in csv.DictReader(open("work/cat/orfaos-agrupados.csv")):
    g, nome = grp_orfao(r.get("grupo_hipotese", ""))
    if g:
        orf[r["funcao"]] = (g, nome)

# p1 propagado
p1 = {}
for r in csv.DictReader(open("work/cat/ancora-propagado.csv")):
    g = r.get("grupo_novo", "").strip()
    if g and g != "nao sei":
        p1[r["funcao"]] = (g, r.get("fonte", "p1"))

mud = Counter()
for r in base:
    if r["grupo"] != "nao sei":
        continue
    a = r["endereco"]
    if a in regtype:
        r["grupo"] = "gerado"; r["nome"] = "reg_type/fields (reflexão)"; r["confianca"] = "hipotese"; r["evidencia"] = "nome de descritor"; mud["reg_type"] += 1
    elif a in p2:
        g, lib, conf = p2[a]; r["grupo"] = g; r["nome"] = lib; r["confianca"] = "hipotese"; r["evidencia"] = "P2 assinatura"; mud["p2"] += 1
    elif a in orf:
        g, nome = orf[a]; r["grupo"] = g; r["nome"] = nome; r["confianca"] = "hipotese"; r["evidencia"] = "P3 órfão agrupado"; mud["orfaos"] += 1
    elif a in p1:
        g, fonte = p1[a]; r["grupo"] = g; r["confianca"] = "hipotese"; r["evidencia"] = "P1 " + fonte; mud["p1"] += 1

cols = ["endereco", "tamanho", "grupo", "nome", "evidencia", "confianca", "ancora"]
with open("mapa/funcoes-v2.csv", "w", newline="") as f:
    w = csv.DictWriter(f, fieldnames=cols); w.writeheader()
    for r in base:
        w.writerow({k: r.get(k, "") for k in cols})

c = Counter((r["grupo"], "" if r["grupo"] == "nao sei"
             else ("confirmado" if r["confianca"] == "confirmado" else "hipotese")) for r in base)
naosei = sum(1 for r in base if r["grupo"] == "nao sei")
ns_anc = sum(1 for r in base if r["grupo"] == "nao sei" and r["ancora"])
print("reclassificadas:", dict(mud), "total", sum(mud.values()))
for k, v in sorted(c.items(), key=lambda x: -x[1]):
    print(f"  {v:6d}  {k[0]:16} {k[1]}")
print(f"'nao sei' final: {naosei}; com ancora: {ns_anc}")
