#!/bin/bash
# relink_batch.sh <lista_de_nomes> <out_csv>
# For each sub_<va> of the list: compiles .obj on the Windows build host (C; fallback C++), resolves
# relocations (relink_check) and, on EXACT-RELINK, writes the .bin. Writes <out_csv>:
#   va,size,result(EXACT-RELINK|DIFERE|FALHA),relocs,note
REPO="$(cd "$(dirname "$0")/../.." && pwd)"
LIST="$1"; OUT="$2"; AG="${3:-relink}"
PD=/tmp/d3/pdata_sz.txt
OBJDIR=/tmp/d3/relink; mkdir -p "$OBJDIR"
echo "va,size,resultado,relocs,nota" > "$OUT"
ok=0; dif=0; fail=0
while read nome; do
  [ -z "$nome" ] && continue
  va=${nome#sub_}
  sz=$(grep -m1 "^${va}," "$PD" | cut -d, -f2)
  cf="$REPO/src/matched/${nome}.c"
  [ -z "$sz" ] && { echo "$va,,FALHA,,sem_size" >>"$OUT"; fail=$((fail+1)); continue; }
  [ -f "$cf" ] || { echo "$va,$sz,FALHA,,sem_c" >>"$OUT"; fail=$((fail+1)); continue; }
  obj="$OBJDIR/${va}.obj"
  # tries C; if it does not compile, C++
  bash "$REPO/tools/match/fetch_obj.sh" "$AG" "$cf" "$obj" "/O2 /GS- /c" >/dev/null 2>&1
  [ -f "$obj" ] || bash "$REPO/tools/match/fetch_obj.sh" "$AG" "$cf" "$obj" "/O2 /TP /GS- /c" >/dev/null 2>&1
  [ -f "$obj" ] || { echo "$va,$sz,FALHA,,no_obj" >>"$OUT"; fail=$((fail+1)); continue; }
  SM=""; [ -n "$SYMMAP" ] && SM="--symmap $SYMMAP"
  r=$(python3 -I "$REPO/tools/match/relink_check.py" "$obj" "0x${va}" "$sz" $SM --writebin "$REPO/src/matched/${nome}.bin" 2>&1)
  line1=$(echo "$r" | head -1)
  relocs=$(echo "$line1" | grep -oE 'relocs_aplicadas=[0-9]+' | cut -d= -f2)
  unres=$(echo "$line1" | grep -oE 'nao_resolvidas=[0-9]+' | cut -d= -f2)
  if echo "$line1" | grep -q EXACT-RELINK; then
    echo "$va,$sz,EXACT-RELINK,$relocs," >>"$OUT"; ok=$((ok+1))
  elif echo "$line1" | grep -q DIFERE; then
    nota="codegen_difere"; [ "${unres:-0}" != "0" ] && nota="unresolved=$unres"
    echo "$va,$sz,DIFERE,$relocs,$nota" >>"$OUT"; dif=$((dif+1))
  else
    echo "$va,$sz,FALHA,,parse" >>"$OUT"; fail=$((fail+1))
  fi
  rm -f "$obj"
done < "$LIST"
echo "RELINK-BATCH: EXACT=$ok DIFERE=$dif FALHA=$fail"
