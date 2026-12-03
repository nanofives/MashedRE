# ORACLE-ALLOWED-SET-62 (run 63) original-side arm: the ref1 recipe (argv of verify/ro_20261116/REFERENCE_RO-REF-NAME.json, as in
# verify/refrefresh_20261203/ref_arms.py on orch/REF-REFRESH-ON-NEW-BOARD) with REF-REFRESH's RAW_NEW tick-raw list, so every run
# compares with the new ref1 / ref2 (prov_compare asserts equal recw). Root: D:\MashedWT\ORACLE-ALLOWED-SET-62_root, a robocopy of
# D:\MashedWT\RO-REF-FIXED-LOAD_root (the refs' root, MASHED.exe sha256 equal, original\mashed_image.bin present) made 2026-12-03
# 12:53, so this row's runs never open the refs' piz files at the same moment (U-9677).
#   py -3.12 verify/oracle_allowed_20261203/run_orig.py <label> [detorig.py args...]   (run under test-slot; takes the game lock)
# Data: D:/MashedWT/ORACLE-ALLOWED-SET-62_data/orig/<label>; a sidecar <label>.ctx.json records wall times and the boot time.
import ctypes, json, os, subprocess, sys, time
from pathlib import Path

WT = Path(__file__).resolve().parents[2]
LOCK = r"C:\Users\maria\Desktop\Proyectos\Mashed\.worktrees\orch-integration\re\orchestrator\mashed_lock.py"
D = Path("D:/MashedWT/ORACLE-ALLOWED-SET-62_data/orig")
ROOT = os.environ.get("ROOT", r"D:\MashedWT\ORACLE-ALLOWED-SET-62_root")
RAW = ("0x00603400-0x00603800,0x00614400-0x00614800,0x00618000-0x00618400,0x0068bc00-0x0068c000,0x006dcc00-0x006dd400,"
       "0x00773800-0x00773c00,0x00773c00-0x00774000,0x007dd000-0x007dd400,0x007f0c00-0x007f1400,0x00911c00-0x00912000,"
       "0x00912800-0x00912c00")
# HB-ORACLE-RWPAD-CLASS: env RAW overrides the list (phaseC_batch.py: RAW_NEW plus the 0x00881c00 / 0x00896400 blocks)
RAW = os.environ.get("RAW", RAW)

L, extra = sys.argv[1], sys.argv[2:]
D.mkdir(parents=True, exist_ok=True)
out = D / L
if out.exists():
    import shutil; shutil.rmtree(out)
k = ctypes.windll.kernel32
k.GetTickCount64.restype = ctypes.c_ulonglong
ctx = {"label": L, "root": ROOT, "raw": RAW, "extra": extra, "start": time.strftime("%Y-%m-%d %H:%M:%S"),
       "boot": time.strftime("%Y-%m-%d %H:%M:%S", time.localtime(time.time() - k.GetTickCount64() / 1000.0)),
       "head": subprocess.run(["git", "-C", str(WT), "rev-parse", "HEAD"], capture_output=True, text=True).stdout.strip(),
       "lock": subprocess.run(["py", "-3.12", LOCK, "status"], capture_output=True, text=True).stdout.strip().splitlines()[:3]}


def displays():
    """attached display devices (EnumDisplayDevicesW: adapter device + its monitor) and the primary mode (L0, 0x00911f80 follows the
    display attached at game start)."""
    class DD(ctypes.Structure):
        _fields_ = [("cb", ctypes.c_ulong), ("DeviceName", ctypes.c_wchar * 32), ("DeviceString", ctypes.c_wchar * 128),
                    ("StateFlags", ctypes.c_ulong), ("DeviceID", ctypes.c_wchar * 128), ("DeviceKey", ctypes.c_wchar * 128)]
    u, out, i = ctypes.windll.user32, [], 0
    while True:
        d = DD(); d.cb = ctypes.sizeof(d)
        if not u.EnumDisplayDevicesW(None, i, ctypes.byref(d), 0):
            break
        if d.StateFlags & 1:   # attached to the desktop
            m = DD(); m.cb = ctypes.sizeof(m)
            mon = m.DeviceString if u.EnumDisplayDevicesW(d.DeviceName, 0, ctypes.byref(m), 0) else ""
            out.append({"device": d.DeviceName, "adapter": d.DeviceString, "monitor": mon, "monitor_id": m.DeviceID,
                        "primary": bool(d.StateFlags & 4)})
        i += 1
    return {"attached": out, "screen": [u.GetSystemMetrics(0), u.GetSystemMetrics(1)]}


ctx["display"] = displays()
# Rule 56 (L0, 2026-12-03 13:27): the game reads the PRIMARY display's mode at game start (0x00911f80, 0x00911f8c, 0x00616028,
# 0x007d40b0 follow it). Launch only when the primary is \\.\DISPLAY5 1920x1080 (the refs' display); otherwise refuse (rc 3).
_prim = [a for a in ctx["display"]["attached"] if a["primary"]]
# rule 56a (L0, 2026-12-03 ~18:05): DISPLAY5 must also be the ONLY attached screen
if not (_prim and _prim[0]["device"] == r"\\.\DISPLAY5" and ctx["display"]["screen"] == [1920, 1080]
        and len(ctx["display"]["attached"]) == 1):
    print(f"[{L}] REFUSED: primary display is {_prim[0]['device'] if _prim else '?'} {ctx['display']['screen']}, "
          f"not \\\\.\\DISPLAY5 [1920, 1080] (rule 56)", flush=True)
    sys.exit(3)
cmd = ["py", "-3.12", LOCK, "run", "--label", "ORACLE-ALLOWED-SET-62", "--",
       "py", "-3.12", "re/frida/detorig.py", "--label", L, "--out", out.as_posix(), "--clock", "tick", "--boot",
       "--q0", "0x40000000", "--tick-raw", RAW, "--timeout", os.environ.get("TMO", "600"), "--tick-cap", "600",
       "--warp-tick", "300", "--warp-clock", "300", "--normalize", "re/frida/warp_normalize.tsv",
       "--load-sleep-ms", "0", "--boot-sleep-ms", "0", "--call-log-boot", "--call-log", "--read-wait", "--read-wait-rtfs",
       "--ckpt-ticks", "0,1,17,18,299,301,600", *extra]
env = dict(os.environ, MASHED_ROOT=ROOT)
with open(D / f"{L}.log", "w") as f:
    rc = subprocess.call(cmd, cwd=WT, env=env, stdout=f, stderr=subprocess.STDOUT)
ctx.update(end=time.strftime("%Y-%m-%d %H:%M:%S"), rc=rc)
(D / f"{L}.ctx.json").write_text(json.dumps(ctx, indent=1))
print(f"[{L}] exit {rc} {time.strftime('%H:%M:%S')}", flush=True)
for line in (D / f"{L}.log").read_text(errors="replace").splitlines():
    if any(s in line for s in ("bootlen", "prov", "warp at", "race anchor", "ticks ", "=== rc", "exited", "error", "crash", "watch")):
        print("   ", line[:300], flush=True)
sys.exit(rc)
