#!/usr/bin/env python3
"""Exporta quem chama quem, pelo REA. Uso: f1_chamadas.py <catalogo-do-ghidra.txt> <saida.tsv> [url]
Saída: uma linha por função que chama alguém: endereço<TAB>chamados separados por espaço."""
import json, re, sys, urllib.request
from concurrent.futures import ThreadPoolExecutor

URL = sys.argv[3] if len(sys.argv) > 3 else "http://127.0.0.1:7812"


def chamados(a):
    p = urllib.request.Request(URL + "/call", json.dumps({"name": "procedure_callees", "arguments": {"procedure": a}}).encode(), {"content-type": "application/json"})
    try:
        r = json.load(urllib.request.urlopen(p, timeout=60))["structuredContent"]
        return a, sorted(set(re.findall(r"0x[0-9a-f]{9}", json.dumps(r.get("normalized_result", r.get("result"))))))
    except Exception as e:  # conta e segue: uma falha não derruba a exportação
        return a, e


fs = ["0x" + l.split()[1] for l in open(sys.argv[1]) if l[0] == "F"]
falhas = arestas = 0
with ThreadPoolExecutor(4) as ex, open(sys.argv[2], "w") as s:
    for a, c in ex.map(chamados, fs, chunksize=1):
        if isinstance(c, Exception): falhas += 1; print("falha", a, c, file=sys.stderr) if falhas < 6 else None
        elif c: arestas += len(c); s.write(a + "\t" + " ".join(c) + "\n")
print(f"{len(fs)} funcoes, {arestas} chamadas diretas, {falhas} falhas")
