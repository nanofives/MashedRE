"""PORT-TOP-BODY-43DFD0-AV: summarise detorig_ticks.py --json NEW blocks for the off / on replay arms: first-record histogram,
the PREREG body blocks, and the blocks NEW in one arm only before the warp.
usage: py -3.12 newblocks.py <off.json> <on.json>"""
import collections, json, sys

BODY = [0x0067ec00, 0x0067e800, 0x00898800, 0x00898c00, 0x007d6000]


def load(p):
    j = json.load(open(p))
    nb = j['new_blocks']
    out = {}
    for e in nb:
        if isinstance(e, dict):
            va = e.get('va', e.get('block'))
            t = e.get('from', e.get('tick', e.get('first')))
        else:
            va, t = e[0], e[1]
        out[int(va, 16) if isinstance(va, str) else int(va)] = int(t)
    return j, out


for name, p in (('off', sys.argv[1]), ('on', sys.argv[2])):
    j, nb = load(p)
    h = collections.Counter(nb.values())
    print('%s: identical_for_ticks %s, NEW %d, first records %s' % (name, j['identical_for_ticks'], len(nb), sorted(h.items())[:6]))
    for b in BODY:
        print('   body block 0x%08x: %s' % (b, ('NEW from record %d' % nb[b]) if b in nb else 'not NEW'))
_, off = load(sys.argv[1])
_, on = load(sys.argv[2])
print('NEW before record 300 in on only:', ['0x%08x@%d' % (b, t) for b, t in sorted(on.items()) if t < 300 and b not in off])
print('NEW before record 300 in off only:', ['0x%08x@%d' % (b, t) for b, t in sorted(off.items()) if t < 300 and b not in on])
