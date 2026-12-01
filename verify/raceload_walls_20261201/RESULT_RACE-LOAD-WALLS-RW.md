# RESULT RACE-LOAD-WALLS-RW (run 58, 2026-12-01)

**7 of the 12 walls moved, measured: 5 to C4 by byte match (match-only, applied by the merge train from
`re/promotions/RACE-LOAD-WALLS-RW.tsv`) and 2 listed PROVISIONAL with their replay fault fixed. Replay-C4 moved: 0.
1 more wall (0x0053d2b0) now has a source (55.0%, not bindable by itself). 4 walls untouched.** The race-load cut's
wall count is not re-measured here (no binder run in this row; G1b owns `re/tools/bind/state`).

Worker: claude3, Opus 5.5 high. Branch `orch/RACE-LOAD-WALLS-RW` from `orch/integration` @ 9151b7651.
Row kind: match / equiv, match-only (no exe TU includes any changed source, see "Checks").

## Per wall (cut order: highest calls_to_anchor first)

| rva | class before | replay / register evidence (L-184, L-189) | new state | evidence |
|---|---|---|---|---|
| 0x0053e6d0 | no_source (53004) | no hit in UNCERTAIN_REGISTER.md or any VERDICTS table | **C4 by match** (new source) | `re/match/rwl03/0053e6d0.c`, rw9044 `/O2 /Ob1 /G5`, BYTE-IDENTICAL 27 B, relocheck OK checked=0 |
| 0x0053e430 | source_not_c4 (3324) | VERDICTS.tsv: IDENTICAL-FOR-600 (b3_060610_031_2); WS2_CLASSES: write-set "B escapes" (caller stack + heap), not promoted | **C4 by match** (44.2 -> 100) | `re/match/rwl03/0053e430.c`, rw9044, BYTE-IDENTICAL 408 B (with jump table), relocheck OK checked=1 |
| 0x0053dea0 | source_not_c4 (672) | no VERDICTS row; c2gen batchB verdict PASS (lint only) | **untouched** at 76.6% (rw9044) | residue is frame packing and register naming over 474 instructions (125 diff lines); equiv NOT-PROVEN call-args at 0x0053dfd0 |
| 0x004222f0 | no_row (24) | no hit | **C4 by match** (new source, plus a C1 row by `c1_add.py`) | `re/match/s05/004222f0.c`, DDK `/O2`, BYTE-IDENTICAL 181 B, relocheck OK checked=8; g2s draft was EQUIV [ORDER,LAYOUT,FRAME,VALUE-FLOW] |
| 0x0053d460 | source_not_c4 (16) | VERDICTS.tsv: IDENTICAL-FOR-600 (b3_060610_088_2); write-set escapes (caller stack) | **C4 by match** (47.5 -> 100) | `re/match/rwl03/0053d460.c`, rw9044, BYTE-IDENTICAL 318 B, relocheck OK checked=6 |
| 0x0053dba0 | source_not_c4 (16) | VERDICTS.tsv: IDENTICAL-FOR-600 (b2_035802_027_3); write-set escapes (heap) | **untouched** at 66.2% (ddk) / 65.8% (rw9044) | raw g2s body with a manual node stack; no attempt this run |
| 0x004c4680 | source_not_c4 (13) | VERDICTS.tsv: CRASH (ret to 0xbf8001d3), recorded 2026-11-21 against the raw g2s body; rewritten by RACE-LOAD-004E99B0 on 2026-11-27 | **untouched**, already PROVISIONAL (run 57 row: equiv NOT-PROVEN x87 call-args at 0x004c3b90) | `re/match/PROVISIONAL.tsv` row 0x004c4680 |
| 0x00420290 | source_not_c4 (4) | VERDICTS.tsv: IDENTICAL-FOR-600; PROV_VERDICTS: IDENTICAL-FOR-2724; WS2: DIVERGED 300 in 2 of 3 write-set runs, leg escapes (own arg slot) | **untouched** at 86.7% | flag sweep (ddk / rw9044, /O2, /G5, /G6) no gain; the s05 header lists 13 clamp spellings and 6 permuter rounds already tried |
| 0x0053d2b0 | no_source (3) | no VERDICTS row; PROVISIONAL row = lifted naked-asm body (RwCore_Lifted_NN.cpp, L-137) | **new source, 55.0%** (rw9044), not C4, not admitted | `re/match/rwl03/0053d2b0.c`; equiv NOT-PROVEN call-args (argument-area address escapes); PROVISIONAL row left on the lifted body (one row per RVA) |
| 0x0045de80 | source_not_c4 (1) | VERDICTS.tsv: **DIVERGED@300**, race blocks 0x68d400..0x68e800 (confirmed 2 of 2) | **PROVISIONAL, fault fixed** | see "Faults fixed"; equiv NOT-PROVEN branch-condition at 0x0045defe |
| 0x00489dc0 | source_not_c4 (1) | VERDICTS.tsv: **CRASH**, read 0x4 at eip 0x4 (confirmed 2 of 2) | **PROVISIONAL, fault fixed** | see "Faults fixed"; equiv NOT-PROVEN call-args (frame) |
| 0x00535700 | source_not_c4 (1) | VERDICTS.tsv: IDENTICAL-FOR-600 (b2_035802_002_3); write-set escapes | **C4 by match** (51.7 -> 100) | `re/match/rwl03/00535700.c`, rw9044, BYTE-IDENTICAL 525 B, relocheck OK checked=2 |

Counts: match-only C4 **5** (0x0053e6d0, 0x0053e430, 0x004222f0, 0x0053d460, 0x00535700). Replay-C4 **0**.
ADMITTED **0**. PROVISIONAL newly listed **2** (0x0045de80, 0x00489dc0). New source not bindable **1** (0x0053d2b0).
Untouched **4** (0x0053dea0, 0x0053dba0, 0x004c4680 already PROVISIONAL, 0x00420290).

## Match levers that closed the five (for ddk-match-levers)

- 0x00535700 (rw9044): each switch arm as one 8-byte struct copy `*out = ext->pair` in place of two int stores. That
  moves the struct-copy scratch into the original's register rotation (edx, param_2 in ecx). First try.
- 0x0053e6d0: a float difference returned as its int bits (`float d = a - b; return *(int *)&d;`), so `fstp [esp+4];
  mov eax,[esp+4]` reuses the first argument slot.
- 0x004222f0 (DDK): `/O2` alone. The function has two 64-byte frame buffers and no /GS cookie, so its object was built
  without /GS (`/O2 /GS /Ob1` 78.9%, `/O2 /Ob1 /G5` 83.3%, `/O2` 95.5%). Then the per-vertex loop as an index loop
  over base + i*0xc (100).
- 0x0053e430 (rw9044), in the order they moved it: typed records (73.7); the index list through a local pointer
  `ix = p->idx` so c2 keeps j as an index (88.2); switch on `mask & 3` with case 1, case 2/3, case 0 in that source
  order, and `n2 = 0` before `n1 = 0` (89.1); `nd = -(d = expr);` as one statement before `mask &= flags`, which gives
  `fst d; fchs; fcom` with d in its frame slot (100). The plain `d = expr; if (-d > m)` gives `fstp; fld`.
- 0x0053d460 (rw9044): RwError path first, its 2-dword record in a block-scope local sharing the options slot, tmp =
  idx + n as a variable, no-flag call as `res = ...` in an else arm with one return (92.4), and the reorder loop as
  `io[i] = tmp[idx[i]]` (the lever-memory rule: pointer copied after the guard = indexing) (100).

## Faults fixed (named replay faults, L-189 (1))

- **0x0045de80 DIVERGED@300.** The original fills each 16-byte record name with `mov ecx, 0x5cc4de` (0x0045dea0)
  splatted from cl: the fill value is the integer 0x005cc4de, the address of the empty string at 0x005cc4de (bytes at
  0x005cc4d8: `2f 00 00 00 5c 00 00 00`), so every byte is 0xde. The source wrote `memset(name, (int)"", 16)`: the DDK
  compiled `mov cl, 0` (fill 0x00) and VS2022 would use its own string's address. The divergence blocks
  0x68d400..0x68e800 cover the record array 0x0068d558..0x0068ecdc. Now `memset(name, 0x005cc4de, 16)`; the DDK body
  splats `mov ecx, 0xdededede`, equal memory effect. Score 52.9 -> 43.0 (semantics over score). Replay after the fix:
  not run.
- **0x00489dc0 CRASH (eip 0x4).** `FUN_00535700(obj, &out, 2, 0x40000000)` writes out[0] and out[1] (its matched
  source above). The original keeps that pair at [esp+8] / [esp+0xc] (after the call at 0x00489ffe, loop
  0x0048a011..0x0048a035). The raw g2s body passed the first of two separate locals, so the stride landed on another
  slot. Now one struct. The source also did not compile as C++ (two errors: `code` is a zero-argument type in C++, and
  an int passed as `int *`), fixed with a typed alloc pointer and a cast that keeps the double load. 36.1 -> 39.5.
  Replay after the fix: not run.

## Checks run

- `match.py --bytes` and `relocheck.py` on the five matched sources: BYTE-IDENTICAL, relocheck OK (numbers in the table).
- `c4_reclass.py batch --tsv re/promotions/RACE-LOAD-WALLS-RW.tsv` (dry run, no --apply): `batch: 5 pass, 0 refused, 0 skipped (already C4), 5 rows [by route: match=5]`.
- `c1_add.py` for 0x004222f0 (the documented re-classify operation for an RVA with no hooks.csv row).
- `equiv.py` (tool commit 1ed7ceb1a) on every wall source at the start and on the three changed non-matched sources at
  the end. End verdicts: 0x0045de80 NOT-PROVEN branch-condition (ours +0x6f / orig 0x0045defe); 0x0053d2b0 NOT-PROVEN
  call-args at 0x004cc790 arg 0 (esp0-0x34 | esp0-0x30); 0x00489dc0 NOT-PROVEN call-args at 0x004c0b30 arg 0
  (esp0-0x14 | esp0-0x38). Start verdicts for the untouched ones: 0x0053dea0 NOT-PROVEN call-args at 0x0053dfd0;
  0x0053dba0 NOT-PROVEN call-regargs at 0x0053dccb; 0x004c4680 NOT-PROVEN call-args (x87) at 0x004c3b90; 0x00420290
  NOT-PROVEN x87-region at 0x00420290 instruction 4.
- VS2022 C++ compile (`cl 19.44 /TP /O2`, each source included as `#define MATCH_PORT 1` + `extern "C" { #include }`,
  the binder TU form) of all eight changed sources: 0 errors (0x00489dc0 after its fix).
- `prov_drop.py` dry run: no row to drop (none of the matched five has a PROVISIONAL row). `git show HEAD:re/match/PROVISIONAL.tsv
  | cut -f1 | sort | uniq -d`: empty.
- No exe TU, `exe_sources.rsp` or ddkobj list includes any changed source (`grep` of `mashedmod/` and `re/tools/ddkobj`),
  so no build, ddkobj check, knob boot or self-test applies (match-only row). Head numbers stand (IDENTICAL 2473/2584,
  DIFFERENT 85); no unit newly DIFFERENT.
- No game run, no Frida harness: frida-<hash> folders created 0, deleted 0.
- Not run: replay of the two fixed PROVISIONAL bodies (PROV-INSITU harness), binder selftest, `porttop_bind.py` (rule:
  not this row's).

## Tool notes

- In Git Bash, `--flags "/O2 ..."` is rewritten by MSYS path conversion to `C:/Program Files/Git/O2 ...`; match.py and
  g2s.py then compile with garbage flags. Set `MSYS_NO_PATHCONV=1`. The first g2s scores of this row (15-50%) were that.
- g2s.py writes `\r\r\n` line ends.

## Unfinished scope (new row filed)

0x0053dea0 (672 calls, 76.6%), 0x0053dba0 (66.2%), 0x00420290 (86.7%), 0x0053d2b0 (55.0%) to match or equiv; replay of
the two fixed bodies 0x0045de80 / 0x00489dc0 (they stay PROVISIONAL until then). Filed as RACE-LOAD-WALLS-RW-2.

## Raw data (not committed)

`D:\MashedWT\RACE-LOAD-WALLS-RW_data\`: `decomp_new.json` (decomp_pc.py of 0x0053e6d0 / 0x0053d2b0 / 0x004222f0),
`g2s_*` drafts, `v\`, `v45\` variant sources, `equiv_start.txt`, `equiv_end.txt`, helper scripts. None is cited as
evidence for a promotion (the promotions recompile the committed sources).
