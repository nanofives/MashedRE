"""HB-ORACLE-RWPAD-CLASS (run 63) runs, one at a time under test-slot, rule 56a gate in run_orig.py. Resumable (skips labels with meta.json).
    py -3.12 verify/oracle_allowed_20261203/phaseC_batch.py [label-prefix ...]
c_r1 / c_r2: no-body controls with read+write watches (--watch-mode rw) on the candidate pad words of the RwMatrix at 0x0089650c
(0x00896528, 0x00896538, 0x00896548) and 0x00882c38. c_w538: body 0x00538d60 with write watches on 0x00882c38 / 0x0088393c.
x_k5..x_k7 + x_b407 + x_b538: scoring runs with RAW_EXT (RAW_NEW plus 0x00881c00-0x00884000 and 0x00896400-0x00896800), so the body vs
control compare decides those blocks per dword.
"""
import os, subprocess, sys, time
from pathlib import Path

HERE = Path(__file__).resolve().parent
WT = HERE.parents[1]
D = Path("D:/MashedWT/ORACLE-ALLOWED-SET-62_data/orig")
BJ = (HERE / "bodies_phaseB.json").relative_to(WT).as_posix()
RAW_EXT = ("0x00603400-0x00603800,0x00614400-0x00614800,0x00618000-0x00618400,0x0068bc00-0x0068c000,0x006dcc00-0x006dd400,"
           "0x00773800-0x00773c00,0x00773c00-0x00774000,0x007dd000-0x007dd400,0x007f0c00-0x007f1400,0x00881c00-0x00884000,"
           "0x00896400-0x00896800,0x00911c00-0x00912000,0x00912800-0x00912c00")
W = ["--watch-from", "install", "--watch-stack", "16"]
B = lambda r: ["--prov", BJ, "--prov-rvas", r, "--prov-count", r]
JOBS = [("c_r1", None, ["--watch", "0x00896528,0x00896538", "--watch-mode", "rw", *W]),
        ("c_r2", None, ["--watch", "0x00896548,0x00882c38", "--watch-mode", "rw", *W]),
        ("c_w538", None, [*B("0x00538d60"), "--watch", "0x00882c38,0x0088393c", *W]),
        ("x_k5", RAW_EXT, []), ("x_b407", RAW_EXT, B("0x00407be0")), ("x_k6", RAW_EXT, []),
        ("x_b538", RAW_EXT, B("0x00538d60")), ("x_k7", RAW_EXT, [])]
# second pass: one watched address per run, so every hit is attributed to its address (watch.jsonl does not name the DR slot)
JOBS += [("c_r3", None, ["--watch", "0x00896548", "--watch-mode", "rw", *W]),
         ("c_r4", None, ["--watch", "0x00882c38", "--watch-mode", "rw", *W]),
         ("c_r5", None, ["--watch", "0x0088393c", "--watch-mode", "rw", *W]),
         ("c_w538a", None, [*B("0x00538d60"), "--watch", "0x00882c38", *W]),
         ("c_w538b", None, [*B("0x00538d60"), "--watch", "0x0088393c", *W])]
# third pass: write watches (control, no body) on the other pad words of the VehiclePhysicsMatrixSet matrices (0x0046d4d0: A = 0x00881ec8 +
# i*0xd04, B = 0x00881f08 + i*0xd04) that differ body-vs-control or control-vs-control in raw_dword_diff_x_b538.txt
PADS = ["0x00881ee4", "0x00881ef4", "0x00881f34", "0x00881f44", "0x00882be8", "0x00882bf8", "0x00882c48", "0x008838ec", "0x008838fc", "0x0088394c", "0x008845f0", "0x00884600", "0x00884640", "0x00884650"]
JOBS += [(f"c_wp{k}", None, ["--watch", f"{PADS[2*k]},{PADS[2*k+1]}", *W]) for k in range(7)]
flt = sys.argv[1:]
for label, raw, args in JOBS:
    if flt and not any(label.startswith(f) for f in flt):
        continue
    if (D / label / "meta.json").exists():
        print(f"[{label}] done already, skip", flush=True)
        continue
    env = dict(os.environ, **({"RAW": raw} if raw else {}))
    t0 = time.time()
    rc = subprocess.call(["py", "-3.12", str(HERE / "run_orig.py"), label, *args], cwd=WT, env=env)
    print(f"[{label}] rc {rc} in {time.time() - t0:.0f} s", flush=True)
    if rc == 3:
        print("[batch] paused: display gate (rule 56a) refused", flush=True)
        break
