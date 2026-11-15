# RESULT PORT-TOP-BODY-43DFD0 (run 49, row PORT-TOP-BODY-43DFD0-AV): GREEN on the PREREG legs, one named deviation

Worker cmwi79ed70xzpp015uhkkexpo (claude3, Opus 5.5), continuing cmwi62bwt0thpp015uvnmxgzy. Parent cmwi60pou0t0tp015o0rupyr6.
Branch `orch/PORT-TOP-BODY-43DFD0`, restacked on orch/integration **38a6f3ae5** (merge 2c280e8c2, which carries the
RWC-FRAME-BOOT-AV fix ce227be22). Top-down row: no G-CTRL, no B, no 12 x 4 captures. Run 48 and run 47 sections below are
kept as they were. Arm driver: `run49.sh` (legs self, frame, ro, orig, walk, frameT, origi, count), under `test-slot`
with `mashed_lock.py run` inside. Every arm ran on this PC (no `[test-hub]` line in the batch logs).

## Verdict (run 49)

**GREEN on every PREREG pass leg, with one deviation named.** The frame-route leg passes only with `MASHED_OT_TIMER=1`
added to the PREREG env (see section 2).
- Self-test (L-165 (a), the call now after MainLoopInit): **returned with no fault on both builds** (`code=00000000`,
  0 stub calls). This wrapper prints `returned`, not `PASS`, for a clean SEH-guarded call.
- Frame route: the body drives `DAT_0067eca4` 1 -> 2 -> 3 on both builds and makes the calls the ladder stand-in skipped
  (Frida counts). Exit 0x5257F001 after present 120.
- Replay pair against og1: the same NEW-block result as run 48 (`newblocks_pair.txt` byte-identical, sha256 65ee0fac...).
  The first NEW block at or before record 17, `0x0067f000`@16, is named with its writer on the original side. The exe
  never writes it before the warp.
- Walk: OFFT x2 equal to each other and to run 48's OFF list. ONT reaches the title capture and stops after it, because
  of how the nav-demo harness works. That is recorded as the knob's behaviour: the PREREG makes no P1 claim for ON.
- Bar for 0x0043dfd0: `match.py` 19.2% now (regs 31.7%, ops 59.1%) against the listed 17.7 in PROVISIONAL.tsv:23, so it is
  not worse. Provisional, never C4.

## Builds and the object-build check (38a6f3ae5 + this branch)

- Built by the predecessor after the L-165 (a) edits (sources 15:32, exe 15:42, object build and check 15:52;
  `build_vs_r49.log` / `build_ddk_r49.log` "Build OK"). Not rebuilt here: the edits are older than both builds, and
  e9cba4827 commits exactly those edits.
  mashed_re.exe `de82438c75cc15d700b78177c58de499e540c099f5d7cd6c2f5f48d27375f948`, mashed_re_ddk.exe
  `4091f8c28283a4369a8a179b3686186845472201941d47a5002c6144116aebd5`.
- `ddkobj_summary.json`: IDENTICAL **1569/1615**, DIFFERENT 31, not-in-map 15, units linked 1547/1756, refusals 9
  (externalized-static-register-convention 5, wrapper-redefines-globals 4). Base 38a6f3ae5 per INTEGRATION_LOG
  (RWC-FRAME-BOOT-AV, 2026-11-15 07:50): DIFFERENT 28. The difference is exactly this branch's three classified rows
  (0x0042aa00 admitted, 0x00432b30 and 0x0043d2a0 provisional; run 48 table). No new DIFFERENT row.

## 0. Self-test after MainLoopInit (L-165 (a))

`MASHED_ORIG_TOP=1 MASHED_DET_FRAMES=600 MASHED_PROV_43DFD0_SELFTEST=1`. The call is in `PortTop_MainLoopInit`
(Match/PortTop_00492370.cpp), after `0x00492770 MainLoopInit returned 1`.

| arm | build | result |
|---|---|---|
| selftest49 | VS | rc 0 after 600 frames. `self-test returned code=00000000 at=00000000 (exe+0x0) DAT_00771a0c=003a85a8 stub calls=0 distinct stubs=0 of 10` |
| ddk_selftest49 | object | rc 0 after 600 frames. Same line, `DAT_00771a0c=003a65a8` |

`DAT_00771a0c` is now the 0x004caea0 stand-in device (non-zero). In run 48, at WinMain, it was 0.

## 1. Frame route (`MASHED_ORIG_TOP=1 MASHED_RWC_CORE=1 MASHED_RWC_FRAME=1 MASHED_RWC_FRAME_N=120`)

| arm | build | extra env | result |
|---|---|---|---|
| vs_frameN49 / ddk_frameN49 | VS / object | none | exit 0x5257F001 after present 120 (the RWC-FRAME-BOOT-AV AV is gone) |
| vs_b43N49 / ddk_b43N49 | VS / object | `MASHED_PROV_43DFD0=1` | exit 0x5257F001 after present 120. `DAT_0067eca4` stays 1: `DAT_007f1004` reads 0.000000 at every logged call, so `DAT_0067eca8 + (int)(DAT_007f1004 * _DAT_005cc9fc)` (0x0043e0a7) never moves |
| vs_frameNT49 / ddk_frameNT49 | VS / object | `MASHED_OT_TIMER=1` | exit 0x5257F001 after present 120 |
| vs_b43NT49 / ddk_b43NT49 | VS / object | `MASHED_OT_TIMER=1 MASHED_PROV_43DFD0=1` | exit 0x5257F001 after present 120. **`DAT_0067eca4` 1 -> 2 at call 17 (`DAT_0067eca8` 240 -> 255), 2 -> 3 at call 49**, `DAT_007f1004` 0.016667 from call 2, on both builds |
| count_vs / count_ddk (`catch_av.py`, `CATCH_COUNT`) | VS / object | as b43NT49 | Frida counts at process exit: `Prov_0043d2a0` (0x0043d2a0) **1 call, 1 from `ProvBody_0043dfd0`**. `MenuAnimTickTwin` (0x004325c0) **98, all 98 from the body**. Body 115. Same on both builds |

- **Deviation from the PREREG env:** the PREREG frame-route arms did not list `MASHED_OT_TIMER=1`. Without it the body
  runs but the ladder does not advance. With it (RO-BIND-TIMER, default OFF: 0x00493480 runs its matched exe body and
  writes the clock globals, `[OT_TIMER] ... checks failed 0`), the body drives the ladder exactly as in the replay arm
  (calls 17 and 49 there too).
- The counts agree with the source path (`re/match/s08/0043dfd0.c:317-329`). Phase 1 -> 2 stores 2 and calls
  `FUN_0043d2a0(DAT_0067ecac, 0)` once (`DAT_0067ecac` 22). Phase 2 calls `FUN_004325c0` on each call. The 98 =
  calls 18..49 (32) plus one per later call from `:450`. That split is read from the source and was not counted
  per site.
- Stand-ins at call 60 (all four knob-ON frame arms and RO_B43IMG-b43on): `FUN_00494f30` 59, `thunk_FUN_00494480` 59.
  The other 8 are 0, and so are the six 0x0040acd0 callee stand-ins. The ONT walk adds `FUN_004098b0` = 1 (raw-source
  stand-in, reason in `gen_wrapper.py`).

## 2. Replay pair against og1 (object build, `A4_RO_CKPT=0,1,16,17,18,299,301,600`, `A4_RO_WATCH=0x0067f0b8`)

| arm | result |
|---|---|
| RO_ROIMG-b43off | `[TRACE] self-test PASS (0 of 38843)`, `[REPLAY] self-test PASS (0 of 666)`. Watch: 2 hits, both at tick 300 (rec 300), value 0, eip 0x001c0f61 = `PinNorm+0x71` (PortTop_Replay.obj, the warp normalisation), bt `_PortTop_Replay_00493390+0x145` |
| RO_B43IMG-b43on | both self-tests PASS. Body ladder 1 -> 2 at call 17, 2 -> 3 at call 49. Watch: **the same 2 hits only** (watch.jsonl byte-identical to the off arm) |
| og1w49 (original, og1 recipe + `--watch 0x0067f0b8`) | rc 0, 600 records, 23 ckpts. Watch armed at the race anchor (after the warp): 0 hits. Re-run below |
| og1wi49 (+ `--watch-from install`) | rc 0, 600 records. **One write: tick 16 (rec 16), value 0x1, eip 0x0042e6c5**, main thread. Value at the warp re-arm: 0x1 |

- NEW blocks (`detorig_ticks.py`, masks warp_normalize + replay_masks): off 629, first `0x00898c00`@17. On 630, first
  `0x0067f000`@16. Body blocks 0x0067ec00 / 0x0067e800 / 0x007d6000 not NEW in either arm. 0x00898c00 NEW only off,
  0x00898800 NEW on from record 300 (the warp). This is the run 48 result unchanged.
- **Writer of 0x0067f0b8 on the original side:** the instruction before eip 0x0042e6c5 is
  `0x0042e6bf mov dword ptr [0x67f0b8], edx`, after `0x0042e6b3 mov edx, [0x67f0b8]`, `0x0042e6b9 test dl, 1`,
  `0x0042e6bc jne 0x42e6c5`, `0x0042e6be inc edx` (capstone over `MASHED.exe.unpatched`). 0x0042e6bf lies in 0x0042e5b0
  (hooks.csv `MenuChromeShellB`, no row between 0x0042e5b0 and 0x0042e700). That is the `++` form of
  `re/match/s07/0042e5b0.c:81`.
- **The exe writes 0x0067f0b8 at no tick before the warp in either arm.** So the block's first difference at record 16
  is a write the exe does not make, not a wrong value from the body.
- [UNCERTAIN] the caller of 0x0042e5b0 at tick 16 in the original. The watch backtrace is `0x134efe70|0x0042e6c5`, and
  0x134efe70 is outside the image. The source says 0x0043c5b0 (`re/match/s08/0043c5b0.c:118`, frontend render, when
  2 <= `DAT_0067eca4` < 5), which the exe compiles only under `MASHED_RWC_CORE` (0 `[RWC_CORE]` lines in the replay arm,
  run 48). Test: a write watch with `--watch-mode w` plus an ebp-chain backtrace that resolves the frame, or an
  original-side Interceptor on 0x0042e5b0 for ticks 15..17 (low rate) logging its return address.

## 3. Menu walk (VS, `walk.py`, nav demo, 300 s cap per run)

| run | spec | rc | captures |
|---|---|---|---|
| walk_r01 / r02 | OFFT (knob off, `MASHED_OT_TIMER=1`) | 0 / 0 | 12 of 12, equal to each other **and to run 48's OFF list** (walk3/walk.tsv) |
| walk_r03 / r04 | ONT (`MASHED_PROV_43DFD0=1 MASHED_OT_TIMER=1`) | 1 / 1 (cap) | capture 1 (`01_title`) equal to OFF, 2..12 not written |

- Under ONT the body drives `DAT_0067eca4` 1 -> 2 -> 3 (calls 17, 49) and stays at 3 for the rest of the run (no later
  phase line; the logger prints every phase change up to 32). In run 48, without the timer, it stayed at 1.
- Where the nav demo stops: `RunNavDemoStep` (exe_main.cpp:1567) step 2 waits for `g_frontend_phase == 3 && g_modal_step == 0`
  (exe_main.cpp:1583). `g_frontend_phase` is a plain exe variable (exe_main.cpp:654) that the hand frontend sets
  (exe_main.cpp:2515-2537). It is not `DAT_0067eca4`. Steps 3+ read `Nav_ScreenId` / `Nav_Cursor`, which are hand-menu
  state too. Under the knob the hand menu does not run (PREREG), so the demo cannot get past step 2. [UNCERTAIN] read from
  source. Test: log `g_frontend_phase` per frame under ONT, or a knob-path nav driver keyed on the original globals
  (proposed row below).

## Proposed rows

1. **NAVDEMO-KNOBPATH:** a nav-demo driver for the knob path that steps on the original's globals (`DAT_0067eca4`, the
   menu screen and cursor globals the body writes) instead of the hand `g_frontend_phase` / `Nav_*`, so the ON walk can
   be compared past the title.
2. **RO-67F0B8-CALLER:** name the original's caller of 0x0042e5b0 at tick 16 (test above). The exe side needs the RW-core
   frontend render (0x0043c5b0) on the replay route, or a replay arm on the frame route, before 0x0067f0b8 can match.
3. PREREG follow-up: knob-ON frame arms take `MASHED_OT_TIMER=1`. Without it `DAT_007f1004` is 0 on the frame route.

## Tool changes (this run)

- `run49.sh` (new): the run 49 legs.
- `b43_arms.sh`: `B43D` overrides the data folder, and a new `orig` mode runs the og1 recipe (`oraclegate/og_arms.sh orig`)
  on `D:\MashedWT\RO-ORACLE-GATE_root` with this row's lock label. Its continuation backslashes were joined into one
  line by a heredoc edit, with no change to its behaviour.
- `catch_av.py`: `CATCH_COUNT=<map syms>` counts calls (Interceptor, low-rate functions only), and `CATCH_CALLER=<sym>`
  counts the calls whose return address lies in that symbol. Counts are sent at process exit.

## Raw files run 49 (D:/MashedWT/PORT-TOP-BODY-43DFD0_data/r49)

| file | sha256 |
|---|---|
| selftest49.log | 8f5e1611ac0591f3fa6edf7465078836e1a20c7bd58d8f5be72141edd9d94408 |
| ddk_selftest49.log | 5dc00bc89c95ee3c89d06ec316980b8fcd3397356e54f828e4efb9b9a13a6fde |
| vs_frameN49.log | f20e3f0fb6872511aee4840bf1de8f2754ad3f4173cb7bac63dac16df34db6b2 |
| vs_b43N49.log | ae95bd0d2c51c6086e81312d8c765d2852d2fa7101af169ba434c3fd2196b064 |
| ddk_frameN49.log | 05c2528dfdb201d7355740866c59be53cb89158be458068cafd7f104e5064363 |
| ddk_b43N49.log | 51aca755fa41f573f3008e655f7412c9141fb5cee23cd6b3bd23b7fb27796d92 |
| vs_frameNT49.log | a859ee3229bae9f7ffd477d7ac54fa80464f48c4a130f2eaa9347ca4ea9bfcb6 |
| vs_b43NT49.log | c16090754c28a61dd1188222e57a6152ad68e8b55ec7a3ee24c659bf0ff7a548 |
| ddk_frameNT49.log | fe31a1f20fef85c1a00f13ab3baa9c79724721ce6bebc3bb779e8231682e23c5 |
| ddk_b43NT49.log | e67e6fe5d2ac8b0008be2555a24cbba55023dd02074a5aec0aaa901bcb809477 |
| count_vs_b43NT49.json / .out | 8b22bea73b77b407d741442c7c03af401095f8ab8fe8ef2ee05f50ac23bbc337 / 4d18958fbf39ee5ed515d2cc01d510bdb1de0ce892709b0b1fe4e1a2b52350fb |
| count_ddk_b43NT49.json / .out | a16169e0cca17cd196d771031d776802aa20b649166d186b19b90bf7870c3ed4 / 0cda2c0ff657957e4bd5a3b6ba8e44d72112455253b015803df0fa54f3865d33 |
| RO_ROIMG-b43off.log | 2c82a24b1fd32f80a10aaeb8018eb4f4ae7fe0b48c68c482b79f2644cff0c5c2 |
| RO_B43IMG-b43on.log | dc9b1d1f32e54dfd7dfe9eb2c4a40deb9a89ecdf1033552b03ae6b35d995c27f |
| RO_ROIMG-b43off/watch.jsonl = RO_B43IMG-b43on/watch.jsonl | cd45645f265bb460680463ce15a6df84e9fc07231245444776e97f6864536d89 |
| og1w49.log | befdc8baa284bae3d25b9f9c3310d79102e4168adf37b1b9ce8e0ad7be9ebb89 |
| og1wi49.log | fa2cefdf13b6b56a9d39f5001cf2ab5fdf754239be43713d97a81df8e46d88e0 |
| og1wi49/watch.jsonl | 1966f850488f112360766a80b95347c480106d09579dc3beaaf72e23c10f2044 |
| ticks_RO_ROIMG-b43off.json | 71d8002f7b451303c8a036125e4e5a61e1b1c600fc33db2954eaf901cd271bb3 |
| ticks_RO_B43IMG-b43on.json | 4b0e496ecadbd2e42b6c142ec6edc10bca16d7f48b7ee5b34e3c45565d553ec6 |
| newblocks_pair.txt | 65ee0facf262f3483b62fcc1913d092b5cab3c8188555c4e4aedbe2f491e4cc7 |
| walk49/walk.tsv | 5ceb765ae59d0a5efb7f23664a946b8a5e3fb17fb614c6919285254f50e21db4 |
| run49_batch.txt / run49b_batch.txt / run49c_batch.txt | fcf8857268e5b3478e85f5b568500343f4b541823396def06ce3456715cb0373 / d03eae02496927c57cea99e1196af24c39d280726e21c4b14c45ad4a49e93284 / ef8f3e8431ee6f4f9fc0334ba9a029363b6afccbb8ba68877fff894f07436aeb |

---

# RESULT PORT-TOP-BODY-43DFD0 (run 48, row PORT-TOP-BODY-43DFD0-AV): RED, one leg open

Worker cmwhjoibo01mtp015nkyp9w3q (claude2, Opus 5.5), lead cmwhjm7s5019tp015txdj5koh. Branch `orch/PORT-TOP-BODY-43DFD0`,
restacked on orch/integration **830f22e19** (merge 8b69731d2, PROVISIONAL.tsv and dual_copy_allowlist.txt union-resolved,
disjoint keys). Top-down row: no G-CTRL, no B, no 12 x 4 captures. The run-47 section below is kept as it was.

## Verdict (run 48)

**RED, one leg open, plus one leg blocked on another row.** The knob-ON fault is found and fixed. Knob-ON boots now run 600
frames on both builds, and the PREREG replay pair passes its body-block leg against og1. Open: the
`MASHED_PROV_43DFD0_SELFTEST=1` line names **FAULT** on both builds. The fault site is outside the body's logic: the self-test
runs at WinMain before librw's raster driver exists (below). Blocked: the PREREG frame-route leg (the body drives
`DAT_0067eca4` to 3 on `MASHED_RWC_FRAME`) needs RWC-FRAME-BOOT-AV's fix (orch/RWC-FRAME-BOOT-AV ce227be22, GREEN). This
branch does not carry it, and its frame route still AVs at `RwCore_004c1040` (`nofix_frameN`, below).

**Step 1 (RWC-FRAME-BOOT-AV), named here as the lead asked:** GREEN. On the head without this row the frame route AVs in
`RwCore_004c1040` (read 0x4), called from `RwCore_005c47e0+0x210`. `re/match/s28/005c47e0.c` called `FUN_004c1040()` with
no arguments, where the original pushes edi (0x005c49f5) and edx (0x005c49fd) before the call at 0x005c4a00. Fixed on
orch/RWC-FRAME-BOOT-AV: both frame arms reach present 120 (exit 0x5257F001). Detail:
`verify/rwcframebootav_20261115/RESULT_RWC-FRAME-BOOT-AV.md` on that branch.

## Knob-ON fault site and fix

- `catch_av.py` as committed in run 47 reported three first-chance `OutputDebugString` exceptions (Frida type `system`,
  from `DbgPrintf_004987b0`) and then killed the game before any AV. Fixed: it skips `system` exceptions and reports the
  process exit (code + stack). It also needed the Frida 17 module API.
- Fault (VS, `av_vs_on.json`): **execute at 0x00000000**, `[esp]` = `_Prov_00495080+0x4a`, `s_fakeDev` at `[esp+4]`.
  0x00495080 (`re/match/s16/00495080.c`) calls 0x00494fd0, which calls `(*dev + 0x1c)` (IDirect3DDevice9 slot 7,
  GetDeviceCaps) on `DAT_00771a0c`. On the ORIG_TOP path `DAT_00771a0c` holds the 0x004caea0 stand-in device
  (`Match/PortTop_00402750_Pieces.cpp`, 0x00402750 stores the result there), whose vtable set only slot 57 (+0xe4). Slot 7
  was 0.
- Fix (5baaebccd): stand-in slot 7 = `FakeDevGetDeviceCaps`, which logs and returns D3DERR_INVALIDCALL (0x8876086c). With
  a negative HRESULT, 0x00494fd0 returns 0 without the gamma-ramp calls (+0x58 / +0x54), and 0x00495080 discards that
  value (`void`). No game global is written on that path in either case [UNCERTAIN: read from the source, test: a
  `MASHED_REPLAY_TRACE_WATCH` on the knob-ON replay arm]. Among the sources the body reaches, only `re/match/s16/00495080.c`
  reads `DAT_00771a0c` (grep over the included sources: 00402750.c, 004034a0.c, 00494820.c and 00496940.c are not on the path).

## Restack fix (41cb9c072)

After the 830f22e19 merge, rva-lint failed `DUP-IN-TARGET 0x00492d10`. The base added `Match/PortTop_00492d10.cpp`
(PORT-TOP-AUDIOTICK-STOPS) to the exe, and this branch had added `Match/MatchS15_00492d10.cpp` for the same RVA. The
0x00432800 wrapper now binds `FUN_00492d10` to `PortTop_Bound_00492d10` (same source `re/match/s15/00492d10.c`), and the
extra exe line is gone (`gen_callee_tus.py` regenerated; 0x004322c0 wrapper comment only). rva-lint OK (328 known).

## Builds and the object-build check (830f22e19 + this branch)

- `set MASHED_NO_DEPLOY=1&& set MASHED_DDKOBJ=1&& mashedmod\build.bat`: OK. mashed_re.exe
  `0159aa6feb25c3b25fef3a68563c76ff7745d5a4a8e5fef669671a3d8666f74d`, mashed_re_ddk.exe
  `2b344494527cf06fcb7223bd1c858a63e62a8d2b13a2ee7323a963626463d446`.
- Fresh check of the base 830f22e19 (built in the RWC-FRAME-BOOT-AV worktree before its cherry-pick): IDENTICAL 1547/1590,
  DIFFERENT 28, refusals 9.
- This branch: IDENTICAL **1569/1615**, DIFFERENT 31, not-in-map 15, units linked 1547/1756, refusals 9
  (externalized-static-register-convention 5, wrapper-redefines-globals 4). **Newly DIFFERENT against the base: three,
  all classified:**

| rva | class | evidence |
|---|---|---|
| 0x0042aa00 | admitted | EQUIV, ADMITTED.tsv EQUIV-ADMIT-1; match 76.8%, relocheck BAD checked 12 |
| 0x00432b30 | provisional | NOT-PROVEN switch-table, PROVISIONAL.tsv (run 47 row); 74.2%, relocheck BAD checked 68 |
| 0x0043d2a0 | provisional | NOT-PROVEN call-regargs, PROVISIONAL.tsv (run 47 row); 54.3%, relocheck BAD checked 101 |

### match.py --bytes and relocheck.py on the sources the exe wrappers include (`match_reloc_r48.txt`)

14 sources (every `#include` of `re/match/...` in `Match/PortTopB43_*.cpp` and `Match/ProvS08_0043dfd0.cpp`). BYTE-IDENTICAL
+ relocheck OK: 0x0040acd0, 0x0040e170, 0x0040e360, 0x0042c1f0, 0x0042f400 (unchecked 2), 0x00432450, 0x004324a0,
0x00432800, 004322c0.c (0x0042f6b0 / 0x00430830 / 0x00430910 / 0x004322c0), 0x0042ac00 / 0x0042ac50 / 0x0042ad10 /
0x0042ad90 / 0x0042add0 in 0043d2a0.c, 00495080.c (0x00494f40 unchecked 1, 0x00494fd0 unchecked 3, 0x00495080).
Below 100%: 0x0042aa00 76.8% (admitted), 0x004307a0 97.1% relocheck OK (provisional, x87 order, never admitted), 0x00432b30
74.2% and 0x0043d2a0 54.3% (provisional), 0x0043dfd0 19.2% relocheck BAD checked 882 (the provisional body itself).

## Arms (restacked build, root D:/MashedWT/PORT-TOP-BODY-43DFD0_root, test-slot outside, mashed_lock inside)

| arm | build | result |
|---|---|---|
| vs_off3 / ddk_off3 (`MASHED_ORIG_TOP=1 MASHED_DET_FRAMES=600`) | both | rc 0, `WinMain 0x00492370 returned 0 after 600 frames` |
| vs_on3 / ddk_on3 (+ `MASHED_PROV_43DFD0=1`) | both | **rc 0 after 600 frames** (run 47: 0xC0000005 at frame 0). Body calls 600. Stand-ins at call 60: `FUN_00494f30` 59, `thunk_FUN_00494480` 59, the other 8 zero, the six 0x0040acd0 callee stand-ins zero. `DAT_0067eca4` stays 1 with `DAT_007f1004` 0.000000 on this boot clock |
| selftest_on3 / ddk_selftest_on3 (`MASHED_PROV_43DFD0_SELFTEST=1`) | both | rc 0 after 600 frames. **`self-test FAULT code=c0000005 at=00000000 DAT_00771a0c=00000000`** |
| RO_ROIMG-b43off (stack ROIMG) | object | `[TRACE] self-test PASS (0 of 33294)`, `[REPLAY] self-test PASS (0 of 666)` |
| RO_B43IMG-b43on (stack B43IMG) | object | both self-tests PASS. Body: `DAT_0067eca4` 1 -> 2 at call 17, 2 -> 3 at call 49 (`DAT_007f1004` 0.016667) |
| walk OFF, OFF (VS) | VS | rc 0, 12 of 12 captures equal to each other and to the knob-path list E of `capflake_runs.py` |
| walk ON, ON (VS, 150 s cap) | VS | rc 1 (cap reached), capture 1 equal to OFF, captures 2..12 not written. Body runs every frame and `DAT_0067eca4` stays 1 under the nav demo. Recorded as the knob's behaviour (PREREG: no P1 claim for ON) |
| nofix_frameN / nofix_frameN_det600 (frame route, knob off, this branch) | VS | rc 0xC0000005, `AV at exe+0x208438 read 00000004; eax 00635CF0` = the RWC-FRAME-BOOT-AV fault, with and without `MASHED_DET_FRAMES=600` |

### Self-test fault site (`av_selftest.json`, first chance, before the self-test's `__except`)

Execute at 0x00000000, `[esp]` = `?create@Raster@rw@@...+0x1c` <- `_MashedRw_RasterCreate_004c77c0+0x25` <-
`_FUN_00494a80+0x10` <- `_ProvBody_0043dfd0+0x80` <- `_ProvBody_0043dfd0_SelfTest+0x76` <- `_PortTop_WinMain+0x4a`. The
self-test runs at WinMain, before the RW engine is opened, so `rw::Raster::create` calls through an unset driver entry.
The same body runs 600 times without a fault after init (vs_on3 / ddk_on3). The PREREG defines the self-test as "one
SEH-guarded call at WinMain", so a self-test PASS needs a decision: move the call after MainLoopInit
(`[ORIG_TOP] 0x00492770 MainLoopInit returned 1`), or accept FAULT-before-engine as the named result. Not changed here.
The self-test line now names the fault address and `DAT_00771a0c` (`gen_wrapper.py`, wrapper regenerated).

### Replay pair against og1 (`detorig_ticks.py` NEW blocks, masks warp_normalize + replay_masks; `newblocks.py`)

| | off (ROIMG) | on (B43IMG) |
|---|---|---|
| NEW blocks | 629 | 630 |
| first NEW block | 0x00898c00 at record 17 | **0x0067f000 at record 16** (tick 17) |
| body block 0x0067ec00 / 0x0067e800 / 0x007d6000 | not NEW | not NEW |
| body block 0x00898c00 | NEW from record 17 | **not NEW** |
| body block 0x00898800 | not NEW | NEW from record 300 (the warp) |
| NEW before record 300 in this arm only | 0x00898c00@17 | 0x0067f000@16 |

PREREG pass leg: no body block is NEW at record 17 or earlier, and 0x00898c00 is no longer NEW. The first NEW block at or
before 17 is 0x0067f000, named here:
- Dwords at tick 17 (`blockdiff.py`, og1 ckpt202 against the arm's ckpt02): **0x0067f0b8 original 1, exe 0** (both 0 at
  tick 1). The other two differing dwords, 0x0067f18c / 0x0067f190, are heap pointers that differ from tick 1. In the off
  arm the same block also differs at 0x0067f0b8, and at 0x0067f1ac (original 0x3e99999a, exe 0) from tick 1, so it is never
  NEW there. The body writes 0x0067f1ac as the original does, which leaves 0x0067f0b8 as the block's first new difference.
- Writer: 0x0042e5b0 (`DAT_0067f0b8 += 2` / `++`, `re/match/s07/0042e5b0.c:78`, `:81`), the only matched source that
  writes it. Its caller: 0x0043c5b0 (`re/match/s08/0043c5b0.c:118`, when 2 <= `DAT_0067eca4` < 5). The exe compiles
  0043c5b0.c only in `RwCore/RwCore_0042aad0.cpp` (MASHED_RWC_CORE), and the replay arm runs without the RW core (0
  `[RWC_CORE]` lines in RO_B43IMG-b43on.log). The callee responsible is the frontend render 0x0043c5b0, not a binding of
  this row [UNCERTAIN: no write of 0x0067f0b8 on the exe's fallback route is read from grep only. Test:
  `MASHED_REPLAY_TRACE_WATCH=0x67f000` on RO_B43IMG-b43on, and `detorig.py --watch 0x67f000` on the original side].
- `detorig_firstdiv.py` asks for tick-16 checkpoints and the watch above to name writers itself. Not run.

## Not run (and why)

- PREREG frame-route legs vs_b43N / ddk_b43N: blocked on the RWC-FRAME-BOOT-AV fix (above).
- 12 x 4 captures, G-CTRL, B: top-down row.

## Proposed next

1. Merge order: RWC-FRAME-BOOT-AV first, then this branch restacked on it, then vs_b43N / ddk_b43N (the body on the RW core
   frame route, `DAT_0067eca4` to 3, 0x0043c5b0 then runs on the core and 0x0067f0b8 can be compared).
2. Decision for the self-test: call it after MainLoopInit, or accept the named FAULT-before-engine.
3. The ON walk: the body under the nav demo keeps `DAT_0067eca4` at 1 with `DAT_007f1004` 0.000000 [UNCERTAIN: clock
   source on the nav-demo knob path, test: log `DAT_007f1004` per frame under `MASHED_NAV_DEMO=1`].

## Raw files run 48 (D:/MashedWT/PORT-TOP-BODY-43DFD0_data)

| file | sha256 |
|---|---|
| av_vs_on.json | b739146fc2632b11696acd5023774cb851fbb13361dd4d72c3370e7d36bfa10d |
| av_vs_on.out | 1c6052eb13858861f395139fb1e4f242d0f7c46a0b0344c99fffd303c1953bf4 |
| vs_on2.log / ddk_on2.log (pre-restack build dd9609c4 / 42ee015c) | b640adef213f6180e64d86c090c39232ad60da5762685909a9f640c256c271be / c986ee0a855e9954d0033b41a98cefdd940cc30efa99b4c2adbba5b053b510d1 |
| vs_off3.log | 336eed905ab2b56fe3fcdfa3f74246ebae04b1802b49c1e772e7feeaf754816e |
| ddk_off3.log | ee116cb77afbd4aabd2716b957e7d41eaa236a1eb756f3392ae1ee89109784cb |
| vs_on3.log | 9d3c99378b697a93a2167b4d204fbf69d699e8a47eabde6eb04b6024c10285a7 |
| ddk_on3.log | f000f41a36d7fa26d483dec9dcd76f8725901408f0e16e61e5875b96a06484e7 |
| selftest_on3.log | 640f80a5190da7afc212f3ec9e196a38facadef1e66066db03d3bfc729ca964c |
| ddk_selftest_on3.log | e87ef627bfc4830e10a1a3f8d185d486dc761f0b6b02a9cf468ee45e5dadff93 |
| av_selftest.json | 836bfb277688c3ac6ce59ed0148b17fa1badcf47b42327a2718737dc076d29b4 |
| RO_ROIMG-b43off.log | 1ca8c950d6a42f6723c8ccf66b86ec381d5acf730686782324df6df73e282b57 |
| RO_B43IMG-b43on.log | f2a147a712612bd8d8a5c9714b7a8280891033a8b8ce30b5a08cd029c7157441 |
| ticks_RO_ROIMG-b43off.json | 1e287163670b9e743e4defe5476e0c1e503233336148b50ae823ad6a3dc12bca |
| ticks_RO_B43IMG-b43on.json | 5143d74eb21e64642b5c61839157a1c407d7b5e337f2752f884813ae9933073c |
| newblocks_pair.txt | 65ee0facf262f3483b62fcc1913d092b5cab3c8188555c4e4aedbe2f491e4cc7 |
| blockdiff_67f000_t17.txt | 2d9a2ba97313dceb4107ffafeff1b9a882b6aa7e3c02f1a17d02226c2cfbd661 |
| firstdiv_b43on_t17.txt | c1e4e54440feb7cee7edcb629e6ebf7a6d269c853232df60d8e263946a3a7d42 |
| walk3/walk.tsv | 5667cb686e63ab688742c319e976bd1eb4363b0bfdbbf9f58d1db81699244273 |
| ddkcheck4_r48.txt | f7cef340b5c5c6b29a525bd942653752f31fb5eb9de5b3b3b401d9fe8af19f4f |
| BYTECHECK_r48.tsv | 991d8e7c3f1cf8f89baa931293260342df490b9bf138c6cc4c4c29aba91b907d |
| match_reloc_r48.txt | 53ee98a991bc431f0652137ed3a8c3a595abff855cbd4d4fe23a5ba1525b5f4e |
| nofix_frameN.log | 72715a115f6ec0da0909a849add4b2c9ed0386bb9432a9faa2a7629b0c5a79d2 |
| nofix_frameN_det600.log | 370467491207cd33a64f0ec35767e841f8d27e3af047cd0861d9569ed031ffa9 |

---

# RESULT PORT-TOP-BODY-43DFD0 (run 47): HANDOFF

Worker cmwh4mwi92i82mz1b8wnso9w1 (replaced cmwh2aiab, blocked on a claude2 .sh write prompt). Moved to claude3 first.
PREREG: `PREREG_PORT-TOP-BODY-43DFD0.md` (a662ac7b2, committed alone). Knob `MASHED_PROV_43DFD0`, default OFF. No default
flipped. Top-down row: no G-CTRL, no B, no 12 x 4 captures.

## Verdict

**HANDOFF.** Both builds link and the object-build check holds, but the knob-ON boot faults
(`0xC0000005`) inside the first call of the provisional body on both builds. The self-test names the same fault. The fault site
was not reached before the run 47 wind-down. The replay arms (RO_ROIMG-b43off, RO_B43IMG-b43on) and the menu walk were not
run: an arm that faults at frame 0 has nothing to compare.

## What changed on the branch

| commit | change |
|---|---|
| 33fda9fff | the previous worker's WIP, committed as found: callee wrappers `Match/PortTopB43_*.cpp`, `PortTopB43_StandIns.cpp`, the `PortTop_StandIns05.cpp` knob, the regenerated `ProvS08_0043dfd0.cpp`, `gen_wrapper.py` binding table, `gen_callee_tus.py`, stack `B43IMG.txt` |
| 135f51915 | (1) the object build links: `gen_callee_tus.py` gives the six file-static callees of `re/match/s08/0043d2a0.c` unit-private names `PortTopB43_0043d2a0_<rva>` (the first object build failed LNK2005: `_FUN_0042ac50` also defined by the 0x004332a0 unit, `_FUN_0042ad10` by `MatchS06_0042ad10`). (2) `re/match/s08/004322c0.c`: its local copy of 0x00430910 is now the one-if-per-test body of `re/match/s07/00430910.c`, indexed `DAT_007f0a40[DAT_0067f17c * 12 + DAT_0067f184]`: 61.7% -> 100%, all four functions of the file BYTE-IDENTICAL, relocheck OK. Only this row's wrapper includes that source. (3) three PROVISIONAL.tsv rows (below). (4) `ProvS08_0043dfd0.cpp` regenerated from `gen_wrapper.py` (comment labels only: the committed file still said "EQUIV, ADMITTED" for callees that have no ADMITTED row and are byte-identical) |
| this commit | `b43_arms.sh` (arm driver), `catch_av.py` (Frida first-AV catcher for the exe), this RESULT |

## Builds and the object-build check

- VS2022: `cmd /c "set MASHED_NO_DEPLOY=1&& mashedmod\build.bat"` OK, `mashed_re.exe` sha256 `f1544d77bdb305ba5f8e30b3108919d7a54406016b2656851f152b01f222f4ec`.
- Object build: `set MASHED_DDKOBJ=1` OK after 135f51915, `mashed_re_ddk.exe` sha256 `f43eaa727a56b83b1ad453bdd353dfc3d0e32e9e41a49b25faa14ff6fd50ed1d`.
- `scripts/lint_rva_bodies.py`: OK, 0 NEW (264 known, ORIGTOP-ONLY 257).
- `ddkobj.py check`: IDENTICAL 1264/1301, DIFFERENT 22, not-in-map 15, units linked 1237/1517, refusals 9
  (externalized-static-register-convention 5, wrapper-redefines-globals 4). No not-in-map row is this row's.

### Newly DIFFERENT against the same-base baseline

Baseline: `MATCH-RWT-PORT-FOLLOWUPS` worktree, merge base 198109d50 (= orch/integration head), DIFFERENT 19
(0x00401690 0x004332a0 0x0043c5b0 0x0045a3a0 0x00475a00 0x004929d0 0x00493710 0x00493900 0x00498510 0x00498810 0x004c0c20
0x004c0f00 0x00552890 0x005530f0 0x005533d0 0x005538a0 0x00554200 0x00554940 0x005572c0; the same 19 in RWC-FRAME-CLUMP).
This branch adds:

| rva | unit (exe symbol) | match.py --bytes | equiv.py @ fea5b5483 | class |
|---|---|---|---|---|
| 0x0042aa00 | `Orig_0042aa00` (Match/PortTopB43_0042aa00.cpp) | 76.8%, 57 bytes from +0x6 | EQUIV (existing ADMITTED.tsv row, EQUIV-ADMIT-1) | admitted |
| 0x00432b30 | `__ddkreg_00432b30`, the file-static copy in re/match/s08/0043d2a0.c | 74.2%, 955 bytes from +0x21 | NOT-PROVEN switch-table (ours +0x6e / orig 0x00432b9c, no relocated entries at ours +0x4e8) | provisional (new row) |
| 0x0043d2a0 | `Prov_0043d2a0` (Match/PortTopB43_0043d2a0.cpp) | 54.3%, first byte +0xf1 | NOT-PROVEN call-regargs (ours +0x2bb / orig 0x0043d578 call 0x42ac00, ebx/edx) | provisional (new row) |

0x004307a0 (97.1%, 5 bytes from +0x5a, equiv NOT-PROVEN x87-region, instruction 11 `fcomp m4[esp+0x4] | fcomp m4[esp+0x8]`)
is DIFFERENT in the first two checks of this run and leaves the list once its PROVISIONAL row exists: its unit now takes
`skip:provisional` and the object build keeps its VS2022 body (L-126 6a). x87 order: never admitted. 0x00430910 was
newly DIFFERENT in check 1 (the 61.7% local copy) and is IDENTICAL after the source fix.

### Callees bound to exe bodies: byte evidence

Every callee the provisional body binds whose source is below 100% by the match.py instruction score is whole-symbol
BYTE-IDENTICAL under `match.py --bytes` (the score counts against Ghidra's shorter function size), IDENTICAL in
BYTECHECK.tsv, and relocheck OK:
0x00414120 (72.7%), 0x0042aeb0 (91.1%), 0x0042b960 (90.9%), 0x0042b9e0 (96.3%), 0x0042bb60 (95.9%), 0x00431b80 (96.7%)
with 0x00431d00, 0x00494f40 (85.0%) with 0x00494fd0 / 0x00495080, and 0x0042ac00 (76.2%, equiv EQUIV [VALUE-FLOW]).
No ADMITTED row is needed for a byte-identical body. relocheck OK also on the 100% wrappers 0x0040acd0, 0x0040e170,
0x0040e360, 0x0042c1f0, 0x00432450, 0x004324a0, 0x00432800, 0x0042f400 and on 004322c0.c (four functions).
relocheck `unchecked` > 0 on 0x00494f40 (1), 0x00494fd0 (3) and 0x0042f400 (2): OK with unchecked relocations, recorded
as the tool printed it.

Named stand-ins left (counting stubs, reason in `gen_wrapper.py` WHY): 0x00402f40, 0x004098b0, 0x00409900, 0x00409930
(raw sources), 0x0042f020 (register arguments, source calls it with none), 0x00431b80 (arity: one argument vs three),
0x004323c0 (its file carries second copies of 0x0042f6b0 / 0x00430830 / 0x00430910), 0x00494f30 and thunk 0x00494480
(asi-only, movie-up branch), 0x004a2c48 (`__ftol`, the source makes no call). Plus the six 0x0040acd0 callees
(0x00409ad0, 0x00409b00, 0x00409e90, 0x0040a130, 0x0040a3a0, 0x0040a650: no source, no exe body). Their call counts were
not logged: no knob-ON run got past the first body call.

## Arms (VS = mashed_re.exe, DDK = mashed_re_ddk.exe; root D:/MashedWT/PORT-TOP-BODY-43DFD0_root)

All under `test-slot bash -c` with `mashed_lock.py run --label PORT-TOP-BODY-43DFD0` inside (`b43_arms.sh knob ...`).
The slot queue waited **736 s** (600 s memory wait, then all 8 slots busy), under 30 min.

| arm | env | result |
|---|---|---|
| vs_off | `MASHED_ORIG_TOP=1 MASHED_DET_FRAMES=600` | rc 0 after 21.0 s, `WinMain 0x00492370 returned 0 after 600 frames`, `MASHED_PROV_43DFD0 off` |
| ddk_off | same, object build | rc 0 after 21.3 s, same lines |
| vs_on | + `MASHED_PROV_43DFD0=1` | **rc 0xC0000005 after 3.1 s**. Last lines: `frame 0 before 0x004929d0: DAT_00771968 -1 -> 1 (DAT_0067ecb0=33 DAT_0067eca4=1 ...)`, then `MASHED_PROV_43DFD0 on`. No `[prov-43dfd0] call 1` line, no stand-in first-call line |
| ddk_on | same, object build | **rc 0xC0000005 after 4.3 s**, same last lines |
| selftest_on | `MASHED_ORIG_TOP=1 MASHED_DET_FRAMES=600 MASHED_PROV_43DFD0_SELFTEST=1` | rc 0 after 600 frames. **Self-test: `[prov-43dfd0] self-test FAULT code=c0000005 stub calls=0 distinct stubs=0 of 10`** |
| vs_frameN | `MASHED_ORIG_TOP=1 MASHED_RWC_CORE=1 MASHED_RWC_FRAME=1 MASHED_RWC_FRAME_N=120` | **rc 0xC0000005 after 2.0 s** after RW-core present call 1. The log (242 lines) has no `first frame` line: the fault is in the RW-core boot, before the run loop, so before 0x0043dfd0 is reached |
| vs_b43N | + `MASHED_PROV_43DFD0=1` | rc 0xC0000005 after 1.6 s, same point |
| ddk_frameN / ddk_b43N | object build | rc 0xC0000005 after 1.9 s / 2.1 s, same point |

Not run: RO_ROIMG-b43off and RO_B43IMG-b43on (the PREREG replay pair against og1), the knob-ON walk. Reason: the knob-ON
arm faults before its first body call returns.

## Fault site

Not found in this session. `catch_av.py` (Frida, first fatal exception with EIP, registers and exe-range stack values
resolved against the .map) was started on vs_on and sat in the test-slot queue at the wind-down. Next session: run it
(command under "Next"). Facts so far:
- The fault is inside `ProvBody_0043dfd0` or a callee it reaches before any stand-in: 0 stub calls in the self-test, and
  `PortTop_RunProv43dfd0` writes `call 1` only after the body returns.
- `PortTop_HandFrameInputGlobals` runs before the body on the knob path and runs on the off path too (vs_off passes), so
  it is not the fault by itself [UNCERTAIN: the order is input-globals then body on both paths; the catch settles it].

## [UNCERTAIN] items and proposed rows

1. Knob-ON fault site in the provisional 0x0043dfd0 path. Test: `catch_av.py` on vs_on and ddk_on (row: continue
   PORT-TOP-BODY-43DFD0).
2. The frame-route AV (`MASHED_RWC_FRAME_N=120`, knob off, after present 1) is not caused by this row: the fault comes
   before the run loop, and this row only changes code reached from 0x0043dfd0. Whether it reproduces on the orch/integration
   head build is not measured. Test: the same `vs_frameN` arm on an integration-head build (proposed row RWC-FRAME-BOOT-AV).
   The PREREG's frame-route pass leg (DAT_0067eca4 driven to 3) cannot run until it is fixed. The RWC-FRAME-CLUMP
   phase-ladder stand-in this row was to replace is on orch/RWC-FRAME-CLUMP (9f48df42f), not on orch/integration.
3. 0x00432b30 runs only as a static copy inside 0x0043d2a0's source, at 74.2%. Its own source `re/match/s08/00432b30.c`
   also scores 74.2%. Proposed match row: lift 0x00432b30 (switch-table NOT-PROVEN).

## Next

1. `test-slot bash -c "py -3.12 <orch-wt>/re/orchestrator/mashed_lock.py run --label PORT-TOP-BODY-43DFD0 -- py -3.12 verify/porttopbody43dfd0_20261114/catch_av.py <wt>/mashedmod/build/mashed_re.exe mashedmod/build/mashed_re.map D:\MashedWT\PORT-TOP-BODY-43DFD0_root D:/MashedWT/PORT-TOP-BODY-43DFD0_data/av_vs_on.json MASHED_WIN_POS=primary-bl MASHED_ORIG_TOP=1 MASHED_DET_FRAMES=600 MASHED_PROV_43DFD0=1"`
   from the worktree, read `eip_sym` and `stack_sym`, fix the binding at fault, rebuild both, rerun vs_on / ddk_on.
2. Then the PREREG replay pair: `A4_RO_CKPT=0,1,17,18,299,301,600 bash verify/porttopbody43dfd0_20261114/b43_arms.sh ro ddk RO_ROIMG-b43off RO_B43IMG-b43on`,
   scored with `re/frida/detorig_firstdiv.py D:/MashedWT/RO-ORACLE-GATE_data/og1 D:/MashedWT/PORT-TOP-BODY-43DFD0_data/<arm> --exe-map mashedmod/build/ddkobj/mashed_re_ddk.map`.
3. Then the knob walk (OFF / OFF / ON / ON).

## Raw files (D:/MashedWT/PORT-TOP-BODY-43DFD0_data)

| file | sha256 |
|---|---|
| vs_off.log | f21bd7c578f01a108c6ac0b04cf920ac9b3c49e99085f2ec575746fe1a48b761 |
| ddk_off.log | 593cd2d022daeb7f28e2a7ae1d82b11258a1f16fe1547321e04e92488611d329 |
| vs_on.log | a4773b80befa0fdd4eaca4701e9a0b1e74a82995ed661c0e46e7d002c4d6ff98 |
| ddk_on.log | 884f492b45b6806a91c7f64d6245784bf7af718d69dde6a9bba37ae262417a1d |
| selftest_on.log | a1c1aad51dec7b5b47dc820f74af48d2abca1bd3b468ca581ad22269de03fecd |
| vs_frameN.log | a43d1c773c3b276b7d5ecc5fef8cff979e409a224bc24bd99964046e675c91eb |
| vs_b43N.log | 04743eb7c66a478fe235f42c87c5b29f8bf80ebcddc3444fa79b7da887f36bde |
| ddk_frameN.log | 1e24729dfae31ea0208440ca1ac8c62b21d427867e0cfdc55cb3b909b3ccd339 |
| ddk_b43N.log | 9024a8fe2b9d52d57639b3b4ad76c37f86ea3d3e384689fe4f9b30b7bc700fa3 |
| arms_knob.txt | 24cbabcd4702aee48f1eb947ef3acd5184dbbee23d33210a52f7208535e01019 |
| ddkcheck3.txt | 5082870b7dbc821e4e19f1dddc9a2f490df1ac06e456f4cbb2440f37116e94e3 |
| relocheck_callees.txt | 3e1d1ef9084536c0b4e63bdd7eaf82e1689c6f8310b97ccfc183ef18073c1544 |
| equiv/004307a0_0x004307a0.txt | 85c6391cabc05e7ff7a301f56741b329d9bdee02ecde25ead2e1e10283d143b7 |
| equiv/0043d2a0_0x0043d2a0.txt | ecf74fc0bff2a9b5308fed0a579682d40387cb598a67e545133dda339bb95db3 |
| equiv/0043d2a0_0x00432b30.txt | 2090618c46406f92c9fd8cd32728a8e4d81e9dc989bdaf75a703c9512c1eacf0 |
| equiv/0043d2a0_0x0042ac00.txt | 1ddd40002b09be08b873784ab5f7a539d5e46836bcca3f62c156e2220c3f2d8f |
