# REPLAY-SIMRETURN-COMPARE-62 run 63 port arm (rule 56a): refuses to launch unless \\.\DISPLAY5 1920x1080 is the ONLY active
# screen; records the display state beside the arm; runs verify/savelink_20261023/run_arms.py <arm> under mashed_lock with the
# object exe given.
#   py -3.12 verify/raceload_20261203/simret63/run_port.py <arm label, e.g. RO_RFWADSR-h1> <exe path>   (under test-slot)
import json, os, subprocess, sys, time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from run_orig_display import display_state  # noqa: E402

WT = Path(__file__).resolve().parents[3]
LOCK = r"C:\Users\maria\Desktop\Proyectos\Mashed\.worktrees\orch-integration\re\orchestrator\mashed_lock.py"
D = Path("D:/MashedWT/REPLAY-SIMRETURN-COMPARE-62_data")
label, exe = sys.argv[1], sys.argv[2]
disp = display_state()
scr = disp.get("screens") or []
if scr != [r"\\.\DISPLAY5 primary=True 1920x1080@0,0 bpp=32"]:
    print(f"REFUSED (rule 56a): screens {scr}")
    sys.exit(3)
env = dict(os.environ, A4_EXE=exe, A4_OUT=str(D / "arms"), A4_ROOT=r"D:\MashedWT\REPLAY-SIMRETURN-COMPARE-62_root")
ctx = {"label": label, "exe": exe, "start": time.strftime("%Y-%m-%d %H:%M:%S"), "display": disp,
       "head": subprocess.run(["git", "-C", str(WT), "rev-parse", "HEAD"], capture_output=True, text=True).stdout.strip()}
rc = subprocess.call(["py", "-3.12", LOCK, "run", "--label", "REPLAY-SIMRETURN-COMPARE-62", "--",
                      "py", "-3.12", "verify/savelink_20261023/run_arms.py", label], cwd=WT, env=env)
ctx.update(end=time.strftime("%Y-%m-%d %H:%M:%S"), rc=rc, display_after=display_state())
(D / "arms" / f"{label}.ctx.json").write_text(json.dumps(ctx, indent=1))
print(f"[{label}] rc {rc} {ctx['end']}")
sys.exit(rc)
