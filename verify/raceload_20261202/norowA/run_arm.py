# RACE-TICK-SRC-NOROW-A race-load arm launcher: verify/savelink_20261023/run_arms.py <arm> with this row's root, data folder and
# exe (absolute, a copy of the build in the data folder so a later build cannot change it), inside mashed_lock.
# Run under test-slot.   py -3.12 run_arm.py <arm> <exe>      e.g. RO_ROLOADRWCA-t1 mashedmod/build/mashed_re_ddk.exe
import hashlib, os, shutil, subprocess, sys
from pathlib import Path

ARM, EXE = sys.argv[1], Path(sys.argv[2]).resolve()
WT = Path(__file__).resolve().parents[3]
LOCK = r"C:\Users\maria\Desktop\Proyectos\Mashed\.worktrees\orch-integration\re\orchestrator\mashed_lock.py"
DATA = Path("D:/MashedWT/RACE-TICK-SRC-NOROW-A_data")
ROOT = r"D:\MashedWT\RACE-TICK-SRC-NOROW-A_root2"
sha = hashlib.sha256(EXE.read_bytes()).hexdigest()
copy = DATA / "exe" / f"{EXE.stem}_{sha[:8]}.exe"
copy.parent.mkdir(parents=True, exist_ok=True)
if not copy.exists():
    shutil.copy2(EXE, copy)
print(f"[{ARM}] exe {EXE} sha256 {sha} -> {copy}", flush=True)
env = dict(os.environ, A4_EXE=str(copy), A4_ROOT=ROOT, A4_OUT=(DATA / "arms").as_posix())
cmd = ["py", "-3.12", LOCK, "run", "--label", "RACE-TICK-SRC-NOROW-A", "--",
       "py", "-3.12", "verify/savelink_20261023/run_arms.py", ARM]
rc = subprocess.call(cmd, cwd=WT, env=env)
print(f"[{ARM}] exit {rc}", flush=True)
log = DATA / "arms" / f"{ARM}.log"
if log.exists():
    for line in log.read_text(errors="replace").splitlines():
        if any(k in line for k in ("code-trap", "race-load stop", "stop (", "race anchor", "exited", "returned", "warp", "error", "AV ")):
            print("   ", line[:300], flush=True)
sys.exit(rc)
