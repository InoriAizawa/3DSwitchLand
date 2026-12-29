#!/usr/bin/env python3
"""tools/samples.py <log> <3dnewland.elf> [libnl_aot.so] [-n 30] [--last K]
Names the functions in a log's "sample:" lines (PWR_NX_SAMPLE=gx|main|game, nx.c): the share of the thread's time in
each function, over the last K ten-second blocks (all of them by default)."""
import argparse, bisect, collections, re, subprocess
NM = '/opt/devkitpro/devkitA64/bin/aarch64-none-elf-nm'
def symbols(path):
    out = subprocess.run([NM, '-C', '-n', '--defined-only', path], capture_output=True, text=True).stdout
    s = [(int(l.split()[0], 16), l.split(None, 2)[2]) for l in out.splitlines() if len(l.split(None, 2)) == 3 and l.split()[1] in 'tTwW']
    return [a for a, _ in s], [n for _, n in s]
p = argparse.ArgumentParser(); p.add_argument('log'); p.add_argument('elf'); p.add_argument('so', nargs='?')
p.add_argument('-n', type=int, default=30); p.add_argument('--last', type=int, default=0); a = p.parse_args()
table = {'3dnewland.nro': symbols(a.elf)}
if a.so: table['libnl_aot.so'] = symbols(a.so)
def name(t):
    m = re.match(r'(\S+?)\+0x([0-9a-f]+)', t)
    if not m or m[1] not in table: return m[1] if m else t
    addrs, names = table[m[1]]; i = bisect.bisect_right(addrs, int(m[2], 16)) - 1
    return names[i][:90] if i >= 0 else t
blocks = []
for line in open(a.log, errors='replace'):
    m = re.search(r'sample: ---- (\w+) thread, (\d+)', line)
    if m: blocks.append((m[1], int(m[2]), [])); continue
    m = re.search(r'sample: (\d+) (.*)', line)
    if m and blocks: blocks[-1][2].append((int(m[1]), m[2].strip()))
if a.last: blocks = blocks[-a.last:]
total = sum(b[1] for b in blocks); c = collections.Counter()
for _, _, lines in blocks:
    for n, where in lines:
        parts = [name(x) for x in where.split(' < ')]
        c[' < '.join(dict.fromkeys(parts[:4]))] += n
print(f'{blocks[-1][0] if blocks else "?"} thread, {total} samples in {len(blocks)} blocks; {sum(c.values()) / max(total, 1):.0%} named')
for k, n in c.most_common(a.n): print(f'{n / total:6.1%}  {k}')
