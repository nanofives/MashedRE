"""HB-EQUIV-X87-PUSHDEPTH regression: re/tools/match/equiv.py with and without --x87-pushdepth over every ADMITTED.tsv
row, every PROVISIONAL.tsv row with a re/match source, and extra (rva, source) pairs given on the command line.

usage: py -3.12 verify/equivpd_20261203/regress.py <out.tsv> [--jobs N] [--extra 0xRVA=path ...]

One line per row as it finishes: [n/M] rva OFF->ON. The table: rva, set, source, verdict_off, verdict_on, flip, reason_off,
reason_on. A run that exceeds --timeout seconds is recorded as TIMEOUT.
"""
import argparse
import concurrent.futures as cf
import os
import pathlib
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
EQ = ROOT / 're' / 'tools' / 'match' / 'equiv.py'


def rows():
    out = []
    for name, col in (('ADMITTED', 2), ('PROVISIONAL', 2)):
        for l in open(ROOT / 're' / 'match' / (name + '.tsv'), encoding='utf-8'):
            if not l.startswith('0x'):
                continue
            f = l.rstrip('\r\n').split('\t')
            src = f[col]
            if not (src.startswith('re/match/') and src.endswith('.c') and (ROOT / src).exists()):
                continue
            out.append((f[0].lower(), name, src))
    seen, uniq = set(), []
    for r in out:
        if (r[0], r[2]) not in seen:
            seen.add((r[0], r[2]))
            uniq.append(r)
    return uniq


def run(rva, src, flag, timeout):
    cmd = [sys.executable, str(EQ), str(ROOT / src), '--only', rva] + (['--x87-pushdepth'] if flag else [])
    try:
        p = subprocess.run(cmd, capture_output=True, text=True, timeout=timeout, cwd=str(ROOT))
    except subprocess.TimeoutExpired:
        return 'TIMEOUT', ''
    for line in p.stdout.splitlines():
        f = line.split('\t')
        if len(f) >= 2 and f[0].lower() == rva:
            return f[1].split(' ')[0] if f[1].startswith('NOT-PROVEN') else f[1], '\t'.join(f[1:])[:300]
    tail = (p.stdout + p.stderr).strip().splitlines()
    return 'ERROR', (tail[-1] if tail else '')[:300]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('out')
    ap.add_argument('--jobs', type=int, default=6)
    ap.add_argument('--timeout', type=int, default=900)
    ap.add_argument('--extra', nargs='*', default=[])
    a = ap.parse_args()
    rs = rows()
    for e in a.extra:
        rva, src = e.split('=', 1)
        rs.append((rva.lower(), 'EXTRA', src))
    n = len(rs)
    res = {}

    def job(r):
        rva, kind, src = r
        off = run(rva, src, False, a.timeout)
        on = run(rva, src, True, a.timeout)
        return r, off, on

    done = 0
    with cf.ThreadPoolExecutor(a.jobs) as ex:
        for r, off, on in ex.map(job, rs):
            done += 1
            res[r] = (off, on)
            print('[%d/%d] %s %s->%s' % (done, n, r[0], off[0], on[0]), flush=True)
    with open(a.out, 'w', encoding='utf-8', newline='\n') as f:
        f.write('rva\tset\tsource\tverdict_off\tverdict_on\tflip\treason_off\treason_on\n')
        for r in rs:
            off, on = res[r]
            flip = '' if off[0] == on[0] else '%s->%s' % (off[0], on[0])
            f.write('\t'.join([r[0], r[1], r[2], off[0], on[0], flip, off[1].replace('\t', ' '), on[1].replace('\t', ' ')]) + '\n')
    flips = [(r, res[r]) for r in rs if res[r][0][0] != res[r][1][0]]
    print('rows %d, flips %d' % (n, len(flips)))
    for r, (off, on) in flips:
        print('FLIP %s %s %s -> %s | off: %s' % (r[0], r[2], off[0], on[0], off[1][:200]))


if __name__ == '__main__':
    main()
