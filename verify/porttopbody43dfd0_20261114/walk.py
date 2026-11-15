"""PORT-TOP-BODY-43DFD0-AV menu walk (call inside test-slot + mashed_lock): 12 nav-demo captures on the MASHED_ORIG_TOP
path, MASHED_PROV_43DFD0 per spec (OFF / ON), the settings baseline restored before each run (as
verify/porttop_20261108/capflake_runs.py). MASHED_DET_MPG_PIN is left to knob_boot.py (HB-CAPTURE-MPGPIN default 0).
usage: py -3.12 walk.py <exe> <data_dir> <root> <spec> [<spec> ...]      spec = OFF | ON
Prints "[n/N] label rc=... hashes" per run and appends to <data_dir>/walk.tsv."""
import hashlib, os, re, shutil, subprocess, sys

W = os.path.normpath(os.path.join(os.path.dirname(__file__), '..', '..'))
BASE = 'D:/MashedWT/PORT-TOP-04E_data/settings_baseline.bin'


def caps(out):
    hs = []
    for i in range(1, 13):
        k = 'walk_%02d_' % i
        f = [x for x in os.listdir(out) if x.startswith(k) and x.endswith('.bmp')] if os.path.isdir(out) else []
        hs.append(hashlib.sha256(open(os.path.join(out, f[0]), 'rb').read()).hexdigest()[:16] if f else 'MISSING')
    return hs


def main():
    exe, d, root, specs = sys.argv[1], sys.argv[2], sys.argv[3], sys.argv[4:]
    os.makedirs(d, exist_ok=True)
    tsv = os.path.join(d, 'walk.tsv')
    if not os.path.exists(tsv):
        open(tsv, 'w').write('run\tprov\trc\tprov_lines\thashes\n')
    for n, spec in enumerate(specs, 1):
        lab = 'walk_r%02d_%s' % (n, spec)
        out = os.path.join(d, lab)
        os.makedirs(out, exist_ok=True)
        shutil.copyfile(BASE, os.path.join(root, 'mashed_re_settings.bin'))
        kv = ['MASHED_NAV_DEMO=1', 'MASHED_DETERMINISTIC=1', 'MASHED_VERIFY_OUT=' + out, 'MASHED_ORIG_TOP=1',
              'MASHED_WIN_POS=primary-bl']
        if spec.startswith('ON'):
            kv.append('MASHED_PROV_43DFD0=1')
        if spec.endswith('T'):   # run 49: ONT / OFFT add MASHED_OT_TIMER=1 (0x00493480 writes DAT_007f1004)
            kv.append('MASHED_OT_TIMER=1')
        env = dict(os.environ, PORTTOP_OUT=d, KNOB_EXE=exe, PYTHONWARNINGS='ignore')
        for k in ('MASHED_ORIG_TOP', 'MASHED_DET_MPG_PIN', 'MASHED_PROV_43DFD0'):
            env.pop(k, None)
        p = subprocess.run(['py', '-3.12', 'verify/porttop_20261108/knob_boot.py', lab, root, os.environ.get('WALK_TMO', '300')] + kv, cwd=W, env=env,
                           capture_output=True, text=True)
        m = re.search(r'rc=(-?\d+)', p.stdout)
        rc = m.group(1) if m else '?'
        logf = os.path.join(d, lab + '.log')
        nprov = 0
        if os.path.exists(logf):
            nprov = sum(1 for ln in open(logf, encoding='latin-1') if '[prov-43dfd0]' in ln)
        hs = caps(out)
        open(tsv, 'a').write('\t'.join([lab, spec, rc, str(nprov), ','.join(hs)]) + '\n')
        print('[%d/%d] %s rc=%s prov_lines=%d %s' % (n, len(specs), lab, rc, nprov, ','.join(hs)), flush=True)


if __name__ == '__main__':
    main()
