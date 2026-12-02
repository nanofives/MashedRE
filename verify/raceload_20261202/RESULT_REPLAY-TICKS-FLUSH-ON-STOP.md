ticks.bin holds 300 records == meta ticks.total 300 on RO_ROLOADRWCA-b2 and b4 (committed object build, was 283 of 300); both runs end at the same stop as before the change (0x00426030, exit 0x52570007); full-run ref1 compare IDENTICAL-FOR-N 1 of 300 (was 1 of 283), anchor-aligned 0 of 0 (the arm still stops before the first race tick record).

# RESULT REPLAY-TICKS-FLUSH-ON-STOP (run 60, G1 point 3c, top-down row)

Worker claude-sonnet-5-5 medium on claude2. Branch `orch/REPLAY-TICKS-FLUSH-ON-STOP` from fad6e3948. Raw data `D:\MashedWT\REPLAY-TICKS-FLUSH-ON-STOP_data`.

## 1. Cause and change
- Writer: `ReplayTrace_Tick` fwrite at PortTop_ReplayTrace.cpp:506 into a 1 MiB `setvbuf` stream (:471); the only flush was `fclose` in `ReplayTrace_Finish` (:536). Stop paths call `ExitProcess`, so Finish never ran and the unflushed tail was lost (previous arm: 6,291,456 B = 6 x 1 MiB, 283 records of 22,204 B).
- Fix (no per-tick flush, per L0): new `ReplayTrace_Flush()` (fflush ticks.bin + `WriteMeta(-1)`, no-op with the trace off), called before `ExitProcess` / at fault on: `RwCore_Stop` (RwCore_Knob.cpp, named RW-core stop, the 0x00426030 path), the MASHED_RWC_FRAME boot-end exit (RwCore_Knob.cpp), `RwCore_Veh` AV handler (RwCore_Knob.cpp), `CodePtrStop` (PortTopCodePtr.cpp) and `CodeTrap::Stop` (CodeTrap.cpp). The Compat files call it only under MASHED_STANDALONE. Nothing runs unless MASHED_REPLAY_TRACE is on, so no default-path code changes.

## 2. Measured
| item | RO_ROLOADRWCA-b2 | RO_ROLOADRWCA-b4 |
|---|---|---|
| ticks.bin bytes / record bytes | 6,661,200 / 22,204 | 6,661,200 / 22,204 |
| records vs meta ticks.total | **300 == 300** | **300 == 300** |
| stop | `[RWC_CORE] STOP: rva 0x00426030`, exit 0x52570007 | same |
| race anchor / race.n / dn_warp | tick 300 / 2405 / 3 | same |
| selftest (meta) | 16,647 checks, 0 fails | same |
| replay init / portstate / OT_AUDIOINIT self-tests | 76 (0 failed) / PASS 0 of 8 / PASS 0 of 12 | same |
Exe `mashedmod/build/ddkobj/mashed_re_ddk.exe` sha256 d762e2b3..., stack ROLOADRWCA (ROAUDINIT knobs), root `D:\MashedWT\BIND-DDKCRT-ROUTE_root` (original\ + mashed_image.bin), test-slot outside, mashed_lock inside. ticks.bin sha256: b2 0427467a..., b4 f15e58b8... (they differ run to run, as the real QPC reads do).

Compares (masks `re/frida/warp_normalize.tsv,re/frida/replay_masks.tsv`, ignore `0x00614400-0x00614800,0x00771800-0x00771c00`, `--no-statics`; ref1 = RO-REF-NAME_data/ref1):
- full run ref1 vs b2 and vs b4: **IDENTICAL-FOR-N 1 of 300**, first NEW block 0x7f0c00 at record 1 (before: 1 of 283). `fd_full_RO_ROLOADRWCA-b2_flush.md`.
- `--align-anchor` ref1 vs b2 and vs b4: **0 of 0**, run has no record after the race anchor (offset +105 clock frames declared, ref dn_warp 108 vs 3). `fd_aligned_RO_ROLOADRWCA-b2_flush.md`. The lost 17 records were all before the anchor, so this number does not move: the arm stops in the first render frame after the anchor, before the tick-301 boundary.

## 3. Checks
| check | result |
|---|---|
| VS2022 build and object build | Build OK both (build_obj2.log) |
| ddkobj.py check | **IDENTICAL 2523/2650, DIFFERENT 89**, same list as before the change (ddkobj_check.log vs ddkobj_check2.log DIFFERENT lists byte-equal), 0 newly DIFFERENT |
| binder / bindings | no rule or binding touched |
| PROVISIONAL dup check | prints nothing |
| default gates | not run (top-down row); the change is behind MASHED_REPLAY_TRACE only |
| frida-<hash> folders | no harness run: 0 created, 0 deleted (3 present at start, 7 at end, from other sessions) |

## 4. Slip, reported
First arm pair ran the VS2022 `mashed_re.exe` instead of `build\ddkobj\mashed_re_ddk.exe`: it ended on AV 0xC0000005 at exe+0x1316F5 writing 0x001EF3C8 (the VS2022 fault already recorded in RESULT_BIND-DDKCRT-ROUTE.md section 6, v1 row), race not reached, but ticks.bin there already held 300 == 300 with the per-record flush then in place. That flush was removed afterwards (L0). Not a finding about the object build.

## 5. Not done
- AV-handler path flush is built but not exercised on the object build (the object build does not fault here); the VS2022 AV run above exercised the earlier per-record variant only.
- No anchor-aligned race-tick number: needs a port arm past 0x00426030 (RACE-FRAME-WALL).
