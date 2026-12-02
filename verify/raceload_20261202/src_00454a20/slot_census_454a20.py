# RACE-TICK-SRC-00454A20 slot-table census arm (RULE 26): copy of verify/raceload_20261201/stop563020/slot_census.py with this
# T2-RACEPATH-CENSUS recipe) with this row's root, data folder and lock label, and a counter list of the 45 trap-slot
# targets the T2 census did not instrument (count_targets.txt). Snap 0x00426e10:enter = the track loader's first enter
# (start of the race load); the race anchor is detorig's own. Run under test-slot; the launch takes mashed_lock.
#   py -3.12 slot_census.py <label> [<worktree>]
import os, subprocess, sys
from pathlib import Path

WT = Path(sys.argv[2]) if len(sys.argv) > 2 else Path(r"C:\Users\maria\Desktop\Proyectos\Mashed\.worktrees\orch-integration")
LOCK = r"C:\Users\maria\Desktop\Proyectos\Mashed\.worktrees\orch-integration\re\orchestrator\mashed_lock.py"
D = Path("D:/MashedWT/RACE-TICK-SRC-00454A20_data/census")
ROOT = r"D:\MashedWT\RACE-TICK-SRC-00538D60_root"
RAW = ("0x00603400-0x00603800,0x00614400-0x00614800,0x00618000-0x00618400,0x006dcc00-0x006dd400,"
       "0x00773800-0x00773c00,0x007dd000-0x007dd400,0x007f0c00-0x007f1400")
SNAP = "0x00426e10:enter,0x004111c0:enter#1,0x004111c0:enter#2"
L = sys.argv[1]
D.mkdir(parents=True, exist_ok=True)
out = D / L
if out.exists():
    raise SystemExit(f"{out} exists; pick a new label")
env = dict(os.environ, MASHED_ROOT=ROOT)
cmd = ["py", "-3.12", LOCK, "run", "--label", "RACE-TICK-SRC-00538D60", "--",
       "py", "-3.12", "re/frida/detorig.py", "--label", L, "--out", out.as_posix(), "--clock", "tick", "--boot",
       "--q0", "0x40000000", "--tick-raw", RAW, "--timeout", os.environ.get("TMO", "600"), "--tick-cap", "600",
       "--warp-tick", "300", "--warp-clock", "300", "--normalize", "re/frida/warp_normalize.tsv",
       "--load-sleep-ms", "0", "--boot-sleep-ms", "0",
       "--call-log-boot", "--call-log", "--read-wait", "--read-wait-rtfs", "--ckpt-ticks", "0,1,17,18,299,301,600",
       "--prov-count", "D:/MashedWT/RACE-TICK-SRC-00454A20_data/count_targets.txt", "--prov-snap", SNAP]
with open(D / f"{L}.log", "w") as f:
    rc = subprocess.call(cmd, cwd=WT, env=env, stdout=f, stderr=subprocess.STDOUT)
print(f"[{L}] exit {rc}", flush=True)
for line in (D / f"{L}.log").read_text(errors="replace").splitlines():
    if any(k in line for k in ("bootlen", "prov", "warp at", "race anchor", "=== rc", "exited", "error", "crash", "snap")):
        print("   ", line[:300], flush=True)
sys.exit(rc)
