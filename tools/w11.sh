#!/bin/bash
# tools/w11.sh <nro> <tag> [NAME=value ...]   course 1-1 at once in the emulator, from a state saved there (.deps/saves/w1-1.state): the
# pictures a second and each thread's load. IDLE=1: Mario stands still (the same picture each run: for comparing two
# builds); else he runs and jumps
P=$(cd "$(dirname "$0")/.." && pwd); nro=$1; tag=$2; shift 2; U=$P/.deps/emu/data/sdcard/switch/3dnewland/user
rm -rf "$U/native-save"; cp -r "$P/.deps/saves/map1" "$U/native-save"; mkdir -p "$U/states"; cp "$P/.deps/saves/w1-1.state" "$U/states/native-quick.state"
S=$(python3 -c "
o=[];t=30.0
while t<120: o+=['%.1f:sup'%t,'%.1f:sup+b'%(t+1.2),'%.1f:sup'%(t+1.7),'%.1f:sright'%(t+2.2)]; t+=2.8
print(','.join(o))"); [ -z "${IDLE:-}" ] || S=0:none
python3 "$P/tools/hostthreads.py" "${T0:-50}" "${T1:-72}" > "$P/.deps/emu/threads-$tag.txt" 2>&1 &
"$P/tools/emulator.sh" "$nro" "${SECS:-78}" "$tag" PWR_STATS_EVERY=2 PWR_QUICK_LOAD_AT=22 PWR_NX_THREADS=1 "PWR_TEST_PAD=$S" "$@" | grep 'exit\|png'
L=$(ls "$P/.deps/emu/runs/$tag"/*.log); grep CRASH "$L"; wait
grep 'pictures a second' "$L" | awk '{t=substr($2,2)+0} t>48{printf "%.0f:%s ", t, $(NF-3); s+=$(NF-3); n++} END{printf "\nmean %.2f\n", s/n}'
grep -o 'threads: [0-9]* is .*' "$L" | sort -u | paste -sd' '; cat "$P/.deps/emu/threads-$tag.txt"
