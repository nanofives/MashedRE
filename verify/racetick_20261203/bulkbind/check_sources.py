# RACE-TICK-BULK-BIND-62: match.py --bytes + relocheck.py on every source a checkpoint newly binds (rule 9).
# Usage (worktree root): py -3.12 verify/racetick_20261203/bulkbind/check_sources.py <newbinds listing> <out tsv>
# <newbinds listing>: plan listing lines "<rva> bind <src> C4 <name>" of the checkpoint's new binds.
import csv, re, subprocess, sys

lst, out = sys.argv[1], sys.argv[2]
rows = [l.split() for l in open(lst) if l.strip()]
c4 = {}
for r in csv.reader(open('hooks.csv', encoding='utf-8', errors='replace')):
    if r:
        m = re.search(r'c4=([a-z-]+)', ' '.join(r))
        c4[r[0]] = m.group(1) if m else ''


def run(cmd):
    p = subprocess.run(cmd, capture_output=True, text=True, errors='replace')
    return (p.stdout + p.stderr).strip().splitlines()


with open(out, 'w', newline='\n') as f:
    f.write('rva\tsrc\troute\tmatch_bytes\trelocheck\n')
    for n, r in enumerate(rows, 1):
        rva, src = r[0], r[2]
        mo = run(['py', '-3.12', 're/tools/match/match.py', src, '--bytes'])
        # the verdict of this rva: its "0x<rva> ..." line, then the next "bytes:" line
        i = next((k for k, l in enumerate(mo) if l.lower().startswith('0x' + rva)), None)
        pct = mo[i].split(':', 1)[1].split('(')[0].strip() if i is not None else '?'
        bl = next((l for l in mo[i + 1:] if l.strip().startswith('bytes:')), '') if i is not None else ''
        mb = pct + ' ' + (bl.split('->')[-1].strip() if '->' in bl else 'no bytes line')
        ro = run(['py', '-3.12', 're/tools/match/relocheck.py', src])
        rc = 'BAD' if any(' BAD' in l or l.startswith('BAD') for l in ro) else ('OK' if any('OK' in l for l in ro) else (ro[-1] if ro else '?'))
        f.write('%s\t%s\t%s\t%s\t%s\n' % (rva, src, c4.get(rva, ''), mb.strip()[:160], rc[:160]))
        print('[%d/%d] %s %s %s %s' % (n, len(rows), rva, c4.get(rva, ''), 'BI' if 'BYTE-IDENTICAL' in mb else 'NOT-BI', rc[:40]), flush=True)
