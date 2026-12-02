# RACE-LOAD-SRC-00567350 handoff (updated 2026-12-01 17:3x, second LIVING-PC token-leak reboot)

Worker session cmx54gk0b1l3no31ct9us6lfe (moved claude3 -> PFB at 95%). Lead "Run59 WALLS lead" cmx54g7xx1kypo31crj8kcjtd.
Worktree C:\Users\maria\Desktop\Proyectos\Mashed\.worktrees\RACE-LOAD-SRC-00567350, branch orch/RACE-LOAD-SRC-00567350
(base orch/integration 3451ff0e8). Match-only row: no build, no gates, no harness, no frida-<hash> folders created.

## Done (committed on the branch)
- re/match/rwl06/00567350.c rewritten: `// TOOLCHAIN rw9044`, `// FLAGS: /O2 /Ob1 /G5`.
  match.py: **8.2% -> 83.2%** (regs 87.9, ops 94.8, 228/232) under rw9044; 78.4% under ddk. `--bytes`: 616 of 635 bytes differ.
- equiv.py (integration head, file last changed d1a827e7d) on the new source: **`0x00567350 EQUIV [ORDER,LAYOUT,VALUE-FLOW]`**
  (default mode). The old source was NOT-PROVEN.
- re/match/PROVISIONAL.tsv line 1009 (0x00567350) replaced in place (one row per RVA): best 83.2, equiv EQUIV, status
  provisional, evidence = the RESULT path below. `cut -f1 re/match/PROVISIONAL.tsv | sort | uniq -d` printed nothing
  (working tree; repeat on HEAD after commit).
- Search record: work/ (generators gen7350.py, gen2.py, search.py, search2.py; candidates). Findings: one-statement sum is
  canonicalised; 2+-use size variables stay separate adds; shared variable for the C allocations puts C in ebx; unsigned C
  sizes make the whole allocation chain match (75.4%) but split the C term of the total into two temps. 5040 assignment orders,
  5040 sum orders, 256 cmp/add sharing patterns, 128 unsigned subsets searched: none above 83.2%.

## Left to do (no long runs needed)
1. `git show HEAD:re/match/PROVISIONAL.tsv | cut -f1 | sort | uniq -d` (must print nothing).
2. Optional: `py -3.12 re/tools/match/prov_drop.py` dry run (it was interrupted by the reboot warning; the row is not 100%,
   so it must not be listed for drop).
3. Write verify/race-load-src-00567350_20261201/RESULT_RACE-LOAD-SRC-00567350.md (first line: "not met: 83.2%, not 100%";
   % before/after, verdict line, PROVISIONAL line, checks run, ADMITTED.tsv note: EQUIV in default mode qualifies under L-126
   once the caller scan of 0x0055f800 and the cross-check are recorded, not done here), commit, ledger
   `roadmap.ps1 set RACE-LOAD-SRC-00567350 review -Evidence <RESULT>`, add an open row for the residual (C/E register and
   sum interplay, prologue m load at 0x00567357, A/q/B spill slots) and for the ADMITTED.tsv admission, then the REPORT.
