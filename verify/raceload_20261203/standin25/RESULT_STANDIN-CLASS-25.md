# RESULT STANDIN-CLASS-25 (run 63)

not met: no arm has run with the new sub-knobs on, so placeholders on path stay 41 (RFWAD) / 42 (RFWA) for now. The boot
and piz FS matched bodies are bound and selectable (default OFF). The RW core and hand menu classes are listed, not
bound (reasons below).

state: reboot happened 12:41:25. Commit 68da2f726 = profile standin25 + selectors, VS2022 build OK, match.py / relocheck
11/11. Running after the reboot: binder selftest --applied, object build, ddkobj check. Worktree
.worktrees\STANDIN-CLASS-25 locked. Branch orch/STANDIN-CLASS-25, cut from 1bd70d44b.

## 1. Input
List: verify/raceload_20261203/placeholders/PLACEHOLDERS_followup.tsv section C @ b785429ad (on main = 1bd70d44b).
Out of scope (brief item 4): printf 0x004a2cbd and acos 0x004a3384 (LIB-ROUTE-166).

## 2. What was bound (profile standin25, data only: re/tools/bind/state/standin25/{profile.json,roots.txt,rules.tsv})
profile.json is generated from the gates profile by verify/raceload_20261203/standin25/mkprof_standin25.py (full closure,
own stop file Match/PortTop_StandinStops.cpp, no stops planned). Roots: 0x00403640, 0x004924f0, 0x004960e0, 0x004b6540,
0x00495280, 0x004952f0, 0x004b68f0. Plan: plan_listing_2.txt (written before the alias, so it still shows 0x004924f0
as a bind; after the alias the closure is bind 10, reuse 12, stop 0).

| rva | source | exe body | selector |
|---|---|---|---|
| 0x00403640 | re/match/s01/raw/00403640.c | PortTop_Bound_00403640 (C unit, cpp-unclean C2660) | MASHED_OT_SC25_BOOT=1, Match/PortTop_00402750_Pieces.cpp PortTop_Piece_00403640 |
| 0x004960e0 | re/match/s16/004960e0.c | PortTop_Bound_004960e0 | MASHED_OT_SC25_BOOT=1, Match/PortTop_00499820.cpp PortTop_StandIn_004960e0 |
| 0x004924f0 | re/match/topm01/004924f0.c | alias DataZeroFill (Boot/SubsystemInit.cpp:221, samesrc; no second copy) | existing: MASHED_OT_RACELOAD=1 already runs it (PortTop_00492370.cpp PortTop_StandIn_004924f0), so every race-load arm runs the matched body today |
| 0x004b6540 | re/match/s18/004b6540.c | PortTop_Bound_004b6540 | MASHED_OT_SC25_PIZ=1, PortTop_PizFs_Init_004b6540 |
| 0x00495280 | re/match/s16/00495280.c | PortTop_Bound_00495280 | MASHED_OT_SC25_PIZ=1, PortTop_PizFs_Mount_00495280 |
| 0x004952f0 | re/match/s16/004952f0.c | PortTop_Bound_004952f0 (C unit, cpp-unclean C2660) | MASHED_OT_SC25_PIZ=1, PortTop_PizFs_Unmount_004952f0 |
| 0x004b68f0 | re/match/s18/004b68f0.c | PortTop_Bound_004b68f0 | MASHED_OT_SC25_PIZ=1, PortTop_PizFs_EntryLength_004b68f0 |
Closure bodies bound with them: 0x00402b70, 0x004034a0, 0x00498be0, 0x004b65c0 (BINDINGS.tsv +4, no other row changed).
Extern-guard step: re/match/s01/004034a0.c (3) and re/match/s01/raw/00403640.c (1) put under MATCH_PORT; both stay
BYTE-IDENTICAL. rsp +13 (the 10 wrappers and the stop file, with 0x00403640 / 0x004952f0 as .c), allowlist +2.
Rule 9: match.py --bytes BYTE-IDENTICAL and relocheck OK for all 11 sources the exe now includes
(match_relocheck.txt): 11 match, 0 replay-C4.

## 3. Left, with reasons
Boot:
- 0x00496e40 PCVS_Init: its closure registers callback pointers 0x00496e00 / 0x00496e20 (re/match/s16/00496e40.c:46/:50),
  which have no source (plan_listing_1.txt: stop). Needs those two sourced first.
- 0x00495350 HardwareShowIntroVideo: closure stops 0x00493fd0 (C2) and 0x004944c0 (C2), no matched body.
- 0x00428390: the matched body already runs (Orig_00428390). What is left is the hand piece 5 after it
  (HandTop_InitFrontendAssets: fonts, settings, save restore, nav init), which the hand menu 0x0043dfd0 still reads.
  Not removable while 0x0043dfd0 is a hand stand-in.
- 0x0047b9b0: the matched body is linked and runs under MASHED_OT_BOOT_LUA=1 on the RW core frame route
  (PortTop_0045bae0.cpp:65-80). Its blocker 0x00430250 is bound on orch/RACE-BIND-63 (Match/PortTop_00430250.cpp), so
  switching the arm stack to BOOT_LUA is the stack worker's step, not a binding here.
Piz FS: bound behind MASHED_OT_SC25_PIZ. [UNCERTAIN] (UNCERTAIN_REGISTER.md): with the knob on, the exe piz reader mounts
nothing, so PortTop_PizFs_Find finds no entry for matched loaders that still read through the exe reader. That is the
REPLAY-RWFS-DEVICE-ROUTE move (RW file opens 0x004cc230 to the RtFS + piz: device route). The two rows must land together
before the knob can go into the arm stack. Today the frame route already runs the original mount / unmount chains
(0x004b6570, 0x004b67a0, 0x004b6640) beside the exe reader (Pieces.cpp RACE-PIZ-DEVICE).
RW core (L-124, no source above 90%, not raised here):
- 0x004dd140 Direct3DCreate9: c4=match import thunk, not bound in this commit (it is an RW-core define at
  RwCore/RwCore_004c7a70.cpp:33, owned by the RW core TU, not a binder root).
- below 90%: 0x005cb2a0 15.6%, 0x004ccef0 0.0%, 0x004dcf90 2.4%, 0x004dcff0 7.0%, 0x004dd050 4.8%, 0x004dd0b0 1.7%.
- no source: 0x004cca80, 0x004ccf00, 0x004cfdd0, 0x005cb404.
Hand menu / frame:
- 0x0043dfd0: PROVISIONAL 17.7%, L-168 (raise the match first).
- 0x00496530 input globals and the hand session: the change is in the frame selectors MatchS15_00492d20.cpp:12 and
  PortTop_00492370.cpp:294-295, which the race-frame stack edits. Left for orch/RACE-BIND-63 so the stack has one owner.

## 4. Checks
- VS2022 build on 68da2f726 (worktree, incremental, not evidence): OK.
- match.py --bytes / relocheck: 11 of 11 (match_relocheck.txt).
- binder selftest --applied: see section 5.
- object build + ddkobj check: see section 5.
- knob boot / self-test / arms: see section 5.
