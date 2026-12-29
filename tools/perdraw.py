#!/usr/bin/env python3
"""tools/perdraw.py <log>...   the GX thread's work of each statistics block of a Switch log: pictures, its ms a second, draws and
vertices a second, microseconds a draw; to compare a console's log with the emulator's at the same scene"""
import re, sys
for f in sys.argv[1:]:
    print('==', f); pt = pd = pv = ld = None
    for l in open(f, errors='replace'):
        m = re.search(r'\+([\d.]+)\]', l)
        if not m: continue
        t = float(m[1])
        if '[state]' in l: print('    %.1f %s' % (t, l.split('[state]')[1].strip()[:50]))
        m = re.search(r'load: ([\d.]+) of.*GX commands ([\d.]+) ms', l)
        if m: ld = (float(m[1]), float(m[2]))
        m = re.search(r'vk draws=(\d+).*verts=(\d+).*pipelines=(\d+)', l)
        if not m: continue
        d, v, p = map(int, m.groups())
        if pt and t > pt and ld and d > pd:
            dt = t - pt; ms = ld[0] * ld[1]
            print('%7.1f fps %5.1f GX ms/s %6.1f draws/s %6.0f verts/s %8.0f programs %3d: %.0f us a draw' % (t, ld[0], ms, (d - pd) / dt, (v - pv) / dt, p, ms * 1000 * dt / (d - pd)))
        pt, pd, pv = t, d, v; ld = None
