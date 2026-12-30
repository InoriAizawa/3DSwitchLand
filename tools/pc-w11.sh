#!/bin/bash
# tools/pc-w11.sh <tag> [NAME=value ...]   course 1-1 on this PC with the Switch's renderer under tools/pcprof.c, from the emulator's
# state (.deps/saves/w1-1.state; STATE=opening: the opening cutscene), Mario standing still: the game thread's and the GX thread's work over 30 s. BIN=<program>
P=$(cd "$(dirname "$0")/.." && pwd); tag=$1; shift; U=$P/.deps/pc/user
mkdir -p "$P/.deps/prof"; gcc -O2 -shared -fPIC -w -o "$P/.deps/prof/pcprof.so" "$P/tools/pcprof.c" -ldl -lpthread || exit 1
rm -rf "$U/native-save"; cp -r "$P/.deps/saves/map1" "$U/native-save"; mkdir -p "$P/.deps/states" "$P/.deps/nl"; cp "$P/.deps/saves/${STATE:-w1-1}.state" "$P/.deps/states/native-quick.state"   # (no settings file here: ../nl/../states)
"$P/tools/pc-reference.sh" 52 "$tag" LD_PRELOAD="$P/.deps/prof/pcprof.so" PCPROF_OUT="$P/.deps/prof/$tag.txt" PCPROF_FROM=20 PCPROF_TO=50 \
    PWR_GL_CPU_VS=1 PWR_GL_PROF=1 PWR_QUICK_LOAD_AT=12 PWR_TEST_PAD=0:none "$@" | grep 'exit\|png'
L=$(ls "$P/.deps/pc/runs/$tag"/*.log); grep 'CRASH\|state: \|entry points' "$L" | cut -c14-200
grep 'pictures a second' "$L" | tail -1 | cut -c14-100
python3 "$P/tools/pcprof.py" "$P/.deps/prof/$tag.txt" "${BIN:-$P/build-pc/3dnewland}" --threads 6 -n "${N:-3}"
