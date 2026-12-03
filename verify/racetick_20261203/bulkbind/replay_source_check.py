# RACE-TICK-BULK-BIND-62, rule 13 (L0 2026-12-03): every c4=frida-replay body the bulk profile binds is checked per RVA
# against the replay runs that made it C4: the source path each replay table names for the RVA, and the blob of that
# file at the commit that put the RVA's row in the table, against the blob bound now (HEAD).
# Replay tables (rows with a `source` column and a replay verdict), read for every RVA:
#   verify/provinsitu_ref1_20261121/PROMOTIONS.tsv   (PROV-INSITU-REF1 promotions, ref1 replay)
#   verify/provinsitu_ref1_20261121/VERDICTS.tsv     (ref1 replay verdicts)
#   verify/provinsitu_20261111/PROV_VERDICTS.tsv     (PROV-INSITU replay verdicts, the base of PROV-PROMOTE-44,
#                                                     PROV-WRITESET-PROMOTE and PROV-WRITESET-SCENARIO)
# plus every RESULT the RVA's hooks.csv row or its re/promotions/applied row cites: its lines that name the RVA, and
# every .tsv beside it with a `source` / `src` column on the RVA's row.
# Verdict: SAME = at least one replay table names the bound path, and that path's blob at the row's commit equals HEAD's
# blob; PATH-SAME, BLOB-CHANGED; PATH-DIFFERS; NO-VERIFIED-PATH.
# Usage (worktree root): py -3.12 verify/racetick_20261203/bulkbind/replay_source_check.py <plan listing> <out tsv> [rva ...]
import csv, glob, os, re, subprocess, sys

lst, out = sys.argv[1], sys.argv[2]
only = {r.lower().replace('0x', '') for r in sys.argv[3:]}
bound = {}
for l in open(lst):
    f = l.split()
    if len(f) > 2 and f[1] == 'bind':
        bound[f[0]] = f[2]
note = {}
for r in csv.reader(open('hooks.csv', encoding='utf-8', errors='replace')):
    if r:
        note[r[0]] = ' '.join(r)


def c4route(rva):
    m = re.search(r'c4=([a-z-]+)', note.get(rva, ''))
    return m.group(1) if m else ''


def git(*a):
    p = subprocess.run(['git'] + list(a), capture_output=True, text=True, errors='replace')
    return p.stdout.strip() if p.returncode == 0 else ''


_tsv = {}


def rows_of(t):
    if t not in _tsv:
        try:
            _tsv[t] = list(csv.DictReader(open(t, encoding='utf-8', errors='replace'), delimiter='\t'))
        except Exception:
            _tsv[t] = []
    return _tsv[t]


def table_sources(t, rva):
    out = set()
    for r in rows_of(t):
        if any(isinstance(v, str) and v.lower() in (rva, '0x' + rva) for v in r.values()):
            for k in ('source', 'src', 'source_path'):
                if r.get(k) and r[k].startswith('re/match/'):
                    out.add(r[k])
    return out


GLOBAL = ['verify/provinsitu_ref1_20261121/PROMOTIONS.tsv', 'verify/provinsitu_ref1_20261121/VERDICTS.tsv',
          'verify/provinsitu_20261111/PROV_VERDICTS.tsv']
promo = {}
for t in sorted(glob.glob('re/promotions/applied/*.tsv')):
    for r in rows_of(t):
        if r.get('route') == 'frida-replay' and r.get('rva'):
            promo[r['rva'][2:].lower()] = r.get('result', '')

res_rows = []
for rva, src in sorted(bound.items()):
    if (only and rva not in only) or (not only and c4route(rva) != 'frida-replay'):
        continue
    ev = []   # (path named, where, commit that introduced the rva there)
    tables = list(GLOBAL)
    results = ([promo[rva]] if promo.get(rva) else []) + re.findall(r'verify/[\w./-]+RESULT[\w.-]*\.md', note.get(rva, ''))
    for rs in dict.fromkeys(results):
        if os.path.exists(rs):
            tables += [t.replace('\\', '/') for t in glob.glob(os.path.join(os.path.dirname(rs), '*.tsv'))]
            for l in open(rs, encoding='utf-8', errors='replace'):
                if rva in l.lower():
                    for p in set(re.findall(r're/match/[\w/]+\.c\b', l)):
                        ev.append((p, rs, git('log', '--format=%h', '--diff-filter=A', '-1', '--', rs)))
    for t in dict.fromkeys(tables):
        for p in table_sources(t, rva):
            c = git('log', '--reverse', '--format=%h', '-S', '0x' + rva, '--', t).split('\n')[0] or \
                git('log', '--format=%h', '--diff-filter=A', '-1', '--', t)
            ev.append((p, t, c))
    now = git('rev-parse', 'HEAD:%s' % src)
    same_path = [e for e in ev if e[0] == src]
    blobs = {e[2]: git('rev-parse', '%s:%s' % (e[2], src)) for e in same_path if e[2]}
    if not ev:
        v = 'NO-VERIFIED-PATH'
    elif not same_path:
        v = 'PATH-DIFFERS'
    elif any(b == now for b in blobs.values()):
        v = 'SAME'
    elif blobs:
        v = 'PATH-SAME, BLOB-CHANGED'
    else:
        v = 'PATH-SAME, blob at row commit unknown'
    paths = ','.join(sorted({e[0] for e in ev})) or '-'
    where = ' ; '.join(sorted({'%s@%s' % (e[1], e[2]) for e in same_path or ev})) or '-'
    bl = ','.join(sorted({'%s:%s' % (c, (b or '-')[:10]) for c, b in blobs.items()})) or '-'
    res_rows.append((rva, src, paths, where, bl, now[:10], v))
with open(out, 'w', newline='\n') as f:
    f.write('rva\tbound_src\treplay_named_src\twhere@commit\tblob_at_commit\tblob_now\tverdict\n')
    for r in res_rows:
        f.write('\t'.join(r) + '\n')
for r in res_rows:
    print(r[0], r[6])
print('checked', len(res_rows), 'SAME', sum(r[6] == 'SAME' for r in res_rows))
