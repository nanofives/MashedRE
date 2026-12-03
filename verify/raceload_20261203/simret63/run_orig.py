# REPLAY-SIMRETURN-COMPARE-62 run 63 original-side arm. The ref1 recipe as REF-REFRESH-ON-NEW-BOARD records it
# (verify/refrefresh_20261203/ref_arms.py @ 79059c515 on orch/REF-REFRESH-ON-NEW-BOARD: RO-REF-NAME argv, --tick-raw = RAW_NEW,
# the 7 old ranges plus the 4 ORACLE-ALLOWED-SET-62 ranges; root D:\MashedWT\RO-REF-FIXED-LOAD_root), plus extra detorig args
# (this row: --simret 0x004111c0). It must run in the SAME Windows boot as the new refs (kernel32 pointer at 0x00773d60).
#   py -3.12 verify/raceload_20261203/simret63/run_orig.py <label> [detorig.py args...]   (under test-slot; takes mashed_lock)
# A sidecar <label>.ctx.json records wall times, Windows boot time, root file hashes, lock status and the harness commit.
import ctypes, hashlib, json, os, subprocess, sys, time
from pathlib import Path

WT = Path(__file__).resolve().parents[3]
LOCK = r"C:\Users\maria\Desktop\Proyectos\Mashed\.worktrees\orch-integration\re\orchestrator\mashed_lock.py"
D = Path("D:/MashedWT/REPLAY-SIMRETURN-COMPARE-62_data/orig63")
ROOT = os.environ.get("ROOT", r"D:\MashedWT\RO-REF-FIXED-LOAD_root")
# RAW_NEW, verbatim from ref_arms.py @ 79059c515 (prov_compare asserts equal recw against the new refs)
RAW = ("0x00603400-0x00603800,0x00614400-0x00614800,0x00618000-0x00618400,0x0068bc00-0x0068c000,0x006dcc00-0x006dd400,"
       "0x00773800-0x00773c00,0x00773c00-0x00774000,0x007dd000-0x007dd400,0x007f0c00-0x007f1400,0x00911c00-0x00912000,"
       "0x00912800-0x00912c00")
FILES = ("MASHED.exe", "MASHED.exe.unpatched", "gamesave.bin", "videocfg.bin", "mashed_re_dev.asi", "mashed_qol.asi",
         "d3d9.dll", "d3d9_real.dll", "dinput8.dll", "dinput8_real.dll")


def hashes():
    o = Path(ROOT) / "original"
    return {f: hashlib.sha256((o / f).read_bytes()).hexdigest() for f in FILES if (o / f).exists()}


def boot_time():
    k = ctypes.windll.kernel32
    k.GetTickCount64.restype = ctypes.c_ulonglong
    return time.strftime("%Y-%m-%d %H:%M:%S", time.localtime(time.time() - k.GetTickCount64() / 1000.0))


# display_state: verbatim from verify/refrefresh_20261203/ref_arms.py @ 86b6a187b (0x00911f80, FUN_004c7a70, follows the display
# attached at boot, ORACLE-ALLOWED-SET-62)
DISPLAY_PS = (
    "Add-Type -AssemblyName System.Windows.Forms; "
    "$s = [System.Windows.Forms.Screen]::AllScreens | ForEach-Object { \"$($_.DeviceName) primary=$($_.Primary) "
    "$($_.Bounds.Width)x$($_.Bounds.Height)@$($_.Bounds.X),$($_.Bounds.Y) bpp=$($_.BitsPerPixel)\" }; "
    "$m = Get-CimInstance Win32_DesktopMonitor | ForEach-Object { \"$($_.Name) | $($_.PNPDeviceID) | $($_.Status)\" }; "
    "$v = Get-CimInstance Win32_VideoController | ForEach-Object { \"$($_.Name) | $($_.CurrentHorizontalResolution)x"
    "$($_.CurrentVerticalResolution)@$($_.CurrentRefreshRate)Hz bpp=$($_.CurrentBitsPerPixel) | $($_.Status)\" }; "
    "$p = Get-PnpDevice -Class Monitor -PresentOnly -ErrorAction SilentlyContinue | ForEach-Object { \"$($_.FriendlyName) | $($_.InstanceId) | $($_.Status)\" }; "
    "@{screens=@($s); desktop_monitors=@($m); video=@($v); pnp_monitors=@($p)} | ConvertTo-Json -Depth 3")


def display_state():
    r = subprocess.run(["pwsh", "-NoProfile", "-Command", DISPLAY_PS], capture_output=True, text=True)
    try:
        return json.loads(r.stdout)
    except ValueError:
        return {"error": (r.stdout + r.stderr)[-400:]}


def lock_status():
    return subprocess.run(["py", "-3.12", LOCK, "status"], capture_output=True, text=True).stdout.strip().splitlines()[:4]


L, extra = sys.argv[1], sys.argv[2:]
D.mkdir(parents=True, exist_ok=True)
out = D / L
if out.exists():
    raise SystemExit(f"{out} exists; pick a new label")
head = subprocess.run(["git", "-C", str(WT), "rev-parse", "HEAD"], capture_output=True, text=True).stdout.strip()
cmd = ["py", "-3.12", LOCK, "run", "--label", "REPLAY-SIMRETURN-COMPARE-62", "--",
       "py", "-3.12", "re/frida/detorig.py", "--label", L, "--out", out.as_posix(), "--clock", "tick", "--boot",
       "--q0", "0x40000000", "--tick-raw", RAW, "--timeout", os.environ.get("TMO", "600"), "--tick-cap", "600",
       "--warp-tick", "300", "--warp-clock", "300", "--normalize", "re/frida/warp_normalize.tsv",
       "--load-sleep-ms", "0", "--boot-sleep-ms", "0", "--call-log-boot", "--call-log", "--read-wait", "--read-wait-rtfs",
       "--ckpt-ticks", "0,1,17,18,299,301,600", *extra]
ctx = {"label": L, "out": out.as_posix(), "root": ROOT, "harness_head": head, "boot_time": boot_time(),
       "start": time.strftime("%Y-%m-%d %H:%M:%S"), "lock_before": lock_status(), "root_hashes_before": hashes(),
       "display": display_state(), "argv": " ".join(cmd[cmd.index("re/frida/detorig.py") - 2:])}
with open(D / f"{L}.log", "w") as f:
    rc = subprocess.call(cmd, cwd=WT, env=dict(os.environ, MASHED_ROOT=ROOT), stdout=f, stderr=subprocess.STDOUT)
ctx.update(end=time.strftime("%Y-%m-%d %H:%M:%S"), rc=rc, root_hashes_after=hashes())
(D / f"{L}.ctx.json").write_text(json.dumps(ctx, indent=1))
print(f"[{L}] exit {rc} {ctx['end']} boot {ctx['boot_time']}", flush=True)
for line in (D / f"{L}.log").read_text(errors="replace").splitlines():
    if any(k in line for k in ("bootlen", "simret", "warp at", "race anchor", "ticks ", "=== rc", "exited", "error", "crash")):
        print("   ", line[:300], flush=True)
sys.exit(rc)
