# RACE-TICK-CENSUS-TICK1-ORIG: one census arm = the ref1 argv (verify/ro_20261116/REFERENCE_RO-REF-NAME.json "argv") with
# --label / --out changed, --timeout raised (wall-clock limit only), plus --census-sites. Run under test-slot, inside
# mashed_lock (this script does not take the lock itself; detorig.py's launch guard checks it).
#   MASHED_ROOT=<root> py -3.12 verify/census_tick1_20261203/run_census.py <label> [extra detorig args]
import subprocess, sys
from pathlib import Path

W = Path(__file__).resolve().parents[2]
label = sys.argv[1]
out = 'D:/MashedWT/RACE-TICK-CENSUS-TICK1-ORIG_data/' + label
argv = [sys.executable, str(W / 're/frida/detorig.py'), '--label', label, '--out', out, '--clock', 'tick', '--boot', '--q0', '0x40000000',
        '--tick-raw', '0x00603400-0x00603800,0x00614400-0x00614800,0x00618000-0x00618400,0x006dcc00-0x006dd400,0x00773800-0x00773c00,0x007dd000-0x007dd400,0x007f0c00-0x007f1400',
        '--timeout', '3600', '--tick-cap', '600', '--warp-tick', '300', '--warp-clock', '300', '--normalize', str(W / 're/frida/warp_normalize.tsv'),
        '--load-sleep-ms', '0', '--boot-sleep-ms', '0', '--call-log-boot', '--call-log', '--read-wait', '--read-wait-rtfs',
        '--ckpt-ticks', '0,1,17,18,299,301,600', '--census-sites', str(W / 'verify/census_tick1_20261203/sites.tsv')] + sys.argv[2:]
print(' '.join(argv), flush=True)
sys.exit(subprocess.call(argv, cwd=str(W)))
