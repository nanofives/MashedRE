"""ORACLE-ALLOWED-SET-62 phase B, the runs (one at a time; each run_orig.py call takes the game lock). Run the whole batch under
test-slot. Resumable: a label whose folder already has meta.json is skipped.
    py -3.12 verify/oracle_allowed_20261203/phaseB_batch.py [label-prefix-filter ...]
Order: watch run wb, no-body controls k1..k3, the 0x005ab090 write-log run (wl_5ab090), then one body run per RVA (b_<rva>,
--prov bodies_phaseB.json --prov-rvas <rva> --prov-count <rva>), then k4 (a fourth control after the bodies, a drift check).
"""
import json, subprocess, sys, time
from pathlib import Path

HERE = Path(__file__).resolve().parent
WT = HERE.parents[1]
D = Path("D:/MashedWT/ORACLE-ALLOWED-SET-62_data/orig")
BODIES = HERE / "bodies_phaseB.json"
RVAS = [b["rva"] for b in json.loads(BODIES.read_text())["bodies"]]
BJ = BODIES.relative_to(WT).as_posix()

JOBS = [("wb", ["--watch", "0x00912bb4,0x0068bcec", "--watch-from", "install", "--watch-stack", "16"]),
        ("k1", []), ("k2", []), ("k3", []),
        ("wl_5ab090", ["--prov", BJ, "--prov-rvas", "0x005ab090", "--prov-count", "0x005ab090", "--prov-wlog", "8"])]
JOBS += [(f"b_{r[2:]}", ["--prov", BJ, "--prov-rvas", r, "--prov-count", r]) for r in RVAS]
JOBS += [("k4", [])]
# L0 2026-12-03: 0x005ab090 is a byte match now (orch/RACE-TICK-SRC-005AB090 @ 799b1821e, bound c4=match, PROVISIONAL row dropped):
# off the phase B list, write-log run included.
JOBS = [(l, a) for l, a in JOBS if l not in ("wl_5ab090", "b_005ab090")]

flt = sys.argv[1:]
for label, args in JOBS:
    if flt and not any(label.startswith(f) for f in flt):
        continue
    if (D / label / "meta.json").exists():
        print(f"[{label}] done already, skip", flush=True)
        continue
    t0 = time.time()
    rc = subprocess.call(["py", "-3.12", str(HERE / "run_orig.py"), label, *args], cwd=WT)
    print(f"[{label}] rc {rc} in {time.time() - t0:.0f} s", flush=True)
    if rc == 3:   # run_orig.py refused: the primary display is not DISPLAY5 1920x1080 (rule 56). Pause: stop the batch here.
        print("[batch] paused: primary display is not DISPLAY5 (rule 56); re-launch the batch once it is", flush=True)
        break
