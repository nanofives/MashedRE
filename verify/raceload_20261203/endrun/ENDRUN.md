# RACE-BIND-62 end-of-run checks (L0, run 62, 2026-12-03) on 7320290be

Code under test: 7320290be (0x005a75b0 bound), clean object build (git archive) `D:/MashedWT/RACE-BIND-62_data/exes/ddk_clean_7320290be.exe`
sha256 593f83827e11f2b1c31cc94d52e061d8cf600c9f898ec04658a671ebd9c7d570, map
`D:/MashedWT/RACE-BIND-62_clean/7320290be/mashedmod/build/ddkobj/mashed_re_ddk.map`. Both checks are inventories, not scores.

## (a) Placeholder inventory, RFWA and RFWAD (PLACEHOLDERS-RFWA-62 tool and table)

Tools: `verify/raceload_20261203/placeholders/` @ 51a165d0e (targets.py, census_exe.py, build_table.py), unchanged.
Baseline: `placeholders/PLACEHOLDERS_RFWA.tsv` (clean build of 5808ab292, census RO_RFWA-c3), N = 50.

Steps:
1. `targets.py <map> endrun/targets_7320290be.tsv`: 754 rows. The committed targets.tsv @ 51a165d0e also holds 271 map-scan
   rows (kinds mapscan / mapscan2) that no committed script writes, so `endrun/targets_ext.py` adds them back from the new map:
   252 of the 271 old names are still in the map; the word scan of RESULT_PLACEHOLDERS-RFWA-62.md:23-26 adds 14 new names; keys
   normalised as census_exe.py:34 does. Result `targets_ext_7320290be.tsv`, 1020 rows. (A first census with only the 754 rows,
   x1 / x2, missed the harness and hand symbols: superseded, not used.)
2. `census_exe.py` RO_RFWA-x3 and RO_RFWAD-x3 (test-slot + mashed_lock, clean exe, root D:/MashedWT/RACE-BIND-62_root): 830
   targets attached, 189 / 191 entered, exit through NtTerminateProcess at the arms' own stops (RFWAD: the timer call of 0x005afa00,
   RFWA: the AV exe+0x6B560). Raw json `D:/MashedWT/RACE-BIND-62_data/census/RO_RFWA-x3.json`, `RO_RFWAD-x3.json`.
3. `build_table.py <x3 json> placeholders/census/RO_ROLOAD-c2.json <ref1_r1..r4 prov.json> ... <map>`: `PLACEHOLDERS_RFWA-x3.tsv`,
   `PLACEHOLDERS_RFWAD-x3.tsv` (113 rows each). The ROLOAD column is the 5808ab292 census (not re-run); the row classes
   (what_runs_instead) are build_table.py's ROWS, read from the 5808ab292 source.

| | start (5808ab292) | end (7320290be) |
|---|---|---|
| RFWA, rows with RFWA in `stacks` (the table's N) | 50 | **42** |
| RFWAD, same rule | (not measured at 5808ab292) | 42 by the rule; **41** counting 0x0040d110 as run (see below) |

Classes at the end (RFWA): hand 22, placeholder 15, harness 3, nothing 1, count 1. ref1 class: A in window 37, n/a 3 (harness),
C never 1 (0x00494c80), not in a ref1 census 1 (0x00496530).

Rows gone between start and end (8), each now a matched body on the RFWA path:
- 0x005c4ad0 (PortTop_StandInHIA_005c4ad0): RwCore_005c4ad0 on the RW core frame route (PortTop_SelHIA_005c4ad0).
- 0x0048ae00 (PortTop_StandIn04G_0048ae00): PortTop_Sel04G_0048ae00, matched body on the RW core route.
- 0x004cca80, 0x004ccef0 (RwCoreHand_*): hand bodies removed, the RW core TUs of the re/match sources (hand-off #6).
- PortTop_HandFrameGameFlow (0x00492d30 wrapper): not called on the RW core route (PortTop_00492370.cpp, PortTop_Bound_00492d30).
- 0x004074a0, 0x00411d90 (PortTop_StandInRL_*): PortTop_Bound_ C4 bodies in 0x0040d270.
- 0x00487de0 (PortTop_RRStop_00487de0): bound (renderframe reuse alias).
Rows new at the end: none. Call-count changes on rows kept: 0x00495280 151 -> 152 (RFWAD 165), 0x004ccf00 230 -> 231 (RFWAD 242),
0x00496530 301 -> 300 (RFWAD 300).

RFWA vs RFWAD: the same 42 rows by symbol entry. The one difference the census cannot see: PortTop_RL_0040d110 is a selector,
entered on both; on RFWAD (MASHED_OT_RL_D110=1) it runs PortTop_Bound_0040d110 (arm log: "0x0040d110 executed"), on RFWA the
count stand-in. So RFWAD has 41 placeholders on the path, RFWA 42.

Caveat on the row classes: build_table.py classifies by symbol, from the 5808ab292 source. Two kept rows changed body on the RW
core route since then and are still listed because their exe symbol is entered: 0x004967e0 (PortTop_StandIn_004967e0 now calls the
linked PROVISIONAL body PortTop_Local_00496530_004967e0 on that route, PortTop_00492370.cpp:278-284) and 0x00429290
(PortTop_AInit_00429290 calls PortTop_Bound_00429290 on that route, PortTop_004669b0.cpp). Counted with them as run, RFWA is 40 and
RFWAD 39. The table rule (42 / 42) is the comparable number to the start's 50.

The RESULT's earlier "placeholders on path 38 (RFWAD) / 39 (RFWA)" was 50 minus the 11 switched rows, not a census. The census
replaces it: 41 (RFWAD) / 42 (RFWA).

## (b) Tick-1 distance re-join (TICK1-DISTANCE-62, the 181 functions)

`make_tick1.py` writes `tick1_distance_7320290be.py`, a copy of verify/tick1_distance_20261203/tick1_distance.py with HEAD =
c3af30c6f, STACK = 7320290be, the RW core body list of 7320290be (`rwcore_bodies_7320290be.tsv`: tu 851, lift 681, hand 14) and
the 7320290be object-build map. Output: `tick1_states.tsv`, `race526_reconcile.tsv`, `tick1_summary_7320290be.txt`,
`tick1_nobody_7320290be.tsv` (tick1_states / race526_reconcile carry the sha in the name).

| state (tick-1, 181 functions, 29888 B) | 681cf20ef (TICK1-DISTANCE-62) | 7320290be |
|---|---|---|
| bound | 134 / 26414 B | 134 / 26414 B |
| c4_unbound | 39 / 2659 B | 39 / 2659 B |
| PROVISIONAL (unbound) | 2 / 252 B | 2 / 252 B |
| no_source | 4 / 498 B | 4 / 498 B |
| source_not_c4 | 1 / 29 B | 1 / 29 B |
| no_row | 1 / 36 B | 1 / 36 B |
| without an exe body | 47 / 3474 B | 47 / 3474 B |
| of those: RW core body 3, ddkcrt member 9, none 35 (2276 B) | same | same |

No tick-1 function changed state: the binds since 681cf20ef (0x0053dba0, 0x0053dea0, 0x005c24e0, 0x00421930, 0x00430250,
0x005a75b0, the boot and input selectors) are on the race-load, boot and audio-timer paths, none of them in the tick-1 list.

The 47 without an exe body, with owners (`tick1_nobody_7320290be.tsv`): 4 have an open ledger row: 0x004a3440
(RO-PIZFS-COUNTER-READERS-RUN), 0x004a5984 and 0x004a2d18 (MATCH-NOSRC-CRTRANGE), 0x004773f0 (MATCH-TU-HELDPAIR-MERGE). The other
43 have no open ledger row: 9 CRT rows linked as ddkcrt members (0x004a8828 _getptd, 0x004a70d5 _fload_withFB, 0x004a70a5 _load_CW,
0x004a713b _math_exit, 0x004a7047 _startOneArgErrorHandling, 0x004a820b _handle_exc, 0x004a879e _set_statfp, 0x004a877a _ctrlfp,
0x004a842d _set_errno), 7 CRT rows not linked (0x004a5f4a __lock_file2, 0x004a5fbf __stbuf, 0x004ac3ab __isatty, 0x004a4fc1
_write_char, 0x004a6047 __ftbuf, 0x004a5f9c __unlock_file2, 0x004a59bf __SEH_epilog), 3 with a RW core TU outside the plans
(0x004dc410 PROVISIONAL, 0x004b5300 source_not_c4, 0x004e4440 c4_unbound), and 24 with nothing: no_source 0x004a338d, 0x004ae17b;
no_row 0x00474d30; c4_unbound 0x004b64e0, 0x00413fa0, 0x0042fe80, 0x004547c0, 0x00454170, 0x00454fa0, 0x00454ff0, 0x00458360,
0x00458020, 0x00457ba0, 0x0045b810, 0x00454e40, 0x00454bd0, 0x00454c00, 0x00418a30, 0x00418e30, 0x00418de0, 0x004190f0, 0x00421c50,
0x0041adb0, 0x0041c380.

race_run c4_unbound (526 at f60937fba) on 7320290be: bound 161 (was 159), reuse 17 (15), held 0 (2), failed link 4, failed C++ 3,
dual copy dropped 21, library identity 165 (166), no re/match source 21, never attempted 134 (135); lane C binds 2.

## Second pass on the final code 0376fbbbd (0x005afa00 bound, refs / BINDINGS fix)

Clean object build `ddk_clean_0376fbbbd.exe` sha256 515adabb246e7d7f74e9c750e45f684698dc8c39d8730f8d4d9ae153d8c12e40.

(a) targets.py 753 rows, targets_ext 1019 (`targets_ext_0376fbbbd.tsv`; 0x005afa00's named stop is gone from the list), census
RO_RFWA-x4 / RO_RFWAD-x4 (829 attached, 189 / 191 entered), build_table `PLACEHOLDERS_RFWA-x4.tsv` / `PLACEHOLDERS_RFWAD-x4.tsv`:
42 rows by the table rule on both, the same row keys as x3 (no row added or removed). RFWAD 41 with 0x0040d110 run, RFWA 42.

(b) `make_tick1.py 0376fbbbd` -> `tick1_distance_0376fbbbd.py`, `tick1_summary_0376fbbbd.txt`, `tick1_states_0376fbbbd.tsv`,
`race526_reconcile_0376fbbbd.tsv`: tick-1 states identical to 7320290be (bound 134 / 26414 B, 47 without an exe body). race_run
c4_unbound: reuse 18 / 4638 B (was 17), never attempted 133 / 26859 B (was 134), the rest unchanged.
