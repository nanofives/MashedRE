"""RO-AUDIOINIT-45D460-REACH-7: resolve exe addresses against an MSVC .map (nearest symbol at or below).
usage: py -3.12 map_sym.py <map> <hex addr> ...   (addresses as the running exe saw them; the map's preferred base is
read from the map, and --base <hex> gives the base the process loaded it at, default = preferred)"""
import re, sys
args = sys.argv[1:]
base = None
if '--base' in args:
    i = args.index('--base'); base = int(args[i + 1], 16); del args[i:i + 2]
mp, addrs = args[0], [int(a, 16) for a in args[1:]]
pref = None
syms = []
for line in open(mp, encoding='latin-1'):
    m = re.search(r'Preferred load address is ([0-9a-fA-F]+)', line)
    if m:
        pref = int(m.group(1), 16)
    m = re.match(r'\s*[0-9a-fA-F]{4}:[0-9a-fA-F]{8}\s+(\S+)\s+([0-9a-fA-F]{8})\s', line)
    if m:
        syms.append((int(m.group(2), 16), m.group(1)))
syms.sort()
if base is None:
    base = pref
for a in addrs:
    va = a - base + pref
    best = None
    for s in syms:
        if s[0] <= va:
            best = s
        else:
            break
    print('0x%08x -> %s+0x%x' % (a, best[1], va - best[0]) if best else '0x%08x -> ?' % a)
