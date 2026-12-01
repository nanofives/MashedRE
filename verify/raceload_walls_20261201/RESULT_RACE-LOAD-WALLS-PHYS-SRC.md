Not met: 9 of the 12 RW-Physics walls now have a byte-identical source (C4 by match once the train applies re/promotions/RACE-LOAD-WALLS-PHYS-SRC.tsv), 1 has a provisional source, 2 have no source. The cut's wall count does not move from this row: these 12 are c4_unbound and stay so until a binding row binds the new sources.

# RESULT RACE-LOAD-WALLS-PHYS-SRC (run 58, 2026-12-01)

Row: write matched sources for the 12 RenderWare-Physics 3.7 walls of the race-load cut that were C4 only by shadow A/B on
hand ports (list: `git show orch/RACE-LOAD-BIND-C4-WALLS:verify/raceload_bindc4walls_20261201/RESULT_RACE-LOAD-BIND-C4-WALLS.md`,
branch @ 436a6a1b8, last table row). Row kind: match-only. No exe body was added, no bind state was touched and no
porttop_bind.py run was made. Hand ports (Collision/RwpIntegrator.cpp and the other Rwp*.cpp files) were read as a behaviour
reference only. No source binds a hand-path body (decided by Claude, run 58).

Branch `orch/RACE-LOAD-WALLS-PHYS-SRC`, worktree `.worktrees/RACE-LOAD-WALLS-PHYS-SRC`, from orch/integration @ 9151b7651.

## Per wall (highest calls_to_anchor first, verify/raceload_95d0_20261128/cut_walls.tsv)

| rva | calls_to_anchor | size | new state | source | evidence |
|---|---|---|---|---|---|
| 0x00563e70 | 344 | 239 | **C4 by match** (TSV line `0x00563e70	match	re/match/rwps/00563e70.c	1	<RESULT>`) | re/match/rwps/00563e70.c | 100.0%, BYTE-IDENTICAL 239 B, relocheck OK 0/0 |
| 0x005641b0 | 144 | 351 | **C4 by match** (TSV line) | re/match/rwps/005641b0.c | 100.0%, BYTE-IDENTICAL 351 B, relocheck OK 12/0 |
| 0x0055dff0 | 108 | 83 | **C4 by match** (TSV line) | re/match/rwps/0055dff0.c | 100.0%, BYTE-IDENTICAL 83 B, relocheck OK 1/0 |
| 0x00565120 | 84 | 60 | **C4 by match** (TSV line) | re/match/rwps/00565120.c | 100.0%, BYTE-IDENTICAL 60 B, relocheck OK 0/0 |
| 0x005651b0 | 84 | 70 | **C4 by match** (TSV line) | re/match/rwps/005651b0.c | 100.0%, BYTE-IDENTICAL 70 B, relocheck OK 0/0 |
| 0x0057c210 | 72 | 14 | **C4 by match** (TSV line) | re/match/rwps/0057c210.c | 100.0%, BYTE-IDENTICAL 14 B, relocheck OK 1/0 |
| 0x005646c0 | 60 | 1465 | **untouched**: no source written. Raw g2s output (decomp_pc.py --port --callees on pool slot 10, then g2s.py) scored 10.8% and was not reviewed. Raw g2s sources compute the wrong thing under VS2022 often enough (memory note raw-g2s-sources-break-under-vs2022) that an unreviewed one does not go into PROVISIONAL | - | - |
| 0x00564c80 | 60 | 1179 | **untouched**: same reason, raw g2s 29.6%, not reviewed. It calls 0x005646c0, 0x00564310, 0x005641b0, 0x00565120, 0x00565160, 0x005651b0 | - | - |
| 0x0055ab30 | 24 | 117 | **C4 by match** (TSV line) | re/match/rwps/0055ab30.c | 100.0%, BYTE-IDENTICAL 117 B, relocheck OK 2/0 |
| 0x0055ac00 | 24 | 78 | **C4 by match** (TSV line) | re/match/rwps/0055ac00.c | 100.0%, BYTE-IDENTICAL 78 B, relocheck OK 0/0 |
| 0x00563f60 | 24 | 221 | **C4 by match** (TSV line) | re/match/rwps/00563f60.c | 100.0%, BYTE-IDENTICAL 221 B, relocheck OK 0/0 |
| 0x00565260 | 24 | 747 | **PROVISIONAL** (new source, 25.3%). Verdict line: `0x00565260	NOT-PROVEN	branch-condition: region ours +0x0 / orig 0x00565260: ...` (verbatim in equiv_00565260.txt, equiv.py tool commit 1ed7ceb1a) | re/match/rwps/00565260.c | match 25.3% (190/190 ins, regs 52.6, ops 71.6), relocheck OK 1/0 |

Moved: 10 of 12 have a source, up from 0 of 12. Counted apart: **match C4: 9** (pending the train's `--apply --strict`).
**Replay C4: 0.** ADMITTED: 0. PROVISIONAL: 1 (0x00565260). Untouched: 2 (0x005646c0, 0x00564c80).

All 12 were already C4 by shadow A/B and carry no `c4=` tag in hooks.csv, so the TSV has the `reearn` column = 1 (the rows are
gated like new promotions, and on PASS they keep C4 and gain the `c4=match` note). Dry run: `c4_reclass.py batch --tsv
re/promotions/RACE-LOAD-WALLS-PHYS-SRC.tsv` gives **9 pass, 0 refused, 0 skipped** (c4_reclass_dryrun.txt).

## Source notes (NO-GUESSING)

- Recorded compiler for all ten: XP DDK cl 13.00.9176 / c2 13.00.9178 (`// TOOLCHAIN` default ddk), `// FLAGS: /O2 /Ob1 /G5`. These
  are the flags the neighbouring rwl05 sources in this range matched with (verify/matchrwl05_20261107/results.tsv).
- 0x0055ac00 returns param_1. EAX is loaded with param_1 at 0x0055ac11 and is not written again before either RET (0x0055ac33,
  0x0055ac4d). The `void` return type made the build use EAX as scratch, which held the source at 29%. The hand port
  Collision/RwpIntegrator.cpp declares the function `void`. Whether any caller reads EAX is not checked: [UNCERTAIN], and nothing
  depends on it here, because the match route needs only the bytes.
- 0x005641b0: its constants are the .rdata words 0x005cc318 = 0x3f19999a (0.6f) and 0x005e5418 = 0x3ecccccc (0.39999998f, not
  0.4f = 0x3ecccccd). The source writes them as literals, and relocheck checked all 12 operand sites.
- 0x00563e70 / 0x00563f60 / 0x00565260 work on 8-byte node records ({u16 +0, +2, +4, +6} at *(param_1+8), free head at
  param_1+0xc) and on the grid at param_1+0x8020 / +0x881e / +0x9820 / +0x9c1c. The field names are mechanical. Every block is cited by
  address in each source's header.
- 0x00565260: the recount loop at 0x0056546a..0x00565486 never advances its node index. The source keeps that as written
  (`while (i != 0x3ff && n < 0x1f) { if (flag) n++; }`), so the provisional body has the original's behaviour: an endless loop
  when the head node lacks bit 15, otherwise a count up to 0x1f. Match residue: the original lays out the `k == 0x3f` block
  first and computes k with a 16-bit AX load; this build moves the byte through DL. 41 variants were tried (condition form,
  types of k and c, bitfield form, block scope, goto layouts), and none went past 26.3% instruction match.
- All ten sources compile as C++ under VS2022 (`cl /c /TP /W3 /DMATCH_PORT`) with no diagnostics.

## Checks run

| check | result |
|---|---|
| match.py --bytes, 10 sources | 9 BYTE-IDENTICAL, 0x00565260 25.3% (match_bytes.txt) |
| relocheck.py, 10 sources | 10 OK (relocheck.txt) |
| equiv.py re/match/rwps/00565260.c | NOT-PROVEN branch-condition at entry (equiv_00565260.txt). Also run on 5 variants without the byte move: still NOT-PROVEN at the same branch (the and32(ins32(ret, ld16), 0x3f) term is not reduced) |
| c4_reclass.py batch --tsv (dry run, no --apply) | 9 pass, 0 refused, 0 skipped (c4_reclass_dryrun.txt) |
| PROVISIONAL.tsv duplicate keys (`cut -f1 \| sort \| uniq -d`, working tree and HEAD after commit) | prints nothing |
| VS2022 C++ compile of the 10 sources | clean |
| L-184 / L-189 grep of re/orchestrator/UNCERTAIN_REGISTER.md and the VERDICTS tables for the 12 RVAs | UNCERTAIN_REGISTER.md: 0 hits. gate_verdicts_manual.tsv and the verify/*verdicts.tsv tables: 0 hits. scripts/ghidra/call_targets_verdicts.json: 11 hits, all `RH_ScopedInstall` call-target lines of the hand ports, no verdict on behaviour. verify/provinsitu_ref1_20261121/PROMOTIONS.tsv: 0 hits. Only replay-oracle mention: DESIGN_REPLAY-ORACLE.md line 94 names 0x00564c80 as a caller. No replay or crash evidence exists for any of the 12 |
| mashed_lock.py status | free (no build, check, selftest or arm was run: match row) |
| builds, ddkobj check, selftest, knob boot, G-CTRL / B / 12x4 | not run: match row, no exe TU includes these sources. No newly DIFFERENT ddkobj unit can come from this row |
| frida-<hash> folders in %LOCALAPPDATA%\Temp | 2 present, no harness run by this row, 0 deleted |
| disk | C: 113 GB free, D: 574 GB free |

Raw data: none (no arms). Scratch decompiles and variant sources are in the session scratchpad only and are not cited.

## Unfinished scope

New open row **RACE-LOAD-WALLS-PHYS-SRC-2** (MATCH, wave 3): checked sources for 0x00564c80 and 0x005646c0, and a match raise
for 0x00565260 (25.3%). Ownership notes: 0x00564c80 calls 0x00564310 (bound as a replay-C4 body by RACE-LOAD-BIND-C4-WALLS),
and 0x005646c0 belongs to the same grid unit.
