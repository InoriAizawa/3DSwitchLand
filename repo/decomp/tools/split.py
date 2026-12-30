"""split.py SCRATCH [--dry]: puts right what bounds.py found (build/bounds.json): splits and joins functions of the list. Works everything
out in the folder SCRATCH (a copy of config, orig and build/auto), then puts the new entries into the real files."""
import json, os, re, shutil, subprocess, sys
here, root, scratch = os.path.dirname(os.path.abspath(__file__)), os.environ.get('DECOMP_ROOT') or os.getcwd().replace('\\', '/'), sys.argv[1]
AUTO = os.environ.get('AUTO') or root + '/build/auto'
found = json.load(open(root + '/build/bounds.json'))
not_these = set(json.load(open(root + '/config/game.json')).get('no_split', ()))
rows = {}
for l in open(root + '/config/functions.tsv', encoding='utf-8'):
    if re.match(r'[0-9A-F]{8}\t', l):
        a, n, k = l.rstrip('\n').split('\t')[:3]
        rows[int(a, 16)] = [int(n), k]
before, order = {a: list(v) for a, v in rows.items()}, sorted(rows)
gone, changed = [], set()
for a, b, why, others in found['join']:
    a, b = int(a, 16), int(b, 16)
    if others or a not in before or b not in before:
        continue
    head = a if a in rows else max(x for x in rows if x < a)
    between = [x for x in rows if head < x <= b]
    if any(x != b and x not in {int(q, 16) for p in found['join'] if not p[3] for q in p[:2]} for x in between):
        print('not joined, something lies between:', f'{a:08X} {b:08X}', [f'{x:08X}' for x in between])
        continue
    last = max(x + rows[x][0] for x in [head, *between])
    for x in between:
        del rows[x]
        gone.append(x)
    rows[head][0] = last - head
    changed.add(head)
new = []
for a, b, *_ in found['split']:
    if b in not_these:
        continue
    b = int(b, 16)
    a = max(x for x in rows if x < b)
    if not a < b < a + rows[a][0]:
        continue
    rows[b] = [a + rows[a][0] - b, rows[a][1]]
    rows[a][0] = b - a
    new.append(b)
    changed.update((a, b))
print(len(gone), 'gone,', len(new), 'new')
if os.path.exists(scratch):
    shutil.rmtree(scratch)
for x in ('config', 'orig', 'include', 'upstream/shared'):
    if os.path.exists(f'{root}/{x}'):
        shutil.copytree(f'{root}/{x}', f'{scratch}/{x}')
shutil.copytree(AUTO, scratch + '/build/auto', ignore=shutil.ignore_patterns('tmp', 'results*'))
os.makedirs(scratch + '/build/auto/tmp')
shutil.copy(os.environ.get('ENGINE') or root + '/build/engine.dll', scratch + '/build/engine.dll')
open(scratch + '/config/functions.tsv', 'w', encoding='utf-8', newline='\n').write(''.join(f'{a:08X}\t{n}\t{k}\n' for a, (n, k) in sorted(rows.items())))
env = {**os.environ, 'DECOMP_ROOT': scratch, 'AUTO': scratch + '/build/auto', 'ENGINE': scratch + '/build/engine.dll', 'PYTHONIOENCODING': 'utf-8'}
print(subprocess.run([sys.executable, here + '/translate.py', 'analyze'], env=env, capture_output=True, text=True, encoding='utf-8').stdout[-300:])
was, now = (json.load(open(f'{x}/program.json')) for x in (AUTO, scratch + '/build/auto'))
other = [a for a in now if a in was and now[a] != was[a] and int(a, 16) not in changed]
print(len(other), 'more functions are seen differently:', other[:8])
# Whoever jumps to one of them, too.
import bisect
code = open(root + '/orig/code.bin', 'rb').read()
base, starts = int(json.load(open(root + '/config/game.json'))['base'], 16), sorted(rows)
near = {x for x in new} | set(gone)
for i in range(0, len(code) - 3, 4):
    w = int.from_bytes(code[i:i + 4], 'little')
    if w >> 24 & 0xE == 0xA and w >> 28 != 15:
        t = base + i + 8 + ((w & 0xFFFFFF ^ 0x800000) - 0x800000) * 4
        if t in near:
            q = starts[bisect.bisect_right(starts, base + i) - 1]
            if base + i < q + rows[q][0]:
                changed.add(q)
todo = sorted({f'{x:08X}' for x in changed} | set(other))
print(len(todo), 'to translate again')
one = ('import sys,json; sys.path.insert(0,sys.argv[1]); import translate as T\n'
       'if __name__=="__main__":\n    r=T.translate([int(x,16) for x in open(sys.argv[3]).read().split()],16,8,say=False); json.dump({f"{a:08X}":v for a,v in r.items()},open(sys.argv[2],"w"))\n')
open(scratch + '/one.py', 'w').write(one)
open(scratch + '/todo.txt', 'w').write(' '.join(todo))
r = subprocess.run([sys.executable, scratch + '/one.py', here, scratch + '/new.json', scratch + '/todo.txt'], env=env, capture_output=True, text=True, encoding='utf-8')
print(r.stderr[-600:])
res = json.load(open(scratch + '/new.json'))
import collections
print(collections.Counter(v[0] for v in res.values()), {a: v[:2] for a, v in res.items() if v[0] not in ('equivalent', 'mocked')})
if '--dry' in sys.argv:
    sys.exit()
def put(path, more, all_=False):
    have = json.load(open(path, encoding='utf-8'))
    if isinstance(have, dict):
        for a in gone:
            have.pop(f'{a:08X}', None)
        have.update({a: v for a, v in more.items() if all_ or a in todo})
        open(path + '.new', 'w', encoding='utf-8').write(json.dumps(have))
        os.replace(path + '.new', path)
for p in {AUTO, root + '/build/auto'}:
    for n in ('program', 'keeps', 'pointers', 'touch'):
        if os.path.exists(f'{p}/{n}.json') and os.path.exists(f'{scratch}/build/auto/{n}.json'):
            put(f'{p}/{n}.json', json.load(open(f'{scratch}/build/auto/{n}.json', encoding='utf-8')))
    put(p + '/results.json', res, True)
put(os.environ.get('DRAFTS', root + '/build/drafts') + '/results.json', res, True)
shutil.copy(root + '/config/functions.tsv', root + '/build/functions_before.tsv')
shutil.copy(scratch + '/config/functions.tsv', root + '/config/functions.tsv')
json.dump({'gone': [f'{x:08X}' for x in gone], 'new': [f'{x:08X}' for x in new]}, open(root + '/build/bounds_done.json', 'w'))
print('done')
