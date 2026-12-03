"""RACE-BIND-62 end-of-run (L0, 2026-12-03): the TICK1-DISTANCE-62 re-join on the final code 7320290be.
    py -3.12 verify/raceload_20261203/endrun/make_tick1.py
Writes endrun/rwcore_bodies_7320290be.tsv (same recipe as verify/tick1_distance_20261203/TICK1_DISTANCE.md:17: RwCore_<rva>.cpp
TUs = tu, `// HAND-LIFT 0x<rva>` = lift, `// HAND 0x<rva>` = hand, read from the commit with git ls-tree / git grep) and
endrun/tick1_distance_7320290be.py, a copy of verify/tick1_distance_20261203/tick1_distance.py with only these changes:
HEAD = c3af30c6f (orch/integration as merged into the stack), STACK = 7320290be (the final code), the RW core body list above,
the object-build map of the clean build of 7320290be, W one level deeper. Run the copy after this script."""
import re, subprocess, sys
from pathlib import Path

W = Path(__file__).resolve().parents[3]
OUT = Path(__file__).resolve().parent
REF = sys.argv[1] if len(sys.argv) > 1 else "7320290be"   # the final code; 0376fbbbd for the second pass
rows = set()
ls = subprocess.run(["git", "ls-tree", "-r", "--name-only", REF, "--", "mashedmod/src/mashed_re/RwCore"], cwd=W,
                    capture_output=True, text=True).stdout.split()
for p in ls:
    m = re.search(r"RwCore_([0-9a-fA-F]{8})\.cpp$", p)
    if m:
        rows.add(("tu", m.group(1).lower()))
gr = subprocess.run(["git", "grep", "-hoE", r"// HAND(-LIFT)? 0x[0-9a-fA-F]{8}", REF, "--", "mashedmod/src/mashed_re"], cwd=W,
                    capture_output=True, text=True).stdout.splitlines()
for l in gr:
    m = re.search(r"// HAND(-LIFT)? 0x([0-9a-fA-F]{8})", l)
    rows.add(("lift" if m.group(1) else "hand", m.group(2).lower()))
(OUT / f"rwcore_bodies_{REF}.tsv").write_text("".join(f"{k}\t{h}\n" for k, h in sorted(rows)), encoding="utf-8")
print("rwcore bodies", {k: sum(1 for r in rows if r[0] == k) for k in ("tu", "lift", "hand")})

src = (W / "verify/tick1_distance_20261203/tick1_distance.py").read_text(encoding="utf-8")
subs = [
    ('W = Path(__file__).resolve().parents[2]', 'W = Path(__file__).resolve().parents[3]'),
    ('HEAD, STACK, LANEC, STUDY = "94b2963a3", "681cf20ef",', 'HEAD, STACK, LANEC, STUDY = "c3af30c6f", "%s",' % REF),
    ('(OUT / "rwcore_bodies_681cf20ef.tsv")', '(OUT / "rwcore_bodies_%s.tsv")' % REF),
    ('Path(r"D:/MashedWT/PLACEHOLDERS-RFWA-62_clean/5808ab292/mashedmod/build/ddkobj/mashed_re_ddk.map")',
     'Path(r"D:/MashedWT/RACE-BIND-62_clean/%s/mashedmod/build/ddkobj/mashed_re_ddk.map")' % REF),
    ('(hit[0] + " (5808ab292 map)")', '(hit[0] + " (%s map)")' % REF),
]
for a, b in subs:
    if src.count(a) != 1:
        raise SystemExit(f"{src.count(a)} hits for {a!r}")
    src = src.replace(a, b)
(OUT / f"tick1_distance_{REF}.py").write_text(
    "# RACE-BIND-62 end-of-run copy of verify/tick1_distance_20261203/tick1_distance.py (make_tick1.py); refs and inputs only.\n" + src,
    encoding="utf-8")
print("wrote", OUT / f"tick1_distance_{REF}.py")
