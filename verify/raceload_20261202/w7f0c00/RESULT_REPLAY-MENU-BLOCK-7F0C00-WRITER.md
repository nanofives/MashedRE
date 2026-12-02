Writer measured on both sides: 0x007f0ffc (the only differing dword of block 0x007f0c00) is stored at 0x004933b1 (watch pc 0x004933b7) in 0x00493390 (C4; port: its DDK object, exe pc 0x18f17) at tick 1, ref1 0x184ac (99500), port 0x14ff0 (86000). Cause is the replay harness, not 0x00493390: the port's virtual clock took 8 steps between MainLoopInit's 0x00495110 read and the tick-1 read against the original's 11, because 0x004926c0 is a no-op without MASHED_OT_AUDIOTICK (2 reads) and Replay_QPC passed 0x005ab040's QPC to the real API (1 read). Fixed behind default-OFF knob MASHED_REPLAY_QPCWRAP=1 plus MASHED_OT_AUDIOTICK=1: block 0x007f0c00 equal to ref1, ref1 compare IDENTICAL-FOR-N 1 -> 16 of 283, first NEW block now 0x0067e800 at record 16 (known T2 row 0x0067e9f8). First divergent record stays 0 (58 counted blocks, was 75).

# RESULT REPLAY-MENU-BLOCK-7F0C00-WRITER (run 60, G1, diagnosis, claude2 Opus 5.5 high)

Branch `orch/REPLAY-MENU-BLOCK-7F0C00-WRITER` from `orch/integration` ff689c541. Worktree `.worktrees\REPLAY-MENU-BLOCK-7F0C00-WRITER`
(C:, object build). Root `D:\MashedWT\REPLAY-MENU-BLOCK-7F0C00-WRITER_root` (`scripts/mashedwt_cleanup.py prep`, original\ +
original\mashed_image.bin sha256 81CC7775..., MASHED.exe b9977dab... = ref1's). Raw data `D:\MashedWT\REPLAY-MENU-BLOCK-7F0C00-WRITER_data`
(SHA-256 in `RAW_SHA256.txt`). PREREG committed alone at 34afe273d before the q2 / a1 / w1 / w2 arms. ref1 =
`D:/MashedWT/RO-REF-NAME_data/ref1`. Evidence start: `verify/raceload_20261202/RESULT_BIND-DDKCRT-ROUTE.md` (arm b2).
All files of this row are in `verify/raceload_20261202/w7f0c00/`.

## 1. Which dword (no run)

`rawdiff.py` on the ticks.bin raw words (block 0x007f0c00 is inside the raw range 0x007f0c00..0x007f1400 of both traces):
ref1 against b2, records 0..4, range 0x007f0c00..0x007f1000.

| record (tick) | 0x007f0ffc ref1 | 0x007f0ffc b2 |
|---|---|---|
| 0 (1) | 0x00000000 | 0x00000000 |
| 1 (2) | 0x000184ac (99500) | 0x00014ff0 (86000) |
| 2 (3) | 0x000184aa (99498) | 0x00014fee (85998) |
| 282 (283) | 0x00018296 (98966) | 0x00014dda (85466) |

No other dword of the block differs at any record. The difference is a constant 0x34bc (13500) from record 1 on: the
per-tick changes are equal on both sides.

## 2. Writer (watch on both sides)

Static: `xref_abs.py 7f0ffc` on MASHED.exe.unpatched: two stores, `mov [0x7f0ffc], ecx` at 0x004933b1 and 0x004933c6, both in
0x00493390. Disassembly 0x00493390..0x004933c6: `call 0x004950b0` (QPC * 3000000 / [0x00771e70]); ecx = eax + [0x00771984] -
[0x007f1030]; store at 0x004933b1; clamp to 0x30d40 (200000) at 0x004933ab / 0x004933b9, or `neg` if negative; store at 0x004933c6.
[0x007f1030] is written by 0x00493459 (in 0x00493390) and by 0x00495115 in 0x00495110 (`call 0x004950b0; mov [0x7f1030], eax;
ret`), whose only caller is MainLoopInit 0x00492779 (`xref_call.py 495110`).

| side | arm | hits on 0x007f0ffc / 0x007f1030 up to tick 2 (`o1_watch_ticks0-2.jsonl`, `w2_port_watch_ticks0-2.jsonl`) |
|---|---|---|
| original | o1: ref1 recipe (`writer_arms.py`, copy of racewriter_20261121's) + `--watch 0x007f0ffc,0x007f1030 --watch-from install --watch-stack 16`; exit 0, bootlen N 235 qpc 222 tgt 13, race anchor N 3633 dn_warp 108 (= ref1) | tick 0 N 223: 0x007f1030 = 0x13419e9b (323067547) at pc 0x0049511a (0x00495110, return 0x0049277e in MainLoopInit); tick 1 N 235: **0x007f0ffc = 0x184ac at pc 0x004933b7 (store 0x004933b1)**, then 0x007f1030 = 0x13432347 at 0x0049345f |
| port | RO_ROLOADRWCA-w2: b2's exe `mashed_re_ddk_9d642df10.exe` (mashedmod identical to ff689c541: `git diff --stat 9d642df10 ff689c541 -- mashedmod re/tools/ddkobj re/tools/bind re/match` empty), ROLOADRWCA stack, 60 frames, `MASHED_REPLAY_TRACE_WATCH=0x7f0ffc,0x7f1030` | tick 0: DataZeroFill (0x19752) and memset (0x31b9cc) write 0; **0x007f1030 at exe pc 0x18caa twice: 322122547 then 322127047** (Store7f1030_Qpc3Mhz = 0x00495110's DDK object, called from MainLoopInit); tick 1: **0x007f0ffc = 0x14ff0 at exe pc 0x18f17** (PortTop_Body_00493390 +0x27), 0x007f1030 = 322213047 at 0x18fbf |

The first port arm (RO_ROLOADRWCA-w1, 600 frames) armed the watch (613 hits) but wrote no watch.jsonl: it exits at the
0x00426030 RW-core stop, and `WatchWrite` runs only from `ReplayTrace_Finish` at WinMain exit. The 60-frame form exits
normally. (REPLAY-TICKS-FLUSH-ON-STOP, merge-queued, flushes ticks.bin on that path; it does not touch the watch.)

Both values follow 0x007f0ffc - 50000 = 4500 x (virtual-clock steps from the 0x00495110 read to the tick-1 read), qstep 15000
x 0.3 (QPF 10,000,000 at 0x00771e70): original 11 steps (99500), port 8 (86000).

## 3. Which reads are missing (measured)

Original, ref1 `calllog_boot.bin` (`origseq.py` -> `ref1_bootcalls.tsv`; o1 gives the same sequence plus one early tgt
call, `o1_bootcalls.tsv`), main-thread QPC calls after the 0x00495110 read (qpc ordinal 211) and up to the tick-1 read
(ordinal 222, return into 0x00493480's call at 0x004922c2): 0x00492d30 at 0x00492d36 and 0x00492e2c; 0x00492e90 at 0x00492eb3,
0x00492eba, 0x004932e8, 0x004932f4, 0x00493315; 0x004926c0 at 0x004926c6 and 0x0049271e; and one QPC at 0x005ab052 (return
0x005ab058) whose stack scan holds 0x005a60bf, 0x0045d414, 0x0049270a (inside 0x004926c0). detorig.js `qpcStub` hands Q to
every main-thread QPC through MASHED.exe's IAT cell, so all 10 advance the clock.

Port, diagnostic `MASHED_REPLAY_QPCLOG=1` (section 4), arms on this branch's object build (60 frames, `qpclog_*.txt`, names
from mashed_re_ddk.map with `mapname.py`):

| arm | stack | reads in the window (caller return, name) | 0x007f0ffc at record 1 | PREREG |
|---|---|---|---|---|
| q2 | ROLOADRWCAQL | Orig_00492d30 +0x6 / +0xfc; RwCore_00492e90 +0x23 / +0x2a / +0x458 / +0x464 / +0x485 (= 0x00492e90 + the original's offsets 0x23 0x2a 0x458 0x464 0x485 of 0x00492eb3 .. 0x00493315); log line `[OT_TIMER] MASHED_OT_AUDIOTICK off: 0x004926c0 stays a no-op` | 0x14ff0 (86000) | holds |
| a1 | ROLOADRWCAQLAT (+ MASHED_OT_AUDIOTICK=1) | q2's 7, then AudioTickAndAvg +0x6 / +0x5e (wrapped) and PortTop_Bound_005ab040 +0x18 via PortTop_Bound_005a60b0 +0xf (passed to the real API) | 0x17318 (95000) | holds |
| w1 | ROLOADRWCAQLATW (+ MASHED_REPLAY_QPCWRAP=1) | a1's sequence with the PortTop_Bound_005ab040 read wrapped: same 10 reads, same order as the original | 0x184ac (99500) = ref1; block 0x007f0c00 equal to ref1 at all 60 records | holds |

The object build folds `RwCore_004950b0` and `QpcTimeScaledTo3Mhz` into one body (map: exe 0x18cce = `_RwCore_004950b0 +0x1e`
is the return address `FindQpcCallSite` found in QpcTimeScaledTo3Mhz), so the RW-core frame's reads were already virtual.

## 4. Change (harness only, default OFF, ORIGTOP-ONLY)

`mashedmod/src/mashed_re/Match/PortTop_Replay.cpp` (no game RVA body touched):
- `MASHED_REPLAY_QPCLOG=1`: run-length log (key: return address, wrapped/passed, tick, caller return) of the main-thread QPC
  calls through the IAT slot from the first wrapped read to tick 2, dumped at the tick-2 entry or at WinMain exit.
- `MASHED_REPLAY_QPCWRAP=1`: the IAT QPC calls inside PortTop_Bound_005ab040 (original call 0x005ab052) and
  PortTop_Bound_005aafb0 (original call 0x005aafb5) get the virtual Q, with the same boot-step, warp and anchor handling as the
  QpcTimeScaledTo3Mhz call site. Init logs both call sites (object build: +0x12 and +0x5; VS2022: +0x11 and +0x6) and the
  summary the count of such reads.
- Stacks `verify/savelink_20261023/stacks/ROLOADRWCAQL.txt`, `ROLOADRWCAQLAT.txt`, `ROLOADRWCAQLATW.txt` (each includes the one
  before it; ROLOADRWCAQL includes ROLOADRWCA, so every arm carries the ROAUDINIT knobs).

Not changed: ROLOADRWCA.txt, any default, any bind profile, hooks.csv, PROVISIONAL.tsv, ADMITTED.tsv. Adopting the two knobs in
the ref1 compare stack changes captures on the knob path (not class P1), so it is a new open row for L0 (section 7).

## 5. Full-run compare (w2) and the knob-off control

w2 = RO_ROLOADRWCAQLATW-w2, object build fcc17afc, 600 frames, `A4_RO_CKPT=1,150,299,301,450,600`: race anchor reached at tick 300
(race.n 3335, dn_warp 3; b2: n 2405, dn_warp 3; ref1: N 3634, dn_warp 108), exit 0x52570007 at the same
`[RWC_CORE] STOP: rva 0x00426030`, meta selftest 16,647 checks 0 fails, OT_TIMER checks 3,364 failed 0, replay init self-test 76 / 0,
portstate-image PASS (0 of 8), OT_CODEPTR PASS (0 of 390), OT_AUDIOINIT PASS (0 of 12). No D3D 0x8876086C.

`detorig_firstdiv.py ref1 <run> --masks re/frida/warp_normalize.tsv,re/frida/replay_masks.tsv --ignore 0x00614400-0x00614800,0x00771800-0x00771c00`
(the evidence RESULT's options):

| run | IDENTICAL-FOR-N (NEW blocks) | first NEW block | first divergent record | counted blocks at record 0 |
|---|---|---|---|---|
| b2 (evidence) | 1 of 283 | 0x007f0c00 at record 1 | 0 | 75 |
| **w2** | **16 of 283** | **0x0067e800 at record 16** | 0 | **58** |

0x0067e800 at record 16 is the block of T2_DIVERGENCES row 0x0067e9f8 (writer 0x0043d7a3 in 0x0043d2a0 at tick 16, under the
L-168 hand-menu stand-in). `fd_ref1_RO_ROLOADRWCAQLATW-w2.md`.

Control (knob-off behaviour unchanged), 60-frame arms on this branch's exe, same compare:

| run | stack | IDENTICAL-FOR-N | first NEW block | 0x007f0ffc rec 1 |
|---|---|---|---|---|
| c1 | ROLOADRWCA | 1 of 60 | 0x007f0c00 at record 1 | 0x14ff0 |
| c2 | ROLOADRWCA | 1 of 60 | 0x007f0c00 at record 1 | 0x14ff0 |
| q2 | ROLOADRWCAQL | 1 of 60 | 0x007f0c00 at record 1 | 0x14ff0 |
| a1 | ROLOADRWCAQLAT | 1 of 60 | 0x007f0c00 at record 1 | 0x17318 |
| w1 | ROLOADRWCAQLATW | 16 of 60 | 0x0067e800 at record 16 | 0x184ac |

Run-to-run spread on the knob-off arm, c1 against c2: up to 10 differing block hashes and 6 raw words per record (unmasked
noise blocks); c1 against q2: 8 / 6 (inside that spread); c1 against b2 (other exe): 28 / 10.

Still different from record 0 (unfinished, row REPLAY-BOOT-CLOCK-BASE-7F1030): block 0x007f1000. On w2 at record 0,
0x007f1030 ref1 0x13419e9b against port 0x1335541f (the second 0x00495110 read comes after 31 virtual steps on the port,
after 210 on the original: ref1's boot log has 90 QPC reads from 0x00428af4 and 118 from 0x005ab058 before it), and seven
words 0x007f10a8 + k x 0x4c (k = 0..6) = 1 on ref1, 0 on the port.

## 6. Checks

| check | result |
|---|---|
| mashed_lock.py status before each build and arm | free, except arm w2 and the RO_ROLOADRWCA-w2 arm, which queued behind RACE-LOAD-RAND-COUNT-231 inside mashed_lock and then ran; no PRIORITY-HOLD / SOLO seen |
| test-slot --status / disk before each build | printed; C: 124-135 GB free, D: 595 GB |
| VS2022 build + object build (one `set MASHED_NO_DEPLOY=1&& set MASHED_DDKOBJ=1&& mashedmod\build.bat`), twice | Build OK both times (build_obj1.log: qpclog first form; build_obj2.log: final). Final exes: mashed_re.exe 79501ea1, mashed_re_ddk.exe fcc17afc |
| ddkobj.py check (inside the object build) | **IDENTICAL 2523/2650, DIFFERENT 89**, not-in-map 38, refusals 17, dual body 33; DIFFERENT list sorted-equal to the head's (BIND-DDKCRT-ROUTE branch list, the merged head numbers): **0 newly DIFFERENT**. Listed unit -> 100% neighbour that fell back to its VS2022 body: none (no unit changed) |
| knob boot kb1 (VS2022 exe, ROAUDINIT knobs, MASHED_DETERMINISTIC, 600 frames) | `WinMain 0x00492370 returned 0 after 600 frames`, rc 0 |
| knob boot kb2 (VS2022 exe, + MASHED_REPLAY, QPCWRAP, QPCLOG, AUDIOTICK, 60 frames) | rc 0; replay self-test PASS (0 of 136), per-tick clock checks 60 failed 0; OT_TIMER self-test PASS (0 of 841), 0x004926c0 calls 60, audio branch 60; QPCWRAP 90 reads from the two bodies |
| self-test of the change | the replay knob's own per-tick check (DAT_007f1030 = model of the virtual clock) PASS on kb2 (60 / 0); on w2 the OT_TIMER model checks 3,364 / 0 |
| rva-lint / asm-lint | NEW 0 / OK |
| PROVISIONAL dup check | `git show HEAD:re/match/PROVISIONAL.tsv \| cut -f1 \| sort \| uniq -d` prints nothing |
| match.py / relocheck / binder selftest | not run: no matched source, bind profile or promotion changed |
| G-CTRL / B / 12x4 | not run (row kind) |
| frida-<hash> in %LOCALAPPDATA%\Temp | before my first Frida run: 2 (frida-3caafea2..., frida-b807f9ae..., not mine); my only Frida run is o1, which created frida-a12b71de... (07:29:03.59, o1 data folder 07:29:03.38): **1 deleted**. At the end: 1 folder, frida-8fba0286... created 07:53:24, when I ran no Frida harness: not mine, left |

## 7. Decisions, register, rows

- No decision row and no DECISIONS.md line: nothing landed on a default or on the shared stack. P4 not used.
- [UNCERTAIN] lines: none. Every claim above rests on a run (watch, qpclog, compare) or on disassembly that the measured values
  confirm (99500 = 323167047 - 323067547; 86000 = 322213047 - 322127047).
- `re/orchestrator/T2_DIVERGENCES.md`: row 0x007f0ffc (first tick 1, writer, cause, fix knobs, follow-ups).
- New open rows (roadmap.ps1 add, section G1):
  - **REPLAY-QPCWRAP-ADOPT**: adopt MASHED_OT_AUDIOTICK=1 + MASHED_REPLAY_QPCWRAP=1 in the ref1 compare stack (or make QPCWRAP
    part of the replay knob). Knob-path change with changed captures: L0 decides (L-188).
  - **REPLAY-BOOT-CLOCK-BASE-7F1030**: block 0x007f1000 from record 0 (section 5).

## 8. Unfinished scope

- Block 0x007f1000 at record 0 (0x007f1030 base: 31 against 210 virtual steps before the second 0x00495110 read, the port
  running 0x00495110 twice, timeGetTime not virtualised on the exe; the seven 0x4c-stride words): REPLAY-BOOT-CLOCK-BASE-7F1030.
- The other 57 blocks that differ at record 0 on w2: not examined.
- Adoption of the two knobs in ROLOADRWCA: REPLAY-QPCWRAP-ADOPT.
- Load length: not measured here (rule 25); w2's dn_warp 3 is the same arm field as b2's.

## 9. Files

Committed: PortTop_Replay.cpp (QPCLOG, QPCWRAP), the three stack files, T2_DIVERGENCES.md row, and in
`verify/raceload_20261202/w7f0c00/`: this RESULT, the PREREG, rawdiff.py, xref_abs.py, xref_call.py, origseq.py, mapname.py,
writer_arms.py, run_q.py, ref1_bootcalls.tsv, o1_bootcalls.tsv, o1_watch_ticks0-2.jsonl, w2_port_watch_ticks0-2.jsonl,
qpclog_q2.txt, qpclog_a1.txt, qpclog_w1.txt, fd_ref1_RO_ROLOADRWCAQLATW-w2.md, RAW_SHA256.txt. Raw:
`D:\MashedWT\REPLAY-MENU-BLOCK-7F0C00-WRITER_data` (orig/o1, arms/*, kb/*, build logs, exe/ copies of the final exes and map).
