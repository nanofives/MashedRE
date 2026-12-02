# RACE-LOAD-RAND-COUNT-231 original-side ordered call log (copy of verify/raceload_20261202/rand_census.py, BIND-DDKCRT-ROUTE; that file is a copy of verify/raceload_20261201/stop563020/slot_census.py): the ref1 recipe (verify/racepiz_20261127/cut_census.py, itself the
# T2-RACEPATH-CENSUS recipe) with this row's root, data folder and lock label, and a counter list of the original's CRT rand
# state users: _rand 0x005c229b, _srand 0x005c228e, Lua math_random 0x004c03b0 (rand caller 0x004c03b4), math_randomseed
# 0x004c04f0 (srand caller 0x004c0502), 0x00564310. Snap 0x00426e10:enter = the track loader's first enter (start of the
# race load); the race anchor is detorig's own. Run under test-slot; the launch takes mashed_lock.
#   py -3.12 rlog_census.py <label> [<worktree>]
import os, subprocess, sys
from pathlib import Path

WT = Path(sys.argv[2]) if len(sys.argv) > 2 else Path(r"C:\Users\maria\Desktop\Proyectos\Mashed\.worktrees\RACE-LOAD-RAND-COUNT-231")
LOCK = r"C:\Users\maria\Desktop\Proyectos\Mashed\.worktrees\orch-integration\re\orchestrator\mashed_lock.py"
D = Path("D:/MashedWT/RACE-LOAD-RAND-COUNT-231_data/orig")
ROOT = r"D:\MashedWT\RACE-LOAD-RAND-COUNT-231_root"
RAW = ("0x00603400-0x00603800,0x00614400-0x00614800,0x00618000-0x00618400,0x006dcc00-0x006dd400,"
       "0x00773800-0x00773c00,0x007dd000-0x007dd400,0x007f0c00-0x007f1400")
SNAP = "0x00426e10:enter,0x0047a020:enter"
# ordered log: _rand, 0x00564310, 0x00564c80, its three caller functions and their callers (refgraph refs.tsv)
RLOG = ("0x005c229b,0x00564310,0x00564c80,0x00559c40,0x0055ab30,0x0055ae70,"
        "0x00421960,0x00421d20,0x0044f830,0x0047d080,0x0047d180,0x0047d240,0x0047d3c0,0x0047f940,0x0047fad0,0x0047fc40,"
        "0x0047fe00,0x0047ff70,0x00480100,0x00480720,0x004809e0,0x0055e050,0x00561390")
L = sys.argv[1]
D.mkdir(parents=True, exist_ok=True)
out = D / L
if out.exists():
    raise SystemExit(f"{out} exists; pick a new label")
env = dict(os.environ, MASHED_ROOT=ROOT)
cmd = ["py", "-3.12", LOCK, "run", "--label", "RACE-LOAD-RAND-COUNT-231", "--",
       "py", "-3.12", "re/frida/detorig.py", "--label", L, "--out", out.as_posix(), "--clock", "tick", "--boot",
       "--q0", "0x40000000", "--tick-raw", RAW, "--timeout", os.environ.get("TMO", "600"), "--tick-cap", "600",
       "--warp-tick", "300", "--warp-clock", "300", "--normalize", "re/frida/warp_normalize.tsv",
       "--load-sleep-ms", "0", "--boot-sleep-ms", "0",
       "--call-log-boot", "--call-log", "--read-wait", "--read-wait-rtfs", "--ckpt-ticks", "0,1,17,18,299,301,600",
       "--prov-count", "D:/MashedWT/RACE-LOAD-RAND-COUNT-231_data/count_rand.txt", "--prov-snap", SNAP, "--prov-rlog", RLOG]
with open(D / f"{L}.log", "w") as f:
    rc = subprocess.call(cmd, cwd=WT, env=env, stdout=f, stderr=subprocess.STDOUT)
print(f"[{L}] exit {rc}", flush=True)
for line in (D / f"{L}.log").read_text(errors="replace").splitlines():
    if any(k in line for k in ("bootlen", "prov", "rlog", "warp at", "race anchor", "=== rc", "exited", "error", "crash", "snap")):
        print("   ", line[:300], flush=True)
sys.exit(rc)
