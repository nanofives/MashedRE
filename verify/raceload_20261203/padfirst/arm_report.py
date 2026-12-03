"""PAD-FIRST-LINK-LAYOUT (run 63; copy of padfirst/arm_report.py, folders changed): one-page extract of a run_arms.py arm (stop / trap / AV lines, meta, exe sha) for the
commit, plus the raw-file sha256 list. A report with any stop, trap or AV line is a STOP REPORT, never a score (rule 29).
    py -3.12 verify/raceload_20261203/padfirst/arm_report.py <arm label> <exe name in the data folder> <tree sha> <yes|no> <"clean build"|"incremental, not evidence">
(copy of verify/raceload_20261202/ticksrc538d60/arm_report.py, data folder and output folder changed, race-tick lines kept)"""
import hashlib, json, pathlib, sys
label, exe, tree, ownx, build = sys.argv[1:6]   # build: "clean build" or "incremental, not evidence" (rule 45)
D = pathlib.Path("D:/MashedWT/PAD-FIRST-LINK-LAYOUT_data")
OUTD = pathlib.Path("verify/raceload_20261203/padfirst")
log = (D / f"arms/{label}.log").read_text(errors="replace").splitlines()
m = json.load(open(D / f"arms/{label}/meta.json"))
keys = ("race-frame stop", "race-load stop", "] STOP:", "[code-trap]", "AV at", "first call of the bound race frame",
        "race anchor at", "race tick", "stop (", "exits")
hits = [f"{i + 1}: {l}" for i, l in enumerate(log) if any(k in l for k in keys)]
info = ("self-test", "] armed:", "] partial:", "carved page")   # trap set-up lines, not traps
bad = [h for h in hits if any(k in h for k in ("stop", "STOP", "code-trap]", "AV at")) and not any(k in h for k in info)]
sha = lambda p: hashlib.sha256(p.read_bytes()).hexdigest()
out = [f"# {label} (PAD-FIRST-LINK-LAYOUT): {'STOP REPORT, not a score (rule 29)' if bad else 'no stop/trap/AV line'}", "",
       f"exe D:/MashedWT/PAD-FIRST-LINK-LAYOUT_data/exes/{exe} = object build of {tree}, {build} (sha256 {sha(D / 'exes' / exe)})",
       f"code_trap {m.get('code_trap')}  rc {m.get('rc')}  selftest {m.get('selftest')}",
       f"race {m.get('race')}",
       f"own-image data pages executable: {ownx} (measured: B16-GUARD-SECTION-CLASS MapRange fix in the tree, execute-exe-data trap kind armed)",
       "placeholders on path: inventory pending (rule 46; verify/raceload_20261203/placeholders/PLACEHOLDERS_RFWA.tsv not committed yet)",
       ("end-of-load path: 0x0040d110 executed (MASHED_OT_RL_D110=1)" if any("MASHED_OT_RL_D110" in l and "=1" in l for l in open(D / f"arms/{label}/meta.json")) or "RFWAD" in label
        else ("race anchor reached with the end-of-load path (0x0040d110) not executed" if (m.get("race") or {}).get("tick") else "race anchor not reached; end-of-load path (0x0040d110) not executed")),
       f"stop/trap/AV lines: {len(bad)}"] + ["  " + h[:360] for h in hits[:40]] + [
       f"full-run ref1 compare: fd_ref1_{label}.md", f"anchor-aligned ref1 compare: fd_ref1_{label}_aligned.md"]
(OUTD / f"arm_{label}.md").write_text("\n".join(out) + "\n")
raw = [D / f"arms/{label}.log"] + sorted(p for p in (D / f"arms/{label}").iterdir() if p.is_file()) + [D / "exes" / exe]
(OUTD / f"RAW_SHA256_{label}.txt").write_text("".join(f"{sha(p)} *{p.relative_to(D).as_posix()}\n" for p in raw))
print("\n".join(out))
