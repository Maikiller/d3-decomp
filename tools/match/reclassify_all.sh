#!/bin/bash
# Reclassifies ALL src/matched/*.c with the current criterion (EXACT/STRUCT/NOMATCH),
# trying a LADDER of flags (for byte-identical; the binary is /GS- and appears to
# use /d2SSAOptimizer-). Stops at the 1st EXACT; otherwise keeps the best STRUCT.
# Output: count + lists in /tmp/d3/reclass_{exact,struct,nomatch}.txt (va,size[,flag])
# Does NOT change matched.csv (consolidation is the orchestrator's, after review).
set -u
cd "$(dirname "$0")/../.." || exit 1
OUT=/tmp/d3/reclass
: > ${OUT}_exact.txt; : > ${OUT}_struct.txt; : > ${OUT}_nomatch.txt
LADDER=("/O2 /GS-" "/O2 /GS- /d2SSAOptimizer-" "/O2 /TP /GS- /Zc:inline" "/O2 /fp:fast /TP /GS-" "/O2 /TP /GS- /EHsc" "/O1 /GS-" "/Os /GS-")
declare -A SZ
for f in tools/splat/slices/match_s*.csv tools/splat/slices/leaf/*.csv tools/splat/buckets/*.csv; do
  [ -f "$f" ] || continue
  while IFS=, read -r va sz _; do [[ "$va" == 0x* ]] && SZ[$va]="$sz"; done < "$f"
done
# fallback: pdata/slots
for f in tools/splat/functions_pdata.csv; do
  while IFS=, read -r va a b _; do [[ "$va" == 0x* ]] && SZ[${va,,}]="${SZ[${va,,}]:-$b}"; done < "$f"
done
ex=0; st=0; nm=0; sk=0
for cf in src/matched/*.c; do
  base=$(basename "$cf" .c); va="0x${base#sub_}"; sz="${SZ[$va]:-${SZ[${va,,}]:-}}"
  if [ -z "$sz" ]; then sk=$((sk+1)); continue; fi
  best=""; bestflag=""
  for fl in "${LADDER[@]}"; do
    r=$(bash tools/match/try_match.sh rc "$va" "$sz" "$cf" "$fl" 2>/dev/null | head -1)
    case "$r" in
      EXACT*) best="EXACT"; bestflag="$fl"; break ;;
      STRUCT*) [ -z "$best" ] && { best="STRUCT"; bestflag="$fl"; } ;;
    esac
  done
  case "$best" in
    EXACT)  ex=$((ex+1)); echo "$va,$sz,$bestflag" >> ${OUT}_exact.txt ;;
    STRUCT) st=$((st+1)); echo "$va,$sz,$bestflag" >> ${OUT}_struct.txt ;;
    *)      nm=$((nm+1)); echo "$va,$sz" >> ${OUT}_nomatch.txt ;;
  esac
done
echo "RECLASS: EXACT=$ex STRUCT=$st NOMATCH=$nm (sem_tamanho=$sk)"
