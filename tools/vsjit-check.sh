#!/bin/bash
# tools/vsjit-check.sh [rounds] [seed] [draws...]   the Switch's vertex shader compiler against the interpreter, in qemu
# (tools/vsjit_check.c). The draws are captured from the game (.deps/vsprog/*.bin: made from it, never commit them)
P=$(cd "$(dirname "$0")/.." && pwd); W=/tmp/opencode/vsjit; mkdir -p $W; r=${1:-40}; s=${2:-1}; shift 2 2>/dev/null
awk '/^\/\* -+ vertex shader interpreter/{on=1} /^\/\* -+ vertex fetch/{on=0} on' "$P/repo/native/runtime/pica_sw.c" > $W/interpreter.h
aarch64-linux-gnu-gcc -O2 -w -static -o $W/check "$P/tools/vsjit_check.c" -I$W -I"$P/repo/native/runtime" -lm || exit 1
[ $# -gt 0 ] || set -- "$P"/.deps/vsprog/*.bin
"$(find "$P/.deps/qemu" -name 'qemu-aarch64' -type f | head -1)" $W/check "$r" "$s" "$@"
