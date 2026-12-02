# BIND-C-EMIT-MGLOBAL: hooks.csv C4-by-match rows whose note names a source this row edited (git diff vs the base),
# written as re/promotions/<ID>-refresh.tsv (header rva, src, result) for c4_reclass.py refresh.
#   py -3.12 verify/raceload_20261202/cemit/refresh_rows.py <base> <out tsv> <result path>
import csv, subprocess, sys
base, out, result = sys.argv[1:4]
srcs = [s for s in subprocess.run(['git', 'diff', '--name-only', base, '--', 're/match'], capture_output=True,
                                  text=True).stdout.split() if s.endswith('.c')]
rows = []
for r in csv.reader(open('hooks.csv', encoding='utf-8', errors='replace')):
    if len(r) < 9 or r[3] != 'C4' or 'c4=match' not in r[8]:
        continue
    for s in srcs:
        if s in r[8] and 'src sha256' in r[8]:
            rows.append(('0x' + r[0].lower().replace('0x', ''), s))
with open(out, 'w', newline='\n') as f:
    f.write('rva\tsrc\tresult\n')
    for rva, s in sorted(set(rows)):
        f.write('%s\t%s\t%s\n' % (rva, s, result))
print(len(srcs), 'edited sources,', len(set(rows)), 'rows')
