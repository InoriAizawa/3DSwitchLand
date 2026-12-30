#!/bin/bash
# tools/frames.sh <tag> <state> [NAME=value ...]   24 pictures in a row, as shown, on this PC from a saved state (.deps/saves/<state>.state),
# put together in one: does each show what it should. (tools/pcprof.c gives the OpenGL renderer its contexts here: without it the
# program draws in software)
P=$(cd "$(dirname "$0")/.." && pwd); tag=$1; st=$2; shift 2; U=$P/.deps/pc/user
rm -rf "$U/native-save"; cp -r "$P/.deps/saves/map1" "$U/native-save"; mkdir -p "$P/.deps/states" "$P/.deps/nl"; cp "$P/.deps/saves/$st.state" "$P/.deps/states/native-quick.state"
S=$(python3 -c "print(','.join('%.3f' % (${AT:-20} + i * ${STEP:-0.017}) for i in range(24)))")
"$P/tools/pc-reference.sh" "${SECS:-28}" "$tag" PWR_GL_CPU_VS=1 PWR_QUICK_LOAD_AT=12 PWR_TEST_PAD=0:none PWR_GL_SHOT="$S" LD_PRELOAD="$P/.deps/prof/pcprof.so" PCPROF_OUT=/dev/null PCPROF_FROM=9998 PCPROF_TO=9999 "$@" | grep exit
python3 - "$P/.deps/pc/runs/$tag" <<'PY'
import glob, sys
from PIL import Image
fs = sorted(glob.glob(sys.argv[1] + '/gl-shot-*.png'), key=lambda f: float(f.split('gl-shot-')[1][:-4]))
w = Image.new('RGB', (6 * 240, 4 * 136)); bad = 0
for i, f in enumerate(fs[:24]):
    im = Image.open(f).convert('RGB'); w.paste(im.resize((238, 134)), ((i % 6) * 240, (i // 6) * 136))
    x, y = im.size; bad += sum(im.getpixel((int(x * .21) + k, int(y * .1))) [1] > 220 for k in range(4)) == 4 and im.getpixel((int(x * .9), int(y * .3)))[2] > 230
w.save(sys.argv[1] + '/all.jpg', quality=88); print(len(fs), 'pictures,', bad, 'with the touch screen in them:', sys.argv[1] + '/all.jpg')
PY
