not met, stop moved from 0x0045ba10 to the audio timer call of original 0x005b1260 (C2, re/match/s27/005b1260.c 63.0%, no PROVISIONAL row) after the first race frame and render frame (RO_RFWAD-u1, 0x0040d110 executed, 0x005a75b0 / 0x005afa00 bound PROVISIONAL and 0x005aa180 bound as a byte match, all passed); race ticks completed 0 (clean build of 3c41d1181); placeholders on path 41 (RFWAD) / 42 (RFWA), census on 7320290be and 0376fbbbd (endrun/ENDRUN.md)

> **Hand-off to the run 63 stack worker (2026-12-03, run 62 end)**
> 1. Branch orch/RACE-BIND-62 @ 3c41d1181 + text commits (code = 3c41d1181 on head 0daacf6e2; b5ebf63b9 merged by drain 9). Clean builds only (rule 45): `py -3.12 verify/raceload_20261203/bind62/clean_build.py <sha>` (object exe to D:/MashedWT/RACE-BIND-62_data/exes/ddk_clean_<sha>.exe).
> 2. Scored arm: RFWAD (RFWA + MASHED_OT_RL_D110=1), `run_arms.py RO_RFWAD-<rep>` under test-slot + mashed_lock; RFWA is the side arm. Records: `bind62/arm_report.py <label> ddk_clean_<sha>.exe <arm dir> no "clean build"` (4th argument = own-image executable, measured no; I passed yes by mistake once, section 0i).
> 3. RFWAD-u1: anchor reached, 0x0040d110 executed, race frame and render frame entered, 0 race ticks; the stop is the OT_TIMER call of original 0x005b1260 (C2, re/match/s27/005b1260.c 63.0%, no PROVISIONAL row, return address exe 0x000840F9). 0x005aa180 is bound (byte match, bulk root, section 0j).
> 4. RFWA-t1 still AVs at exe+0x6B560 (read 0x80, RW core, log 651) since p1: not investigated, RFWAD does not reach it.
> 5. Bound PROVISIONAL this run (P4, log/orch/DECISIONS.md): 0x0053dba0, 0x0053dea0, 0x004b42c0, 0x004228f0, 0x0045efe0, 0x005a75b0, 0x005afa00. A new timer bind goes in state/audio/rules.tsv (prov_bind), then write / sync / externs --apply / `bindings --profile audio --rva <rva>` (a run without --rva retags 62 stop rows) / codeptr_inventory.py --write.
> 6. Bulk state: L0-approved rules in state/bulk (callee_override 00496530 00495fe0 PortTop_Replay_00495fe0, alias 004957a0, alias 00421930). After any bind that gives a bulk keep-ref a bound caller, run `porttop_bind.py refs --profile raceload` (Match/PortTop_BulkRefs.cpp), else selftest --applied fails; it did after 0x005afa00 (0x005a9ff0 / 0x005ae170).
> 7. Placeholders on path (census, endrun/ENDRUN.md): RFWAD 41, RFWA 42 (start 50). Re-run: placeholders/targets.py + endrun/targets_ext.py (adds the map-scan rows targets.py lacks) + census_exe.py + build_table.py.
> 8. Menu walk (capflake_runs.py OFF/ON/OFF/ON, clean VS2022 and object exes): s11 on 0376fbbbd 8 of 8 = head's 12 hashes; every RW-core-route change keeps the librw knob path unchanged (RwCore_FrameRoute selectors).
> 9. Worktree reaper: `.worktrees\RACE-BIND-62` was removed while I was idle after a queue (09:36). Lock it while you work (`git worktree lock ... --reason`), unlock at the end; push after every commit so nothing is lost.
> 10. Arm data: D:/MashedWT/RACE-BIND-62_{data,root,clean}; ref1 D:/MashedWT/RO-REF-NAME_data/ref1; tick-1 re-join endrun/make_tick1.py <sha>.

# RESULT RACE-TICK-BIND-0045BA10-STATIC (run 62, stack worker, orch/RACE-BIND-62)

Worker claude-opus-5-5 high on claude3. Worktree `.worktrees\RACE-BIND-62` (from orch/integration 50a1fec43), arm root
`D:\MashedWT\RACE-BIND-62_root` (prep of original\ + mashed_image.bin sha256 81CC7775...), data `D:\MashedWT\RACE-BIND-62_data`
(builds\, exes\, arms\), clean-build trees `D:\MashedWT\RACE-BIND-62_clean\<sha>`.
UNCERTAIN_REGISTER / VERDICTS hits (L-189): 0x004a842d 1 register line (CRT, no action); 0x0045ba10, 0x00418990, 0x0041b450,
0x0041eaa0, 0x004721e0, 0x004075a0, 0x00404320, 0x0041ebb0, 0x00476df0: none.

## 0j. 3c41d1181 (on 0daacf6e2; L0 last bind of run 62): 0x005aa180 bound, RO_RFWAD-u1 stops at the timer call of 0x005b1260

Since 0i: merge of orch/RACE-TICK-SRC-005AA180 @ ab69997dc (re/match/s26/005aa180.c, 82 B, byte-identical under ddk and rw9044,
relocheck OK, C1 hooks.csv row + re/promotions/RACE-TICK-SRC-005AA180.tsv for the train; ref1 calls it 96 times, all after the
anchor) and of the head 0daacf6e2 (drain 9; only INTEGRATION_LOG.md differs). 0x005aa180 binds from its source as a bulk root
(state/bulk/roots.txt; its caller 0x005a9ff0 is a bulk bind): Match/PortTop_005aa180.cpp, the PortTop_BulkStops entry gone,
3 more reuses (0x005ad320, 0x005addd0, 0x005ade90), moved.tsv names the 4 moved lines and the totals,
`porttop_bind.py refs --profile raceload` adds its keep include. selftest --applied PASS (bind62/binder_selftest_applied_18.txt,
the train's form, 005aa180 promoted to C4 by the match route). No class P4 line: a byte match is not a provisional body.

Clean build of 3c41d1181: object exe sha256 8e3d7882d84bf4c62e128c55bd17c034d22f9ce9623d191a81c97b5233fa53d0, VS2022 a1948fbf...;
IDENTICAL 2777/2957 (+1, 0x005aa180), DIFFERENT 127, refusals 19, units linked 2789/3118; rva-lint NEW 0. PROVISIONAL.tsv
duplicate rvas: none. Menu walk not run (L0: OT_TIMER-path-only bind; s11 on 0376fbbbd was 8 of 8 = head).

| item | RO_RFWAD-u1 (scored arm) | RO_RFWA-u1 |
|---|---|---|
| race ticks completed | 0 (no tick record after the anchor) | 0 |
| anchor | reached (tick 300) | reached (tick 300) |
| anchor-aligned compare | 0 of 0 (exe records after the anchor 0) | 0 of 0 |
| full-run compare | IDENTICAL-FOR-N 16 of 300, first NEW block 0x67e800 at record 16 | 16 of 300 |
| _rand by the anchor | 202 | 202 |
| end-of-load path | 0x0040d110 executed | not executed |
| placeholders on path | 41 | 42 |
| honest stop | OT_TIMER STOP, log 686: the timer called original 0x005b1260 (C2, re/match/s27/005b1260.c 63.0%, no PROVISIONAL row, no replay), return address exe 0x000840F9 | AV exe+0x6B560 read 0x80, log 651 |
| own-image data pages executable | no | no |

## 0i. 0376fbbbd (on 3d7f08ea6; hand-off #12, run end): 0x005afa00 bound, RO_RFWAD-t1 stops at the timer call of 0x005aa180

Worktree note: `.worktrees\RACE-BIND-62` was removed while I was idle after the c3af30c6f queue (the reaper or the train; the
branch had no local commit that was not on origin). I re-created it at 09:37 from origin/orch/RACE-BIND-62 @ 08f271842 and locked it
while working. Nothing was lost: every commit was pushed, and the data under D:/MashedWT/RACE-BIND-62_* was untouched.

Since 0h: merge of orch/RACE-TICK-SRC-005AFA00 @ ef866cd95, then b835e1f46 (source unchanged, evidence 3 body runs), and of the new
head 3d7f08ea6 (drain 8, which merged 2cbf2d7e8). 0x005afa00 bound PROVISIONAL (audio prov_bind, class P4, log/orch/DECISIONS.md):
re/match/s26/005afa00.c 83.3% rw9044, NOT-PROVEN, in-situ ref1 replay with the body executed (4 calls per run, all after the anchor)
3 of 3 body runs IDENTICAL-FOR-N 600 of 600 against every pair of 3 controls (9 of 9), rule 33 with the 3-control bar. The binder
adds Match/PortTop_005afa00.cpp (caller 0x005af8f0), 3 more reuses, one stop fewer; `porttop_bind.py refs --profile raceload` drops the keep
includes of 0x005a9ff0 / 0x005ae170 (they have a bound caller now), BINDINGS.tsv gains the 0x005b73b0 row (selftest --applied).

Clean build of 0376fbbbd: object exe sha256 515adabb246e7d7f74e9c750e45f684698dc8c39d8730f8d4d9ae153d8c12e40, VS2022 d10742ef...;
IDENTICAL 2776/2956, DIFFERENT 127, refusals 19, units linked 2788/3117; rva-lint NEW 0; selftest --applied PASS
(bind62/binder_selftest_applied_17.txt). PROVISIONAL.tsv duplicate rvas: none. (6d89772f9, the same tree before the refs / BINDINGS
fix: arms RO_RFWAD-s1 / RO_RFWA-s1 with the same stops, menu walk s10 8 of 8 = head.)
Menu walk s11_vs / s11_ddk (0376fbbbd, clean exes, OFF/ON/OFF/ON): 8 of 8 runs rc 0, the head's 12 hashes (the same 203-char list as s7 to s10).

| item | RO_RFWAD-t1 (scored arm) | RO_RFWA-t1 |
|---|---|---|
| race ticks completed | 0 (no tick record after the anchor) | 0 |
| anchor | reached (tick 300) | reached (tick 300) |
| anchor-aligned compare | 0 of 0 (exe records after the anchor 0) | 0 of 0 |
| full-run compare | IDENTICAL-FOR-N 16 of 300, first NEW block 0x67e800 at record 16 | 16 of 300 |
| _rand by the anchor | 202 | 202 |
| end-of-load path | 0x0040d110 executed | not executed |
| placeholders on path | 41 (census of 7320290be, endrun/ENDRUN.md (a); 0x005afa00 is a named stop, not in the inventory) | 42 |
| honest stop | log 686-687: 0x005a9ff0 (C4, bound) calls 0x005aa180, a race-load stop of the bulk profile (RACE-BIND-C4-BULK), from the OT_TIMER path; 0x005aa180 has no hooks.csv row and no re/match source | AV exe+0x6B560 read 0x80 under the RW core, log 651 (unchanged since p1) |
| own-image data pages executable | no (trap self-test exe-data: page protect 0x4, DEP 1, faulted) | no |
| code trap | mode 1, self-test PASS 7 of 7, selftest 16647 checks 0 fails | same |

Correction to 0h: the 0h records were first written with arm_report.py's own-image argument set to yes by mistake; the reports
for q1, r1, s1 and t1 are regenerated with no (the measured value above). The 0h and earlier placeholder figures (38 / 39) were
50 minus the switched rows; the census (endrun/ENDRUN.md) measures 41 (RFWAD) / 42 (RFWA) on 7320290be.

End-of-run checks (L0): endrun/ENDRUN.md. (a) placeholder census on 7320290be, RFWA 50 -> 42, RFWAD 41, 8 rows gone, none new;
(b) tick-1 re-join on 7320290be, unchanged from 681cf20ef: bound 134 / 181 (26414 of 29888 B), 47 without an exe body, 4 of them
with an open ledger row.
Second pass on the final code 0376fbbbd (ENDRUN.md, last section): the same 42 / 41 placeholders (no row differs) and the same 
tick-1 states.

## 0h. 7320290be (on c3af30c6f; hand-off #11, run end): 0x005a75b0 bound, RO_RFWAD-r1 stops at the next timer callee 0x005afa00

Since 0g: merge of c3af30c6f (orch/integration, fast-forward; the exe diff is one PROVISIONAL.tsv row order) and of
orch/RACE-TICK-SRC-005A75B0 @ 5f1953a40; 0x005a75b0 bound PROVISIONAL (audio prov_bind, class P4, log/orch/DECISIONS.md): re/match/s25/005a75b0.c
65.1%, NOT-PROVEN, in-situ ref1 replay with the body executed (55,932 calls per run) 3 of 3 body runs IDENTICAL-FOR-N 600 of 600
against every pair of 3 no-body controls (9 of 9), rule 33 with the 3-control bar. The binder turns the named stop
PortTop_AStop_005a75b0 into Match/PortTop_005a75b0.cpp (callers 0x005a7520 and 0x005a7560); no new stop under it.

Clean build of c3af30c6f (before the bind): object exe sha256 5170f3915b408ffc..., VS2022 3ce8ec50...; IDENTICAL 2776/2956, DIFFERENT
127, refusals 19; rva-lint NEW 0. Clean arms RO_RFWAD-q1 / RO_RFWA-q1: the same stops as p1 (0x005a75b0 timer call / AV exe+0x6B560).
Menu walk s8_vs / s8_ddk (c3af30c6f): 8 of 8 runs rc 0, the head's 12 hashes (same 203-char list as s7).

Clean build of 7320290be: object exe sha256 593f83827e11f2b1c31cc94d52e061d8cf600c9f898ec04658a671ebd9c7d570, VS2022 f84f3605...;
IDENTICAL 2776/2956, DIFFERENT 127, refusals 19, units linked 2788/3116, provisional VS2022 units 309; rva-lint NEW 0.
Menu walk s9_vs / s9_ddk (7320290be, clean exes, OFF/ON/OFF/ON): 8 of 8 runs rc 0, the head's 12 hashes (the same 203-char list as s7 / s8).
selftest --applied PASS (bind62/binder_selftest_applied_16.txt). PROVISIONAL.tsv duplicate rvas at HEAD: none.

| item | RO_RFWAD-r1 (scored arm) | RO_RFWA-r1 |
|---|---|---|
| race ticks completed | 0 (no tick record after the anchor) | 0 |
| anchor | reached (tick 300) | reached (tick 300) |
| anchor-aligned compare | 0 of 0 (exe records after the anchor 0) | 0 of 0 |
| full-run compare | IDENTICAL-FOR-N 16 of 300, first NEW block 0x67e800 at record 16 | 16 of 300 |
| _rand by the anchor | 202 (srand 0x12345678 to 0xCEB0657A pinned at the anchor) | 202 |
| end-of-load path | 0x0040d110 executed | not executed |
| placeholders on path | 38 (39 minus 0x0040d110) | 39 |
| honest stop | OT_TIMER STOP, log 686: the timer called original 0x005afa00 (C2, re/match/s26/005afa00.c 74.7%, no PROVISIONAL row, no replay); return address exe 0x00083FF2 | the same AV as q1: exe+0x6B560 read 0x80 under the RW core, log 651 |
| own-image data pages executable | no | no |
| code trap | mode 1, self-test PASS 7 of 7, selftest 16647 checks 0 fails | same |

Records: verify/raceload_20261203/bind62/arm_RO_RFWAD-r1.md, arm_RO_RFWA-r1.md, fd_ref1_RO_RFWAD-r1{,_aligned}.md,
fd_ref1_RO_RFWA-r1{,_aligned}.md, RAW_SHA256_RO_RFWAD-r1.txt, RAW_SHA256_RO_RFWA-r1.txt (q1 likewise). Next source wall: 0x005afa00
(751 B, caller in the original 0x005af8f0 per re/match/s26/005af8f0.c).

## 0g. 910fbbaf6 (on 57e07f204; hand-off #10): RO_RFWAD-p1 reaches the race anchor with 0x0040d110 executed; RO_RFWA-p1

Since 0f: merge of orch/integration 57e07f204; 0x0053dea0 bound PROVISIONAL on the D110 path (raceload prov_bind, class P4, the
[UNCERTAIN] 2-of-5 replay evidence cited in log/orch/DECISIONS.md); 0x005c24e0 (CRT qsort, libid identical, 656 B) bound by the ddkcrt
route (RO_RFWAD-n1 stop); 0x00421930 bound from its matched source on the D110 path (raceload root + force, bulk alias): the reused
BodyGeometryFirstDword (Match/MatchS05_00421930.cpp) called original 0x0057c210 through its forwarder (RO_RFWAD-o1 code trap). No other
reused TU in the 0x0040d110 closure calls an original address (scan of the bulk plan).

Clean build of 910fbbaf6: object exe sha256 53b4cc57aa956b6421358decddd50300d7dfe97c11eb8a5284d7fc43b7f1ed96, VS2022 c72be007...;
IDENTICAL 2776/2956, DIFFERENT 127, refusals 19; rva-lint NEW 0; selftest --applied PASS (binder_selftest_applied_15.txt).
Menu walk not re-run for 910fbbaf6 (accepted by L0): every change since the last clean walk (cf2be3c04, 8 of 8 = head) is on the RW
core frame route or the 0x0040d110 (RFWAD) path; the librw knob path the walk exercises is untouched.

| item | RO_RFWAD-p1 | RO_RFWA-p1 |
|---|---|---|
| race ticks completed | 0 (no tick record after the anchor) | 0 |
| anchor | **reached (tick 300) with 0x0040d110 executed** | reached, 0x0040d110 not executed |
| anchor-aligned compare | 0 of 0 | 0 of 0 |
| full-run compare | IDENTICAL-FOR-N 16 of 300, first NEW 0x67e800 at record 16 | 16 of 300 |
| _rand by the anchor | 202 (holdrand before 0xCEB0657A) | 202 |
| placeholders on path | 38 (39 minus 0x0040d110) | 39 |
| honest stop | OT_TIMER STOP: the audio timer path calls original 0x005A75B0 from 0x005a7560 (return 0x0002E83A = _PortTop_Bound_005a7560+0x1a), after the first race frame and the render frame; **the 0x0041efc0 AV is gone** (0x00420420 ran and wrote PSlot[i].ent), log 686 | AV in 0x0041efc0, same as l1 / m1 / n1 / o1 |
| own-image data pages executable | no | no |

0x005a75b0: 593 B, PROVISIONAL 43.5% (re/match/s25/005a75b0.c, NOT-PROVEN x87-region), PROV-INSITU crash history (PROV-CRASH-12,
PROV-FIX-9), no clean ref1 replay row; RACE-TICK-MAP-62 classA_tickmap.tsv: 12 window calls, 55932 over 600 ticks. Not bound (rule 33).

## 0f. cf2be3c04 (merged on 40746b0f7, drain 5; hand-off #9), the queueable state: RO_RFWA-m1 / RFWAD-m1 / RFWALUA-m1 + menu walk

Since 0e: merge of orch/integration 40746b0f7 (bulk-C, TICK1-DISTANCE; generated bulk files from the tool, moved.tsv union + totals,
my bulk rules kept); 0x0053dba0 bound PROVISIONAL (raceload prov_bind, 84.0% rw9044, in-situ ref1 600 of 600) and 0x00430250 bound
(byte match, re/promotions/RACE-TICK-SRC-53DBA0-430250.tsv), orch/RACE-TICK-SRC-53DBA0-430250 @ d60b82573.

Clean build of cf2be3c04: object exe sha256 6bd98b0e252e5a1c2792ad560158fc671c58eede2f0f13caec2b3c8c5aee9d17, VS2022 9ec96a14...;
IDENTICAL 2775/2955, DIFFERENT 127, refusals 19, provisional VS2022 units 307; rva-lint NEW 0; selftest --applied PASS
(binder_selftest_applied_12.txt). Menu walk s7_vs / s7_ddk: 8 of 8 runs rc 0 with the head's 12 hashes.

| item | RO_RFWA-m1 | RO_RFWAD-m1 | RO_RFWALUA-m1 |
|---|---|---|---|
| race ticks completed | 0 | 0 | 0 |
| anchor | reached | not reached | reached |
| anchor-aligned compare | 0 of 0 | n/a | 0 of 0 |
| full-run compare | IDENTICAL-FOR-N 16 of 300 | 16 of 300 | 16 of 300 |
| _rand by the anchor | 202 | n/a | 202 |
| end-of-load path | not executed | 0x0040d110 executed | not executed |
| placeholders on path | 39 | 38 (and 0x0040d110) | 38 (and 0x0047b9b0) |
| honest stop | **the same stop as RO_RFWA-l1**: AV in 0x0041efc0 (_PortTop_Bound_0041efc0+0x10) under 0x00463640 in the audio tick after the first race frame and render frame, log 651 | 0x0053dea0 race-load stop (caller 0x0053dba0) inside 0x0040d110, log 632-633 | the Lua route passes the boot (0x00430250 bound); then the same AV as RFWA, log 651 |
| own-image data pages executable | no | no | no |

Open source wall: 0x0053dea0 (1416 B, C2, re/match/rwl03/0053dea0.c 88.8% rw9044; no row in RACE-TICK-MAP-62 classes_w2_w1.tsv).

## 0e. 681cf20ef (merged on 94b2963a3, drain 4), the queueable state: RO_RFWA-l1 / RFWAD-l1 / RFWALUA-l1 + menu walk

Since 0d: 0x00544bf0 bound (hand-off #8, rw9044 byte match); 0x0048ae00 runs on the RW core route with no sub-knob (RO_RFWA48-j1
ran it through the boot with no stop; the knob and stack RFWA48 are dropped); the boot Lua route of 0x0047b9b0 is behind the
sub-knob MASHED_OT_BOOT_LUA (default OFF, stack RFWALUA) because the script's 0x0047b280 calls 0x00430250, which has no body
(RO_RFWA-j1 / RFWA48-j1 / RFWAD-j1 all stopped there); Compat/PortTopCodePtr.inc regenerated (codeptr_inventory.py --write), so the
slot 0x005f99b8 binds PortTop_Bound_00456c30 (RO_RFWA-k1 stopped at that code pointer).

Clean build of 681cf20ef: object exe sha256 64c77fbb4434075e658901d65ecbfebe1c2ef19c81ecd0386b9f3dba8b9d6da2, VS2022 d9318fa7...;
IDENTICAL 2771/2951, DIFFERENT 127, refusals 19 (vs drain-4 head 2764/2944 / 126: new DIFFERENT 0x00420290, ADMITTED); rva-lint NEW 0;
selftest --applied PASS (binder_selftest_applied_10.txt). Menu walk s6_vs / s6_ddk: 8 of 8 runs rc 0 with the head's 12 hashes.

| item | RO_RFWA-l1 | RO_RFWAD-l1 | RO_RFWALUA-l1 |
|---|---|---|---|
| race ticks completed | 0 (no tick record after the anchor) | 0 | 0 |
| anchor | reached (tick 300) | not reached | not reached |
| anchor-aligned compare | 0 of 0 | n/a | n/a |
| full-run compare | IDENTICAL-FOR-N 16 of 300, first NEW 0x67e800 at record 16 | IDENTICAL-FOR-N 16 of 300 (fd_ref1_RO_RFWAD-l1.md) | 0 of 0 (no record after the anchor) |
| _rand by the anchor | 202 (holdrand before 0xCEB0657A) | n/a | n/a |
| end-of-load path | 0x0040d110 not executed | executed | not executed |
| placeholders on path | 39 (inventory 50 minus 11 switched; 0x0047b9b0 back on its hand runner) | 38 (and 0x0040d110) | 38 (and 0x0047b9b0) |
| honest stop | AV in 0x0041efc0 (`*(*(0x0063dc48 + i*0x2ac) + 0x80)`, the record pointer is 0) under 0x00463640 (ADMITTED) <- 0x00462dd0 <- 0x00466b50 <- 0x005a6e10 <- 0x005a6f30 <- 0x004926c0 (the main loop's audio tick, after the first race frame and the render frame returned), log 651 | 0x0053dba0 race-load stop (caller 0x0053d460) inside 0x0040d110, log 632-633 | 0x00430250 race-load stop (caller 0x0047b280), log 344-345 |
| own-image data pages executable | no | no | no |

Writer of 0x0063dc48 (was [UNCERTAIN], resolved): 0x0063dc48 = PSlot record 0x0063d9e0 + 0x268 (`ent`, stride 0x2ac), written by
the C4 0x00420420 at re/match/s05/00420420.c:199-202 (`s = &DAT_0063d9e0[param_1]; ... s->ent = ent;`), a callee of 0x0040d110. The
diagnostic watch arm RO_RFWAW-w1 (clean build of cf2be3c04, exe-side write watch on 0x0063dc48 + i*0x2ac, i = 0..3, from tick 0,
bind62/watch_RO_RFWAW-w1.md) saw 0 writes through the boot, the race load, the anchor and the first race frame, with 0x0040d110 on its
PORT-OT-RACE stand-in; it ends at the same AV in 0x0041efc0. So the RFWA fault is the missing end-of-load path: it moves only when
RFWAD runs 0x00420420 (now blocked at 0x0053dea0).
Open source walls: 0x0053dba0 (679 B, C2, re/match/rwl03/0053dba0.c 75.6% rw9044; 16 ref1 calls to the anchor, class L),
0x00430250 (53 B, C3, re/match/s07/00430250.c 71.4%; 39 ref1 calls before the warp).

## 0d. d7260aad7 (merged on 0e97bd3dd), the queueable state: RO_RFWA-i1 / RO_RFWAD-i1 + menu walk on its clean build

Clean build of d7260aad7: object exe sha256 e26ae3fe0d77ff0fe5b8cfb466f9400773b4381f0e6f40cb9654793d2722bb87, VS2022 545eb787...;
IDENTICAL 2737/2915, DIFFERENT 125, refusals 19, rva-lint NEW 0 (bind62/clean_build_d7260aad7.txt). RO_RFWA-i1 and RO_RFWAD-i1: race
ticks completed 0, race anchor not reached, full-run IDENTICAL-FOR-N 0 of 0 (fd_ref1_RO_RFWA-i1.md, fd_ref1_RO_RFWAD-i1.md), honest
stop 0x00544bf0 race-load stop (caller 0x0048ae00), log 285-286, own-image data pages executable no, placeholders on path 38 / 37
(section 0c); RFWA: 0x0040d110 not executed, RFWAD: executed. Menu walk s4_vs / s4_ddk: 8 of 8 runs rc 0 with the head's 12 hashes.

## 0c. 1ec339637 + merge of 0e97bd3dd: placeholder switches, follow-up, hand-offs #5-#7; RO_RFWA-h1 / RO_RFWAD-h1, STOP REPORTS

Switched (PLACEHOLDERS_RFWA.tsv @ 51a165d0e / b785429ad, 12 of the 50 RFWA rows; RW core frame route = every RFWA arm):
0x004074a0, 0x00411d90 (direct in Match/PortTop_0040d270.cpp, race load only), 0x00487de0 (renderframe unclean_reuse, e2b333fd0),
0x00429290, 0x005c4ad0, 0x0047b9b0 (Lua route, registrar 0x00440bc0), 0x0048ae00 (selector PortTop_Sel04G_0048ae00), the input
globals 0x00496530 / 0x004967e0 (linked bodies; replay seam PortTop_Replay_00495fe0 at the device read; 0x004957a0 bound), the
hand session (GameFlow_Update not called), 0x004ccef0 (byte match, RwCore TU) and 0x004cca80 (PROVISIONAL, RwCore TU). Not switched:
0x00428390 (the hand piece 5 after the matched body is not one original function), 0x0040d110 (RFWAD only, knob). Also bound:
0x00544a70 / 0x00544ad0 (rw9044 byte matches), 0x00420290 (ADMITTED, raceframe; bulk reuses it). The 0x00487de0 C2660 needs no
source edit: renderframe reuses raceload's C unit.

| item | RO_RFWA-h1 | RO_RFWAD-h1 |
|---|---|---|
| exe | ddk_clean_1ec339637.exe, clean build, sha256 21b30c46506c1c47c19c336946b10e4850d7fd7dd964d86f2ca0cd4fc11c2640 (VS2022 8547331e...) | same |
| race ticks completed | 0 (race anchor not reached) | 0 (race anchor not reached) |
| anchor-aligned compare | n/a | n/a |
| full-run compare | IDENTICAL-FOR-N 0 of 0 (no record after the anchor), fd_ref1_RO_RFWA-h1.md | 0 of 0, fd_ref1_RO_RFWAD-h1.md |
| end-of-load path | 0x0040d110 not executed | 0x0040d110 executed |
| placeholders on path | 38 (inventory 50 minus the 12 above) | 37 (and 0x0040d110) |
| honest stop | 0x00544bf0 race-load stop, caller 0x0048ae00 (the boot init now runs its body on the RW core route), log 283-284 | same, log 286-287 |
| own-image data pages executable | no | no |

0x00544bf0: 291 B, C2, re/match/rwl04/00544bf0.c 78.3% (rw9044); RACE-TICK-MAP-62 classes_w2_w1.tsv: 81 ref1 calls before the warp
(boot), 1501 total, 0 in the window (class B). No owner, no byte-identical source.

Menu walk (12 captures, OFF/ON/OFF/ON) on the clean VS2022 and object exes of 1ec339637 (s3_vs, s3_ddk): 8 of 8 runs rc 0 with the
head's 12 hashes (bind62/menuwalk_runs.tsv).

Merge of orch/integration 0e97bd3dd (drain 3): generated conflicts (bulk plan.json, PortTop_BulkStops.cpp, PortTop_BulkRefs.cpp)
taken from the head and regenerated with the tool; moved.tsv as a union plus a new totals row. Worktree object build of the merged
tree: IDENTICAL 2737/2915, DIFFERENT 125, refusals 19, rva-lint NEW 0, selftest --applied PASS (binder_selftest_applied_8.txt);
against the drain-3 head (IDENTICAL 2732/2909, DIFFERENT 124, log/orch/run62_drain3.log): newly DIFFERENT 0x00420290 only (ADMITTED).

## 0b. e2b333fd0 (on f1d3db330): renderframe reuse + D110 stack; RO_RFWA-g1 and RO_RFWAD-g1, STOP REPORTS

Binds: renderframe `unclean_reuse` 0x00487de0 0x00413f50 0x004189c0 0x00413a40 0x00406130 (raceload's byte-identical C units),
`alias 0x004c3d90 RwCoreLift_004c3d90` in renderframe and raceframe (raceload's lifted body; the run-53 race_owned.txt stop
reason no longer blocks, rule 8). Plans: renderframe stops 19 -> 13, raceframe 100 -> 99. Stack RFWAD = RFWA + MASHED_OT_RL_D110=1
(verify/savelink_20261023/stacks/RFWAD.txt, stack_lint PASS). Clean object build of e2b333fd0 sha256
077f65da2d9256181a429dcc4620ebf1521a55947a24907e5f6a3c1fc66078cd (VS2022 54a18a95...), IDENTICAL 2634/2781, DIFFERENT 96 (same set),
refusals 19; rva-lint NEW 0; selftest --applied PASS (bind62/binder_selftest_applied_5.txt).

| item | RO_RFWA-g1 | RO_RFWAD-g1 |
|---|---|---|
| race ticks completed | 0 | 0 (race anchor not reached) |
| anchor-aligned compare | 0 of 0 | n/a (no anchor) |
| full-run compare | IDENTICAL-FOR-N 16 of 300 | IDENTICAL-FOR-N 16 of 300 (fd_ref1_RO_RFWAD-g1.md) |
| _rand by the anchor | 202 (holdrand before 0xCEB0657A) | n/a |
| end-of-load path | race anchor reached with the end-of-load path (0x0040d110) not executed | 0x0040d110 executed: `matched body PortTop_Bound_0040d110(005F2728, 0) entered` (log line 627) |
| placeholders on path | inventory pending (rule 46) | inventory pending |
| honest stop | AV in 0x004770a0 (`*(DAT_00720040+4)` = 0) under 0x0048baf0 <- 0x0040bde0 <- 0x00410b30 <- 0x00492e90 (render frame). Writer: 0x0048ae00 (`FUN_004770c0(&DAT_00720040, 0x80c, 0x40, ...)`), still the PORT-TOP-04G boot stand-in "clump builder (RpClumpDestroy, 0x00544a70.. no source)" | 0x00420290 race-frame stop (caller 0x00420870, under 0x0040d110 / 0x00420420), log 634-635 |
| own-image data pages executable | no | no |
| record | bind62/arm_RO_RFWA-g1.md | bind62/arm_RO_RFWAD-g1.md |

Unowned stops with no byte-identical source (for L0 to staff): 0x00544a70 (96 B, C2, re/match/rwl04/00544a70.c 58.1%) and
0x00544ad0 (281 B, C2, rwl04/00544ad0.c 46.0%), callees of the boot init 0x0048ae00 and in the 0x0040d110 closure; 0x00420290 (168 B,
C2, s05/00420290.c 86.7%, RACE-TICK-MAP-62 classes_w2_w1.tsv: raceframe-stop, ref1 calls 10880 over the run, 4 in the window).

## 0a. Latest scored record (rule 29 / 45): RO_RFWA-f1 on 5808ab292 (based on fcd731f1a), STOP REPORT; menu walk

5808ab292 = 2dd5f57af + the boot selectors: the ten boot inits (0x0041b450 and the nine of section 0) run their matched bodies
only on the RW core frame route (`PortTop_Sel04E_<rva>`, Match/PortTop_00402750_Pieces.cpp, `RwCore_FrameRoute()` =
MASHED_RWC_CORE + MASHED_RWC_FRAME); the librw knob path (MASHED_ORIG_TOP=1 alone) keeps the stand-ins.

| item | value |
|---|---|
| exe | D:/MashedWT/RACE-BIND-62_data/exes/ddk_clean_5808ab292.exe, **clean build** (git archive), sha256 2bd5df8ceb3b400fa3d97f11acd3cbffec380a288b53f3d490be947d9727c868; VS2022 exe sha256 351af8409f88b98cb259d779e7472a13b40beceaf9b9fb3de983a6b9f4ed27ff |
| object build | IDENTICAL 2634/2781, DIFFERENT 96 (same set), refusals 19; rva-lint NEW 0; selftest --applied PASS (bind62/clean_build_5808ab292.txt) |
| race ticks completed | 0 |
| anchor-aligned compare | 0 of 0, bind62/fd_ref1_RO_RFWA-f1_aligned.md |
| full-run compare | IDENTICAL-FOR-N 16 of 300, first NEW block 0x67e800 at record 16, bind62/fd_ref1_RO_RFWA-f1.md |
| _rand by the anchor | 202 (ref1 202), holdrand before 0xCEB0657A at the anchor pin |
| honest stop | 0x00487de0 frame-render named stop, caller 0x0040bde0 (same as e1: the RW core route still runs the matched boot bodies) |
| own-image data pages executable | no |
| record | bind62/arm_RO_RFWA-f1.md, bind62/RAW_SHA256_RO_RFWA-f1.txt |

Menu walk (12 captures, capflake_runs.py OFF@dflt ON@dflt OFF@dflt ON@dflt, ON = MASHED_ORIG_TOP=1, KNOB_EXE = each clean exe,
root D:/MashedWT/RACE-BIND-62_root), table bind62/menuwalk_runs.tsv (raw runs.tsv sha256 030f9e39...5d3672):

| exes | result |
|---|---|
| head fcd731f1a clean VS2022 + object (head_vs, head_ddk) | 16 of 16 runs rc 0, one hash list (the reference) |
| 2dd5f57af clean VS2022 + object (b62_vs, b62_ddk) | OFF 4 of 4 = reference; **ON 4 of 4 rc 0xC0000005, no captures**: the matched panel / target dff loaders on the librw path fault after the dff read (same crash as RACE-TICK-BULK-BIND-62's knob boot of cce4a49a3) |
| 5808ab292 clean VS2022 + object (s2_vs, s2_ddk) | **8 of 8 runs rc 0, the same 12 hashes as head**: captures unchanged ON against OFF and against head; class P1 (DECISIONS.md) |

## 0. Latest scored record (rule 29 / 45): RO_RFWA-e1 on 2dd5f57af (based on orch/integration fcd731f1a), STOP REPORT

| item | value |
|---|---|
| exe | D:/MashedWT/RACE-BIND-62_data/exes/ddk_clean_2dd5f57af.exe, object build of 2dd5f57af, **clean build** (git archive into D:\MashedWT\RACE-BIND-62_clean\2dd5f57af), sha256 d733981ff591e01b6b97482c2c5fe448fa3646660e6e93185f4aa94fdf887675; VS2022 exe of the same clean build sha256 3d8db74dc2c7e03a9f1d8514bc07a98e422c8e2cf2d8301482541507fe60e747 |
| section sizes | .text vsize 0x0035080f, .rdata 0x0008b0e0, .data 0x00d918e8, .fptable 0x80, .rsrc 0x8510, .reloc 0x00029ad4 |
| trap | MASHED_CODE_TRAP=1 armed, code-trap self-test PASS; selftest checks 16647 fails 0; RFWA stack (ROAUDINIT knobs) |
| race ticks completed | **0** (no tick record after the anchor; the first bound race-frame call 0x004111c0 returns, the frame stops in the render frame) |
| anchor-aligned compare | 0 of 0, bind62/fd_ref1_RO_RFWA-e1_aligned.md |
| full-run compare | IDENTICAL-FOR-N 16 of 300, first NEW block 0x67e800 at record 16, bind62/fd_ref1_RO_RFWA-e1.md |
| _rand by the anchor | 202 (ref1 202): holdrand before 0xCEB0657A at the anchor pin |
| honest stop | 0x00487de0, frame-render named stop (PORT-TOP-RENDERFRAME-492E90), caller 0x0040bde0 (return 0x0004F3E3 = _PortTop_Bound_0040bde0+0x13), log lines 642-643. The class-A map lists 0x00487de0 as c4-bound in raceload (re/match/s14/00487de0.c) and a renderframe stop, like 0x00413f50, 0x004189c0, 0x00413a40, 0x00406130: next, renderframe reuses raceload's bodies (alias / unclean_reuse) |
| own-image data pages executable | no |
| record | bind62/arm_RO_RFWA-e1.md, raw sha256 bind62/RAW_SHA256_RO_RFWA-e1.txt |

The d1 cause is confirmed: with 0x0041eaa0 bound at the boot call site the render frame passes 0x0041ebb0 / 0x00476df0.

### Checks of 2dd5f57af (worktree build bind10 and the clean build, same numbers)

| check | result |
|---|---|
| base | merges orch/integration fcd731f1a (drain 1), orch/RACE-TICK-SRC-00401DA0 @ 53a633142, orch/RACE-TICK-SRC-00404320 @ acdfc03a7, all clean |
| binder selftest --applied | PASS, 4 pending promotion files applied on the copy (RACE-BIND-62-MATCH, RACE-TICK-SRC-00401DA0, RACE-TICK-SRC-AUDIO-62, RACE-TICK-SRC-00404320), bind62/binder_selftest_applied_4.txt |
| plans | raceload bind 467 reuse 246 stop 51; raceframe 270/182/100; renderframe 110/141/19; audio 479/98/64; bulk 97/228/174 (regenerated with the tool; moved.tsv names 0x00401da0) |
| object build | IDENTICAL 2634/2781, DIFFERENT 96 (the same 96 rvas as f0e790892's build), not-in-map 51, refusals 19 |
| 0x00401da0 (/Oa) | its unit links with its own FLAGS, IDENTICAL; 0x00401570, 0x00401ee0, 0x00401000 stay IDENTICAL |
| new IDENTICAL | 0x00401da0, 0x0041eaa0, 0x0041bec0, 0x0041cb10, 0x0041d6e0, 0x0041def0, 0x0041c100, 0x0041db90, 0x0041a1e0, 0x00418980, 0x004b48e0, 0x00404320, 0x00403fa0 (static, ddkreg), 0x00403c60, 0x00403d30, 0x00403db0, 0x00403ed0, 0x004041c0, 0x00427ad0 |
| separate bound copies (samesrc, accepted) | 0x0041cb10 / 0x0041d6e0 (MatchS04_0041c320.cpp / MatchS04_0041cd20.cpp call raw addresses through their own forwarders), 0x00427ad0 (MatchS06_00427ad0.cpp calls 0x005555b0 / 0x00556e90 at the original address); allowlist ORIGTOP-ONLY lines from sync |
| rules | raceload: 9 boot roots, alias 0x0041a060 -> PortTop_Local_004194f0_0041a060, not_local 0x00427ad0 0x004277a0 (the source's port view declares it extern), cpp_unclean 0x00418980 / 0x0041a1e0 (C units); renderframe: 7 aliases for 0x00404320 and its callees |
| extern guards | re/match/s01/00401da0.c, s03/h1_0041a1e0.c, s01/00403fa0.c, s01/004041c0.c guarded, each still match.py --bytes BYTE-IDENTICAL; 00401da0 relocheck OK 17/0 |
| rva-lint | OK, NEW 0 (751 allowlisted) |
| knob boots kb_vs / kb_ddk | ORIG_TOP + DETERMINISTIC + AUDIOINIT + RWC_CORE + RWC_FRAME on the clean VS2022 and object exes: rc 0x5257F001 = the MASHED_RWC_FRAME designed end after present 1, 0 stop / trap / AV lines. That env runs the 0x00402750 stand-in, so the boot change is exercised by the arm instead |
| boot through the new bodies | RO_RFWA-e1 runs the matched 0x00402750 with the nine bodies (their stand-in lines are gone from the log), boot, menus and race load with 0 stop / trap / AV lines before the race |
| menu walk (12 captures) | not run; P1 not claimed, the boot change is filed class P4 (DECISIONS.md) |
| PROVISIONAL.tsv duplicate keys | none |

## 1. Earlier scored record: RO_RFWA-d1, STOP REPORT

| item | value |
|---|---|
| exe | D:/MashedWT/RACE-BIND-62_data/exes/ddk_clean_f0e790892.exe, object build of f0e790892, **clean build** (git archive into D:\MashedWT\RACE-BIND-62_clean\f0e790892, bind62/clean_build.py), sha256 b86e4fcace54dc25da6776ffa969242bef1649892be2ec257f24fa050896b80b |
| section sizes | .text vsize 0x0034ef4f, .rdata 0x0008add0, .data 0x00d91868, .fptable 0x80, .rsrc 0x8510, .reloc 0x00029a60 |
| trap | MASHED_CODE_TRAP=1 armed, self-test PASS 0 of 7 failed; selftest checks 16647 fails 0; ROAUDINIT knobs (stack RFWA = ROLOADRWCA + RACEFRAME + RENDERFRAME) |
| race ticks completed | **0**: no tick record after the anchor. The first bound race-frame call 0x004111c0 (arg 50) returns; the frame then faults in the render frame |
| anchor-aligned compare | 0 of 0 (no exe record after the anchor), bind62/fd_ref1_RO_RFWA-d1_aligned.md |
| full-run compare | IDENTICAL-FOR-N 16 of 300, first NEW block 0x67e800 at record 16, bind62/fd_ref1_RO_RFWA-d1.md |
| _rand by the anchor | 202 (ref1 202): ddkcrt holdrand before 0xCEB0657A at the anchor pin, 202 LCG steps from the warp pin 0x12345678 (verify/raceload_20261202/ticksrc538d60/rand_steps.py) |
| honest stop | AV at exe+0x39F5E = _PortTop_Bound_00476df0+0xe (`mov eax,[ebx+4]`, ebx = p = 0), return address 0x0041ebb0+0xb, under 0x00410b30+0x89 <- RwCore_00492e90+0x276 (render frame). Log line 622 |
| own-image data pages executable | no (execute-exe-data trap kind armed, self-test exe-data ok) |
| record | bind62/arm_RO_RFWA-d1.md, raw sha256 bind62/RAW_SHA256_RO_RFWA-d1.txt |

Cause of the stop, from the sources: 0x0041ebb0 (re/match/s04/0041ebb0.c) calls 0x00476df0(DAT_0063e49c) and (DAT_0063e4a0). The
only writer in the sources is 0x0041eaa0 (re/match/s04/0041eaa0.c: DAT_0063e49c = &DAT_0063d8a0, DAT_0063e4a0 = &DAT_0063d860),
which the original calls from the boot 0x00402750. The matched boot on the exe (Match/PortTop_00402750.cpp:66) still binds it to
the stand-in PortTop_StandIn04E_0041eaa0 ("particle emitters"), so both stay 0. Confirmed by RO_RFWA-e1 (section 0).

## 2. Stop chain on this branch (every arm trap-1, RFWA stack)

| arm | exe | build | stop | race ticks |
|---|---|---|---|---|
| RO_RFWA-a1 | ddk_7eccc9aed.exe 81705dc1 | incremental, not evidence | race-frame stop 0x00418990 (caller 0x004111c0) | 0 |
| RO_RFWA-b1 | ddk_clean_33d89abf0.exe 292f9b08 | clean build | AV in 0x004b4130 (NULL), under 0x004b5260 <- 0x0041adb0 <- 0x0041b4d0 (race frame): panel records 0x0063c8d0 slot[5] = 0 | 0 |
| RO_RFWA-c1 | ddk_clean_5320a9f66.exe 0a1cac49 | clean build | RwCore STOP 0x004721e0 (RwCoreMissing, stored by RwCore_004722e0) | 0 |
| RO_RFWA-d1 | ddk_clean_f0e790892.exe b86e4fca | clean build | AV in 0x00476df0 under 0x0041ebb0 (render frame), section 1 | 0 |

All four: full-run IDENTICAL-FOR-N 16 of 300, aligned 0 of 0, _rand by the anchor 202, own-image data pages executable no
(bind62/arm_*.md, fd_ref1_*.md, RAW_SHA256_*.txt). The clean object build of 50a1fec43 in this worktree (first build, empty
build dir) reproduced the head numbers and did not crash in the race load (a1 reached the race frame; L0 item 2).

## 3. What was bound

| rva | how | evidence | commit |
|---|---|---|---|
| 0x0045ba10 | alias to `PortTop_Esi_0045ba10` (Match/PortTop_0045bae0.cpp): naked thunk `push esi; call FUN_0045ba10; add esp,4; ret` over the byte-identical file-static of re/match/s10/0045bae0.c. Object build: ddkobj's DDKOBJ-REGCONV adapter `_FUN_0045ba10` (`push esi; mov esi,[esp+8]; call ___ddkreg_0045ba10; pop esi; ret`) and the wrapper surgery repoints the thunk's call to it; `___ddkreg_0045ba10` is the DDK body, byte-checked IDENTICAL at 0x0045ba10. Disassembly of the linked exe: DDK 0x0045be90 `mov esi,0x88fbe0 .. call thunk .. add esi,0xb4` loop. No binder code change, unit 0045bae0.c stays IDENTICAL (5 functions), refusals 19 | 100% / relocheck as recorded for 0045bae0.c | 7eccc9aed |
| 0x00418990 | raceframe `unclean_reuse` of raceload's C unit | re/match/s03/h1_00418990.c c4=match | 33d89abf0 |
| 0x0041b450 | boot 0x00402750 call site -> `PortTop_Local_0041b4d0_0041b450` (raceload C unit PortTop_0041b4d0.c); stand-in SI line dropped | h1_grp_0041ad60.c c4=match; 0x0041b450 / 0x0041ad60 went not-in-map -> IDENTICAL | 5320a9f66 |
| 0x0042a6b0 -> 0x004b3d80 | raceload `callee_override` to MatchS06_0042a6b0_Call004b3d80 (x,0,0) (L0 item, RACE-TICK-MAP-62 DIAG_clean_build_crash.md) | declared deviation already in MatchS06_0042a6b0.cpp | 5320a9f66 |
| 0x004721e0 (+0x004721b0, 0x00472150) | raceload root; gen_rwcore_tus.py maps it (`PortTop_Bound_004721e0`), RwCore_004722e0.cpp regenerated (RwCore_Missing.cpp renumbered, LIFT_REFUSED -1 line); renderframe selectors re-applied after the generator | racepath/004721e0.c BYTE-IDENTICAL, relocheck OK 10/0, c4=match; all three IDENTICAL in the object build | f0e790892 |
| 0x004075a0 | raceload root as a C unit (C2632 as C++), audio alias; promotion re/promotions/RACE-BIND-62-MATCH.tsv (reearn 1: old-route C4 re-earned as c4=match, dry run PASS) | s01/raw/004075a0.c 6 B BYTE-IDENTICAL, relocheck OK 1/0; IDENTICAL | f0e790892 |
| 0x005b7750, 0x005b7a90, 0x005c7330 | audio, from source (re/promotions/RACE-TICK-SRC-AUDIO-62.tsv, merged 73eaa5470) | byte matches (ddk / rw9044); all three IDENTICAL in the object build (the rw9044 units link) | f0e790892 |
| 0x00463640, 0x005af8f0 | audio, ADMITTED | ADMITTED.tsv (merged); DIFFERENT in the object build as expected (not byte matches) | f0e790892 |
| 0x0045efe0 | audio prov_bind | PROVISIONAL.tsv, in-situ ref1 600/600 (merged) | f0e790892 |
| 0x004b42c0 | raceload prov_bind, renderframe alias | PROVISIONAL.tsv (merged 342431055) | f0e790892 |
| 0x004228f0 | renderframe prov_bind | PROVISIONAL.tsv (merged 342431055) | f0e790892 |
| 0x00420d80 | audio alias to raceframe's `PortTop_Local_00421160_00420d80` (else UNTAGGABLE DUP-IN-TARGET) | s05/00421100.c | f0e790892 |

New closure callees: 0x0041efc0, 0x005b09c0, 0x005b0df0, 0x005b11f0 bind; new named stops 0x005afa00, 0x005afcf0, 0x005b0bb0 (audio).
Not bound: 0x004a842d (CRT __set_errno; callers are CRT bodies; the object build links _ddkcrt__set_errno inside the CRT closure;
no exe caller binds it), 0x00404320 (98.3%, no byte match, no replay evidence: needs a source/replay row).
Binder bug found, not fixed (tool row, rule 2): an audio-profile C unit gains one more `// C unit (BIND-CUNCLEAN-AS-C ...` header
pair on every write (`header()` keep style re-reads the file's comment lines, `wrapper_text` appends the pair again), so the
selftest fails on it. Worked around by binding 0x004075a0 in raceload (hdr template) and aliasing it in audio.

## 4. Checks (worktree build of f0e790892's tree = bind7; clean build = clean_f0e790892)

| check | result |
|---|---|
| binder selftest --applied | PASS (2 pending promotion files applied on the copy, overlay IDENTICAL), bind62/binder_selftest_applied_3.txt |
| plans | raceload bind 450 reuse 230 stop 52; raceframe 269/182/101; renderframe 110/140/20; audio 479/98/64; bulk 97/227/175 |
| object build | IDENTICAL 2609/2757, DIFFERENT 96, not-in-map 52, refusals 19 (unchanged vs head 2597/2744, 93, 19) |
| newly DIFFERENT vs head | 0x00463640 ADMITTED (ADMITTED.tsv), 0x005af8f0 ADMITTED, 0x005b09c0 replay-C4 body (source re/match/s26/005b09c0.c = verify/provinsitu_ref1_20261121/PROMOTIONS.tsv) |
| listed unit -> 100% neighbour fallback | none (refusals unchanged at 19; provisional VS2022 units 301 -> 304 = 0x0045efe0, 0x004b42c0, 0x004228f0) |
| rva-lint | OK, NEW 0 (741 allowlisted) |
| VS2022 exe | links (both builds every step); BINDINGS.tsv from the audio plan regenerated (bindings --profile audio, no --step); raceload bindings not run (rule 14) |
| PROVISIONAL.tsv duplicate keys | `git show HEAD:re/match/PROVISIONAL.tsv | cut -f1 | sort | uniq -d` empty |
| C4 counts | byte-matched bodies newly bound: 0x00418990, 0x0041b450, 0x0041ad60 (linked), 0x004721e0, 0x004721b0, 0x00472150, 0x004075a0, 0x005b7750, 0x005b7a90, 0x005c7330, 0x0041efc0, 0x005b0df0, 0x005b11f0 (match); replay-C4 0x005b09c0; admitted 2; provisional 3 |
| frida folders | 2 before, 17 new after; none from this row (no Frida harness run here), none deleted |

## 5. Merged on this branch

orch/RACE-TICK-SRC-AUDIO-62 @ b69cbb4af, e23a7be4f, 73eaa5470; orch/RACE-TICK-SRC-FRAME-62 @ 410ad5e9e, 342431055 (PROVISIONAL.tsv
conflicts resolved as a union, one row per RVA, 0x005c7330's row dropped per 73eaa5470).

## 6. Left

- 0x0041eaa0 boot stand-in (this stop) and the other boot stand-ins of Match/PortTop_00402750.cpp with C4 match sources
  (0x0041bec0, 0x0041cb10, 0x0041d6e0, 0x0041def0, 0x0041c100, 0x0041db90, 0x0041a1e0, 0x00418980): none has an exe body yet.
- L0 hand-off #2: orch/RACE-TICK-SRC-00401DA0 @ 53a633142 (0x00401da0, raceframe), not merged yet.
- 0x00404320 needs a source / replay row.
