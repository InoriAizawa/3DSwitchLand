#!/bin/bash
# tools/level-twice.sh <nro> <tag> [NAME=value ...]   a new game to the World 1 map and into course 1-1, twice in one emulator
# session (a state saved on the map, loaded again after about 35 s of the course): is its slow start the port's work, or
# the emulator translating what it meets for the first time
P=$(cd "$(dirname "$0")/.." && pwd); nro=$1; tag=$2; shift 2
rm -rf "$P/.deps/emu/data/sdcard/switch/3dnewland/user/native-save"
S=$(python3 -c "
o=[];t=22.0
while t<78: o+= ['%.1f:b'%t,'%.1f:none'%(t+.3)]; t+=2.5
t=100.0
while t<118: o+= ['%.1f:b'%t,'%.1f:none'%(t+.3)]; t+=3
for a in (124.0,176.0):
    t=a
    while t<a+10: o+=['%.1f:sright'%t,'%.1f:none'%(t+1.5),'%.1f:b'%(t+2.2),'%.1f:none'%(t+2.5)]; t+=5
print(','.join(o))")
"$P/tools/emulator.sh" "$nro" "${SECS:-222}" "$tag" PWR_STATS_EVERY=1 PWR_HITCH=45 PWR_QUICK_SAVE_AT=123 PWR_QUICK_LOAD_AT=174 "PWR_TEST_PAD=$S" "$@" | grep exit
L=$(ls "$P/.deps/emu/runs/$tag"/*.log); grep 'in a course\|World 1-1\|World 1 map\|CRASH\|quick' "$L" | cut -c14-150 | tail -12
grep 'pictures a second' "$L" | awk '{t=substr($2,2)+0} t>118{printf "%.0f:%s ", t, $(NF-3)} END{print ""}'
