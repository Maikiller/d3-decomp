#!/bin/bash
# try_match.sh <agent> <va_hex> <size> <cfile> [cl_flags]
AG="$1"; VA="$2"; SZ="$3"; CF="$4"; FLAGS="${5:-/O2}"
REPO="$(cd "$(dirname "$0")/../.." && pwd)"; LHOST="${D3_BUILD_HOST:?defina D3_BUILD_HOST=usuario@host}"
LPW="${D3_BUILD_PASS:?defina D3_BUILD_PASS}"
WSW="H:\\d3build\\match\\$AG"; WSU="H:/d3build/match/$AG"
ORIG=$(python3 -I "$REPO/tools/match/_orig.py" "$VA" "$SZ")
BAT="/tmp/cc_$AG.bat"
cat > "$BAT" <<EOF
@echo off
set BIN=H:\\VS2022_17123\\VC\\Tools\\MSVC\\14.42.34433\\bin\\Hostx64\\x64
set INCLUDE=H:\\VS2022_17123\\VC\\Tools\\MSVC\\14.42.34433\\include;H:\\Windows Kits\\10\\Include\\10.0.22621.0\\ucrt;H:\\Windows Kits\\10\\Include\\10.0.22621.0\\shared;H:\\Windows Kits\\10\\Include\\10.0.22621.0\\um
del $WSW\\f.obj 2>nul
"%BIN%\\cl.exe" /nologo /c $FLAGS /Fo$WSW\\f.obj $WSW\\f.c >nul 2>nul
if not exist $WSW\\f.obj (echo NO_OBJ & exit /b 1)
"%BIN%\\dumpbin.exe" /section:.text\$mn /rawdata:bytes $WSW\\f.obj
EOF
sshpass -p "$LPW" ssh -n -o StrictHostKeyChecking=no "$LHOST" "cmd /c mkdir $WSW & del $WSW\\f.c $WSW\\f.obj 2>nul" >/dev/null 2>&1
if ! sshpass -p "$LPW" scp -o StrictHostKeyChecking=no "$CF" "$LHOST:$WSU/f.c" >/dev/null 2>&1; then echo "NOMATCH $VA (scp f.c falhou)"; exit 1; fi
sshpass -p "$LPW" scp -o StrictHostKeyChecking=no "$BAT" "$LHOST:$WSU/cc.bat" >/dev/null 2>&1
RAW=$(sshpass -p "$LPW" ssh -n -o StrictHostKeyChecking=no "$LHOST" "cmd /c $WSW\\cc.bat" 2>/dev/null)
OURS=$(printf '%s' "$RAW" | python3 -I "$REPO/tools/match/_parse.py" "$SZ")
RES=$(python3 -I "$REPO/tools/match/_cmp.py" "$ORIG" "${OURS:-00}" "$VA" 2>/dev/null)
case "$RES" in
  EXACT|STRUCT*)
    # Guard: do not truncate/change the .bin of a function already matched EXACT in the ledger
    # (a worker with the wrong size overwrote an already correct .bin). Refuses if it differs.
    if ! python3 -I - "$REPO" "${VA#0x}" "$ORIG" <<'GUARD'
import sys,os,csv
repo,va,orig=sys.argv[1],sys.argv[2],sys.argv[3]
new=bytes.fromhex(orig); binp=os.path.join(repo,'src','matched','sub_%s.bin'%va)
led=os.path.join(repo,'docs','data','matched.csv')
is_exact=False
try:
    with open(led) as f:
        for r in csv.reader(f):
            if r and r[0].lower().replace('0x','')==va.lower() and len(r)>4 and r[4]=='exact':
                is_exact=True; break
except FileNotFoundError: pass
if os.path.exists(binp):
    old=open(binp,'rb').read()
    if old!=new and is_exact:
        sys.stderr.write('RECUSADO: .bin de %s ja casado EXACT e difere (old %dB, new %dB) -> nao sobrescrevo\n'%(va,len(old),len(new)))
        sys.exit(3)
open(binp,'wb').write(new)
GUARD
    then echo "GUARD $VA (bin ja casado EXACT diverge; size provavelmente errado)"; exit 1; fi
    echo "$RES $VA ($SZ bytes) flags=$FLAGS" ;;
  *) echo "NOMATCH $VA"; echo "  orig: $ORIG"; echo "  ours: ${OURS:-<erro>}" ;;
esac
