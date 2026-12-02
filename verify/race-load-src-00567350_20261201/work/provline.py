import pathlib
p = pathlib.Path(r"C:\Users\maria\Desktop\Proyectos\Mashed\.worktrees\RACE-LOAD-SRC-00567350\re\match\PROVISIONAL.tsv")
raw = p.read_bytes()
nl = "\r\n" if b"\r\n" in raw else "\n"
lines = raw.decode("utf-8").split(nl)
new = "\t".join([
    "0x00567350", "FUN_00567350", "re/match/rwl06/00567350.c", "/O2 /Ob1 /G5", "83.2", "EQUIV",
    "- (EQUIV [ORDER,LAYOUT,VALUE-FLOW] in default mode, equiv.py at d1a827e7d, source // TOOLCHAIN rw9044; "
    "the previous 8.2% source was NOT-PROVEN)",
    "- (this source not replayed; the previous source was IDENTICAL-FOR-600, verify/provinsitu_ref1_20261121/VERDICTS.tsv)",
    "RACE-LOAD-SRC-00567350 (L-168): source rewritten, each sub-block size aligned on its own as in the original, "
    "8.2% (ddk) -> 83.2% (rw9044); residual is register and spill-slot choice in the prologue and the total's add chain. "
    "EQUIV in default mode qualifies for ADMITTED.tsv under L-126 once a caller scan and cross-check are recorded",
    "-", "provisional", "verify/race-load-src-00567350_20261201/RESULT_RACE-LOAD-SRC-00567350.md",
])
hits = [i for i, l in enumerate(lines) if l.startswith("0x00567350\t")]
assert len(hits) == 1, hits
lines[hits[0]] = new
p.write_bytes(nl.join(lines).encode("utf-8"))
print("replaced line", hits[0] + 1)
