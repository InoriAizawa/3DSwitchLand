#!/usr/bin/env python3
"""tools/hostthreads.py <from s> <to s>   the emulator's threads' processor time on this PC between two moments after its
start (its own version of Horizon counts none): "<order of start> <name> <% of one core>", guest threads in their order."""
import glob, os, subprocess, sys, time
a, b = float(sys.argv[1]), float(sys.argv[2]); t0 = time.time(); pid = None
while not pid and time.time() - t0 < 20:
    for p in glob.glob('/proc/[0-9]*/exe'):
        try:
            c = open(p[:-3] + 'cmdline').read().split('\0')
            if c[0].endswith('publish/Ryujinx') or 'publish/Ryujinx' in os.readlink(p): pid = p.split('/')[2]
        except OSError: pass
    time.sleep(0.2)
if not pid: sys.exit('no emulator')
def snap():
    r = {}
    for d in glob.glob(f'/proc/{pid}/task/*'):
        try: s = open(d + '/stat').read(); r[int(d.split('/')[-1])] = (s[s.index('(') + 1:s.rindex(')')], sum(map(int, s[s.rindex(')') + 2:].split()[11:13])))
        except OSError: pass
    return r
time.sleep(max(0, a - (time.time() - t0))); x = snap(); t = time.time()
time.sleep(b - a); y = snap(); dt = time.time() - t; hz = os.sysconf('SC_CLK_TCK'); n = 0
for tid in sorted(y):
    name, c = y[tid]; guest = name.startswith('HLE.GuestThread'); n += guest
    u = (c - x.get(tid, (0, 0))[1]) / hz / dt * 100
    if u >= 1: print(f'  {("guest %d" % n) if guest else name:16s} {u:5.1f}%')
