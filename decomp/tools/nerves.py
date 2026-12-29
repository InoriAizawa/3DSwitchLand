"""Whom each nerve works for: the class whose functions set it or ask for it. A nerve only gets its keeper, which knows that object.

  nerves.py       writes all drafts (without checking them), reads them and writes build/hosts.json; again for nerves that set others
"""
import collections
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import classes  # noqa: E402
import draft  # noqa: E402
import sources  # noqa: E402
from game import ROOT, the_game  # noqa: E402


def main():
    db, k = draft.database(), classes.known()
    of = {db.vars[int(o, 16)][0]: t for o, t in k['objects'].items() if int(o, 16) in db.vars}
    votes = collections.defaultdict(collections.Counter)
    old = json.load(open(ROOT + '/build/hosts.json')) if os.path.exists(ROOT + '/build/hosts.json') else {}
    texts = sources.all_drafts([(f.addr, None, '') for f in the_game().functions if not f.thumb and f.addr in db.at])
    for a, (ls, _, _) in texts.items():
        f, text = db.at[a], '\n'.join(ls)
        types = {n: t for t, n in re.findall(r'\b((?:\w+::)*\w+)\* (\w+)(?= =|;|,|\))', text)}
        for who, o in re.findall(r'(?:Nerve|State)\w*\((?:\([\w:]+\*\))?(\w+), (?:\([\w:]+\*\))?&(\w+)', text) + re.findall(r'\b(\w+)->(?:setNerve|initNerve|isNerve)\w*\((?:\([\w:]+\*\))?&(\w+)', text):
            n = f['cls'] if who == 'this' else types.get(who)
            if o in of and n and n in db.classes and n[:2] != 'S_' and n not in ('al::LiveActor', 'al::IUseNerve', 'al::NerveExecutor'):
                votes[of[o]][n] += 1
    out = {}
    for t, c in votes.items():
        best = [n for n in c if all(db.derives(m, n) for m in c)]             # the topmost that the others derive from
        out[t] = best[0] if best else c.most_common(1)[0][0]
    # Nerves that lie next to each other work for the same class.
    order = sorted(k['objects'].values())
    for i, t in enumerate(order):
        if t not in out:
            near = [out.get(x) for x in order[max(0, i - 1):i + 2] if x != t and abs(int(x, 16) - int(t, 16)) <= 0x20]
            if len(near) == 2 and near[0] and near[0] == near[1]:
                out[t] = near[0]
    json.dump(out, open(ROOT + '/build/hosts.json', 'w'), indent=0)
    print(len(out), 'of', len(set(of.values())), 'nerves,', len(old), 'before')


if __name__ == '__main__':
    main()
