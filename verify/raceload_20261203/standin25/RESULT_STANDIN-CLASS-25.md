# RESULT STANDIN-CLASS-25 (run 63)

not met: no arm has run with the new sub-knobs on, so placeholders on path stay 41 (RFWAD) / 42 (RFWA) for now. The boot
and piz FS matched bodies are bound and selectable (default OFF). The RW core and hand menu classes are listed, not
bound (reasons below).

state: done for this pass (13:20). Reboot at 12:41:25 is behind us. Binding 68da2f726, checks in section 4 all green.
Worktree .worktrees\STANDIN-CLASS-25 locked until merge. Branch orch/STANDIN-CLASS-25, cut from 1bd70d44b.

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

## 4. Checks (all on the worktree tree of 68da2f726 / 6540e2c48, incremental builds, not score evidence)
- VS2022 build: OK (exe sha256 5e25f1fb6c71...0188).
- match.py --bytes / relocheck: 11 of 11 BYTE-IDENTICAL + OK (match_relocheck.txt).
- binder selftest --applied: PASS, every profile; standin25 roots 7: plan IDENTICAL (bind 10 reuse 12 stop 0), wrappers
  and stops IDENTICAL (selftest_applied.txt).
- object build (MASHED_DDKOBJ=1) + ddkobj check: IDENTICAL 2786/2966 (head 2777/2957: +9 = the 10 new units minus
  0x004034a0), DIFFERENT 127 (head 127, same list, none of ours), not-in-map 53, units linked 2798/3128, refusals 20
  (head 19, +1 = re/match/s01/004034a0.c fail:static-global-unmapped: that unit keeps its VS2022 body), fn-addr refs ok 66
  bad 0 (ddkobj_summary.json, ddkobj_summary_line.txt; object exe sha256 48286d576be0...00e8). No IDENTICAL unit lost.
  Listed unit -> 100% neighbour fallback pairs: none (PROVISIONAL.tsv and ADMITTED.tsv unchanged; duplicate rvas: none).
- Menu walk / knob boot (capflake_runs.py OFF@dflt ON@dflt OFF@dflt ON@dflt, object exe, root
  D:/MashedWT/STANDIN-CLASS-25_root, data D:/MashedWT/STANDIN-CLASS-25_data/runs.tsv): 4 of 4 rc 0, all four runs give the
  head's 12-hash list (the reference list of bind62/menuwalk_runs.tsv, 60 rows). Captures unchanged ON against OFF: the
  sub-knobs default OFF, nothing changes on either path.
- Code-trap self-test (in the knob boot below): PASS, 392/392 pages, OT_CODEPTR self-test 0 of 415 failed.
- Exploratory knob boot, MASHED_ORIG_TOP=1 MASHED_OT_SC25_BOOT=1 on the librw knob path (information only, not score,
  D:/MashedWT/STANDIN-CLASS-25_data/sc25_boot_on.log): the boot reaches "Calling BackBuffRasterOpen" (the matched
  0x00403640 -> 0x004034a0) and the code trap reports execute-null via "call eax", return mashed_re_ddk.exe+0x2A2ADE. On
  the librw path the matched raster open calls a slot the hand piece 4 fills (B15 bridge / RwGlobals). So the BOOT knob
  is for the RW core frame route only. Its first race-load arm with MASHED_RWC_CORE + MASHED_RWC_FRAME + the ROAUDINIT
  knobs is the next step (not run here).
- Frida: 0 folders made by this row (knob_boot / capflake do not use frida). 10 new frida-<hash> folders appeared in
  %LOCALAPPDATA%\Temp during the row from other sessions, so none were deleted.
- No G-CTRL / B (top-down row). No scored arm. No P4 line.

## 5. Placeholders on path
Unchanged at 41 (RFWAD) / 42 (RFWA) on the default arm stacks: the bodies are bound but selected only by
MASHED_OT_SC25_BOOT / MASHED_OT_SC25_PIZ (default OFF). 0x004924f0 already runs its matched body on every race-load arm
(MASHED_OT_RACELOAD=1), so the census can drop it now: expected -1 on re-census. Expected once the knobs go into the
stack: up to -6 more (0x00403640, 0x004960e0 boot, 4 piz FS), after a clean RW-core race-load arm with each knob on, and
the piz knob after REPLAY-RWFS-DEVICE-ROUTE.

## 6. SC25_BOOT arm pair (L0 measurement, 18:06, STOP REPORT, not a score)
exe: D:/MashedWT/RACE-BIND-62_data/exes/ddk_clean_0956d7845.exe = object build of 0956d7845, clean build (git archive),
sha256 70cf973884ae3da6bd80ac13cc5231eb84131f48652b5022d494c9e42bc49f68. Stack RFWAD (OFF) and RFWADSC25 = @RFWAD +
MASHED_OT_SC25_BOOT=1 (ON, verify/savelink_20261023/stacks/RFWADSC25.txt @ 0065aa055). Both: trap mode 1, ROAUDINIT
knobs, RW core frame route, root D:/MashedWT/STANDIN-CLASS-25_root. placeholders on path: 43
(verify/raceload_20261203/placeholders/PLACEHOLDERS_RFWAD.tsv on orch/RACE-BIND-63 @ fc5521564, last changed a8c9e6566).
own-image data pages executable: no (execute-exe-data trap self-test PASS in both logs).

Rule 56a (pair_screens.txt): \\.\DISPLAY5 1920x1080 the only screen before and after each run (18:06:34 / 18:06:52 /
18:06:53 / 18:07:05).

| item | RO_RFWAD-a1 (OFF) | RO_RFWADSC25-a1 (ON) |
|---|---|---|
| code trap | mode 1, self-test PASS 7 of 7, CODEPTR 0 of 415 failed | same |
| race anchor | reached, tick 300 | not reached |
| stop / trap lines | 1: [OT_TIMER] STOP, original 0x005B1260, return exe 0x000840F9 (as the head) | trap at boot: execute-null via "call eax", ret exe+0x2A2ADE |
| port words (ckpt00..ckpt100) | 0x00911f80 0x12, 0x00911f8c 0x3c, 0x00616028 0x280, 0x007d40b0 0x780 | no checkpoint written (trap before tick 1) |
| port gate 0x007d40b0 = 0x780 | pass | not measurable |

The ON trap: exe+0x2A2ADE = PortTop_Bound_004034a0 + 0x3e (mashed_re_ddk.map of the clean build), the matched
0x004034a0 called by the matched 0x00403640 at "Calling BackBuffRasterOpen". ecx = 0x00428660 = s_fakeDev
(PortTop_00402750_Pieces.cpp): [0x00771a0c] holds the stand-in device of 0x004caea0 (PortTop_StandIn04E_004caea0, no
source), whose vtable fills only slot +0xe4. 0x004034a0's first device call is GetDeviceCaps through +0x1c on
[0x00771a0c] (re/match/s01/004034a0.c:82), a NULL slot. Caller chain: 0x00402750 -> 0x00403640 -> 0x004034a0 ->
[[0x00771a0c]+0x1c].

Verdict: SC25_BOOT is not a P4 candidate yet. Its blocker is 0x004caea0 (no source): on the RW core route [0x00771a0c]
must hold the real D3D9 device before 0x00403640 runs. The OFF arm is unchanged against the head (same stop), so the
merged binding changes nothing at default.
Records: pair_stops.txt, portwords_pair.txt, pair_screens.txt, RAW_SHA256_pair.txt (raw under D:/MashedWT/STANDIN-CLASS-25_data/arms).
