#!/bin/bash
# tools/pc-opening.sh <tag> [NAME=value ...]   the opening cutscene on this PC with the Switch's renderer (OpenGL, vertex
# shaders on the CPU) under tools/pcprof.c: the frame rate, and where each thread's processor time goes
P=$(cd "$(dirname "$0")/.." && pwd); tag=$1; shift
mkdir -p "$P/.deps/prof"; gcc -O2 -shared -fPIC -w -o "$P/.deps/prof/pcprof.so" "$P/tools/pcprof.c" -ldl -lpthread || exit 1
rm -rf "$P/.deps/pc/user/native-save"
S=$(python3 -c "
o=[];t=${PRESS_FROM:-12.0}
while t<${PRESS_TO:-60}: o+= ['%.1f:a'%t,'%.1f:none'%(t+.3)]; t+=2.5
print(','.join(o))")
"$P/tools/pc-reference.sh" "${SECS:-100}" "$tag" LD_PRELOAD="$P/.deps/prof/pcprof.so" PCPROF_OUT="$P/.deps/prof/$tag.txt" \
    PCPROF_FROM="${FROM:-65}" PCPROF_TO="${TO:-95}" PWR_GL_CPU_VS=1 PWR_GL_PROF=1 "PWR_TEST_PAD=$S" "$@" | grep 'exit\|png'
L=$(ls "$P/.deps/pc/runs/$tag"/*.log); grep 'state\] [ps]\|native: load:\|renderer on\|unavailable, using\|CRASH' "$L" | cut -c1-215 | tail -14
grep 'write-backs' "$L" | tail -1 | cut -c1-330
