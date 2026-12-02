"""RACE-TICK-SRC-00538D60: regenerate every profile's generated bind files with the tool until a full pass changes nothing
(write per profile, refs --profile raceload, sync per profile; codeptr_image / codeptr_unlisted --write at the end). Prints one
line per step. Used after each merge into the run-61 bind stack (rule 3: generated files are regenerated, never hand-merged).
    py -3.12 verify/raceload_20261202/ticksrc538d60/regen_all.py <step-id> <evidence path>"""
import re, subprocess, sys
step, ev = sys.argv[1], sys.argv[2]
B = ["py", "-3.12", "re/tools/bind/porttop_bind.py"]
PROFILES = ["raceload", "audio", "raceframe", "renderframe", "bulk", "gates"]

def run(args):
    r = subprocess.run(args, capture_output=True, text=True, errors="replace")
    return r.returncode, r.stdout + r.stderr

for it in range(1, 6):
    changed = 0
    for p in PROFILES:
        rc, out = run(B + ["write", "--profile", p])
        cnt = next((l for l in out.splitlines() if l.startswith("Counter({")), "")
        ch = [l.split()[-1] for l in out.splitlines() if l.startswith(("CHANGED", "DELETED", "NEW"))]
        changed += len(ch)
        print(f"[{it}] write {p} rc {rc} {cnt[:90]} changed {len(ch)} {' '.join(x.split('/')[-1] for x in ch)[:300]}", flush=True)
        if p == "bulk" or p == "raceload":
            rc, out = run(B + ["refs", "--profile", "raceload"])
            m = re.search(r"(\d+) files changed", out)
            if m and m.group(1) != "0":
                changed += int(m.group(1))
            print(f"[{it}] refs raceload rc {rc} {m.group(0) if m else out.strip().splitlines()[-1][:120]}", flush=True)
    for p in PROFILES:
        rc, out = run(B + ["sync", "--profile", p, "--step", step, "--evidence", ev])
        nums = " ".join(l.strip() for l in out.splitlines() if re.match(r"\s*(rsp|allowlist) [+-] \d+", l) or "UNTAGG" in l)
        if re.search(r"(rsp|allowlist) \+ [1-9]", nums):
            changed += 1
        print(f"[{it}] sync {p} rc {rc} {nums}", flush=True)
    if changed == 0:
        print(f"stable after pass {it}", flush=True)
        break
for tool in ("re/tools/image/codeptr_image.py", "re/tools/image/codeptr_unlisted.py"):
    rc, out = run(["py", "-3.12", tool, "--write"])
    print(f"{tool.split('/')[-1]} rc {rc} {out.strip().splitlines()[-1][:200] if out.strip() else ''}", flush=True)
