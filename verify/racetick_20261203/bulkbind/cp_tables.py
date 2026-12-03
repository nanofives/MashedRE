# RACE-TICK-BULK-BIND-62: per-checkpoint root disposition (cp<N>_roots.tsv) and unclean list (cp<N>_unclean.tsv) from
# state/bulk/roots.txt (the checkpoint's header block), its plan listing, cpp_unclean.txt and rules.tsv stop_reason lines.
# Usage (worktree root): py -3.12 verify/racetick_20261203/bulkbind/cp_tables.py <cp tag> <plan listing> <dry-run listing>
import sys
tag, lst, dry = sys.argv[1], sys.argv[2], sys.argv[3]
E = 'verify/racetick_20261203/bulkbind'
plan = {l.split()[0]: l.split() for l in open(lst) if len(l.split()) > 1}
src = {l.split()[0]: l.split()[2] for l in open(dry) if len(l.split()) > 2 and l.split()[1] == 'bind'}
t = open('re/tools/bind/state/bulk/roots.txt', newline='').read().split('\r\n')
i = next(k for k, l in enumerate(t) if l.startswith('# RACE-TICK-BULK-BIND-62 %s ' % tag))
cp = []
for l in t[i + 1:]:
    if l.startswith('#'):
        break
    if l:
        cp.append(l)
unc = {l.split('\t')[0]: l.split('\t', 1)[1].strip() for l in open('re/tools/bind/state/bulk/cpp_unclean.txt', encoding='utf-8')
       if l[:1] != '#' and '\t' in l}
rules = {}
for l in open('re/tools/bind/state/bulk/rules.tsv', encoding='utf-8'):
    f = l.rstrip('\r\n').split('\t')
    if f[0] == 'stop_reason':
        rules[f[1]] = f[2]
with open('%s/%s_roots.tsv' % (E, tag), 'w', newline='\n') as o, open('%s/%s_unclean.tsv' % (E, tag), 'w', newline='\n') as u:
    o.write('rva\tkind\tsource_or_reason\n'); u.write('rva\tkind\tsource\tfirst_error\n')
    for r in cp:
        k = plan[r][1]
        if k == 'bind':
            o.write('%s\tbind\t%s\n' % (r, plan[r][2]))
        elif k == 'reuse':
            o.write('%s\treuse\t%s\n' % (r, plan[r][2]))
        elif r in unc:
            o.write('%s\tstop\tcpp-unclean: %s\n' % (r, unc[r])); u.write('%s\tcpp-unclean\t%s\t%s\n' % (r, src.get(r, '-'), unc[r]))
        else:
            why = rules.get(r, ' '.join(plan[r][2:]))
            o.write('%s\tstop\t%s\n' % (r, why)); u.write('%s\tlink-unclean\t%s\t%s\n' % (r, src.get(r, '-'), why))
print(tag, len(cp), 'roots')
