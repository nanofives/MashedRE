# REPLAY-MENU-BLOCK-7F0C00-WRITER exe arms: run_arms.py RO_<stack>-<label> on this branch's object build, private root,
# data folder D:/MashedWT/REPLAY-MENU-BLOCK-7F0C00-WRITER_data/arms, watch 0x007f0ffc / 0x007f1030, mashed_lock inside.
#   py -3.12 run_q.py <frames> <ckpt-ticks> <arm> [<arm> ...]      (run under test-slot)
import os, subprocess, sys
from pathlib import Path
WT = Path(__file__).resolve().parents[3]
LOCK = r"C:\Users\maria\Desktop\Proyectos\Mashed\.worktrees\orch-integration\re\orchestrator\mashed_lock.py"
frames, ckpt, arms = sys.argv[1], sys.argv[2], sys.argv[3:]
env = dict(os.environ,
           A4_EXE=str(WT / "mashedmod" / "build" / "ddkobj" / "mashed_re_ddk.exe"),
           A4_ROOT=r"D:\MashedWT\REPLAY-MENU-BLOCK-7F0C00-WRITER_root",
           A4_OUT=r"D:\MashedWT\REPLAY-MENU-BLOCK-7F0C00-WRITER_data\arms",
           A4_RO_WATCH="0x7f0ffc,0x7f1030", A4_RO_FRAMES=frames, A4_RO_CKPT=ckpt)
rc = 0
for a in arms:
    rc |= subprocess.call(["py", "-3.12", LOCK, "run", "--label", "REPLAY-MENU-BLOCK-7F0C00-WRITER", "--",
                           "py", "-3.12", "verify/savelink_20261023/run_arms.py", a], cwd=WT, env=env)
sys.exit(rc)
