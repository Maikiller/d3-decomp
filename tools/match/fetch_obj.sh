#!/bin/bash
# fetch_obj.sh <agent> <cfile> <out_obj> [cl_flags]
# compiles the .c on the Windows build host and brings the .obj back (for the relink pilot).
AG="$1"; CF="$2"; OUT="$3"; FLAGS="${4:-/O2 /GS- /c}"
LHOST="${D3_BUILD_HOST:?defina D3_BUILD_HOST=usuario@host}"
LPW="${D3_BUILD_PASS:?defina D3_BUILD_PASS}"
WSW="H:\\d3build\\match\\$AG"; WSU="H:/d3build/match/$AG"
BAT="/tmp/ccobj_$AG.bat"
cat > "$BAT" <<EOF
@echo off
set BIN=H:\\VS2022_17123\\VC\\Tools\\MSVC\\14.42.34433\\bin\\Hostx64\\x64
set INCLUDE=H:\\VS2022_17123\\VC\\Tools\\MSVC\\14.42.34433\\include;H:\\Windows Kits\\10\\Include\\10.0.22621.0\\ucrt;H:\\Windows Kits\\10\\Include\\10.0.22621.0\\shared;H:\\Windows Kits\\10\\Include\\10.0.22621.0\\um
del $WSW\\f.obj 2>nul
"%BIN%\\cl.exe" /nologo $FLAGS /Fo$WSW\\f.obj $WSW\\f.c >nul 2>nul
if not exist $WSW\\f.obj (echo NO_OBJ & exit /b 1)
echo OBJ_OK
EOF
sshpass -p "$LPW" ssh -n -o StrictHostKeyChecking=no "$LHOST" "cmd /c mkdir $WSW & del $WSW\\f.c $WSW\\f.obj 2>nul" >/dev/null 2>&1
sshpass -p "$LPW" scp -o StrictHostKeyChecking=no "$CF" "$LHOST:$WSU/f.c" >/dev/null 2>&1 || { echo "SCP_FAIL_C"; exit 1; }
sshpass -p "$LPW" scp -o StrictHostKeyChecking=no "$BAT" "$LHOST:$WSU/ccobj.bat" >/dev/null 2>&1
R=$(sshpass -p "$LPW" ssh -n -o StrictHostKeyChecking=no "$LHOST" "cmd /c $WSW\\ccobj.bat" 2>/dev/null)
echo "$R" | grep -q OBJ_OK || { echo "COMPILE_FAIL ($R)"; exit 1; }
sshpass -p "$LPW" scp -o StrictHostKeyChecking=no "$LHOST:$WSU/f.obj" "$OUT" >/dev/null 2>&1 || { echo "SCP_FAIL_OBJ"; exit 1; }
echo "OBJ $OUT ($(stat -c%s "$OUT" 2>/dev/null) bytes)"
