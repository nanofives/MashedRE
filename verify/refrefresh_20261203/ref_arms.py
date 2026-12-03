# REF-REFRESH-ON-NEW-BOARD (run 63) arms: the RO-REF-NAME fixed-load recipe (verify/ro_20261116/refname_arms.py, argv of
# verify/ro_20261116/REFERENCE_RO-REF-NAME.json, unchanged) re-run on LIVING-PC's board since 2026-11-30.
#   py -3.12 verify/refrefresh_20261203/ref_arms.py <label> [<label> ...]
# Labels ref1 / ref2 (the new references) go to D:/MashedWT/RO-REF-NEWBOARD_data (protected name, never pruned, rule 12 / 18);
# every other label (controls) goes to D:/MashedWT/REF-REFRESH-ON-NEW-BOARD_data.
# Env: ROOT (MASHED_ROOT, default D:\MashedWT\RO-REF-FIXED-LOAD_root = the root ref1/ref2 of 2026-11-16 ran from, original\
#      re-filled 2026-12-03 from Mashed\original with scripts/mashedwt_cleanup.py prep: same exe / save / dll / asi hashes),
#      TMO (detorig timeout, default 600).
# Each launch takes mashed_lock (label REF-REFRESH-ON-NEW-BOARD); run the script under test-slot. A sidecar <label>.ctx.json
# records wall times, Windows boot time, root file hashes before / after, lock status and the harness commit.
import ctypes, hashlib, json, os, subprocess, sys, time
from pathlib import Path

WT = Path(__file__).resolve().parents[2]
LOCK = r"C:\Users\maria\Desktop\Proyectos\Mashed\.worktrees\orch-integration\re\orchestrator\mashed_lock.py"
REFD = Path("D:/MashedWT/RO-REF-NEWBOARD_data")
CTLD = Path("D:/MashedWT/REF-REFRESH-ON-NEW-BOARD_data")
ROOT = os.environ.get("ROOT", r"D:\MashedWT\RO-REF-FIXED-LOAD_root")
# --tick-raw list. RAW_OLD = the RO-REF-NAME list (REFERENCE_RO-REF-NAME.json argv, 2026-11-16; p1..p3 of this row ran with it).
# RAW = RAW_OLD plus the four hash-only blocks of ORACLE-ALLOWED-SET-62 (orch/ORACLE-ALLOWED-SET-62 383bcccde,
# re/frida/oracle_allowed_set.tsv): 0x0068bc00-0x0068c000, 0x00773c00-0x00774000, 0x00911c00-0x00912000, 0x00912800-0x00912c00,
# so prov_compare decides them dword by dword on every tick. Every run compared with the new refs must use this exact RAW string
# (prov_compare asserts equal recw). RAWSET=old selects RAW_OLD.
RAW_OLD = ("0x00603400-0x00603800,0x00614400-0x00614800,0x00618000-0x00618400,0x006dcc00-0x006dd400,"
           "0x00773800-0x00773c00,0x007dd000-0x007dd400,0x007f0c00-0x007f1400")
RAW_NEW = ("0x00603400-0x00603800,0x00614400-0x00614800,0x00618000-0x00618400,0x0068bc00-0x0068c000,0x006dcc00-0x006dd400,"
           "0x00773800-0x00773c00,0x00773c00-0x00774000,0x007dd000-0x007dd400,0x007f0c00-0x007f1400,0x00911c00-0x00912000,"
           "0x00912800-0x00912c00")
RAW = RAW_OLD if os.environ.get("RAWSET") == "old" else RAW_NEW
FILES = ("MASHED.exe", "MASHED.exe.unpatched", "gamesave.bin", "videocfg.bin", "mashed_re_dev.asi", "mashed_qol.asi",
         "d3d9.dll", "d3d9_real.dll", "dinput8.dll", "dinput8_real.dll")


def hashes():
    o = Path(ROOT) / "original"
    return {f: hashlib.sha256((o / f).read_bytes()).hexdigest() for f in FILES if (o / f).exists()}


def boot_time():
    k = ctypes.windll.kernel32
    k.GetTickCount64.restype = ctypes.c_ulonglong
    tick = time.strftime("%Y-%m-%d %H:%M:%S", time.localtime(time.time() - k.GetTickCount64() / 1000.0))
    r = subprocess.run(["pwsh", "-NoProfile", "-Command",
                        "(Get-CimInstance Win32_OperatingSystem).LastBootUpTime.ToString('yyyy-MM-dd HH:mm:ss')"],
                       capture_output=True, text=True)
    return {"LastBootUpTime": r.stdout.strip(), "from_GetTickCount64": tick}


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
    """Display state at launch (ORACLE-ALLOWED-SET-62: 0x00911f80, FUN_004c7a70, is a sum over display formats set at boot, so it
    follows the display attached when the game boots)."""
    r = subprocess.run(["pwsh", "-NoProfile", "-Command", DISPLAY_PS], capture_output=True, text=True)
    try:
        return json.loads(r.stdout)
    except ValueError:
        return {"error": (r.stdout + r.stderr)[-400:]}


def lock_status():
    r = subprocess.run(["py", "-3.12", LOCK, "status"], capture_output=True, text=True)
    return r.stdout.strip().splitlines()[:4]


head = subprocess.run(["git", "-C", str(WT), "rev-parse", "HEAD"], capture_output=True, text=True).stdout.strip()
rc_all = 0
for L in sys.argv[1:]:
    D = REFD if L in ("ref1", "ref2") else CTLD
    D.mkdir(parents=True, exist_ok=True)
    out = D / L
    if out.exists():
        raise SystemExit(f"{out} exists; pick a new label (reference captures are never overwritten)")
    ctx = {"label": L, "out": out.as_posix(), "root": ROOT, "harness_head": head, "boot_time": boot_time(),
           "start": time.strftime("%Y-%m-%d %H:%M:%S"), "lock_before": lock_status(), "root_hashes_before": hashes(), "display": display_state()}
    cmd = ["py", "-3.12", LOCK, "run", "--label", "REF-REFRESH-ON-NEW-BOARD", "--",
           "py", "-3.12", "re/frida/detorig.py", "--label", L, "--out", out.as_posix(), "--clock", "tick", "--boot",
           "--q0", "0x40000000", "--tick-raw", RAW, "--timeout", os.environ.get("TMO", "600"), "--tick-cap", "600",
           "--warp-tick", "300", "--warp-clock", "300", "--normalize", "re/frida/warp_normalize.tsv",
           "--load-sleep-ms", "0", "--boot-sleep-ms", "0", "--call-log-boot", "--call-log", "--read-wait",
           "--read-wait-rtfs", "--ckpt-ticks", "0,1,17,18,299,301,600"]
    ctx["argv"] = " ".join(cmd[cmd.index("re/frida/detorig.py") - 2:])
    with open(D / f"{L}.log", "w") as f:
        rc = subprocess.call(cmd, cwd=WT, env=dict(os.environ, MASHED_ROOT=ROOT), stdout=f, stderr=subprocess.STDOUT)
    ctx.update(end=time.strftime("%Y-%m-%d %H:%M:%S"), rc=rc, root_hashes_after=hashes(), lock_after=lock_status())
    (D / f"{L}.ctx.json").write_text(json.dumps(ctx, indent=1))
    rc_all |= rc
    print(f"[{L}] exit {rc} {ctx['end']}", flush=True)
    for line in (D / f"{L}.log").read_text(errors="replace").splitlines():
        if any(k in line for k in ("bootlen", "readwait", "warp at", "race anchor", "=== rc", "exited", "error", "crash")):
            print("   ", line[:300], flush=True)
    if ctx["root_hashes_before"] != ctx["root_hashes_after"]:
        print(f"[{L}] ROOT FILE CHANGED during the run", flush=True)
sys.exit(rc_all)
