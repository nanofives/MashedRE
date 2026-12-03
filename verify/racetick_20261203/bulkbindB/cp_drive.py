# RACE-TICK-BULK-BIND-62-B checkpoint driver (copy of verify/racetick_20261203/bulkbind/cp_drive.py): runs the SKILL.md "Binding checkpoints" steps for the bulk profile on one
# root list, with the same decisions cp1 took by hand:
#   - append the roots to state/bulk/roots.txt under one header line
#   - write; externs --apply (a guarded source that is not BYTE-IDENTICAL after the edit is reverted and stops the run)
#   - sync; every UNTAGGABLE line that names a wrapper this checkpoint created is a real dual copy (another bound TU
#     compiles that source as a file-local): drop that root, restore rsp / allowlist, repeat
#   - VS2022 build; compile errors -> `unclean --profile bulk <log>`; link errors (LNK2019 in a PortTop_<rva>.obj of a
#     root) -> a `stop_reason <rva> link-unclean: LNK2019 <first symbol>` line in state/bulk/rules.tsv; repeat until OK
#   - sources a checkpoint guarded but no wrapper includes any more are reverted
# It does not commit, run the object build, ddkobj, selftest, prune, bindings or moved: the caller runs and records those.
# Usage (worktree root): py -3.12 verify/racetick_20261203/bulkbind/cp_drive.py <cp tag> <roots file> <log dir>
import os, re, subprocess, sys

tag, roots_file, logdir = sys.argv[1], sys.argv[2], sys.argv[3]
B = ['py', '-3.12', 're/tools/bind/porttop_bind.py']
RT = 're/tools/bind/state/bulk/roots.txt'
RULES = 're/tools/bind/state/bulk/rules.tsv'
MATCH = 'mashedmod/src/mashed_re/Match'
STEP = 'RACE-TICK-BULK-BIND-62-B'
EVID = 'verify/racetick_20261203/bulkbindB/RESULT_RACE-TICK-BULK-BIND-62-B.md'
os.makedirs(logdir, exist_ok=True)


def sh(cmd, log=None):
    p = subprocess.run(cmd, capture_output=True, text=True, errors='replace', shell=isinstance(cmd, str))
    o = p.stdout + p.stderr
    if log:
        open(os.path.join(logdir, log), 'w', encoding='utf-8').write(o)
    return o


def say(*a):
    print('[%s]' % tag, *a, flush=True)


roots = [l.strip() for l in open(roots_file) if l.strip()]
hdr = ('# RACE-TICK-BULK-BIND-62-B %s (run 62): census order (verify/census_tick1_20261203 tick1_ordered.tsv, then '
       'ticks1_300_set.tsv), C4 rows in no plan that the dry-run plan binds' % tag)
t = open(RT, newline='').read()
if hdr not in t:
    open(RT, 'w', newline='').write(t + hdr + '\r\n' + ''.join(r + '\r\n' for r in roots))


def my_roots():
    t = open(RT, newline='').read()
    seg = t[t.index(hdr):].split('\r\n')[1:]
    out = []
    for l in seg:
        if l.startswith('#'):
            break
        if l:
            out.append(l)
    return out


def drop_roots(drop):
    t = open(RT, newline='').read()
    i = t.index(hdr)
    seg = t[i:].split('\r\n')
    keep, done = [seg[0]], False
    for l in seg[1:]:
        if l.startswith('#'):
            done = True
        keep.append(l if done or l not in drop else None)
    open(RT, 'w', newline='').write(t[:i] + '\r\n'.join(l for l in keep if l is not None))


def tracked(p):
    return sh(['git', 'ls-files', '--error-unmatch', p]).strip() != '' and 'error' not in sh(['git', 'ls-files', '--error-unmatch', p])


base_untracked = set(sh(['git', 'ls-files', '--others', '--exclude-standard', MATCH]).split())
dropped = []
for it in range(1, 8):
    sh(['git', 'checkout', '--', 'mashedmod/exe_sources.rsp', 're/tools/dual_copy_allowlist.txt'])
    sh(B + ['write', '--profile', 'bulk'], 'write_%d.txt' % it)
    o = sh(B + ['externs', '--profile', 'bulk', '--apply'], 'externs_%d.txt' % it)
    if 'NOT IDENTICAL' in o:
        say('externs: a guarded source is not BYTE-IDENTICAL, see', 'externs_%d.txt' % it); sys.exit(2)
    o = sh(B + ['sync', '--profile', 'bulk', '--step', STEP, '--evidence', EVID], 'sync_%d.txt' % it)
    new = set(sh(['git', 'ls-files', '--others', '--exclude-standard', MATCH]).split()) - base_untracked
    newr = {re.search(r'PortTop_([0-9a-f]{8})\.c', f).group(1) for f in new if re.search(r'PortTop_([0-9a-f]{8})\.c', f)}
    bad = set()
    for l in o.splitlines():
        if l.startswith('UNTAGGABLE'):
            bad |= {r for r in re.findall(r'PortTop_([0-9a-f]{8})\.c', l) if r in newr and r in my_roots()}
    say('iter', it, 'new wrappers', len(newr), 'UNTAGGABLE lines', sum(l.startswith('UNTAGGABLE') for l in o.splitlines()),
        'dual-copy roots', len(bad))
    if not bad:
        break
    dropped += sorted(bad)
    drop_roots(bad)
open(os.path.join(logdir, 'dropped_dualcopy.txt'), 'w').write(''.join(r + '\n' for r in dropped))
sh(B + ['refs', '--profile', 'raceload'], 'refs.txt')

link_stops = []
for it in range(1, 8):
    log = os.path.join(logdir, 'build_%d.log' % it)
    sh('cmd /c "set MASHED_NO_DEPLOY=1&& mashedmod\\build.bat" > "%s" 2>&1' % log)
    txt = open(log, encoding='mbcs', errors='replace').read()
    comp = re.findall(r'error C\d+', txt)
    lnk = re.findall(r'PortTop_([0-9a-f]{8})\.obj : error LNK2019: \S+ \S+ (\S+)', txt)
    say('build', it, 'OK' if '=== Build OK ===' in txt else 'FAILED', 'compile errors', len(comp), 'LNK2019', len(lnk))
    if '=== Build OK ===' in txt:
        break
    if comp:
        say(sh(B + ['unclean', '--profile', 'bulk', log]).strip())
    first = {}
    for r, sym in lnk:
        first.setdefault(r, sym)
    mine = set(my_roots())
    add = {r: s for r, s in first.items() if r in mine}
    other = {r: s for r, s in first.items() if r not in mine}
    if other:
        say('LNK2019 in wrappers that are not this checkpoint\'s roots:', other)
    if add:
        with open(RULES, 'a', newline='') as f:
            f.write('# RACE-TICK-BULK-BIND-62-B %s: roots whose wrapper compiles but does not link (LNK2019, first unresolved symbol)\r\n' % tag)
            for r, s in sorted(add.items()):
                f.write('stop_reason\t%s\tlink-unclean: LNK2019 %s unresolved\r\n' % (r, s))
        link_stops += sorted(add)
    if not comp and not add:
        say('build failed with nothing to stop, see', log); sys.exit(3)
    sh(['git', 'checkout', '--', 'mashedmod/exe_sources.rsp', 're/tools/dual_copy_allowlist.txt'])
    sh(B + ['write', '--profile', 'bulk'], 'rewrite_%d.txt' % it)
    sh(B + ['externs', '--profile', 'bulk', '--apply'], 'reexterns_%d.txt' % it)
    o = sh(B + ['sync', '--profile', 'bulk', '--step', STEP, '--evidence', EVID], 'resync_%d.txt' % it)
    sh(B + ['refs', '--profile', 'raceload'])
else:
    say('build did not converge'); sys.exit(4)
# guarded sources no wrapper includes any more
inc = ''.join(open(os.path.join(MATCH, f), encoding='utf-8', errors='replace').read() for f in os.listdir(MATCH)
              if f.startswith('PortTop_'))
for s in sh(['git', 'diff', '--name-only', '--', 're/match']).split():
    if s not in inc:
        sh(['git', 'checkout', '--', s]); say('reverted unbound guarded source', s)
open(os.path.join(logdir, 'link_stops.txt'), 'w').write(''.join(r + '\n' for r in link_stops))
say('done: roots', len(my_roots()), 'dropped', len(dropped), 'link stops', len(link_stops))
