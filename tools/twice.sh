#!/bin/bash
# tools/twice.sh <nro> <tag> [NAME=value ...]   the opening from its first picture, twice in one emulator session: a state is saved in
# the menu before it and loaded again after about 40 s of it. What is slow only the first time is the emulator
# translating; what is slow both times is the port's own work. DOCKED=1, CARD=dist/<name>: as tools/emulator.sh
P=$(cd "$(dirname "$0")/.." && pwd); nro=$1; tag=$2; shift 2
rm -rf "$P/.deps/emu/data/sdcard/switch/3dnewland/user/native-save"
S=$(python3 -c "
o=[];t=22.0
while t<76: o+= ['%.1f:b'%t,'%.1f:none'%(t+.3)]; t+=2.5
t=108.0
while t<128: o+= ['%.1f:b'%t,'%.1f:none'%(t+.3)]; t+=2.5
print(','.join(o))")
"$P/tools/emulator.sh" "$nro" "${SECS:-180}" "$tag" PWR_HITCH=40 PWR_STATS_EVERY=2 PWR_QUICK_SAVE_AT="${SAVE:-54}" PWR_QUICK_LOAD_AT=104 "PWR_TEST_PAD=$S" "$@" | grep exit
L=$(ls "$P/.deps/emu/runs/$tag"/*.log); grep 'CRASH' "$L"; python3 "$P/tools/passes.py" "$L"
