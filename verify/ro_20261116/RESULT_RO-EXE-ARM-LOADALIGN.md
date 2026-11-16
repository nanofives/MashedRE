# RESULT RO-EXE-ARM-LOADALIGN (run 51, 2026-11-16)

Branch `orch/RO-EXE-ARM-LOADALIGN` from `orch/RO-REF-NAME` `73bfc1bd4` (that branch is not yet in `orch/integration`).
Row kind: top-down plus race-path measurement. Worker claude2, Opus 5.5 medium, lead cmwiw96jp2orzp015u321hacn.
No exe code change, so only the object build ran (no VS2022 build was needed). No G-CTRL, no B, no 12x4: not run, because
this is a top-down / original-side row. No tracker, mask, stack, harness or default change. Nothing enqueued, merged or pushed.

## 0. Verdict: BLOCKED (measured misalignment, cannot be closed in this row)

One exe replay arm, `RO_ROIMG-la1` (object build, `MASHED_ORIG_TOP` + `MASHED_REPLAY` + `MASHED_REPLAY_TRACE`, stack
`ROIMG`), was scored against ref1 with the reference's control ignore set.

| | ref1 (original) | exe `RO_ROIMG-la1` | aligned |
|---|---|---|---|
| tick counters / records | 600 | 600 | yes (`tick_counters_aligned: True`) |
| load length (`race.dn_warp`) | 108 clock calls | 1 wrapped read. The anchor is at warp + 0 (same tick 300), so no load ran | **no** |
| boot QPC count at tick 1 | 222 (`bootlen.qpc`). Of these, 102 return to `0x004950ce` (FUN_004950b0) | 4 wrapped boot reads (`[REPLAY] ... wrapped QPC reads 1800 (boot 4)`) | **no** |
| N at the race anchor | 3632 (every main-thread clock call) | 903 (wrapped 0x004950b0 reads only) | not comparable by definition (RO-EXE-TICK-TRACE) |
| first divergent record | | record 0 (tick 1): 118 counted blocks, 76 raw words, 5275 VALUE dwords | |
| first VALUE dword | `0x00604604` = `0x00000004` (4) | `0x00000000` (0) | the same word as RO-ORACLE-GATE run 46 |
| detorig_ticks verdict | | IDENTICAL-FOR-N 17 of 600, first NEW block `0x00898c00` at record 17 | the same as run 46 |

Self-tests: `[TRACE] self-test PASS (0 of 33294 checks failed)`. `[REPLAY] self-test PASS (0 of 666 checks failed)`. The arm
exited 0 and self-exited after 23 s.

Object build `mashed_re_ddk.exe` SHA-256 `1d8e8c33d1d81096e36a16a4142dd797a50c5bb73d8cd7245683a95ba31e3df9`, built rc 0.
`ddkobj.py check`: IDENTICAL 1561/1599, DIFFERENT 22, not-in-map 16, units linked 1549/1761, refusals 11
(externalized-static-register-convention 7, wrapper-redefines-globals 4), provisional kept on VS2022: 201 units + 5 fns.

## 1. Why it cannot be aligned here

**Load length.** On the exe the race anchor (the first wrapped read with `DAT_00771968 == 3`) comes at warp + 0.
- Log: `[REPLAY] warp at tick 300 ... DAT_00771968 1 -> 2`, then `race anchor at tick 300 (warp + 0)`.
- So nothing between the warp and the anchor makes clock calls. ORIG_TOP has no race load yet: PORT-OT-RACE is `open`
  (the 0x004929d0 game-mode machine and the race load and race tick under `MASHED_ORIG_TOP`).
- The reference's 108 calls are that load. Porting the piz callback cannot create them, and re-basing a count would only
  hide them. This needs PORT-OT-RACE, an existing row, so no new row was added.

**Boot clock.** The reference's 222 boot QPC calls, split by return address (`loadalign_ref1_bootkinds.txt`, from
ref1 `calllog_boot.bin`):

| return address | calls |
|---|---|
| `0x005ab058` (FUN_005ab040) | 118 |
| `0x004950ce` (FUN_004950b0) | 102 |
| `0x004a581d` | 1 |
| `0x005aafbb` | 1 |

The reference also makes 12 timeGetTime/GetTickCount calls, at `0x0049d089` x6, `0x0049cfcd` x5 and `0x004a5811` x1.

- `detorig_calllog.py --boot` stack scan of the 0x004950ce calls: 90 have the frame `0x00428af4` (FUN_00428a30), and 84 of
  the 0x005ab058 calls have the frame `0x005a60bf` (FUN_005a60b0).
- These are the two QPC calls of the 0x00429290 poll callback named in `re/frida/js/detorig.js:801-802`.
- The exe wraps only the 0x004950b0 call site (`PortTop_Replay.cpp` Replay_QPC, `_ReturnAddress() == g_qpcRet`). It has
  no body for FUN_005ab040 on this path, so at most the 102 are comparable. It makes 4.
- The knob comment (`PortTop_Replay.cpp:11-12`) calls 0x005ab040 a timeGetTime reader. The call log records its 118 calls
  as kind 1 (QPC slot). That is a comment fault, left as is (no code change in this row).

**Measured effect on the frame timer `0x007f1030`** (checkpoint dumps, `loadalign_words.py`):

| tick | ref | exe | ref − exe |
|---|---|---|---|
| 1 | 323067547 | 322127047 | 940500 |
| 17 | 323917048 | 322940548 | 976500 |
| 18 | 323967048 | 322990548 | 976500 |
| 299 | 338017077 | 337040577 | 976500 |
| 301 | 338117077 | 337140577 | 976500 |
| 600 | 352072607 | 352072607 | 0 |

- QPF is 10,000,000 on both sides (`0x00771e70`).
- 976500 at 3 MHz is 3,255,000 QPC units, which is 217 × `boot_qstep` 15000.
- The offset is not constant over ticks 1 to 17 (940500, then 976500). So one re-base at tick 1 would not align ticks 1
  to 17. That rules out a re-base of the boot count as a fix that reproduces the reference. None was added.
- `0x00771998` is also measured: ref 107695 at tick 1, exe 0 until tick 301.
- Porting the callback is not a fix either. The exe reader (PIZ_FS, whole-archive `Piz::Archive::Load` in
  `PortTop_PizFs_Mount_00495280`) has no per-read overlapped poll loop. The 15 `[PIZ_FS]` log lines of this arm are
  5 mounts, 5 unmounts, 3 entry bindings, 1 callback record and 1 other. So the poll count is not reproduced by calling
  the callback per read.
- Getting it would need the original's reader loop (the `0x004b6873` poll loop in the 0x004b6xxx reader) under
  ORIG_TOP. That is port scope beyond this row.

**The first divergence is not the clock.**
- At record 0, 5275 VALUE dwords differ. The `value_census` splits them into BOOT-WRITE .data 1139 (first `0x00604604`),
  BOOT-WRITE .data (bss) 4073 (first `0x0063bd98`), BOOT-WRITE `_rwdseg` 2, FILEINIT-MISSING 16 and OTHER 45.
- So boot-side bodies the ORIG_TOP exe does not run dominate record 0, as RO-ORACLE-GATE run 46 found. The clock words
  are 2 of them (`0x007f1030` in block `0x007f1000`, `0x00771998` in the ignored `0x00771800`).

## 2. Register

One line added to `re/orchestrator/UNCERTAIN_REGISTER.md`. It covers the claim that the 98-read gap of 0x004950b0 calls
before tick 1 comes from the 0x00429290 callback chain. That claim rests on stack-scan frames, not an unwound backtrace.

## 3. Next (for the lead)

- Load-length alignment waits for PORT-OT-RACE (race load under ORIG_TOP).
- The boot-clock count waits for the original's piz reader loop with its callback under ORIG_TOP, or for an accepted
  exe-side clock model that counts the 0x005ab040 site.
- The first divergence at record 0 stays the RO-ORACLE-GATE boot-write class (`0x00604604`, FUN_0045d460 store
  `0x0045d6a5` per run 46). That is the next row, not this one.

## Evidence

**Committed** (`verify/ro_20261116/`):
- this RESULT
- `loadalign_bootkinds.py` and `loadalign_ref1_bootkinds.txt`
- `loadalign_words.py`
- `loadalign_fd_ref1_la1.md` (the `detorig_firstdiv.py` report)
- `raw_sha256_RO-EXE-ARM-LOADALIGN.txt`: SHA-256 of every raw file and of the exe. Selected rows:

| file | SHA-256 |
|---|---|
| `RO_ROIMG-la1/meta.json` | `a1281a1386faa91214c098ad51010e2e22b32ed38dc4d9352f7e2ddd7a9ae326` |
| `RO_ROIMG-la1/ticks.bin` | `5072c51f13bb91f55b83173d319e50504daf60f13e743a01ef7be5752adf5b06` |
| `RO_ROIMG-la1/ckpt01.data.bin` | `f77daf0b6e140d6985379b43903fd7d3e78f8ad42de8c37cbd9f275307980eb2` |
| `RO_ROIMG-la1.out` | `c2d0cfa62037c355d12f8cf5ff125594be14568b51aec13ee5833af10c9fd809` |
| `RO_ROIMG-la1.mashed_re.log` | `954d16810c03b21e933f81a4af55be4ae4c51ee9d5e7b0734d7e564076aaba43` |
| `fd_ref1_la1.json` | `840f1a2ff7b6520943a4e8345c15b5b8bcab3ecdbbba35a0e188ad29f1d34300` |

**Raw** (not committed): `D:/MashedWT/RO-EXE-ARM-LOADALIGN_data`. It holds the arm dir, the build and ddkcheck logs, the
firstdiv json/md and the ref1 call-log split.

Root: `D:/MashedWT/RO-EXE-ARM-LOADALIGN_root`, a robocopy of `RO-ORACLE-GATE_root`.

**Commands:**
- Arm:
  `A4_OUT=D:/MashedWT/RO-EXE-ARM-LOADALIGN_data A4_ROOT=D:/MashedWT/RO-EXE-ARM-LOADALIGN_root A4_EXE=<wt>/mashedmod/build/ddkobj/mashed_re_ddk.exe A4_RO_CKPT=0,1,17,18,299,301,600 test-slot bash -c 'py -3.12 <orch-wt>/re/orchestrator/mashed_lock.py run --label RO-EXE-ARM-LOADALIGN -- py -3.12 verify/savelink_20261023/run_arms.py RO_ROIMG-la1'`
- Score:
  `py -3.12 re/frida/detorig_firstdiv.py D:/MashedWT/RO-REF-NAME_data/ref1 D:/MashedWT/RO-EXE-ARM-LOADALIGN_data/RO_ROIMG-la1 --masks re/frida/warp_normalize.tsv,re/frida/replay_masks.tsv --ignore 0x00614400-0x00614800,0x00771800-0x00771c00 --exe-map mashedmod/build/ddkobj/mashed_re_ddk.map`
