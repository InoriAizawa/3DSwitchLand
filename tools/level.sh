#!/bin/bash
# tools/level.sh <nro> <tag> [NAME=value ...]   a new game through the opening and the World 1 map into course 1-1 in the
# emulator, Mario running and jumping there: does it hold beyond the opening. Pictures and the rates of each 2 s
P=$(cd "$(dirname "$0")/.." && pwd); nro=$1; tag=$2; shift 2
rm -rf "$P/.deps/emu/data/sdcard/switch/3dnewland/user/native-save"
S=$(python3 -c "
o=[];t=22.0
while t<78: o+= ['%.1f:b'%t,'%.1f:none'%(t+.3)]; t+=2.5
t=100.0
while t<118: o+= ['%.1f:b'%t,'%.1f:none'%(t+.3)]; t+=3
t=124.0
while t<160: o+=['%.1f:sright'%t,'%.1f:none'%(t+1.5),'%.1f:b'%(t+2.2),'%.1f:none'%(t+2.5)]; t+=5
while t<290: o+=['%.1f:sup'%t,'%.1f:sup+b'%(t+1.2),'%.1f:sup'%(t+1.7),'%.1f:sright'%(t+2.2)]; t+=2.8
print(','.join(o))")
"$P/tools/emulator.sh" "$nro" "${SECS:-280}" "$tag" PWR_STATS_EVERY=2 PWR_HITCH=40 PWR_GL_SHOT=120,130,140,150,165,180,200,225,250 "PWR_TEST_PAD=$S" "$@" | grep exit
L=$(ls "$P/.deps/emu/runs/$tag"/*.log); grep 'state\] \|CRASH' "$L" | cut -c14-150 | tail -12
grep 'pictures a second' "$L" | awk '{t=substr($2,2)+0} t>100{printf "%.0f:%s ", t, $(NF-3)} END{print ""}'
python3 - "$P/.deps/emu/runs/$tag" <<'PY'
import glob, re, sys
from PIL import Image
fs = sorted(glob.glob(sys.argv[1] + '/gl-shot-*.png'), key=lambda f: int(re.findall(r'(\d+)\.png', f)[0]))[:9]
w = Image.new('RGB', (1440, 810))
for i, f in enumerate(fs): w.paste(Image.open(f).convert('RGB').resize((480, 270)), ((i % 3) * 480, (i // 3) * 270))
w.save(sys.argv[1] + '/all.jpg', quality=88); print(len(fs), 'pictures in', sys.argv[1] + '/all.jpg')
PY
