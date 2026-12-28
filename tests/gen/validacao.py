#!/usr/bin/env python3
"""Proves the generator REJECTS wrong lines in the single source (gen.py:parse).
Each case below must fail; if any passes, the test fails."""
import importlib.util
import os
import sys
import tempfile

RAIZ = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
spec = importlib.util.spec_from_file_location("gen", os.path.join(RAIZ, "tools/gen.py"))
gen = importlib.util.module_from_spec(spec)
spec.loader.exec_module(gen)

CAB = "nome\tva\tretorno\targs\tpureza\tflags\tdominio\timpl\tprologo\n"
P32 = "00112233445566778899aabbccddeeff"
OK = f"f\t0x1000\tvoid\toutptr_f32:4:o\tNATIVO\t-\tgenerico\t-\t{P32}"

MAUS = {
    "colunas de menos": "f\t0x1000\tvoid\toutptr_f32:4:o\tNATIVO\t-\tgenerico\t-",
    "prologo curto": f"f\t0x1000\tvoid\toutptr_f32:4:o\tNATIVO\t-\tgenerico\t-\tdeadbeef",
    "prologo nao-hex": f"f\t0x1000\tvoid\toutptr_f32:4:o\tNATIVO\t-\tgenerico\t-\t{'z'*32}",
    "retorno desconhecido": f"f\t0x1000\tu8\toutptr_f32:4:o\tNATIVO\t-\tgenerico\t-\t{P32}",
    "endereco sem 0x": f"f\t1000\tvoid\toutptr_f32:4:o\tNATIVO\t-\tgenerico\t-\t{P32}",
    "flag desconhecida": f"f\t0x1000\tvoid\toutptr_f32:4:o\tNATIVO\tX\tgenerico\t-\t{P32}",
    "dominio desconhecido": f"f\t0x1000\tvoid\toutptr_f32:4:o\tNATIVO\t-\tzzz\t-\t{P32}",
    "mais de 4 args": f"f\t0x1000\tvoid\ti32:a;i32:b;i32:c;i32:d;i32:e\tNATIVO\t-\tgenerico\t-\t{P32}",
    "nome repetido": OK + "\n" + OK.replace("0x1000", "0x2000"),
    "endereco repetido": OK + "\n" + OK.replace("f\t", "g\t", 1),
}


def falha(texto):
    with tempfile.NamedTemporaryFile("w", suffix=".lista", delete=False) as t:
        t.write(CAB + texto + "\n"); caminho = t.name
    try:
        gen.parse(caminho)
        return False  # did NOT reject -> bad
    except SystemExit:
        return True
    finally:
        os.unlink(caminho)


ruins = 0
# the good case has to pass
try:
    with tempfile.NamedTemporaryFile("w", suffix=".lista", delete=False) as t:
        t.write(CAB + OK + "\n"); bom = t.name
    gen.parse(bom); os.unlink(bom)
except SystemExit as e:
    print(f"FALHOU: caso bom recusado ({e})"); ruins += 1

for nome, texto in MAUS.items():
    if not falha(texto):
        print(f"FALHOU: '{nome}' NAO foi recusado"); ruins += 1

print(f"validacao: {'OK' if not ruins else str(ruins)+' falha(s)'}")
sys.exit(1 if ruins else 0)
