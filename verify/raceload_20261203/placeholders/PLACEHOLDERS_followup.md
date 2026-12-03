# PLACEHOLDERS-RFWA-62 follow-up (L0, 2026-12-03): the after-anchor rows, the hand session, the run-63 list

Table: `PLACEHOLDERS_followup.tsv` (section A = after-anchor rows, section C = the 25 hand stand-ins). Same clean object
build of 5808ab292 (exe sha256 8368c8c0...). New runs here: one exe census (RO_RFWA-g1, counters on GameFlow_RequestRace /
MenuLaunchRace / GameFlow_Update / PortTop_HandFrameGameFlow) and one ref1-recipe original run with a write watch on the input
globals (pi1: `--watch 0x007f1044,0x007f1504 --watch-from install`, run with
verify/raceload_20261203/simret62/run_orig.py of orch/REPLAY-SIMRETURN-COMPARE-62, data under
D:/MashedWT/REPLAY-SIMRETURN-COMPARE-62_data/orig/pi1). match.py / relocheck on 0x004ccef0 and 0x005cb2a0 (MASHED_MATCH_MAIN =
the main checkout, read-only).

**Correction to PLACEHOLDERS_RFWA.tsv:** the row "0x0043dfd0 (input-globals part)" is 0x00496530. The original writes
0x007f1044 / 0x007f1504 from 0x00496530 (pcs 0x00496552 / 0x00496568, every tick from tick 0, 999 hits each until the 2000-hit
cap at tick 749; pi1), reached through 0x00492d20 -> 0x004967e0. With that, the RFWA split is A 45, B 0, C 1, no ref1 class 4
(3 harness rows, the hand session); N stays 50. The TSV is regenerated with the corrected row (its ref1 column still reads
"not in a ref1 census": the class comes from the watch, not a census).

## A. The six rows after the race anchor

| rva | real body | size | to switch it in | open row |
|---|---|---|---|---|
| 0x005cb2a0 | source_not_c4 15.6% (s28 source, relocheck OK, 384/405 B differ) | 355 B | source work or a lift, then the define at RwCore_004c7a70.cpp:38 | none |
| 0x004cca80 | no_source (C1) | 286 B | new source or lift, then 3 defines (RwCore_004c32b0.cpp:27, RwCore_004d7ca0.cpp:9, RwCore_004d7de0.cpp:9) | none |
| 0x004ccef0 | source_not_c4 0.0% (DDK tail jmp vs call/add/ret) | 14 B | a non-tail-call lever, then RwCore_004cce20.cpp:10 + PortTop_005aea60.cpp:11; the hand body uses std::malloc (VS2022 heap), not CRT malloc 0x004a45fb | none |
| 0x00496530 (input globals) | bound: C4 100%, PortTop_Bound_00496530 linked; caller 0x004967e0 PROVISIONAL 98.8%, linked | 687 B (+284 B) | selector MatchS15_00492d20.cpp:12 to the linked 0x004967e0 body, replay input seam at the device read 0x00495fe0, rebind the named stop 0x004957a0 (C4, exe body exists) in PortTop_00496530.cpp, drop PortTop_00492370.cpp:294 | none |
| hand session | none needed: no original counterpart; runtime no-op | - | remove the call at PortTop_00492370.cpp:295 on the ORIG_TOP path | none |
| 0x00487de0 | bound: C4 100%, relocheck OK, linked | 12 B | renderframe unclean_reuse (cpp_unclean.txt:25: C2660, 00487de0.c:28 declares FUN_00487d70(void), :33 passes &DAT_00703050) | RACE-BIND-62-B |

## B. The hand session

- **What the original runs at that point: nothing.** The main loop 0x00492290 calls 0x004929d0, 0x00492d20, 0x00492d30,
  0x00492e90, 0x004926c0, 0x00493480 (re/match/s15/00492290.c:37-45). The exe runs the hand session inside its wrapper of
  0x00492d30, after the matched Orig_00492d30 returns and before the render (Match/PortTop_00492370.cpp:285-298). The race frame
  is inside 0x00492d30 itself (00492d30.c:72 / :90, cases 3 / 6 call 0x004111c0(0x32)); on ref1 the first post-anchor 0x004111c0
  call returns to 0x00492d8a, inside 0x00492d30 (REPLAY-SIMRETURN-COMPARE-62, s1).
- **What the hand session does on RFWA: nothing.** PortTop_HandFrameGameFlow -> HandTop_FrameGameFlow ->
  mashed_re::Race::GameFlow_Update(0.016f) (exe_main.cpp:11150-11155). g_mode leaves Frontend only through GameFlow_RequestRace
  (Race/GameFlow.cpp:365; InRace only from LoadingRace, :404), whose one caller is the hand menu's MenuLaunchRace
  (exe_main.cpp:2500). Census RO_RFWA-g1: GameFlow_Update 301 calls, GameFlow_RequestRace 0, MenuLaunchRace 0, so every call
  takes `case Frontend: break` (:398-399).
- **It replaces no original function.** The frame flow under 0x00492d30 is already the original's: 11 callees, 10 bound to exe
  bodies (0x004030d0, 0x004111c0 via the race-frame selector, 0x0042b930, 0x0043d7c0, 0x0045b350, 0x004671a0, 0x004950b0,
  0x00496920, 0x00498860, 0x005c9d00; PortTop_00492d30.cpp:24-37), 1 hand stand-in (0x0043dfd0, PROVISIONAL 17.7%, 10,938 B).
- **Binding:** none new for the session: drop its call on the ORIG_TOP path. The hand pieces that do stand in for original frame
  code are 0x0043dfd0 (the hand menu, case 4 and the default arm of 0x00492d30) and the input globals (0x00496530 via 0x004967e0
  under 0x00492d20, section A).
- [UNCERTAIN] removing the call is behaviour-neutral on RFWA only while nothing calls GameFlow_RequestRace; the census shows 0
  calls on this arm, not on every path.

## C. The 25 hand stand-ins before the anchor (run-63 list)

| class | rows | rva |
|---|---|---|
| boot pieces | 7 | 0x00496e40, 0x00495350, 0x00403640, 0x00428390 (hand addition after the matched body), 0x004924f0, 0x004960e0, 0x0047b9b0 (L-114 Lua runner; body linked) |
| piz FS | 4 | 0x004b6540, 0x00495280, 0x004952f0, 0x004b68f0 (all c4=match, unlinked); related to REPLAY-RWFS-DEVICE-ROUTE, not named in it |
| RW core hand bodies | 11 | 0x005cb2a0, 0x004cca80, 0x004ccef0, 0x004ccf00, 0x004cfdd0, 0x004dcf90, 0x004dcff0, 0x004dd050, 0x004dd0b0, 0x005cb404, 0x004dd140 |
| hand menu / frame | 3 | 0x0043dfd0 (L-168), 0x00496530 input globals, the hand session |

Covered by open rows: the piz FS group is related to REPLAY-RWFS-DEVICE-ROUTE (not named in its title). None of the 25 is the
D110 path: RACE-BIND-62-B covers 0x0040d110 (a count-only row, not hand) and 0x00487de0 (section A).

Raw: sha256 in RAW_SHA256_followup.txt.
