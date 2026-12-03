not met, stop moved from 0x0045BA10 (caller 0x0045be90) to 0x00401DA0 (caller 0x00401570) on the RFWAPZ arm: the port now calls the original piz progress callback from the matched reader 0x004b67e0, and its first race-load call reaches the unbound 0x00401da0.

# RESULT REPLAY-PIZ-PROGRESS-CB-429290 (run 62, 2026-12-03)

Worker cmx72o6530y3gpl1bciudaqew (claude3, Opus 5.5 medium), L0 cmx72knp70x3apl1b1615lrfq. Branch
`orch/REPLAY-PIZ-PROGRESS-CB-429290` from orch/integration `50a1fec43`, worktree `Mashed\.worktrees\REPLAY-PIZ-PROGRESS-CB-429290`.
Row kind: race-path top-down source row. Code commit `719ab44de`. Raw data `D:\MashedWT\REPLAY-PIZ-PROGRESS-CB-429290_data`
(sha256 in `RAW_SHA256.txt`). Every number below is from the **clean build** of `719ab44de` (git archive of the commit into
`D:\MashedWT\REPLAY-PIZ-PROGRESS-CB-429290_data\clean_719ab44de`, rule 45). Arms p1 / c1 / p2 / c2 ran on incremental builds of
`8879f80e0` / `719ab44de`: "incremental, not evidence", not quoted.

## 1. What the original does (cited)

- `0x00402750` passes `FUN_00429290` and 0 to `0x004b6560` (re/match/s01/00402750.c:122), a 5-byte `jmp 0x004b6610`
  (re/match/s18/004b6560.c). `0x004b6610` stores `DAT_007d3e5c = param_1`, `DAT_007d3e60 = param_2` (re/match/s18/004b6610.c).
- The piz read `0x004b67e0` (overlapped branch, `DAT_007d3e50` bit 0 clear): `ReadFile` at `0x004b685d`, then the loop at
  `0x004b6875`: if `[0x007d3e5c] != 0` it pushes `[0x007d3e60]`, `0x008ab6e0`, `0x008ad8a0` and `call eax` at `0x004b688f`
  (`add esp, 0xc` at `0x004b6891`), then `GetOverlappedResult` through `ebp = [0x005cc100]` at `0x004b68a2` with bWait pushed 0 at
  `0x004b6899`; it repeats while the error is `0x3e4` (`0x004b68b0`). Disassembled from `original\MASHED.exe.unpatched` (capstone, this
  session). ref1's `--read-wait` makes that poll wait, so each read costs exactly one callback (re/frida/detorig.py:553).
- Callers of `0x004b67e0` with a matched source: `0x004b6940` (mount: header / entry table), `0x004b6b20` (window refill of 0x20000 at
  a 0x800-aligned position, called from the device read `0x004b6cd0`, piz: device slot +0x30).

## 2. What changed (port, knob path only)

- `Match/PortTop_PizCb_004b6610.cpp` (new exe TU, `mashedmod/exe_sources.rsp`): the byte-matched `0x004b6610`
  (match.py --bytes BYTE-IDENTICAL 20 B, relocheck OK `checked=2`) as `PortTop_PizCb_004b6610`. Allowlisted as
  `ORIGTOP-ONLY CROSS-TARGET:004b6610` against the asi body `Boot/PromoLoop_round6.cpp`.
- `PortTop_PizFs_SetIdle_004b6560` (`Match/PortTop_00402750_Pieces.cpp`): new sub-knob `MASHED_OT_PIZCB=1` (default OFF) runs
  `0x004b6610` with the pointer and argument the matched `0x00402750` passes. The matched `0x004b67e0` (already bound,
  `Match/PortTop_004b67e0.cpp`) then calls it at its own `0x004b688f` point with the original's three arguments: the log shows
  `args 008AD8A0 008AB6E0` on every call. The pointer is `PortTop_Sel_00429290`, which selects the byte-matched `0x00429290`
  (`Match/PortTop_00429290.cpp`) under `MASHED_OT_TITLETICK=1`. One `[PIZ_CB]` log line per call (knob on only).
- `Match/PortTop_Replay.cpp`: `MASHED_REPLAY_READWAIT=1` (default OFF), the exe counterpart of ref1's `--read-wait`: the exe's IAT
  cell of kernel32!GetOverlappedResult (found in the exe import directory) goes to `Replay_GOR`, which passes bWait = TRUE for
  main-thread calls returning into the `0x004b67e0` body and passes every other call through. Warp / anchor / summary lines carry the
  callback count and the waited polls.
- Stack `verify/savelink_20261023/stacks/RFWAPZ.txt` = `@RFWA` + `MASHED_OT_TITLETICK=1` + `MASHED_OT_PIZCB=1` +
  `MASHED_REPLAY_READWAIT=1`. The RFWA stack and the default path are unchanged.

Not done (out of this row's reach): the port's RW file opens `0x004cc230` go to the RW_FS binding (`Match/PortTop_RwStream04F.cpp`:
whole file from the exe piz reader into an RW memory stream). They never reach the original device read `0x004b6cd0` -> `0x004b6b20`
-> `0x004b67e0`, so the callbacks the original makes from window refills during RW stream reads cannot happen on the port until that
binding is replaced by the original RtFS route (RwStreamOpen `0x004cc230` type 2 -> RtFS -> piz: device slots +0x28 `0x004b6c00` /
+0x30 `0x004b6cd0`). Only the mount-chain reads (`0x004b6570` -> `0x004b6940` -> `0x004b67e0`) call it now. That binding is in the
raceload / bulk / audio rules (`alias 004cc230 PortTop_RwStreamOpen_004cc230`), which this row did not touch (no rebase on
orch/RACE-BIND-62 needed, rule 39).

## 3. Arm RO_RFWAPZ-p3 (trap 1, ROAUDINIT knobs, clean object build of 719ab44de): STOP REPORT, not a score (rule 29)

exe `ddk_clean_719ab44de.exe` sha256 `fb3490e551fb03e6f35b1a12f7f696bb92b0c2714f87828910a3bc6743cf821b`, clean build, commit `719ab44de`.
code_trap mode 1 armed, selftest 16647 checks 0 fails, own-image data pages executable: no (code-trap self-test `exe-data` faulted,
`kind execute-exe-data`). Log extract `arm_RO_RFWAPZ-p3_extract.txt`.

| measure | port RO_RFWAPZ-p3 | ref1 | source |
|---|---|---|---|
| 0x00429290 calls before the warp (boot, phase 1) | 20 (4 per mount x 5 mounts: font36, sfx, powerups, Panel, perm) | not split here | extract lines 199-396 |
| 0x00429290 calls in the load (warp to anchor) | 1, then the arm exits inside it | 104 | extract line 523; RESULT_T2-LOADLEN-3-VS-108 section 2 |
| 0x004c52f0 calls in the load | 0 (the stop 0x00401da0 comes before 0x004c1480 -> 0x004c52f0 in the chain) | 104 | extract 524 |
| load clock calls dn_warp | not measured: no race anchor (meta race `reached: False`) | 108 | p3 meta.json |
| _rand by the anchor | not measured: no anchor | 202 | |
| port 0x007f1010 at the first anchor-aligned record | not measured: no record after the anchor | 0x42e4e0f8 (114.439392) | |
| race ticks completed | 0 | | |
| full-run ref1 compare | IDENTICAL-FOR-N 16 of 300, first NEW block 0x67e800 at record 16; record 0: 79 counted blocks, 68 raw words | | fd_ref1_RO_RFWAPZ-p3.md |
| stop | `rva 0x00401DA0: race-frame stop (PORT-TOP-06), call 1, callers 0x00401570`, exit code 0x00401DA0, inside callback call 21 at the `training.piz` mount (phase 2) | | extract 522-525 |

Control RO_RFWA-c3 (same clean exe, knobs off): race anchor at tick 300, dn_warp 3, stop 0x0045BA10 (caller 0x0045be90),
IDENTICAL-FOR-N 16 of 300, record 0: 79 blocks / 68 raw words (`fd_ref1_RO_RFWA-c3.md`, `arm_RO_RFWA-c3_extract.txt`). Same as the
start state (RO_RFWA-s63). The 20 boot callbacks change no counted block at records 0..15 (79/78 on both arms).
The clean object build did not hit the known textures.txd AV of the clean 50a1fec43 build (rule 45 note): c3 loads to the anchor.

## 4. Walls in the callback chain (reported, not sourced; L0 assigns owners)

ref1 chain `0x00429290 -> 0x00429240 -> 0x00428d30 -> 0x00401ee0 -> 0x00401da0 -> 0x004c1480 -> 0x004c52f0`
(RACE-TICK-SRC-004C52F0 @ a5b65502e chain_c1.txt). Exe body state from the bound wrappers:

| rva | state on the exe |
|---|---|
| 0x00429290 | bound, byte-matched (Match/PortTop_00429290.cpp, renderframe) |
| 0x00429240 | file-local in re/match/s06/00429290.c |
| 0x00428d30 | bound (`PortTop_Bound_00428d30`) |
| 0x00401ee0 | file-local in the 0x00401570 source (`PortTop_Local_00401570_00401ee0`) |
| **0x00401da0** | **WALL: no exe body, named stop `PortTop_RFStop_00401da0` (raceframe profile). re/match/s01/00401da0.c at 93.5% (its header), hooks.csv C2. Reached by this arm** |
| 0x004c1480 | bound (`Match/PortTop_004c1480.cpp`) |
| 0x004c52f0 | bound (`Match/PortTop_004c52f0.cpp`) |
| 0x0045d3f0 / 0x0045d430 / 0x00466b50 / 0x004967e0 (other callees of 0x00429290) | bound / local exe bodies (Match/PortTop_00429290.cpp defines) |

[UNCERTAIN] that 0x00401da0 is the only wall on the path: the table is read from the wrapper `#define` lines, and every body after
0x00401da0 is unexecuted on the port. Register line added. The stop was not released as class P4: the row brief says to report chain
walls for L0 to assign.

## 5. Checks run

| check | result |
|---|---|
| match.py --bytes re/match/s18/004b6610.c | 100.0%, BYTE-IDENTICAL 20 B |
| relocheck.py re/match/s18/004b6610.c | OK checked=2 |
| VS2022 build (worktree, MASHED_NO_DEPLOY=1) | Build OK (after the rva-lint allowlist line) |
| object build (worktree, MASHED_DDKOBJ=1) + ddkobj check | IDENTICAL 2598/2745 (head 2597/2744, +1 = 0x004b6610 IDENTICAL), DIFFERENT 93 (same list as the head figure), not-in-map 54, refusals 19 (`ddkobj_summary_b2.txt`). No newly DIFFERENT unit, no unit fell back to VS2022 |
| clean object build of 719ab44de (git archive, MASHED_MATCH_MAIN / MASHED_VC7DDK to the main checkout) | Build OK, IDENTICAL 2598/2745, DIFFERENT 93, the same DIFFERENT list (`ddkobj_summary_clean_719ab44de.txt`) |
| clean-archive dry build (publish.sh archive paths of 8879f80e0, VS2022, exe_sources.rsp changed) | Build OK (`D:\MashedWT\REPLAY-PIZ-PROGRESS-CB-429290_data\lanbuild.log`) |
| porttop_bind.py selftest --applied | PASS (`binder_selftest_applied.txt`) |
| knob boot kb1 (clean VS2022 exe, ROAUDINIT + RW core frame knobs + TITLETICK + PIZCB) | `WinMain 0x00492370 returned 0 after 600 frames`, rc 0, 20 callback calls, 0 stop / trap lines, 42.6 s |
| knob boot kb0 (same, PIZCB / TITLETICK off) | 600 frames, rc 0, 0 callback calls, 0 stop lines, 10.8 s |
| arms RO_RFWAPZ-p3 / RO_RFWA-c3 (clean object build) | section 3 |
| menu walk | not run: no menu code changed |
| frida-<hash> folders | 13 new folders appeared in %LOCALAPPDATA%\Temp during the row; none is this row's (its arms run the exe, no Frida), so none deleted |

## 6. Unfinished scope

- 0x00401da0 (wall above). After it: the callback count in the load (104 on ref1) needs the RW stream reads on the original RtFS +
  piz: device route (section 2, "Not done"); with the RW_FS binding the port makes only the mount-chain reads.
- dn_warp, _rand by the anchor and port 0x007f1010 at aligned tick' 1 on the RFWAPZ path wait for an arm that passes the wall.
