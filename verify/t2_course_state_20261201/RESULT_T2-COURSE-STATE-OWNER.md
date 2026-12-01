Measured up to the race-load stop 0x0055F800 on the object build: (2) the hand course loader does not write the course states, 0 calls to its five pieces and no hand writer at any of the 8 watched dwords, and the matched chain writes them (one owner, no second owner found). (3) 0x0047b9b0 is still bound to Save::RunTrackPowerupsScript (L-114) at the 0x0045bae0 call site, 1 call. On the same arm the matched body PortTop_Bound_0047b9b0 runs 2 times on the race-load path through the exe's Lua VM.

# RESULT T2-COURSE-STATE-OWNER (run 58, G3, evidence-only row)

Branch `orch/T2-COURSE-STATE-OWNER` from orch/integration 9151b7651, worktree `.worktrees\T2-COURSE-STATE-OWNER` (object
build, so under `.worktrees\`, RULE 10). Worker claude-opus-5-5 medium, claude2. **No source, binder state, tracker or knob
change**: the only committed files are this folder (RESULT, the Frida write-watch tool, small extracts). Binds nothing.
Private root `D:\MashedWT\T2-COURSE-STATE-OWNER_root` (`mashedwt_cleanup.py prep original`, plus `original\mashed_image.bin`
from `re/tools/image/extract_image.py` on MASHED.exe.unpatched, sha256 81cc7775..., RULE 15). G-CTRL / B / 12x4: not run
(evidence-only row, no exe change).

## 0. Verdict

| item | result |
|---|---|
| L-190 (2), L-113: does the hand loader write the five course states on a ROLOADRWC arm? | **No, up to the stop 0x0055F800.** Entry counts (object build, Frida): `TrackRenderer::Load` 0, `Ai_BridgeLoad` 0, `CourseTableState_OnCourseLoad` 0, `GameModeState_OnCourseLoad` 0, `PathNodes RunLapData` 0. Hardware write watch on 8 dwords: no trap in hand-loader code |
| who writes them | the matched chain under `PortTop_Bound_00426e10`, plus the image load and the replay warp (section 2) |
| second owner | **none found** on this arm, so the row stays evidence-only |
| L-190 (3), L-114: is 0x0047b9b0 still bound to Save::RunTrackPowerupsScript? | **Yes, at one call site.** 0x0045bae0's call (`Orig_0045bae0` 1 call, before the warp, on the 0x00402750 boot path) goes to `PortTop_PWI_Call0047b9b0` -> `RunTrackPowerupsScript` (1 call). Log: `rva 0x0047b9b0: deviation L-114, hand runner Save::RunTrackPowerupsScript on the span 0x007f0a40: 4925 bytes, 39 Set_Track_Powerups calls, 0 statements skipped, from piz` |
| the matched 0x0047b9b0 on the same arm | `PortTop_Bound_0047b9b0` **2 calls**, from `PortTop_Bound_0047a020` (COURSE.LUA, 1) and `PortTop_Bound_0047a0f0` (LAPDATA.LUA, 1). The 0x00644158 write comes from `PortTop_Bound_0047a180` with `_callCclosure` / `_luaD_call` / `_luaV_execute` in its backtrace, so the exe's Lua 4.0 VM runs a script on this path |
| stop | exit 5634048 = **0x0055F800** (caller 0x0055f450) on every arm, after `Searching piz for LAPDATA.LUA`, same as RACE-LOAD-005595D0. race.n 0, reached false |
| race frame body on a knob-on arm | no |

## 1. Arms (object build mashed_re_ddk.exe 00b6b9db, ROLOADRWC knob set)

Env: `A4_PLAN=1 run_arms.py RO_ROLOADRWC-<tag>` with `A4_EXE=mashedmod/build/ddkobj/mashed_re_ddk.exe`,
`A4_ROOT=D:/MashedWT/T2-COURSE-STATE-OWNER_root`: MASHED_DETERMINISTIC=1 MASHED_DET_FRAMES=600 MASHED_ORIG_TOP=1
MASHED_OT_RACELOAD=1 MASHED_PORTSTATE_IMAGE=1 MASHED_REPLAY=verify/replayoracle_20261113/replay_trace.json
MASHED_REPLAY_TRACE=<arm dir> MASHED_REPLAY_TRACE_CKPT=1,150,299,301,450,600 MASHED_RWC_CORE=1 MASHED_RWC_FRAME=1
MASHED_RWC_FRAME_N=100000 MASHED_WIN_POS=primary-bl (`env_f.txt`). Every run: test-slot outside, `mashed_lock.py run` inside,
`mashed_lock.py status` first.

| arm | tool | result |
|---|---|---|
| RO_ROLOADRWC-w1, -w2 | run_arms.py with A4_RO_WATCH (the exe's own DR watch, PortTop_ReplayTrace.cpp:173) | exit 0x0055F800, 8 s / 6 s; watch armed, `hits 1` each in meta.json. The hit list (watch.jsonl) is written only by ReplayTrace_Finish, which the stop exit does not reach, so these arms give a count only. Replaced by the Frida watch below |
| f1, f2 (set 1), f3 (set 2) | `watch_writes.py` (this folder): 4 x86 hardware write watchpoints on the main thread, set before resume; each trap streams pc + fuzzy backtrace, mapped with mashed_re_ddk.map | exit 0x0055F800 each, 6 s; f1 = f2 without backtraces |
| s<va> x 6 | same tool, one address per run, to tell which dword a trap hit (the trap does not say) | `single_watch_summary.txt` |
| c1 | `verify/bindgates_20261127/tools/count_body.py`, 17 symbols | `count_c1.txt` |
| RO_ROLOADRWCC cc1, fc2, fc3 (count mode, MASHED_OT_RL_STOPS=count, reported apart) | count_body / watch_writes | counts and writer sets identical to c1 / f2 / f3; the load does not get further in count mode (RACE-LOAD-005595D0 section 1: AV in 0x0055fe10) |

Set 1 = 0x005f2770 (AI image), 0x005f2570 (course tables), 0x0066d6d8 (course block C+0x16240 count), 0x0067f17c
(course-index word). Set 2 = 0x00644158 (the 0x00426c00 getter's word), 0x0063d7e4 (selector written by 0x0041e870),
0x00663658 (course block C+0x0c1c0, first node record), 0x0063ba7c (course-index word). The five states and their hand
owners are the L-113 table (verify/portorigtop_20261109/RESULT_PORT-OT-TRACKLOAD.md section 2).

## 2. Writers per dword (pc = instruction after the store, symbol from the map)

| dword | writers on the arm (trap count), caller chain from the backtrace | hand writer |
|---|---|---|
| 0x005f2770 | `CopyUpLargeMov` 4 under `PortStateImage_Apply` (the MASHED_PORTSTATE_IMAGE copy; value ends 0x005f2728) | none (`Ai_BridgeLoad` 0 calls). Matched 0x004235b0 / 0x00423630 also 0 calls before the stop |
| 0x005f2570 | `CopyUpLargeMov` 4 under `PortStateImage_Apply` (value 0x1e) | none (`CourseTableState_OnCourseLoad` 0 calls) |
| 0x0066d6d8 | `_MemsetInline` 1 under `Orig_004b6520` <- `PortTop_Bound_0047a0f0+0x1f` <- `PortTop_Bound_00426e10+0x14e`; `PortTop_Bound_00478660+0x3b` 1 (value 0x1e) | none (`RunLapData` 0 calls) |
| 0x00663658 | `___ddkreg_004785e0+0x40` 1 and `RwCore_004c39b0+0xd7` 1, both under `FUN_004785e0` <- `PortTop_Bound_00478660+0x176` | none |
| 0x0063d7e4 | `TrackNodeRecordScan` (= 0x0041e870) 2 (+0x11, +0x29; value 0x005f33f8) <- `PortTop_Bound_00426e10+0xa3` | none (the hand path's 0x0041e870 call sits in `CourseTableState_OnCourseLoad`, 0 calls) |
| 0x00644158 | `_MemsetInline` 1 under `Orig_004b6520` <- `PortTop_Bound_0047a020+0x3e` <- `PortTop_Bound_00426e10+0x11c`; `PortTop_Bound_0047a180+0x21` 1 (value 0x1e) under the Lua VM | none (AiControllerAB.cpp writers: no trap) |
| 0x0067f17c, 0x0063ba7c | `Replay_QPC` 1 each = the replay warp `DoWarp` (PortTop_Replay.cpp:274 writes c.track to both, value 0), the harness side of detorig.js's warp | none (`GameModeState_OnCourseLoad` 0 calls). No matched writer before the stop either |

The fuzzy backtrace frames past the first symbol of the image-copy traps (`PortTop_Bound_004270f0+0x13f` repeated) are stack
residue, not a chain, and are not cited.

## 3. Register and VERDICTS hits (L-189), `register_grep.txt`

- UNCERTAIN_REGISTER.md: 0x00426e10 line 93 (BIND-GATES-ALLKNOBS, the gate bodies reached only from bound callers on the
  race-load path), 0x0047a020 line 50 (RACE-COURSELUA-BODIES, equiv.py does not end), 0x00479330 / 0x00478660 line 51
  (relocheck BAD is code shift), 0x0047a180 lines 107 / 112 (RACE-LOAD-LUA-2, settled at link level), 0x0055f800 line 44
  (PORT-OT-RACE checkpoint 2, count-mode fault). No hit for 0x0047b9b0, 0x0041e870, 0x0047a0f0, 0x004235b0, 0x00423630,
  0x0040d270, 0x00426c00, 0x004785e0, 0x004c39b0, 0x0047a130, 0x004b6520, 0x004270f0.
- VERDICTS tables: c4rmatchbatch PASS (byte-identical, relocheck OK) for 0x0047b9b0, 0x00426e10, 0x0041e870, 0x0047a0f0,
  0x0047a130, 0x0047a180, 0x004235b0, 0x00423630, 0x00426c00, 0x004270f0, 0x004b6520, 0x0045bae0; provinsitu_ref1 VERDICTS
  IDENTICAL-FOR-600 for 0x0047a020, 0x00479330, 0x00478660, 0x004785e0, 0x004c39b0; CRASH for 0x0055f800 (provinsitu_ref1
  VERDICTS.tsv:296); provcrash CRASH_VERDICTS.tsv:6 for 0x00440bc0 (the registrar).

## 4. Checks run

| check | result |
|---|---|
| mashed_lock.py status before each build and arm | free, except before w1 (HELD by FIX-0055F800-CRASH; `mashed_lock.py run` waited) |
| test-slot --status / C: free before builds | printed; C: 148 GB free, D: 585 GB free |
| VS2022 build (MASHED_NO_DEPLOY=1) | Build OK, mashed_re.exe 8d08f454 |
| object build (MASHED_DDKOBJ=1) + ddkobj check | Build OK. `IDENTICAL 2473/2584 DIFFERENT 85 ... refusals 17 ... provisional kept VS2022 273 units + 7 fns, dual body 33, fn-addr refs ok 66 bad 0` = the head numbers (9151b7651); the DIFFERENT list is the head's, no newly DIFFERENT unit, no listed unit -> 100% neighbour fallback (no source changed) |
| arms w1, w2, f1-f3, 6 single-address, c1, count-mode cc1 / fc2 / fc3 | sections 1-2; every arm exit 0x0055F800 or process end at the stop, no crash |
| UNCERTAIN_REGISTER / VERDICTS grep | section 3 |
| binder selftest, match.py, relocheck, equiv, PROVISIONAL dup check | not run: no binder input, source or PROVISIONAL.tsv changed (evidence-only row) |
| knob boot (600 frames) | not run: the exe is unchanged from the head |
| G-CTRL / B / 12x4 | not run (row kind) |
| frida-<hash> folders in %LOCALAPPDATA%\Temp | 5 before, 13 after, the 13 new ones = this row's 13 Frida sessions, deleted by name (13); 0 left. The 5 present before were gone by the end, not deleted by this row |

## 5. Unfinished scope, next

- **Past 0x0055F800 is not measured.** The race load stops there on every arm (count mode too), so any hand writer that would
  run later in the load is not observable here. `TrackRenderer::Load` has 0 calls up to the stop. Re-run sets 1 and 2 and the
  c1 counter (commands in section 1, tool in this folder) once FIX-0055F800-CRASH lets the load pass that stop, and before the
  first tick compare.
- 0x0067f17c / 0x0063ba7c are written only by the replay warp before the stop. The original-side writer of these words is the
  0x0040d270 chain (L-113 table); whether the matched chain writes them after 0x0055F800 is open with the item above.
- L-114 follow-up for L0: the race-load path now runs the matched 0x0047b9b0 and a Lua VM, while 0x0045bae0's site still uses
  the hand runner. Whether that site can drop the deviation (L-114 option (a)) is a separate row, not taken here.
- The exe's own write watch (A4_RO_WATCH) loses its hit list when the run ends at a race-load stop (ReplayTrace_Finish not
  reached). Harness item, not fixed here.

## 6. Raw files (`D:/MashedWT/T2-COURSE-STATE-OWNER_data`)

| file | sha256 |
|---|---|
| build_vs_1.log | f5aaaab4438bd6c19036191c6baf24c10ad59339356a7871cc7b98bd48a77743 |
| build_ddk_1.log | 78502762eb713ec2757232b965f06763d3afbc729c1866af4ac4af53cb8465ee |
| arm_w1.console.txt / arm_w2.console.txt | c1fd0d5ec58b99138ba1c7740f7a6f48ee983f9af95c9da081c8cbfd3b50a2b7 / 9b3708cb1997ff52cc8926799688db99ee522000a5179b41557c78b57459e325 |
| arms/RO_ROLOADRWC-w1.log / -w2.log | 2f966de22556bd714cbae5d2587643a86a9917d04c942cdd362b7f6d7e5f8ce6 / fd141461a0ef3176cb34754fe5a96b5d96079ef75479190321de3e4a8163ce64 |
| arms/RO_ROLOADRWC-w1/meta.json / -w2/meta.json | 9c7d505af1bc880d7872557838c04671fbf8e12b4d5880c063a6680c25ecd2d6 / a6f76584d31bec4a203c947c8200460fa3aecd129ec86165d0693a3cf4a4ce17 |
| watch_f1.txt / watch_f2.txt / watch_f3.txt | bc58cb796154fbac9b3e74d1db53eb6935a363f3c9746f726f351db36ac9c786 / 848352b5e9a7388c5789ab5815237fe225842030b60e30d7ccadae80437feec0 / 57473a1fec4517756684f87ab2bcca845e6e4e5bb837582dcf27c7a9df872691 |
| watch_s005f2770 / s005f2570 / s0066d6d8 | 4d6ec3777e576472a7e93375381ab0768b91f79cea79406283e91723f2d2e218 / 5c372a570062e0bf4a355546d8948e462dacc7bae24b82de14852d8b3aac72e3 / 33fefb1825c933c5ac6d38fdd69c1fe0b183ed3f3036039181bf8e85191699b7 |
| watch_s0067f17c / s00644158 / s0063ba7c | 6a4feec181663e33b5fd74c05b3781b5ffc4612ce81dd289a7e5abd9ee9cd1ee / 70d8f896070aa2c83c0acbf6f2a31987512060c342bae5263d1522b9a3e3f037 / 464194f626db48764a4f3cbf9bc2081b57ab9f9439b306233faebbd32d640f1f |
| watch_fc2.txt / watch_fc3.txt (count mode) | 537685c1e763203e6b5c1c1e7fc45986aaa065c2899606aac734ec348db3d038 / 0facef9ebfedc19b60eec33073a4b512e83f9bea1fd58295156bd5c7c0c1d3f9 |
| count_c1.txt / count_cc1.txt (count mode) | 3fb32998124e85b1d903433b93a0b256f81d63b3d69dceaea2a7533a9cec0c09 / df85cc6e14d4555fff959137bd13e9dd8318b4cfdb163563d8bec1b1f5c5e1ec |
| env_f.txt | 0471f3a733c563e6ae55b7a7fd1bf157d9968d3a4a4ed693a6c433bd447fecd6 |
| frida_before.txt / frida_after.txt / frida_new.txt | 43cb73ddb307a1e792f8bcf41790f6bf50ba04504dc8f47a2248d7b3b07cfb41 / 16ef38152cfadf5bcf05de4fd85fd4672d450a5b32533ed311f9d01f6d707f6f / same |
| prep.log | 7eb70257593da06f682a3ddda54a9d260d4fc514f645237f5ca74b08f8da61a6 |
| root original\mashed_image.bin | 81cc77758ffe93ac0b681eb1fed3d63912d25e7d059503af6d4f871dea9afcd8 |
| worktree mashedmod/build/ddkobj/mashed_re_ddk.exe / .map | 00b6b9dbc528a5972f613e05bb0024e3fc68cce845b69cfe7d10092c727f32c2 / 37bb9af7997994493fe183fbb9e8b761d6e224cc7728053b58a4a7efa433d84c |
| worktree mashedmod/build/mashed_re.exe | 8d08f45463e1635e0dc01df2372a19f6f891fffee7d3ee64e78bb79fbd87b3cb |

Committed here: this RESULT, watch_writes.py (the tool), watch_f2.txt, watch_f3.txt, count_c1.txt, single_watch_summary.txt,
register_grep.txt.
