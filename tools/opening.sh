#!/bin/bash
# tools/opening.sh <nro> <tag> [NAME=value ...]   a new game up to and through the opening cutscene in the emulator, and
# the frame rate, frame time and GX time of each 10 s of it
P=$(cd "$(dirname "$0")/.." && pwd); nro=$1; tag=$2; shift 2
rm -rf "$P/.deps/emu/data/sdcard/switch/3dnewland/user/native-save"   # (CARD=dist/<name>: a finished folder, emulator.sh)
S=$(python3 -c "
o=[];t=22.0
while t<78: o+= ['%.1f:b'%t,'%.1f:none'%(t+.3)]; t+=2.5
print(','.join(o))")
python3 "$P/tools/hostthreads.py" "${T0:-86}" "${T1:-116}" > "$P/.deps/emu/threads-$tag.txt" 2>&1 &
"$P/tools/emulator.sh" "$nro" "${SECS:-125}" "$tag" PWR_NX_THREADS=1 "PWR_TEST_PAD=$S" "$@" | grep 'exit\|png'
L=$(ls "$P/.deps/emu/runs/$tag"/*.log)
awk '/place: the opening/{on=1} on && /native: load:/{print substr($0,1,24), $0}' "$L" | sed -E 's/\[[^]]*\] native: load: //; s/per frame: the game.s thread at work ([^,]*),/game \1,/; s/; processor.*//' | cut -c1-170
awk '/place: the opening/{on=1} on && /native: threads:/' "$L" | cut -c1-24,26-400 | tail -4
grep -o 'threads: [0-9]* is .*' "$L" | paste -sd' '; cat "$P/.deps/emu/threads-$tag.txt"
grep 'CRASH' "$L"; true
