"""LIB-ROUTE-166: the 166 race_run libid rows of race526_reconcile.tsv (TICK1-DISTANCE-62 @ d326eb381), census order,
with the libid identity hooks.csv records for each (last 'identical[-unlisted] <obj> <symbol>' in the notes) and the
evidence file it cites. Output: libid166.tsv (rva, size, lib, obj, symbol, verdict, evidence, flags)."""
import csv, re, sys, os

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
REC = os.path.join(ROOT, 'verify', 'tick1_distance_20261203', 'race526_reconcile.tsv')
HOOKS = os.path.join(ROOT, 'hooks.csv')
OUT = os.path.join(os.path.dirname(__file__), 'libid166.tsv')

rows = []
with open(REC, newline='') as f:
    for r in csv.DictReader(f, delimiter='\t'):
        if r['category'] == 'no re/match source: library identity':
            rows.append(r)
hk = {}
with open(HOOKS, newline='', encoding='utf-8') as f:
    for r in csv.DictReader(f):
        hk[r['rva'].lower().replace('0x', '').zfill(8)] = r

pat = re.compile(r'(identical(?:-unlisted)?|ambiguous[^ ]*|AMBIG[^ ]*)\s+(\S+\.obj)\s+(\S+)\s+\((\d+) B;\s*([^)]*)\)', re.I)
evp = re.compile(r'(verify/[^\s;,)]+\.(?:tsv|md))')
with open(OUT, 'w', newline='') as f:
    w = csv.writer(f, delimiter='\t', lineterminator='\n')
    w.writerow(['n', 'rva', 'size', 'lib', 'confidence', 'verdict', 'obj', 'symbol', 'libsize', 'flags', 'evidence', 'name'])
    for i, r in enumerate(rows, 1):
        k = r['rva'].lower().replace('0x', '').zfill(8)
        h = hk.get(k, {})
        notes = h.get('notes', '')
        m = pat.findall(notes)
        ev = evp.findall(notes)
        if m:
            v, obj, sym, sz, fl = m[-1]
        else:
            v = obj = sym = sz = fl = ''
        w.writerow([i, '0x' + k, r['size'], r['subsystem'].replace('third-party-library', '').strip('[]'),
                    h.get('confidence', ''), v or 'NO-IDENTITY-IN-NOTES', obj, sym, sz, fl[:120],
                    ev[-1] if ev else '', h.get('name', '')])
print(OUT, len(rows))
