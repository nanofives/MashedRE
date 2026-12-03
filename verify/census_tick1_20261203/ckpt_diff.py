import json, sys
from collections import Counter
LO = 0x005ea000
r1, r2, run = sys.argv[1:4]
def load(d, k):
    m = {c['k']: c for c in json.load(open(d + '/meta.json'))['ckpt']}
    return open(d + '/' + m[k]['file'], 'rb').read()
for k in (204, 205, 206):
    a, b, c = load(r1, k), load(r2, k), load(run, k)
    n = min(len(a), len(b), len(c))
    d12 = {o for o in range(0, n, 4) if a[o:o+4] != b[o:o+4]}
    d1c = {o for o in range(0, n, 4) if a[o:o+4] != c[o:o+4]}
    extra = sorted(d1c - d12)
    pages = Counter((LO + o) & ~0x3ff for o in extra)
    print('ckpt', k, 'ref1!=ref2', len(d12), 'ref1!=c4', len(d1c), 'c4-only', len(extra), 'blocks', ' '.join('%x:%d' % kv for kv in sorted(pages.items())))
