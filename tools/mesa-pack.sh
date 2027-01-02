#!/bin/bash
# tools/mesa-pack.sh
# Packs the graphics driver tools/mesa.sh built (.deps/mesa/prefix) into tools/mesa/driver.tar.xz, without its debug
# information. The build scripts for Windows and macOS take it from there (tools/switch_build.py), because Mesa's own build
# needs tools these systems do not have. Nothing of the game is in it. Mesa and the patches are MIT licensed.
set -euo pipefail
P=$(cd "$(dirname "$0")/.." && pwd); from=$P/.deps/mesa; strip=/opt/devkitpro/devkitA64/bin/aarch64-none-elf-strip
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
mkdir "$T/driver"; cp -r "$from"/prefix/{lib,include,id.txt} "$T/driver/"; rm -rf "$T/driver/lib/pkgconfig"
"$strip" -g "$T"/driver/lib/*.a
{ echo "The OpenGL driver of 3DSwitchLand: Mesa 20.1.0-rc3 with devkitPro's patches (switch-mesa 20.1.0-5) and the patches in"
  echo "tools/mesa, which are from SwitchWaker (github.com/centollOS/SwitchWaker). Built with tools/mesa.sh. All of it is under"
  echo "the MIT license; Mesa's own notice follows."; echo
  sed -z -e 's/<[^>]*>//g' -e 's/&lt;/</g; s/&gt;/>/g; s/&quot;/"/g; s/&amp;/\&/g' "$from"/mesa-*/docs/license.html | cat -s; } > "$T/driver/LICENSE.txt"
tar -C "$T" --sort=name --owner=0 --group=0 --numeric-owner --mtime=@0 -cf - driver | xz -9e > "$P/tools/mesa/driver.tar.xz"
ls -l "$P/tools/mesa/driver.tar.xz"; sha256sum "$P/tools/mesa/driver.tar.xz"; cat "$T/driver/id.txt"
