"""MATCH-RAISE-00487280: the four in-situ ref1 arms of the replay re-run on the new source, in order.
c0, c1 = fresh controls (no body); b2, b3 = 0x00487280 (new source) + 0x00487180 (admitted callback) installed from the warp on.
Then prov_compare.py for each body run against both controls (strict, no allowed pair), as in
verify/raceload_20261202/RESULT_RACE-TICK-SRC-00487280.md section 2.
    test-slot py -3.12 verify/match_20261202/raise487280/run_all.py"""
import subprocess, sys, time
from pathlib import Path
WT = Path(__file__).resolve().parents[3]
D = "D:/MashedWT/MATCH-RAISE-00487280_data"
ARM = str(Path(__file__).resolve().parent / "run_arm.py")
PROV = ["--prov", f"{D}/prov_pair.json"]
for lab, extra in (("c0", []), ("c1", []), ("b2", PROV), ("b3", PROV)):
    print(f"[{time.strftime('%H:%M:%S')}] arm {lab}", flush=True)
    rc = subprocess.call(["py", "-3.12", ARM, lab, *extra], cwd=WT)
    print(f"[{time.strftime('%H:%M:%S')}] arm {lab} rc {rc}", flush=True)
for run in ("b2", "b3"):
    for ref in ("c0", "c1"):
        other = "c1" if ref == "c0" else "c0"
        out = f"{D}/insitu/cmp_strict_{run}_{ref}.json"
        rc = subprocess.call(["py", "-3.12", "re/frida/prov_compare.py", f"{D}/insitu/{run}", f"{D}/insitu/{ref}",
                              f"{D}/insitu/{ref}", "--json", out], cwd=WT)
        print(f"cmp {run} vs {ref} rc {rc}", flush=True)
    rc = subprocess.call(["py", "-3.12", "re/frida/prov_compare.py", f"{D}/insitu/{run}", f"{D}/insitu/c0",
                          f"{D}/insitu/c1", "--json", f"{D}/insitu/cmp_{run}_c0c1.json"], cwd=WT)
    print(f"cmp {run} vs c0/c1 rc {rc}", flush=True)
rc = subprocess.call(["py", "-3.12", "re/frida/prov_compare.py", f"{D}/insitu/c1", f"{D}/insitu/c0", f"{D}/insitu/c0",
                      "--json", f"{D}/insitu/cmp_c1_c0.json"], cwd=WT)
print(f"cmp c1 vs c0 rc {rc}", flush=True)
