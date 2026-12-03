"""LIB-ROUTE-166: per profile, the 166 rvas in the committed plan.json (HEAD) against the dry-run listing plan_<p>.txt.
Prints changed rvas and counts; writes plandiff.tsv (profile, rva, before, after)."""
import json, os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
rv = {l.strip().lower().replace('0x', '').zfill(8) for l in open(os.path.join(HERE, 'rvas166.txt')) if l.strip()}
rows = []
for p in ['raceload', 'audio', 'raceframe', 'renderframe', 'bulk', 'gates']:
    try:
        old = json.loads(subprocess.run(['git', 'show', 'HEAD:re/tools/bind/state/%s/plan.json' % p], cwd=ROOT,
                                        capture_output=True, text=True).stdout)
    except Exception:
        old = {}
    oplan = old.get('plan', old)
    new = {}
    for l in open(os.path.join(HERE, 'plan_%s.txt' % p), encoding='utf-8', errors='replace'):
        f = l.split()
        if len(f) >= 2 and len(f[0]) == 8 and all(c in '0123456789abcdef' for c in f[0]):
            new[f[0]] = ' '.join(f[1:3])
    allr = set(new) | {k.lower().replace('0x', '').zfill(8) for k in oplan}
    ch = 0
    for r in sorted(allr):
        o = oplan.get(r) or oplan.get('0x' + r)
        o = ' '.join(str(x) for x in o[:2]) if isinstance(o, list) else (str(o) if o else '-')
        n = new.get(r, '-')
        if r in rv or o.split(' ')[0] != n.split(' ')[0] or (o != n and ('ddkcrt' in n or 'qh_' in n)):
            if o != n:
                ch += 1
            rows.append((p, r, o, n, 'in166' if r in rv else ''))
    print(p, 'in plan of 166:', sum(1 for r in rv if r in new), 'changed rows:', ch)
with open(os.path.join(HERE, 'plandiff.tsv'), 'w', newline='\n') as f:
    f.write('profile\trva\tbefore\tafter\tset\n')
    for r in rows:
        f.write('\t'.join(r) + '\n')
