"""HB-TRAIN-KEEP-LIVE-WORKTREE harness: Get-WtKeepReason (merge_train.ps1) on four fake cases.

Run: py -3.12 re/tools/test_keep_live_worktree.py
Builds a scratch repo with four worktrees, extracts the KEEP-LIVE block from merge_train.ps1, runs it in pwsh and
prints one line per case. Expected: ahead SKIP, process SKIP, dirty SKIP, clean-merged REMOVE. Exit 0 only then.
"""
import os
import re
import shutil
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
SCRIPT = os.path.join(HERE, '..', 'orchestrator', 'merge_train.ps1')


def git(repo, *a):
    r = subprocess.run(['git', '-C', repo, *a], capture_output=True, text=True, check=True)
    return r.stdout.strip()


def main():
    src = open(SCRIPT, encoding='utf-8').read()
    m = re.search(r'# KEEP-LIVE-BEGIN[^\n]*\n(.*?)# KEEP-LIVE-END', src, re.S)
    if not m:
        print('FAIL: KEEP-LIVE block not found'); return 1
    root = tempfile.mkdtemp(prefix='keeplive_')
    repo = os.path.join(root, 'repo')
    os.makedirs(repo)
    git(repo, 'init', '-q', '-b', 'integration')
    git(repo, 'config', 'user.email', 't@t'); git(repo, 'config', 'user.name', 't')
    open(os.path.join(repo, 'a.txt'), 'w').write('a')
    git(repo, 'add', '.'); git(repo, 'commit', '-q', '-m', 'base')
    merged = git(repo, 'rev-parse', 'HEAD')
    wts = {}
    for n in ('ahead', 'process', 'dirty', 'clean'):
        git(repo, 'branch', 'step-' + n)
        wts[n] = os.path.join(repo, '.worktrees', 'step-' + n)
        git(repo, 'worktree', 'add', '-q', wts[n], 'step-' + n)
    # ahead: worker committed after the merged sha
    open(os.path.join(wts['ahead'], 'b.txt'), 'w').write('b')
    git(wts['ahead'], 'add', '.'); git(wts['ahead'], 'commit', '-q', '-m', 'newer')
    # dirty: untracked file
    open(os.path.join(wts['dirty'], 'scratch.txt'), 'w').write('x')
    # process: a live pwsh whose command line holds the worktree path
    holder = subprocess.Popen(['pwsh', '-NoProfile', '-Command', "Start-Sleep 120 # holds %s" % wts['process']],
                              stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    drv = os.path.join(root, 'drv.ps1')
    lines = [m.group(1)]
    for n in ('ahead', 'process', 'dirty', 'clean'):
        lines.append("$r = Get-WtKeepReason '%s' 'step-%s' '%s'; Write-Output ('CASE %s|' + $r)" % (wts[n], n, merged, n))
    open(drv, 'w', encoding='utf-8').write('\n'.join(lines))
    try:
        import time; time.sleep(3)   # let the holder register in Win32_Process
        out = subprocess.run(['pwsh', '-NoProfile', '-File', drv], capture_output=True, text=True).stdout
    finally:
        holder.kill()   # the PID this harness started
    res = {}
    for ln in out.splitlines():
        if ln.startswith('CASE '):
            k, _, why = ln[5:].partition('|')
            res[k] = why
    ok = True
    for n in ('ahead', 'process', 'dirty', 'clean'):
        why = res.get(n)
        want_skip = n != 'clean'
        good = why is not None and (bool(why) == want_skip)
        ok &= good
        print('%s %-8s %s%s' % ('PASS' if good else 'FAIL', n, 'SKIP: ' + why if why else 'REMOVE', ''))
    if res.get('clean') == '':   # the clean case really goes through the safe (non-force) removal
        git(repo, 'worktree', 'remove', wts['clean'])
        gone = not os.path.exists(wts['clean'])
        print('%s clean     git worktree remove (no --force) removed it: %s' % ('PASS' if gone else 'FAIL', gone)); ok &= gone
    shutil.rmtree(root, ignore_errors=True)
    print('ALL PASS' if ok else 'FAILED')
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
