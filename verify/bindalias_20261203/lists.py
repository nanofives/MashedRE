"""BIND-ALIAS-EXISTING-118 (run 63): the rva lists this row binds.

(a) race526_reconcile.tsv rows category 'never attempted' with lane A dry-run 'reuse' (118 expected), in census order
    (the order of verify/t2_study_20261203/race_states_head.tsv if present, else file order).
(b) tick1_states.tsv rows not bound on the stack with an rwcore_body or ddkcrt_member (12 expected).
Writes roots_118.txt, tick1_12.tsv and prints counts.
"""
import csv, os, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
D = os.path.join(ROOT, 'verify', 'tick1_distance_20261203')
OUT = os.path.dirname(os.path.abspath(__file__))


def rows(p):
    with open(p, newline='', encoding='utf-8') as f:
        return list(csv.DictReader(f, delimiter='\t'))


rec = rows(os.path.join(D, 'race526_reconcile.tsv'))
a = [r for r in rec if r['category'].strip() == 'never attempted' and r['laneA_dryrun'].strip().startswith('reuse')]
print('race526 never attempted + dry-run reuse:', len(a), 'rwcore:', sum(1 for r in a if r['rwcore_body'].strip()))
with open(os.path.join(OUT, 'roots_118.tsv'), 'w', encoding='utf-8', newline='\n') as f:
    f.write('rva\tsize\tsubsystem\trwcore_body\tdryrun_symbol\n')
    for r in a:
        f.write('%s\t%s\t%s\t%s\t%s\n' % (r['rva'], r['size'], r['subsystem'], r['rwcore_body'].strip(),
                                         r['laneA_dryrun'].split()[1]))

t1 = rows(os.path.join(D, 'tick1_states.tsv'))
b = [r for r in t1 if r['state_stack'] != 'bound' and (r['rwcore_body'].strip() or r['ddkcrt_member'].strip().startswith('_ddkcrt'))]
print('tick1 not bound with an exe body outside the plans:', len(b))
with open(os.path.join(OUT, 'tick1_12.tsv'), 'w', encoding='utf-8', newline='\n') as f:
    f.write('rva\tname\tstate_stack\trwcore_body\tddkcrt_member\n')
    for r in b:
        f.write('%s\t%s\t%s\t%s\t%s\n' % (r['rva'], r['name'], r['state_stack'], r['rwcore_body'], r['ddkcrt_member']))
        print(' ', r['rva'], r['name'], r['state_stack'], r['rwcore_body'], r['ddkcrt_member'])
