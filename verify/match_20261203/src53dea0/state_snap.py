"""ORACLE-REPEATABILITY-62: machine-state snapshots while original-side runs go (item 4: other game / D3D processes, test-slot and lock
state). Appends one JSON line per snapshot to <out> every <period> s until <stopfile> exists or <max> s pass.
    py -3.12 state_snap.py <out.jsonl> <stopfile> [period 15] [max 3600]"""
import json, subprocess, sys, time
from pathlib import Path

out, stop = Path(sys.argv[1]), Path(sys.argv[2])
period = float(sys.argv[3]) if len(sys.argv) > 3 else 15
mx = float(sys.argv[4]) if len(sys.argv) > 4 else 3600
NAMES = ("MASHED", "mashed_re", "SIMCITY", "simcity", "SimGolf", "td5", "TD5", "Labyrinthine", "gta", "samp")
t0 = time.time()
while not stop.exists() and time.time() - t0 < mx:
    ps = subprocess.run(["powershell", "-NoProfile", "-Command",
                         "Get-CimInstance Win32_Process | Select-Object ProcessId,Name,CreationDate,WorkingSetSize | ConvertTo-Json -Compress"],
                        capture_output=True, text=True).stdout
    try:
        procs = json.loads(ps)
    except Exception:
        procs = []
    games = [{"pid": p["ProcessId"], "name": p["Name"], "ws_mb": round((p.get("WorkingSetSize") or 0) / 2**20)}
             for p in procs if any(n.lower() in (p.get("Name") or "").lower() for n in NAMES)]
    slot = subprocess.run(["py", "-3.12", r"C:\Users\maria\Desktop\Proyectos\.claude\scripts\testslot\proyectos_test_slot.py", "--status"],
                          capture_output=True, text=True).stdout
    lock = subprocess.run(["py", "-3.12", r"C:\Users\maria\Desktop\Proyectos\Mashed\re\orchestrator\mashed_lock.py", "status"],
                          capture_output=True, text=True).stdout.strip().splitlines()[:1]
    busy = [l.strip() for l in slot.splitlines() if l.strip().startswith("slot") and "free" not in l]
    mem = [l.strip() for l in slot.splitlines() if l.strip().startswith(("memory:", "dynamic gate:"))]
    with out.open("a", encoding="utf-8") as f:
        f.write(json.dumps({"t": time.strftime("%Y-%m-%d %H:%M:%S"), "games": games, "slots_busy": busy, "mem": mem, "lock": lock}) + "\n")
    time.sleep(period)
