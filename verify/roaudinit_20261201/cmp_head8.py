"""RO-AUDIOINIT-45D460-REACH-8: compare this tree's object build against the head's train build (run 57 drain 6,
D:/MashedWT/mtrain_data/20261128_010606/build.log, IDENTICAL 2473/2584 DIFFERENT 85, log/orch/run57_drain6.log:30):
DIFFERENT units new / gone, and the skip:provisional lines (listed unit -> 100% neighbour that fell back to VS2022).
usage: py -3.12 cmp_head7.py <this build log>"""
import re, sys
HEAD = 'D:/MashedWT/mtrain_data/20261128_010606/build.log'


def parse(p):
    t = open(p, encoding='utf-8', errors='replace').read()
    m = re.search(r'\[ddkobj summary\] IDENTICAL (\d+)/(\d+)\s+DIFFERENT (\d+) \[([^\]]*)\]', t)
    diff = set(m.group(4).split())
    skips = sorted(set(re.findall(r'\[ddkobj\]\s+skip:provisional: (\S+)', t)))
    return (m.group(1), m.group(2), m.group(3)), diff, skips


h, hd, hs = parse(HEAD)
n, nd, ns = parse(sys.argv[1])
print('head  IDENTICAL %s/%s DIFFERENT %s (%s)' % (h + (HEAD,)))
print('tree  IDENTICAL %s/%s DIFFERENT %s (%s)' % (n + (sys.argv[1],)))
print('DIFFERENT new: %s' % (' '.join(sorted(nd - hd)) or 'none'))
print('DIFFERENT gone: %s' % (' '.join(sorted(hd - nd)) or 'none'))
print('skip:provisional head %d, tree %d; new: %s; gone: %s' % (len(hs), len(ns), ' '.join(sorted(set(ns) - set(hs))) or 'none',
                                                                 ' '.join(sorted(set(hs) - set(ns))) or 'none'))
