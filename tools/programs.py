#!/usr/bin/env python3
# tools/programs.py <out> <file> [<file> ...]   lists of the shader programs the game used, put together: each a
# pwr_gl_programs.bin of the Switch build (a console's or the emulator's) or of this PC's (its fragment shaders' settings are
# the same; its own code for them is left out). The result is a list for the Switch (tools/sdcard.sh takes
# .deps/seen-programs.bin). Those a list says the game starts with (pica_gl.c FILE_START) come first, in the files' order:
# the console makes them before the rest. Format: pica_gl.c cache_save. Made from the game: not for the repository
import struct, sys
MAGIC, STAMP, NSC, VS_GEN, START = b'MSRGLP01', 256, 38, 2, 2
out, files = sys.argv[1], sys.argv[2:]
stamp, seen, start = None, {}, {}
for name in files:
    b = open(name, 'rb').read(); assert b[:8] == MAGIC, name
    st = b[8:8 + STAMP]; p = 8 + STAMP; before = len(seen); total = 0
    if b'|programs only' in st: stamp = stamp or st
    n, = struct.unpack_from('<I', b, p); p += 4
    for _ in range(n): _, ln = struct.unpack_from('<QI', b, p); p += 12 + ln
    n, = struct.unpack_from('<I', b, p); p += 4
    for _ in range(n):
        kind, vkey, fs, nd, spec = struct.unpack_from('<IQQII', b, p); p += 28
        sc = b[p:p + 4 * NSC]; p += 4 * NSC
        fmt, ln = struct.unpack_from('<II', b, p); p += 8 + ln
        if spec:
            total += 1; key = (fs, nd & 1); seen.setdefault(key, sc)
            if nd & START: start.setdefault(key, sc)
    print(f'{name}: {total} programs, {len(seen) - before} new')
assert stamp, 'none of these is a Switch list'
with open(out, 'wb') as f:
    f.write(MAGIC + stamp + struct.pack('<II', 0, len(seen)))
    for (fs, nd), sc in (start | {k: v for k, v in seen.items() if k not in start}).items():
        f.write(struct.pack('<IQQII', 0, 0, fs, nd | (START if (fs, nd) in start else 0), 1) + sc + struct.pack('<II', 0, 0))
print(f'{out}: {len(seen)} programs, {len(start)} of them of the start')
