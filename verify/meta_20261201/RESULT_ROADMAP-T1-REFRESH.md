# RESULT ROADMAP-T1-REFRESH (run 58, text row)

Met: the T1 checklist, the T0 exit and the two freeze-list closures in `ROADMAP.md` now match the ledger and the RESULTs. No stop moved.

Branch `orch/ROADMAP-T1-REFRESH` from `orch/integration` 9151b7651. Text row: no build, no gates, no body run. Only `ROADMAP.md` and this file change.

## What changed in ROADMAP.md
- T0: added "T0 exit recorded" paragraph. All T0 rows are merged/done in the ledger; `ADMITTED.tsv` has 63 lines, `PROVISIONAL.tsv` 1003 lines (`wc` on the worktree, 2026-12-01).
- T1 checklist: items 1, 2, 3, 5, 7, 8 closed; items 4, 6, 9, 10 stay open or blocked, each with its row state and RESULT path.
- Freeze list: `D4-DC-4d20-GRID-FLIP` (duplicate of merged `D4-DC-4d20-FLIP`) and `D3-CF-R7INPUT` (merged, continued by merged `D3-CF-R7JOYPAD`) marked closed and removed from the lists.

## Per-item evidence (ledger row -> RESULT, read in the main checkout `verify/`)
| Item | Ledger stage | RESULT | What I read |
|---|---|---|---|
| HUDINIT-C | merged | verify/hudinit_20261116/RESULT_HUDINIT-C.md | verdict lines: non-zero DAT_0067d838, rc 0, self-test PASS |
| RWC-FRAME-JITTER-STRICT | merged | verify/rwcframejitter_20261116/RESULT_RWC-FRAME-JITTER-STRICT.md | title: 82 / 82 strict |
| RWC-FRAME-LADDER-CHECK | merged | verify/rwcframeladder_20261116/RESULT_RWC-FRAME-LADDER-CHECK.md | 0 mismatches of 49 calls, one 0x0043d2a0 mismatch filed |
| PORT-UNBLOCK-RWGLOBALS | merged | verify/portunblock_20261116/RESULT_PORT-UNBLOCK-RWGLOBALS.md | self-test 0 of 34 failed |
| RWC-FRAME-BOMB-DESTROY | merged | verify/rwcbombdestroy_20261116/RESULT_RWC-FRAME-BOMB-DESTROY.md | title GREEN |
| RWC-CORE-RUN | done | verify/rwccorerun_20261111/RESULT_RWC-CORE-RUN.md | ledger note only; file head is the run 38 RED |
| MATCH-43DFD0-RAISE | merged | verify/match_20261116/RESULT_MATCH-43DFD0-RAISE-R3.md | 51.5% merged |
| RASTER-555FF0 | blocked | verify/raster555ff0_20261116/RESULT_RASTER-555FF0.md | file NOT in main checkout; ledger note and branch orch/RASTER-555FF0 @ 861b4d988 only |
| RWC-NULL-DESTROY-GUARD | blocked | verify/rwcnulldestroy_20261116/RESULT_RWC-NULL-DESTROY-GUARD.md | file NOT in main checkout; ledger note, branch @ ca6e55d06 |
| D3-CF-R7INPUT / R7JOYPAD / D4-DC-4d20-FLIP | blocked (FROZEN) / merged / merged | r7input_20261025, r7joypad_20261025, dc4d20flip_20261025 | existence plus first lines |
| T0 rows (11 RESULTs) | merged/done | see ROADMAP T0 exit paragraph | existence only; REGCONV text read |

## Checks run
1. Every RESULT path cited in ROADMAP.md exists in the main checkout `verify/`: yes for all except the two branch-only ones above (stated as such in the text).
2. Ledger stages read from `log/orch/roadmap.json` with a Python reader: as in the table.
3. `git diff` shows only `ROADMAP.md` plus this RESULT (checked before commit).

## Not done / [UNCERTAIN]
- Ledger stages of `D3-CF-R7INPUT` and `D4-DC-4d20-GRID-FLIP` are still `blocked` with the FROZEN note: the row's scope was ROADMAP text only. [UNCERTAIN] whether the lead wants them set to merged/obsolete in the ledger, test: ask L0.
- I did not read the full body of the RESULTs for the T0 rows, only existence and ledger notes (plus REGCONV, CELLS greps). The T1 `[UNCERTAIN]` register lines `T1-STANDIN-COUNT` and `T1-PORTTOP08-PHASE34` are unchanged: not re-measured here.
- The exit of T1 (no stand-in on the menu path, nav walk parity) is not asserted met.
