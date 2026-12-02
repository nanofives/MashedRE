"""B16-GUARD-SECTION-CLASS: write the committed evidence extracts into verify/b16guard_20261202/ (run from the worktree root).
gate hashes, B16 / chrome / trap lines of every arm, exe-level scans, PE facts, RAW_SHA256 of the raw files."""
import hashlib, re, shutil, subprocess, sys
from pathlib import Path
D = Path(r"D:\MashedWT\B16-GUARD-SECTION-CLASS_data")
V = Path("verify/b16guard_20261202")
V.mkdir(parents=True, exist_ok=True)


def sha(p):
    return hashlib.sha256(Path(p).read_bytes()).hexdigest()


# gate hashes
rows = ["tree\tH_DEF.step\tH_DEF.gates\tH_DEF.ptrace\tB_DEF_K0\tB_DEF_K1\tB_DEF_K26\texe sha256"]
for tag, tree, exe in (("gates_c1", "combined 841d8a609", "vs_c1_run.exe"), ("gates_c2", "combined 062472ae7", "vs_c2.exe"),
                       ("gates_h", "head 459b2fc6f + fix (c80fd9610)", "vs_h.exe")):
    g = D / tag
    hs = [sha(g / f)[:8] for f in ("H_DEF.step.csv", "H_DEF.gates.csv", "H_DEF.ptrace.log", "B_DEF_K0.step.csv",
                                    "B_DEF_K1.step.csv", "B_DEF_K26.step.csv")]
    rows.append(f"{tree}\t" + "\t".join(hs) + f"\t{sha(D / 'exes' / exe)[:16]}")
(V / "gates.tsv").write_text("\n".join(rows) + "\nreference (re/orchestrator/merge_train.json): G-CTRL 8284be46/67931834/31fe043e, "
                             "B 1d5bf4f9 x3\n")

KEYS = ("[B16]", "Milestone B16", "B17-SUMMARY", "self-test PASS (0 of 7", "self-test PASS (0 of 6", "self-test exe-data",
        "AV at", "] STOP:", "race-load stop", "[code-trap] execute", "B16 probe", "code-trap] self-test FAIL")
out = []
logs = [("gates_c2/H_DEF.log", "default exe, combined 062472ae7"), ("gates_h/H_DEF.log", "default exe, head + fix"),
        ("arms/RO_RFWA-c1.log", "knob trap-1 RO_RFWA, object build of 841d8a609 (before the 0x0042d5a0 routing: exercises the INFO path)"),
        ("arms/RO_RFWA-c2.log", "knob trap-1 RO_RFWA, object build of 062472ae7 (combined, final)"),
        ("arms/RO_RFWA-s0.log", "knob trap-1 RO_RFWA, the stack's own object build of bec7f83df (baseline, no fix)"),
        ("arms/RO_RFWA-h1.log", "knob trap-1 RO_RFWA, object build of c80fd9610 (head + fix)")]
for rel, what in logs:
    p = D / rel
    out.append(f"## {rel}: {what}\nraw sha256 {sha(p)}")
    for i, l in enumerate(p.read_text(errors="replace").splitlines()):
        if any(k in l for k in KEYS):
            out.append(f"  {i + 1}: {l[:300]}")
    out.append("")
(V / "arm_lines.md").write_text("\n".join(out))

for f in ("scan_vs_c2.tsv", "scan_ddk_c2.tsv", "scan_vs_h.tsv", "scan_ddk_h.tsv"):
    shutil.copy(D / f, V / f)
pf = subprocess.run([sys.executable, str(D / "pefacts.py")] + [str(D / "exes" / e) for e in
                    ("vs_c2.exe", "ddk_c2.exe", "vs_h.exe", "ddk_h.exe", "ddk_stack_bec7f83df.exe")],
                    capture_output=True, text=True).stdout
(V / "pefacts.txt").write_text(pf)
raw = []
for p in sorted(list((D / "exes").glob("*.exe")) + list((D / "exes").glob("*.map")) + [D / x for x in (
        "build_vs_c2.log", "build_ddk_c2.log", "build_vs_h.log", "build_ddk_h.log", "selftest_c.log", "selftest_h.log",
        "pubdry_c.log", "pubdry_h.log", "arms/RO_RFWA-c1.log", "arms/RO_RFWA-c2.log", "arms/RO_RFWA-s0.log",
        "arms/RO_RFWA-h1.log")]):
    raw.append(f"{sha(p)}  {p}")
(V / "RAW_SHA256.txt").write_text("\n".join(raw) + "\n")
for s in ("patch_thunks.py", "patch_p1.py", "patch_p1b.py", "rel32_scan.py", "pefacts.py", "src_survey.py", "extracts.py"):
    shutil.copy(D / s, V / s)
print("wrote", sorted(x.name for x in V.iterdir()))
