Row met (measured): the race load makes **202** _rand calls warp -> anchor on this branch's committed object build, ref1's 202 (was 231). Anchor ddkcrt holdrand **0xCEB0657A** = ref1's 3467666810. Ordered call log IDENTICAL for **564 of 564** events. First differing caller (head): 0x00564310 called from **0x0056504e** (return 0x00565053) inside 0x00564c80, at event 133. Cause: the factors at 0x005e5418 / 0x005cc318 were declared int (loaded with fild) where the original reads them as float (fmul dword). Load length unchanged: dn_warp 3 against ref1's 108, and the run still stops at 0x00426030 (owned by RACE-FRAME-WALL-00426030).

# RESULT RACE-LOAD-RAND-COUNT-231 (run 60, G1, race-path diagnosis then fix)

Worker claude-opus-5-5 high on claude2 (no Ghidra MCP used). Branch `orch/RACE-LOAD-RAND-COUNT-231` from orch/integration
ff689c541, worktree `.worktrees\RACE-LOAD-RAND-COUNT-231` (C:), root `D:\MashedWT\RACE-LOAD-RAND-COUNT-231_root` (prepped
with mashedwt_cleanup.py prep; original\mashed_image.bin sha256 81CC7775...), raw data `D:\MashedWT\RACE-LOAD-RAND-COUNT-231_data`
(hashes in `randlog/RAW_SHA256.txt`). Every arm carries the ROAUDINIT knobs (stack ROLOADRWCA). test-slot outside, mashed_lock inside.

## 1. Tools (one ordered call log on both sides)

| file | what |
|---|---|
| re/frida/detorig.py, re/frida/js/detorig.js | `--prov-rlog <rva,...>`: a native call-listener CModule appends (index, return address, thread id, arg0) per call to a buffer, with the record count at the warp and at the anchor. Written as `rlog_<stage>.bin/.json` (stage warp / anchor / end). Off unless the flag is given |
| verify/raceload_20261202/randlog/rlog_census.py | original arm: the ref1 recipe of rand_census.py (BIND-DDKCRT-ROUTE) + `--prov-rlog` on 23 RVAs (0x005c229b, 0x00564310, 0x00564c80, its 3 callers 0x00559c40 / 0x0055ab30 / 0x0055ae70, and their 17 callers from log/refgraph/refs.tsv) |
| verify/raceload_20261202/randlog/rlog_port.py | port arm: runs verify/savelink_20261023/run_arms.py unchanged (same env, files, RUNLOG) with its Popen replaced by a Frida spawn of the same exe. The same CModule record sits on the exe symbols at those RVAs (`_PortTop_Bound_<rva>`, else `_FUN_<rva>`, from the exe .map) plus `_ddkcrt_rand` / `_ddkcrt_srand`. The log is sent at the first NtTerminateProcess |
| verify/raceload_20261202/randlog/rlog_diff.py | window: original [at_warp, at_anchor). Port: from the PortTop_Replay PinRngs ddkcrt_srand(0x12345678) at the warp to the one at the anchor (the init self-test also seeds it, so those calls are excluded). Port return addresses are translated through the map: `_PortTop_Bound_<rva>` + offset = original rva + offset |

## 2. Diagnosis (measured)

Original arm **o2** (ref1 recipe): race anchor N 3632, **dn_warp 108** (ref1: N 3632, dn_warp 108). 564 logged calls warp -> anchor,
0 before the warp, all on one thread (tid 10328). Port arm **p2** on the head's object build (tree ff689c541 + tools only, exe
`exes/pre/mashed_re_ddk.exe` e13bd96a, ddkobj IDENTICAL 2523/2650, DIFFERENT 89, the same list as run 59 drain 5): 622 events in the window.

Per callee and caller site, warp -> anchor (`randlog/diff_p2.md`):

| callee | caller site (return) | original | port (head) |
|---|---|---|---|
| 0x00564c80 | 0x00559d20 (call 0x00559d1b) | 36 | 36 |
| 0x00564c80 | 0x0055ab7f (call 0x0055ab7a) | 24 | 24 |
| 0x00564c80 | 0x0055af0d (call 0x0055af08) | 0 | 0 |
| 0x00564310 | 0x00564d91 (call 0x00564d8c) | 60 | 60 |
| 0x00564310 | 0x00564de3 (call 0x00564dde) | 58 | **72** |
| 0x00564310 | 0x00565053 (call 0x0056504e) | 84 | **99** |
| 0x005c229b | 0x0056431c (call 0x00564317) | 202 | **231** |
| 0x00559c40 | 0x0047fc14 / 0x0047fdb4 / 0x004800b6 | 12 / 15 / 9 | 12 / 15 / 9 |
| 0x0055ab30 | 0x0048026b | 24 | 24 |
| 0x0047d080 / 0x0047fad0 / 0x0047fc40 / 0x0047ff70 / 0x00480100 | as listed in diff_p2.md | 24 / 12 / 1 / 2 / 1 | same |

The ordered (callee, caller site) sequence is **identical for the first 133 events**. At event 133 the original's 0x00564c80
call (entered from 0x00559d1b) has returned and 0x00559c40 is entered again from 0x0047fdb4. The port's call goes on into
0x00564310 from **0x0056504e** (return 0x00565053): 0x00564c80 descends further in the port than in the original. So every count
upstream of 0x00564c80 matches (the same 60 calls in the same order), and the difference is in what 0x00564310 returns to 0x00564c80.
All 231 port `_ddkcrt_rand` calls in the window return to 0x0056431c inside `PortTop_Bound_00564310`. Before the warp pin the only
callers are the init self-test (8 rand, 2 srand). This answers the BIND-DDKCRT-ROUTE register line by measurement.

**Cause.** The head's object build links the DDK compile of re/match/rwl05/00564310.c (ddkobj DIFFERENT, 593 of 624 B). That
source declared `MGLOBAL(int, _DAT_005e5418, ...)` and `MGLOBAL(int, _DAT_005cc318, ...)`. The original reads both as float operands:
`fmul dword ptr [0x005cc318]` at 0x00564329 and `fmul dword ptr [0x005e5418]` at 0x00564347. The image bytes are cccccc3e (0.4f) at
0x005e5418 and 9a99193f (0.6f) at 0x005cc318. The port body loads them with `fild dword ptr [0x5cc318]` / `fild dword ptr
[0x5e5418]` (disassembly of `_PortTop_Bound_00564310` at exe 0x0005b16c / 0x0005b172), which is the integer value of those bits.
That changes the octant tests that decide whether 0x00564c80 walks on. equiv.py on the head source:
`x87-region: ... fild m4[const:3f19999a] | fld m4[ecx+0x10]`.

## 3. Fix

re/match/rwl05/00564310.c: both factors are declared `float`, with the addresses cited in a comment. Nothing else changed.

- match.py --bytes: 15.4% -> **20.6%** (565 of 644 B differ). The body is not byte-matched: the x87 schedule differs.
- equiv.py (branch): `0x00564310 NOT-PROVEN x87-region: region ours +0x0 / orig 0x00564310 x87 instruction 1 differs: fld m4[const:3ecccccc] | fld m4[ecx+0x10]`.
- relocheck.py: **BAD** (12 checked, the operand offsets shift because the instruction order differs). The head source is BAD too
  (2 checked). Every absolute reference resolves to 0x005e5418 / 0x005cc318.
- The edited file is no longer the source the replay verified, and equiv is NOT-PROVEN, so the body is listed in
  **re/match/PROVISIONAL.tsv** (one new row 0x00564310, status provisional, class P4 on clean-arm evidence; line in
  log/orch/DECISIONS.md). Never C4 by that status. ddkobj then keeps the VS2022 compile of the fixed source for this RVA
  (`_PortTop_Bound_00564310` from PortTop_00564310.obj).

Measured on the fixed source, in both object-build forms:

| arm | exe | _rand warp -> anchor | ordered log vs original | anchor ddkcrt holdrand | dn_warp | race.n | stop |
|---|---|---|---|---|---|---|---|
| p2 (head source, Frida) | pre e13bd96a | 231 | identical for 133 of 564 | (0xEA6BF8E1 in run 59 b2) | | | 0x00426030 |
| f1 (float source, DDK body linked, Frida) | fix 746a9039 | **202** | **identical 564 of 564** (rand path 524 of 524) | | | | 0x00426030 |
| b1 (same exe, plain arm) | fix 746a9039 | | | **0xCEB0657A** | 3 | 2405 | 0x00426030 |
| pr1 (float source, PROVISIONAL: VS2022 body, Frida) | prov e6b61f50 | **202** | **identical 564 of 564** (rand path 524 of 524) | | | | 0x00426030 |
| **pb1** (committed form, plain arm) | prov e6b61f50 | | | **0xCEB0657A** | **3** | **2405** | 0x00426030 |

pb1 is the committed form (aa393bb3e: the source plus the PROVISIONAL row; the exe was built from exactly those two files before the
commit). Load length (rule 25): dn_warp **3** measured on this branch's object build, not on the head's. ref1's is 108, so the
load-length gap is unchanged by this row. The rand count was not what set the load length.

ref1 replay compare (`detorig_firstdiv.py D:/MashedWT/RO-REF-NAME_data/ref1 <arm> --masks warp_normalize.tsv,replay_masks.tsv
--ignore 0x00614400-0x00614800,0x00771800-0x00771c00`): b1 and pb1 both give **IDENTICAL-FOR-N 1 of 283, first NEW block 0x007f0c00
at record 1, first divergent record 0 (tick 1)**. That is run 59's verdict: all 283 records are menu-phase ticks before the warp, and
this row does not touch them (`randlog/fd_ref1_RO_ROLOADRWCA-b1.md`, `-pb1.md`).

## 4. Checks

| check | result |
|---|---|
| mashed_lock.py status before every build, arm, selftest | free (once HELD by RACE-FRAME-WALL-00426030's game run, not PRIORITY-HOLD / SOLO: build started, arms waited inside the lock) |
| test-slot --status / disk | printed before each build. C: 135 -> 124 GB free, D: 596 GB |
| VS2022 build | Build OK (3 builds: obj1 head, obj2 fix, obj3 fix + PROVISIONAL); mashed_re.exe 38e3370f (obj3) |
| object build (MASHED_DDKOBJ=1) | Build OK, link rc 0, every build |
| ddkobj.py check (in build.bat) | head tree: IDENTICAL 2523/2650, DIFFERENT 89 (= run 59 drain 5). Fix before listing: 2523/2650, 89, the same list. **Committed form: IDENTICAL 2523/2649, DIFFERENT 88**: the only change is 0x00564310 leaving the check (now provisional, VS2022 body). **0 newly DIFFERENT.** not-in-map 38, refusals 17, dual body 33, provisional kept VS2022 294 units (was 293). Listed unit -> 100% neighbour that fell back to its VS2022 body: none |
| binder selftest --applied | **PASS** every profile (`randlog/binder_selftest_applied.txt`): raceload 367 / 172 / 42, audio 468 / 93 / 69, bulk 97 / 227 / 175 (86 moved lines all named), raceframe 269 / 167 / 116, renderframe 100 / 116 / 45, gates 3 / 35 / 9, every plan IDENTICAL; BINDINGS.tsv IDENTICAL |
| knob boot kb1, VS2022 exe (obj3), ROAUDINIT knobs, 600 frames | `WinMain 0x00492370 returned 0 after 600 frames`, Present 0x00000000, self-tests PASS |
| self-tests on pb1 | replay init self-test 76 checks 0 failed; meta selftest 16,647 checks 0 fails; portstate-image PASS (0 of 8); OT_CODEPTR PASS (0 of 390); OT_AUDIOINIT PASS (0 of 12); RWC-DEVICE PASS |
| match.py --bytes / relocheck (RULE 9) | 0x00564310: 20.6%, relocheck BAD (above). Newly bound by match 0, by replay-C4 0; 1 PROVISIONAL body (0x00564310, was a linked DIFFERENT replay-C4 body) |
| equiv.py | 0x00564310 NOT-PROVEN x87-region (branch equiv.py = head's; an equiv verdict counts only on the merged equiv.py) |
| PROVISIONAL dup check | `git show HEAD:re/match/PROVISIONAL.tsv \| cut -f1 \| sort \| uniq -d` prints nothing |
| publish.sh dry build | publish.sh has no dry mode (it stages and deploys). Its build step replayed by hand: `git archive HEAD` of the archive_paths.txt paths into D:\MashedWT\RACE-LOAD-RAND-COUNT-231_data\lanbuild, MASHED_MATCH_MAIN = main checkout, MASHED_NO_DEPLOY=1, MASHED_LOCK_WAIT=off, build.bat on aa393bb3e: **Build OK** (exe 3158 of 3158 TUs compiled, ddkcrt_exe.lib built, mashed_re.exe 4,484,096 B; lanbuild.log). No stage, no deploy |
| D3D 0x8876086C | no |
| G-CTRL / B / 12x4 | not run (row kind) |
| frida-<hash> in %LOCALAPPDATA%\Temp | 0 before my first harness run, 8 after my last. 6 are mine, matched to my runs by creation second (o1 07:25:58, o2 07:26:33, p1 07:33:12, p2 07:33:31, f1 07:41:29, pr1 07:48:45): **6 deleted**. 2 left (07:34:56, 07:37:22, created while RACE-FRAME-WALL-00426030 held the game lock), not mine |

## 5. Register, decisions, rows

- log/orch/DECISIONS.md (live): one `auto, class P4 | RACE-LOAD-RAND-COUNT-231 | 0x00564310 ...` line.
- re/orchestrator/UNCERTAIN_REGISTER.md: +2 lines. (1) The BIND-DDKCRT-ROUTE line "all 231 calls come from
  PortTop_Bound_00564310" is answered by measurement (p2). (2) [UNCERTAIN] verify/provinsitu_ref1_20261121/PROMOTIONS.tsv lists
  0x00564310 IDENTICAL-FOR-600 (c4=frida-replay) for the int-factor source, and this measurement contradicts it on the race
  load. No run explains it yet.
- Greps (L-189): gate_verdicts_manual.tsv has no line for 0x00564310 / 0x00564c80. UNCERTAIN_REGISTER had the BIND-DDKCRT-ROUTE line above.
- New open row **RECLASSIFY-00564310-REPLAY-C4** (roadmap.ps1 add): re-run the PROV-INSITU replay of 0x00564310 with both
  sources against ref1, explain the IDENTICAL-FOR-600, then re-classify. hooks.csv is not touched here.

## 6. Unfinished scope

- Load length 3 against 108 (0x00567350, run 59) and the stop at 0x00426030: not this row's (RACE-FRAME-WALL-00426030 owns 0x00426030).
- Menu-phase compare divergence at record 0 (block 0x007f0c00): REPLAY-MENU-BLOCK-7F0C00-WRITER's.
- The replay-C4 status of 0x00564310: row RECLASSIFY-00564310-REPLAY-C4.
- 0x00564310 stays PROVISIONAL until a source that is byte-identical or EQUIV exists (x87 order).

## 7. Files

Committed: the tools (section 1), re/match/rwl05/00564310.c, re/match/PROVISIONAL.tsv (+1 row), re/orchestrator/UNCERTAIN_REGISTER.md
(+2), this RESULT, randlog/{diff_p2.md, diff_f1.md, diff_pr1.md, fd_ref1_RO_ROLOADRWCA-b1.md, fd_ref1_RO_ROLOADRWCA-pb1.md,
binder_selftest_applied.txt, RAW_SHA256.txt}. Live: log/orch/DECISIONS.md (+1), ledger rows RACE-LOAD-RAND-COUNT-231 and
RECLASSIFY-00564310-REPLAY-C4. Raw: D:\MashedWT\RACE-LOAD-RAND-COUNT-231_data (orig/o2, arms/RO_ROLOADRWCA-{p1,p2,f1,pr1,b1,pb1},
kb/kb1.log, exes/{pre,fix,prov}, build logs, lanbuild; SHA-256 in randlog/RAW_SHA256.txt).
