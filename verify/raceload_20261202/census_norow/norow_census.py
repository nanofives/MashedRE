# RACE-TICK-CENSUS-NOROW-WEAK (run 61): rule-26 original-side census arm for 0x005a8680 (audio OT_TIMER callee stop), the one
# no_row / weak RVA of the run-61 staffing table with no window count in a committed census file. Recipe copied from
# verify/raceload_20261202/framewall/frame_census.py (itself the ref1 recipe of verify/raceload_20261201/stop563020/slot_census.py)
# with this row's root, data folder, lock label and counter list. Same 600-tick cap and same snaps as that row's arm w3, so the
# window (race anchor -> 0x004111c0 enter#2) and the full counts come from one arm. The other four census RVAs
# (0x00484360, 0x00451460, 0x004514f0, 0x004c52f0) ride along as a control against their committed counts.
# Run under test-slot; the launch takes mashed_lock.
#   py -3.12 norow_census.py <label> <tick_cap>
import os, subprocess, sys
from pathlib import Path

L, CAP = sys.argv[1], sys.argv[2]
WT = Path(__file__).resolve().parents[3]
LOCK = r"C:\Users\maria\Desktop\Proyectos\Mashed\.worktrees\orch-integration\re\orchestrator\mashed_lock.py"
D = Path("D:/MashedWT/RACE-TICK-CENSUS-NOROW-WEAK_data/census")
ROOT = r"D:\MashedWT\RACE-TICK-CENSUS-NOROW-WEAK_root"
RAW = ("0x00603400-0x00603800,0x00614400-0x00614800,0x00618000-0x00618400,0x006dcc00-0x006dd400,"
       "0x00773800-0x00773c00,0x007dd000-0x007dd400,0x007f0c00-0x007f1400")
SNAP = "0x00426e10:enter,0x004111c0:enter,0x004111c0:leave,0x00426030:enter,0x00426030:leave,0x004111c0:enter#2"
COUNT = Path(__file__).resolve().parent / "count_norow.txt"
D.mkdir(parents=True, exist_ok=True)
out = D / L
if out.exists():
    raise SystemExit(f"{out} exists; pick a new label")
env = dict(os.environ, MASHED_ROOT=ROOT)
cmd = ["py", "-3.12", LOCK, "run", "--label", "RACE-TICK-CENSUS-NOROW-WEAK", "--",
       "py", "-3.12", "re/frida/detorig.py", "--label", L, "--out", out.as_posix(), "--clock", "tick", "--boot",
       "--q0", "0x40000000", "--tick-raw", RAW, "--timeout", "600", "--tick-cap", CAP,
       "--warp-tick", "300", "--warp-clock", "300", "--normalize", "re/frida/warp_normalize.tsv",
       "--load-sleep-ms", "0", "--boot-sleep-ms", "0",
       "--call-log-boot", "--call-log", "--read-wait", "--read-wait-rtfs", "--ckpt-ticks", "0,1,17,18,299,301",
       "--prov-count", COUNT.as_posix(), "--prov-snap", SNAP]
with open(D / f"{L}.log", "w") as f:
    rc = subprocess.call(cmd, cwd=WT, env=env, stdout=f, stderr=subprocess.STDOUT)
print(f"[{L}] exit {rc}", flush=True)
for line in (D / f"{L}.log").read_text(errors="replace").splitlines():
    if any(k in line for k in ("bootlen", "prov", "warp at", "race anchor", "=== rc", "exited", "error", "crash", "snap")):
        print("   ", line[:300], flush=True)
sys.exit(rc)
