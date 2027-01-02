#!/usr/bin/env python3
# tools/vkseed.py <out folder> <build folder> <spirv-opt> <file> [<file> ...]   the shaders a Switch 2 build is handed out with.
# Each <file> is a pwr_shaders.bin that a run with Vulkan wrote (this PC's with libshaderc, .deps/vkpc.sh, or a console's),
# in the order the game comes by them: the console makes them in that order while the game runs. Writes
#   pwr_shaders.start.bin    which pipelines, and the vertex shaders translated from the game's (the console has no compiler
#                            for those), optimized
#   pwr_fragments.start.bin  the fragment shader of each pipeline with its constants worked in (57 KB become 3 to 17)
# A <file> may also be a list of OpenGL programs (pwr_gl_programs.bin of the Switch 1, .deps/seen-programs.bin): its fragment
# shaders' constants are the same, so effects seen there have theirs ready too, without a pipeline made ahead.
# <build folder>: the build they are for, its shaders/pica*.frag.inc. Formats: pica_vk.c seed_save, frags_load.
# Made from the game: not for the repository
import os, re, struct, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
NSC, PKEY, MASK = 38, 176, (1 << 64) - 1
out, build, opt, files = sys.argv[1], sys.argv[2], sys.argv[3], sys.argv[4:]

def read(name):
    b = open(name, 'rb').read(); assert b[:8] == b'MSRSHD01', name
    pk, nvs, np = struct.unpack_from('<III', b, 72); p = 84; vs = {}; ps = []
    assert pk == PKEY, f'{name}: keys of {pk} bytes'
    for _ in range(nvs):
        k, n = struct.unpack_from('<QI', b, p); p += 12; vs[k] = b[p:p + n]; p += n
    for _ in range(np):
        kind, vkey = struct.unpack_from('<IQ', b, p); p += 12; ps.append((kind, vkey, b[p:p + pk])); p += pk
    return b[8:72], vs, ps

def read_gl(name):
    b = open(name, 'rb').read(); p = 8 + 256; r = []
    n, = struct.unpack_from('<I', b, p); p += 4
    for _ in range(n): _, ln = struct.unpack_from('<QI', b, p); p += 12 + ln
    n, = struct.unpack_from('<I', b, p); p += 4
    for _ in range(n):
        nd, spec = struct.unpack_from('<II', b, p + 20); p += 28; sc = b[p:p + 4 * NSC]; p += 4 * NSC
        p += 8 + struct.unpack_from('<I', b, p + 4)[0]
        if spec: r.append((nd & 1, sc))
    return r

def run(args, code):
    with tempfile.TemporaryDirectory() as d:
        open(d + '/a', 'wb').write(code)
        subprocess.run([opt, *args, d + '/a', '-o', d + '/b'], check=True)
        return open(d + '/b', 'rb').read()

stamp, vs, pipes, more = None, {}, {}, []
for name in files:
    if open(name, 'rb').read(8) == b'MSRGLP01': more += read_gl(name); continue
    st, v, ps = read(name); assert stamp in (None, st), f'{name}: another build\'s ({st})'
    stamp = st; before = len(pipes)
    vs |= {k: c for k, c in v.items() if k not in vs}
    # the generic pipelines (no constants) first: with them everything can be drawn, if slowly; the file has the most
    # recently used first, here the first used comes first
    for p in sorted(reversed(ps), key=lambda p: any(p[2][20:20 + 4 * NSC])): pipes.setdefault(p)
    print(f'{name}: {len(ps)} pipelines, {len(pipes) - before} new, {len(v)} vertex shaders')
pipes = [p for p in pipes if p[0] != 2 or p[1] in vs]
used = {p[1] for p in pipes if p[0] == 2}

base = {}; h = 0xcbf29ce484222325
for nd, name in ((0, 'pica'), (1, 'pica_nd')):
    words = [int(x, 0) for x in re.findall(r'0x[0-9a-fA-F]+', open(f'{build}/shaders/{name}.frag.inc').read())]
    for w in words: h = (h ^ w) * 0x100000001B3 & MASK
    base[nd] = struct.pack(f'<{len(words)}I', *words)

frags = list(dict.fromkeys([(p[2][16], p[2][20:20 + 4 * NSC]) for p in pipes if any(p[2][20:20 + 4 * NSC])] + more))
def fragment(f):
    sc = struct.unpack(f'<{NSC}I', f[1])
    return run(['--set-spec-const-default-value=' + ' '.join(f'{i}:{v}' for i, v in enumerate(sc)), '--freeze-spec-const',
                '--fold-spec-const-op-composite', '-O', '-O'], base[f[0]])
with ThreadPoolExecutor(os.cpu_count()) as ex:
    code = list(ex.map(fragment, frags)); keys = [k for k in vs if k in used]
    vcode = list(ex.map(lambda k: run(['-O'], vs[k]), keys))
with open(f'{out}/pwr_shaders.start.bin', 'wb') as f:
    f.write(b'MSRSHD01' + stamp + struct.pack('<III', PKEY, len(keys), len(pipes)))
    for k, c in zip(keys, vcode): f.write(struct.pack('<QI', k, len(c)) + c)
    for kind, vkey, key in pipes: f.write(struct.pack('<IQ', kind, vkey) + key)
with open(f'{out}/pwr_fragments.start.bin', 'wb') as f:
    f.write(b'MSRFRG01' + struct.pack('<QI', h, len(frags)))
    for (nd, sc), c in zip(frags, code): f.write(struct.pack('<I', nd) + sc + struct.pack('<I', len(c)) + c)
print(f'{len(pipes)} pipelines; {len(keys)} vertex shaders, {sum(map(len, vs.values())) >> 10} KB, now {sum(map(len, vcode)) >> 10}; '
      f'{len(frags)} fragment shaders, {sum(map(len, code)) >> 10} KB; for {stamp.rstrip(bytes(1)).decode()}')
