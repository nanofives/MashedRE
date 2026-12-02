"""RACE-TICK-SRC-00538D60: one-page extract of a run_arms.py arm (stop / trap / AV lines, meta, exe sha) for the commit.
A report with any stop, trap or AV line is a STOP REPORT, never a score (rule 29).
    py -3.12 verify/raceload_20261202/ticksrc538d60/arm_report.py <arm label> <exe name in the data folder> <tree sha> [yes|no]"""
import hashlib, json, pathlib, sys
label, exe, tree = sys.argv[1:4]
ownx = sys.argv[4] if len(sys.argv) > 4 else "yes"   # own-image data pages executable (L0 parent condition 3)
D = pathlib.Path("D:/MashedWT/RACE-TICK-SRC-00538D60_data")
log = (D / f"arms/{label}.log").read_text(errors="replace").splitlines()
m = json.load(open(D / f"arms/{label}/meta.json"))
keys = ("race-frame stop", "race-load stop", "] STOP:", "[code-trap] execute", "AV at", "first call of the bound race frame",
        "race anchor at", "race tick")
hits = [f"{i + 1}: {l}" for i, l in enumerate(log) if any(k in l for k in keys)]
bad = [h for h in hits if any(k in h for k in ("stop", "STOP", "code-trap] execute", "AV at"))]
ticks = [h for h in hits if "race tick" in h]
out = [f"# {label} (RACE-TICK-SRC-00538D60): {'STOP REPORT, not a score (rule 29)' if bad else 'no stop/trap/AV line'}", "",
       f"exe D:/MashedWT/RACE-TICK-SRC-00538D60_data/exes/{exe} = object build of {tree} "
       f"(sha256 {hashlib.sha256((D / 'exes' / exe).read_bytes()).hexdigest()})",
       f"code_trap {m.get('code_trap')}  rc {m.get('rc')}  selftest {m.get('selftest')}",
       f"race {m.get('race')}",
       f"own-image data pages executable: {ownx} (StandaloneThunks_MapRange; L0 parent condition 3: yes until the MapRange page-protection fix merges, no after B16-GUARD-SECTION-CLASS)",
       f"stop/trap/AV lines: {len(bad)}"] + ["  " + h[:320] for h in hits] + [
       f"race ticks completed: {'0 (the stop is inside the first call of the bound race frame 0x004111c0)' if bad and any('first call of the bound' in h for h in hits) else ticks or 'see log'}",
       f"full-run ref1 compare: fd_ref1_{label}.md"]
pathlib.Path(f"verify/raceload_20261202/ticksrc538d60/arm_{label}.md").write_text("\n".join(out) + "\n")
print("\n".join(out))
