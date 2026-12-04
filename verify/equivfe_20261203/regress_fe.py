"""HB-EQUIV-FRAME-ESCAPE regression: re/tools/match/equiv.py under several flag sets over every ADMITTED.tsv row, every
PROVISIONAL.tsv row with a re/match source, and extra (rva, source) pairs.

usage: py -3.12 verify/equivfe_20261203/regress_fe.py <out.tsv> [--jobs N] [--timeout S] [--extra 0xRVA=path ...]

Configs: none (no flag), fe (--frame-escape), pdfe (--x87-pushdepth --frame-escape). One line per row as it finishes:
[n/M] rva none->fe pdfe. Table: rva, set, source, then verdict and reason per config, then flip_fe (none -> fe) and
flip_pdfe (none -> pdfe). A run past --timeout seconds is TIMEOUT.
"""
import argparse
import concurrent.futures as cf
import pathlib
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
EQ = ROOT / 're' / 'tools' / 'match' / 'equiv.py'
CONFIGS = [('none', []), ('fe', ['--frame-escape']), ('pdfe', ['--x87-pushdepth', '--frame-escape'])]


def rows():
    out = []
    for name in ('ADMITTED', 'PROVISIONAL'):
        for l in open(ROOT / 're' / 'match' / (name + '.tsv'), encoding='utf-8'):
            if not l.startswith('0x'):
                continue
            f = l.rstrip('\r\n').split('\t')
            src = f[2]
            if not (src.startswith('re/match/') and src.endswith('.c') and (ROOT / src).exists()):
                continue
            out.append((f[0].lower(), name, src))
    seen, uniq = set(), []
    for r in out:
        if (r[0], r[2]) not in seen:
            seen.add((r[0], r[2]))
            uniq.append(r)
    return uniq


def run(rva, src, flags, timeout):
    cmd = [sys.executable, str(EQ), str(ROOT / src), '--only', rva] + flags
    try:
        p = subprocess.run(cmd, capture_output=True, text=True, timeout=timeout, cwd=str(ROOT))
    except subprocess.TimeoutExpired:
        return 'TIMEOUT', ''
    for line in p.stdout.splitlines():
        f = line.split('\t')
        if len(f) >= 2 and f[0].lower() == rva:
            v = f[1].split(' ')[0] if f[1].startswith('NOT-PROVEN') else f[1]
            return v, '\t'.join(f[1:])[:400]
    tail = (p.stdout + p.stderr).strip().splitlines()
    return 'ERROR', (tail[-1] if tail else '')[:400]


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
        return r, [run(r[0], r[2], fl, a.timeout) for _, fl in CONFIGS]

    done = 0
    with cf.ThreadPoolExecutor(a.jobs) as ex:
        for r, vs in ex.map(job, rs):
            done += 1
            res[r] = vs
            print('[%d/%d] %s %s' % (done, n, r[0], ' '.join('%s=%s' % (c[0], v[0]) for c, v in zip(CONFIGS, vs))),
                  flush=True)
    with open(a.out, 'w', encoding='utf-8', newline='\n') as f:
        f.write('rva\tset\tsource\t' + '\t'.join('verdict_%s\treason_%s' % (c, c) for c, _ in CONFIGS) +
                '\tflip_fe\tflip_pdfe\n')
        for r in rs:
            vs = res[r]
            flips = ['' if vs[0][0] == v[0] else '%s->%s' % (vs[0][0], v[0]) for v in vs[1:]]
            f.write('\t'.join(list(r) + [x for v in vs for x in (v[0], v[1].replace('\t', ' '))] + flips) + '\n')
    print('rows %d' % n)
    for r in rs:
        vs = res[r]
        for (c, _), v in zip(CONFIGS[1:], vs[1:]):
            if v[0] != vs[0][0]:
                print('FLIP %s %s %s: %s -> %s | none: %s | %s: %s' % (c, r[0], r[2], vs[0][0], v[0], vs[0][1][:160], c,
                                                                     v[1][:200]))


if __name__ == '__main__':
    main()
