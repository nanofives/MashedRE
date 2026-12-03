"""LIB-ROUTE-166: candidate binder rules from libid166.tsv (census order).
CRT rows  -> `ddkcrt <rva> <member> <symbol>` (BIND-DDKCRT-ROUTE; the tool re-checks identity against the original).
qhull rows -> `lib <rva> qhull-2002.1 <symbol>` (BIND-LIB-ROUTE; C symbol = libid symbol less the leading '_').
Other rows (directshow-baseclasses, RenderWare-Physics-3.7) get no rule here; refusals are listed in refusals.tsv.
Usage: py -3.12 mkrules.py [--skip <file of rvas to leave out, 'rva<TAB>reason'>]  -> candidate_rules.tsv"""
import csv, os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
skip = {}
if '--skip' in sys.argv:
    for l in open(sys.argv[sys.argv.index('--skip') + 1], encoding='utf-8'):
        if l.strip() and not l.startswith('#'):
            f = l.rstrip('\n').split('\t')
            skip[f[0].lower()] = f[1] if len(f) > 1 else ''
out = []
with open(os.path.join(HERE, 'libid166.tsv'), newline='') as f:
    for r in csv.DictReader(f, delimiter='\t'):
        rva = r['rva'].lower().replace('0x', '')
        if '0x' + rva in skip:
            continue
        if r['lib'].startswith('msvc-crt'):
            mem = r['obj'].replace('\\', '/').split('/')[-1]
            out.append('ddkcrt\t%s\t%s\t%s' % (rva, mem, r['symbol']))
        elif r['lib'].startswith('qhull'):
            sym = r['symbol'][1:] if r['symbol'].startswith('_') else r['symbol']
            out.append('lib\t%s\tqhull-2002.1\t%s' % (rva, sym))
with open(os.path.join(HERE, 'candidate_rules.tsv'), 'w', newline='\n') as f:
    f.write('\n'.join(out) + '\n')
print(len(out), 'candidate rules')
