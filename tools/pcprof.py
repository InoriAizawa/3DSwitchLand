#!/usr/bin/env python3
"""tools/pcprof.py <profile> <program> [-n 40] [--thread K] [--callers]   names what tools/pcprof.c counted: each thread's
processor time (ms, at 1 ms a sample) and its functions. The game's own recompiled code is one line per library."""
import argparse, bisect, collections, re, subprocess
p = argparse.ArgumentParser(); p.add_argument('profile'); p.add_argument('program'); p.add_argument('-n', type=int, default=40)
p.add_argument('--threads', type=int, default=4); p.add_argument('--callers', action='store_true'); a = p.parse_args()
prog = a.program.split('/')[-1]
s = [(int(l.split()[0], 16), l.split(None, 2)[2]) for l in subprocess.run(['nm', '-C', '-n', '--defined-only', a.program], capture_output=True, text=True).stdout.splitlines() if l.split()[1] in 'tTwWiu']
addrs = [x for x, _ in s]
def name(t):
    m = re.match(r'(\S+?)\+0x([0-9a-f]+)$', t)
    if not m: return t
    if m[1] != prog: return m[1]
    i = bisect.bisect_right(addrs, int(m[2], 16)) - 1
    return s[i][1][:80] if i >= 0 else t
th = collections.defaultdict(lambda: [0, collections.Counter(), collections.Counter()])
for l in open(a.profile):
    tid, n, where = l.split(None, 2); parts = [name(x) for x in where.strip().split(' < ')]; e = th[tid]; n = int(n)
    e[0] += n; e[1][' < '.join(dict.fromkeys(parts[:4])) if a.callers else parts[0]] += n
    for f in dict.fromkeys(parts): e[2][f] += n
for tid, (tot, c, inc) in sorted(th.items(), key=lambda x: -x[1][0])[:a.threads]:
    print(f'== thread {tid}: {tot} ms')
    for k, n in c.most_common(a.n): print(f'  {n / tot:6.1%} {n:6d}  {k}')
