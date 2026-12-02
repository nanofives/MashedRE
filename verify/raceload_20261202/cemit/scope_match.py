# BIND-C-EMIT-MGLOBAL rule 9: match.py --bytes (--only <rva>) and relocheck.py on every rva this row newly binds.
#   py -3.12 verify/raceload_20261202/cemit/scope_match.py <head plan.json> > verify/raceload_20261202/cemit/scope_match.txt
import json, subprocess, sys
head = json.load(open(sys.argv[1]))
new = json.load(open('re/tools/bind/state/raceload/plan.json'))
rvas = sorted(r for r, v in new.items() if v and v[0] == 'bind' and not (head.get(r) and head[r][0] == 'bind'))
rc = {}
n = {'BYTE-IDENTICAL': 0, 'other': 0}
for i, r in enumerate(rvas, 1):
    src, kind = new[r][1], new[r][2]
    m = subprocess.run([sys.executable, 're/tools/match/match.py', src, '--bytes', '--only', r], capture_output=True, text=True)
    lines = [l.strip() for l in m.stdout.splitlines() if l.startswith('0x') or 'bytes:' in l]
    if src not in rc:
        rc[src] = subprocess.run([sys.executable, 're/tools/match/relocheck.py', src], capture_output=True, text=True).stdout.splitlines()
    rl = [l for l in rc[src] if l.lower().startswith('0x' + r)]
    bi = any('BYTE-IDENTICAL' in l for l in lines)
    n['BYTE-IDENTICAL' if bi else 'other'] += 1
    print('[%d/%d] %s | %s | %s | %s | relocheck %s' % (i, len(rvas), r, kind, src, ' | '.join(lines), ' '.join(rl).replace('\t', ' ')[:200]))
    sys.stdout.flush()
print('total', len(rvas), n)
