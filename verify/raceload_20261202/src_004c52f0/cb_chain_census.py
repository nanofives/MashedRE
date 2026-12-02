# RACE-TICK-SRC-004C52F0 (run 61) FIRST STEP: original-side ordered call log of the static path
# 0x00429290 -> 0x00429240 -> 0x00428d30 -> 0x00401ee0 -> 0x00401da0 -> 0x004c1480 -> 0x004c52f0 (Ghidra graph_call_paths,
# Mashed_pool11). Recipe = verify/raceload_20261202/census_norow/norow_census.py (aa1257f50, the ref1 recipe) with this row's
# root, data folder, lock label, and --prov-rlog over the seven chain functions (detorig.js RACE-LOAD-RAND-COUNT-231 log:
# rlog index, return address, tid, arg0 per call). The T2-RACETICK-CENSUS census (9172afaf3) gives every chain function
# 0 boot / menu calls except 0x00429290 / 0x00429240 (98 boot, 3 audio-init), so the 200000-record log cannot fill before the load.
# Run under test-slot; the launch takes mashed_lock.
#   py -3.12 cb_chain_census.py <label> <tick_cap>
import os, subprocess, sys
from pathlib import Path

L, CAP = sys.argv[1], sys.argv[2]
WT = Path(__file__).resolve().parents[3]
LOCK = r"C:\Users\maria\Desktop\Proyectos\Mashed\.worktrees\orch-integration\re\orchestrator\mashed_lock.py"
D = Path("D:/MashedWT/RACE-TICK-SRC-004C52F0_data/census")
ROOT = r"D:\MashedWT\RACE-TICK-SRC-004C52F0_root"
RAW = ("0x00603400-0x00603800,0x00614400-0x00614800,0x00618000-0x00618400,0x006dcc00-0x006dd400,"
       "0x00773800-0x00773c00,0x007dd000-0x007dd400,0x007f0c00-0x007f1400")
SNAP = "0x00426e10:enter,0x004111c0:enter,0x004111c0:leave,0x00426030:enter,0x00426030:leave,0x004111c0:enter#2"
CHAIN = "0x00429290,0x00429240,0x00428d30,0x00401ee0,0x00401da0,0x004c1480,0x004c52f0"
D.mkdir(parents=True, exist_ok=True)
out = D / L
if out.exists():
    raise SystemExit(f"{out} exists; pick a new label")
env = dict(os.environ, MASHED_ROOT=ROOT)
cmd = ["py", "-3.12", LOCK, "run", "--label", "RACE-TICK-SRC-004C52F0", "--",
       "py", "-3.12", "re/frida/detorig.py", "--label", L, "--out", out.as_posix(), "--clock", "tick", "--boot",
       "--q0", "0x40000000", "--tick-raw", RAW, "--timeout", "600", "--tick-cap", CAP,
       "--warp-tick", "300", "--warp-clock", "300", "--normalize", "re/frida/warp_normalize.tsv",
       "--load-sleep-ms", "0", "--boot-sleep-ms", "0",
       "--call-log-boot", "--call-log", "--read-wait", "--read-wait-rtfs", "--ckpt-ticks", "0,1,17,18,299,301",
       "--prov-count", CHAIN, "--prov-snap", SNAP, "--prov-rlog", CHAIN]
with open(D / f"{L}.log", "w") as f:
    rc = subprocess.call(cmd, cwd=WT, env=env, stdout=f, stderr=subprocess.STDOUT)
print(f"[{L}] exit {rc}", flush=True)
for line in (D / f"{L}.log").read_text(errors="replace").splitlines():
    if any(k in line for k in ("bootlen", "prov", "rlog", "warp at", "race anchor", "=== rc", "exited", "error", "crash", "snap")):
        print("   ", line[:300], flush=True)
sys.exit(rc)
