#!/usr/bin/env python3
"""Consolidates docs/F3B-alvos-rede.csv: targets of the stateful network capture (Phase 3b/B1).

Sources (generate first `python3 tools/f1_m3b_mensagens.py`, which creates work/m3b-*.csv):
  - work/m3b-dispatch-handlers.csv  (recv handlers per opcode)
  - work/m3b-opcode-classe.csv      (opcode -> class/RTTI of the message)
  - src/portable/online_svc.cpp     (OnlineService getters already ported)

The handler RVAs come from the capstone extraction of the jump table of D3_280_x64.exe itself;
the structural anchors were checked in objdump (see docs/F3B-alvos-rede.md).

Usage: python3 tools/f3b_alvos_rede.py   (at the repo root)
"""
import csv, re, os, glob
from collections import Counter

BASE = 0x140000000

def coletar_portados():
    vas = set()
    pat = re.compile(r"0x1[0-9a-fA-F]{8}")
    for cam in glob.glob("src/portable/*") + glob.glob("tools/*"):
        try:
            for m in pat.findall(open(cam, encoding="utf-8", errors="ignore").read()):
                vas.add(m.lower())
        except OSError:
            pass
    return vas

GRUPOS = [
    (r"Trade", "trade"),
    (r"Guild|Clan", "guild"),
    (r"Party|Group|Invite|Lobby|Match|VoteKick", "grupo/party"),
    (r"Social|Friend|Presence|Whisper", "amigos/social"),
    (r"Chat|Console", "chat"),
    (r"Store|Shop|Purchase|Commerce|Gold|Currency|Platinum|PVPToken|Blood", "loja/moeda"),
    (r"Achievement", "conquistas"),
    (r"Season|Leaderboard|Rank", "season/ranking"),
    (r"Quest|Bounty|Rift|LootRun|SetDungeon|TimedEvent|Objective", "quest/rift"),
    (r"Scene|ACD|Reveal|World|Map|Nav|Projectile|Ragdoll|Portal|Animation|Effect|Conv|ActTransition|Weather", "mundo/cena"),
    (r"Attribute|Attr|Stat|Power|Skill|Transmute|Buff", "atributos/skills"),
    (r"Item|Inventory|Equip|Stash|Salvage|Loot|Drop|Pickup", "itens/inventario"),
    (r"Player|Hero|Toon|Actor|Pet|Hireling|Follower|Victim|Kill", "jogador/heroi"),
    (r"Lore|Cinematic|Dialog", "narrativa"),
    (r"GenericBlob|Blob", "generico/blob"),
    (r"Quit|Simple|Int|ANN|Ping|Ack|SNOData|Trickle", "generico/controle"),
]

def grupo(nome, rtti):
    s = (nome or "") + " " + (rtti or "")
    for pat, g in GRUPOS:
        if re.search(pat, s, re.I):
            return g
    return "indefinido"

def main():
    port = coletar_portados()
    rows = []

    classe = {l["opcode"]: l["nome_rtti_ou_simbolo"]
              for l in csv.DictReader(open("work/m3b-opcode-classe.csv"))}
    for l in csv.DictReader(open("work/m3b-dispatch-handlers.csv")):
        va = l["endereco_handler"].lower()
        rtti = classe.get(l["opcode"], "")
        rows.append({
            "rva": hex(int(va, 16) - BASE), "va": va, "nome": l["nome"],
            "tipo_alvo": "recv_handler", "grupo_estado": grupo(l["nome"], rtti),
            "assinatura_provavel": "void(msg* rcx, ...)" if l["arg"] == "campo" else "void(msg* rcx)",
            "confianca": l["confianca"], "opcode": l["opcode"], "classe_msg": rtti,
            "portado": "sim" if va in port else "nao",
            "obs": f'caso={l["caso"]}; fonte={l["fonte"]}',
        })

    svc = open("src/portable/online_svc.cpp").read()
    getters = re.findall(r"//\s*(0x1[0-9a-f]{8})[^\n]*\n[^\n]*?\b([a-z_][a-z0-9_]*)\s*\(", svc, re.I)
    GRP_SVC = {"party": "grupo/party", "groups": "grupo/party", "service": "servico/bnet",
               "client": "servico/bnet", "achievements": "conquistas", "chat": "chat",
               "social": "amigos/social", "guild": "guild", "store": "loja/moeda"}
    for va, nome in getters:
        va = va.lower(); g = "servico/bnet"
        for k, v in GRP_SVC.items():
            if k in nome:
                g = v; break
        rows.append({
            "rva": hex(int(va, 16) - BASE), "va": va, "nome": nome,
            "tipo_alvo": "getter_estado", "grupo_estado": g,
            "assinatura_provavel": "escalar/ponteiro __fastcall(this*)", "confianca": "forte",
            "opcode": "-", "classe_msg": "OnlineService",
            "portado": "sim" if va in port else "nao",
            "obs": "validar por captura (obj_capture/replay_runner)",
        })

    cols = ["rva", "va", "nome", "tipo_alvo", "grupo_estado", "assinatura_provavel",
            "confianca", "opcode", "classe_msg", "portado", "obs"]
    ordem = {"forte": 0, "media": 1, "fraca": 2}
    rows.sort(key=lambda r: (0 if r["tipo_alvo"] == "getter_estado" else 1,
                             ordem.get(r["confianca"], 3), r["va"]))
    os.makedirs("docs", exist_ok=True)
    with open("docs/F3B-alvos-rede.csv", "w", newline="") as s:
        w = csv.DictWriter(s, fieldnames=cols); w.writeheader(); w.writerows(rows)

    print("total alvos:", len(rows))
    print("por tipo:", dict(Counter(r["tipo_alvo"] for r in rows)))
    print("recv por confianca:", dict(Counter(r["confianca"] for r in rows if r["tipo_alvo"] == "recv_handler")))
    print("getters portados:", sum(1 for r in rows if r["tipo_alvo"] == "getter_estado" and r["portado"] == "sim"),
          "de", sum(1 for r in rows if r["tipo_alvo"] == "getter_estado"))

if __name__ == "__main__":
    main()
