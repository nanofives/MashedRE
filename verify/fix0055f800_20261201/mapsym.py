# FIX-0055F800-CRASH-2: name the function that holds an exe-relative offset, from an MSVC link map.
#   py -3.12 mapsym.py <map> <exe+offset hex> [...]
import re, sys

mp, offs = sys.argv[1], [int(a, 16) for a in sys.argv[2:]]
base = None
syms = []
for ln in open(mp, encoding='latin-1'):
    m = re.search(r'Preferred load address is ([0-9a-fA-F]+)', ln)
    if m:
        base = int(m.group(1), 16)
    m = re.match(r'\s*[0-9a-fA-F]{4}:[0-9a-fA-F]{8}\s+(\S+)\s+([0-9a-fA-F]{8})\s', ln)
    if m:
        syms.append((int(m.group(2), 16), m.group(1)))
syms.sort()
for o in offs:
    va = base + o
    best = None
    for a, n in syms:
        if a <= va:
            best = (a, n)
        else:
            break
    print('exe+0x%X = %08X  %s+0x%X' % (o, va, best[1], va - best[0]) if best else 'exe+0x%X: none' % o)
