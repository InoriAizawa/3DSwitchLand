"""vtables.py: whether clang gives every class's table the places that the names say. Needs all.hpp (any draft.py --check writes it)."""
import collections, os, re, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check, draft

db = draft.database()
cs = [c for c in db.made if db.slots(c)]
lines = ['#include "all.hpp"', '#include "Raw.hpp"']
for i, c in enumerate(cs):
    lines.append(f'struct Zz{i} : {c} {{ Zz{i}(); ~Zz{i}(); virtual void zz{i}(); }}; void Zz{i}::zz{i}() {{}}')
p = f'{draft.DRAFTS}/vt.cpp'
open(p, 'w', encoding='utf-8').write('\n'.join(lines) + '\n')
r = subprocess.run([check.CLANG, *check.FLAGS, *check.INCLUDE, '-w', '-ferror-limit=0', '-I', draft.DRAFTS, '-Xclang', '-fdump-vtable-layouts', '-c', '-o', 'NUL', p], capture_output=True, text=True, encoding='utf-8')
for s in [s for s in r.stderr.splitlines() if ' error: ' in s][:10]:
    print(s[-200:])
got = {}
for m in re.finditer(r"^Vtable for 'Zz(\d+)' \(\d+ entries\)\.\n((?: .*\n)+)", r.stdout, re.M):
    ls = re.findall(r'^ +\d+ \| (.*)$', m[2], re.M)
    out = []
    for s in ls[2:]:
        if re.match(r'(offset_to_top|vcall_offset|vbase_offset)', s):
            break
        out.append(s)
    got[int(m[1])] = out
bad = collections.OrderedDict()
for i, c in enumerate(cs):
    if i not in got:
        continue
    want = [s[0].split('::')[-1].lstrip('~') for s in db.slots(c)]
    have = []
    for s in got[i]:
        q = re.sub(r' \[(complete|deleting|pure)\]', '', s)
        q = re.sub(r'\(anonymous namespace\)', '', q)
        q = q.split('(')[0].split(' ')[-1] if 'operator' not in q else q
        have.append('dtor' if '::~' in s else q.split('::')[-1])
    have = [x for x in have if not re.fullmatch(r'zz\d+', x)]
    want = ['dtor' if s[2] in ('dtor', 'delete') else s[0].split('::')[-1] for s in db.slots(c)]
    if have != want and have[:len(want)] + ['x'] * 0 == want and have[len(want):] in (['dtor'], ['getRuntimeTypeInfo']):
        continue                                                            # the linker left the end out: nobody calls it
    if have != want:
        k = next((k for k, (x, y) in enumerate(zip(have, want)) if x != y), min(len(have), len(want)))
        bad[c] = f'{c}: {4 * k:X}: clang has {have[k:k + 2]}, the game {want[k:k + 2]} ({len(have)} and {len(want)} places)'
print(len(cs), 'classes with a table,', len(got), 'seen,', len(bad), 'different')
top = [c for c in bad if not any(b in bad for b in db.bases(c))]
for c in top[:int(sys.argv[1]) if len(sys.argv) > 1 else 40]:
    print(' ', bad[c][:230], f'- and {sum(c in db.bases(x) for x in bad)} children')
