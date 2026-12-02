Row met (decision B numbers measured, the race load completes on the committed object build), G1 parity not met: (1) load length dn_warp 3 against ref1's 108 (0x00567350: 1/6 diverged at tick 304, not its write); (2) race.n 2405, race anchor reached at tick 300; (3) ref1 compare IDENTICAL-FOR-N 1 of 283, first divergent record 0 (tick 1, menu phase, before the warp), first NEW block 0x007f0c00 at record 1, no race tick compared (the arm exits at the first render frame); (4) CUT walls 22 -> 21 (6,903 -> 6,869 B), race-load stops 0; stop RVA 0x00426030 (RW-core missing, first render frame after the anchor, outside the G1 load). New measured divergence inside the load: 231 _rand calls on the port against ref1's 202 (row RACE-LOAD-RAND-COUNT-231)

# RESULT BIND-DDKCRT-ROUTE (run 59, G1, binder tool row (RULE 2) + race-path arm)

Worker claude-opus-5-5 high on PFB. Branch `orch/BIND-DDKCRT-ROUTE` from 60ec99fee, prep merge of 97af7c451
(RACE-LOAD-STOP-00563020, fast-forward), then `git -c merge.autoStash=false merge orch/integration` at **3ae89d5c0** after
`git merge-base --is-ancestor 97af7c451 orch/integration` held (drain 4). **RULE 12: every check below ran on the merged
tree** (selftest, both builds, ddkobj check, the counted arm b2, the VS2022 runs). Worktree `.worktrees\BIND-DDKCRT-ROUTE`
(C:), root `D:\MashedWT\BIND-DDKCRT-ROUTE_root` (original\ + original\mashed_image.bin sha256 81CC7775..., MASHED.exe
b9977dab = ref1's), raw data `D:\MashedWT\BIND-DDKCRT-ROUTE_data` (hashes in RAW_SHA256.txt).

## 1. The ddkcrt route (tool row, RULE 2)

| file | change |
|---|---|
| re/tools/bind/porttop_bind.py | rule kind `ddkcrt <rva> <member> <symbol>`; `resolve_ddkcrt()` refuses a rule unless the member's symbol bytes equal the original at the rva with relocation fields masked; the planner gives the rva `('reuse', 'ddkcrt' + symbol, 'ddkcrt:<member>:<symbol>')` ahead of every stop rule (same place as the `lib` route); `bindings` writes kind `library`. A profile with no ddkcrt rule never touches the DDK (plans unchanged) |
| re/tools/bind/ddkcrt_lib.py (new) | the route's link step: every `ddkcrt` rule of every profile, identity per rule (FATAL unless IDENTICAL), extract exactly those libcmt members from tools\vc7ddk (no closure), rename every symbol they define plus the shim names to `_ddkcrt<name>`, refuse SEH members, @feat.00 = 1, `lib /OUT:ddkcrt_exe.lib`; a shim name referenced by a member the shim does not model fails |
| re/tools/ddkobj/mathprobe/ddkcrt_rename.py | `build(..., rename=())`: undefined externals renamed with the prefix but defined elsewhere (`__getptd` -> `_ddkcrt__getptd`) |
| mashedmod/build.bat | runs ddkcrt_lib.py before the exe link and links `ddkcrt_exe.lib` (a member is pulled only when referenced) |
| re/tools/ddkobj/ddkobj.py | the object build sees (`default_link_symbols`) and links (`do_link`) the same lib |
| Match/PortTop_DdkCrt.cpp (new, exe_sources.rsp) | the `__getptd` shim (section 3) |
| re/tools/bind/state/raceload/rules.tsv | `ddkcrt 005c229b rand.obj _rand` (replaces the `stop_reason` line), extra_def of 0x00564310 `#define _rand ddkcrt_rand` |
| generated (porttop_bind write) | Match/PortTop_00564310.cpp (the define), Match/PortTop_RaceLoadStops.cpp (PortTop_RLStop_005c229b removed), raceload/plan.json (0x005c229b stop -> reuse ddkcrt_rand) |
| Match/PortTop_Replay.cpp | RNG pins also `ddkcrt_srand(holdrand)` and log the DDK state before the pin; init self-test checks the shim field and 8 DDK rand draws against the LCG |

Not changed: c_hold.txt, moved.tsv, any other profile's state, hooks.csv, the hand-path rand of
Collision/RwpSolverLeaves1.cpp (frozen until T4). DDK objects used: tools\vc7ddk\lib\wxp\i386\libcmt.lib members (the CRT
the original links, per hooks.csv libid notes and CRT-MATH-FINAL-FORM / L-190 (1), which already links libcmt members
renamed `_ddkcrt` in the object build); no new dependency.

Raceload plan: bind 367, reuse 171 -> **172**, stop 43 -> **42** (only 0x005c229b moved). `externs` 0, `sync` rsp/allowlist
+0/-0, `prune` dry 0. **RULE 14:** `bindings --profile raceload --step BIND-DDKCRT-ROUTE --rva 005c229b`: updated 1 (the
0x005c229b row, missing PortTop_BulkStop -> library ddkcrt_rand), added 0, no other row touched.

## 2. Identity of _rand (as RACE-LOAD-STOP-00574920 did for strncmp)

`verify/raceload_20261202/crt_rand_identity.py` -> `rand_identity.txt`:
- bytes: `_rand` 0x005c229b against rand.obj `_rand`: **IDENTICAL** (34 B, 1 relocation field masked at +0x1); `_srand`
  0x005c228e: IDENTICAL (13 B). The masked call goes to 0x004a8828 in the image and to `__getptd` (the object's only
  undefined external) in rand.obj; 0x004a8828 against tidtable.obj `__getptd`: IDENTICAL (113 B).
- emulated run (unicorn): image bytes and rand.obj bytes, both calling one `__getptd` stub that returns a per-side block,
  2,006 seeds (1, 0x12345678, 0, 0xffffffff, 0x7fff, 0x80000000, 2,000 random) x 64 calls = **128,384 calls: EAX image !=
  object 0, +0x14 state image != object 0, image != LCG model 0**. VERDICT bytes IDENTICAL + DIFF-RUN-CLEAN.
- The VS2022 rand alias was not used (brief). The listing: `call __getptd; mov ecx,[eax+0x14]; imul ecx,0x343fd
  (0x005c22a3); add ecx,0x269ec3 (0x005c22a9); mov [eax+0x14],ecx; shr eax,0x10; and eax,0x7fff`. `_srand`: `call
  __getptd; mov ecx,[esp+4]; mov [eax+0x14],ecx`. Both touch only `[__getptd() + 0x14]`.
- Build-time identity (ddkcrt_lib.py and the binder): `0x005c229b rand.obj:_rand -> ddkcrt_rand: IDENTICAL (34 B)`.
  Maps: `_ddkcrt_rand` / `_ddkcrt_srand` from `ddkcrt_exe:rand.obj` and `_ddkcrt__getptd` from PortTop_DdkCrt.obj in both
  mashed_re.map and mashed_re_ddk.map.

## 3. The __getptd shim: per-thread state and the seed

The original's `__getptd` 0x004a8828 keeps one 0x88-byte block per thread (TlsGetValue on the index at 0x00616658,
0x004a882a..0x004a8838; calloc(1, 0x88) 0x004a8844..0x004a884b; TlsSetValue 0x004a885f) and stores _holdrand = 1 at +0x14 in
each new block: 0x004a8870 (first call on a thread), 0x004a8a52 (_mtinit, main thread), 0x004a8820 (_initptd).
`ddkcrt__getptd` (Match/PortTop_DdkCrt.cpp) returns a static-TLS 0x88-byte block per thread with +0x14 = 1 and the other
fields 0. rand.obj reads nothing else (section 2); the fields the original also sets (+0x00 thread id 0x004a8881, +0x04 = -1
0x004a887d, +0x54 = 0x00616920 0x004a8869) stay 0. ddkcrt_lib.py refuses any other member that calls the shim.
**PROVISIONAL** (re/match/PROVISIONAL.tsv, 0x004a8828 `ddkcrt__getptd` Match/PortTop_DdkCrt.cpp): equiv.py on the C
rendering `shim/004a8828_shim.c`: `0x004a8828 NOT-PROVEN call-sequence: region ours +0x0 / orig 0x004a8828: 0 vs 2 calls`;
match.py --bytes 9 of 21 B differ. Never C4.

How the seed matches the original (measured, not read):
- **Original, census arm r1** (`rand_census.py r1`, ref1 recipe, counters on 0x005c229b, 0x005c228e, 0x004c03b0,
  0x004c04f0, 0x00564310; 5 installed, 0 failed; race anchor N 3634, dn_warp 108): `_rand` 0 before the warp / **202** to the
  anchor / 48,983 total; 0x00564310 0 / **202** / 48,983 (each 0x00564310 call makes one rand call: the call at 0x00564317,
  source line 54); `_srand` 0 / 0 / 0; Lua math_random 0x004c03b0 0 / 0 / 0; math_randomseed 0x004c04f0 0 / 0 / 0.
  detorig.js pinRngs on the main thread read the block at ptd 0x043b05c0: `holdrand_before` **1** at the warp, **3467666810 =
  0xCEB0657A** at the anchor. LCG from the pin 0x12345678 after 202 steps = 0xCEB0657A, exact. So every race-load rand call
  of the original runs on the main thread's block, from the pin, and only 0x00564310 consumes it.
- **Port, arm b2**: PortTop_Replay pins `ddkcrt_srand(0x12345678)` on the main thread at the warp and the anchor (as
  detorig.js writes `__getptd()+0x14`). Logged DDK state before the pin: **0x00000001** at the warp (same as the original),
  **0xEA6BF8E1** at the anchor = **231** LCG steps from 0x12345678. Init self-test 76 checks, 0 failed (66 before this row:
  the 10 new ones are the shim field at 1, ddkcrt_srand writing +0x14, 8 DDK draws against the LCG).
- **Finding: the port's race load makes 231 rand calls against the original's 202.** Every original rand call site is inside
  0x00564c80 (0x00564d8c, 0x00564dde, 0x0056504e call 0x00564310), called from 0x00559d1b, 0x0055ab7a, 0x0055af08. Both
  0x00564310 and 0x00564c80 are C4. The 29 extra calls come from upstream of them. New open row **RACE-LOAD-RAND-COUNT-231**.
  [UNCERTAIN] that all 231 port calls come from PortTop_Bound_00564310 (map reading: the only other `_ddkcrt_rand`
  referencer is the self-test, which runs before the warp and resets the state to 1; the warp pin read 1). Test: one line in
  re/orchestrator/UNCERTAIN_REGISTER.md.
- The census also settles, for ref1, the rand part of UNCERTAIN_REGISTER line "RACE-LOAD-CRT-LIBID-BIND (callers of the 9
  CRT walls)": 0x004c03b4's function (0x004c03b0) runs 0 times; the total rand count equals 0x00564310's.

## 4. G1e arm (decision B) on the committed object build

Tree 9d642df10 (merged head + this row). Object build `mashed_re_ddk.exe` sha256 21f0a140..., stack
`verify/savelink_20261023/stacks/ROLOADRWCA.txt` (ROAUDINIT knobs, RULE 21), absolute A4_EXE, root above, test-slot
outside, mashed_lock inside.

| item | RO_ROLOADRWCA-b2 (counted) |
|---|---|
| race anchor | **reached**, tick 300, race.n **2405** |
| load length (`race.dn_warp`) | **3** (ref1 **108**). 0x00567350: 1/6 diverged at tick 304, not its write |
| stop RVA | **0x00426030**: `[RWC_CORE] STOP: rva 0x00426030 called, no body on the RW core path`, exit 0x52570007 (1381433351) |
| race-load stops | **0**: no PortTop_RLStop line between the warp and the anchor; 0x005c229b no longer stops |
| ticks / selftest | 300 ticks (phase 1); meta selftest 16,647 checks, 0 fails; replay init self-test 76, 0 failed; portstate-image PASS (0 of 8); OT_CODEPTR PASS (0 of 390); OT_AUDIOINIT PASS (0 of 12) |
| D3D 0x8876086C | no |

b1 (same tree before the pin log line, 29796aa50 + merge, exe bfc46acc) gave the same: race.n 2405, dn_warp 3, stop
0x00426030. The immediate one-line notice went to the lead after b1.

**0x00426030 is a render-frame wall outside the G1 load.** Evidence: in RO_ROLOADRWCA-b2.log the lines run `pins at anchor
(tick 300)` -> `race anchor at tick 300 (warp + 0)` -> `0x004111c0 ... race tick` stand-in -> `[RWC_CORE] STOP: rva
0x00426030`; meta.json has the race record (n 2405) written before the exit; the stack runs with MASHED_OT_RENDERFRAME off;
RACE-LOAD-STOP-00563020's count arm k2 met the same stop at the first render frame after the anchor. RW-core / renderframe
work, not reported as a raceload wall.

**First ref1 replay-oracle compare** (`detorig_firstdiv.py ref1 RO_ROLOADRWCA-b2 --masks warp_normalize.tsv,replay_masks.tsv
--ignore 0x00614400-0x00614800,0x00771800-0x00771c00`, `fd_ref1_RO_ROLOADRWCA-b2.md`): 283 records compared, tick counters
aligned; **IDENTICAL-FOR-N 1 of 283, first NEW block 0x007f0c00 at record 1; first divergent record 0 (tick 1)**, 75
counted blocks / 68 raw words. All 283 records are menu-phase ticks before the warp (the arm has no race tick: it exits at
the first render frame). The same verdict as run 58's RO_ROLOADRWC-pr1 (verify/raceload_20261121/fd_ref1_RO_ROLOADRWC-pr1.md):
not caused by this row. b1 gave the identical verdict.

## 5. Walls (cut_join.py on prov_anchor.json 4043240e0ec2b0b1)

| class | head 3ae89d5c0 | this branch |
|---|---|---|
| bound | 281 / 50,269 B | 282 / 50,303 B |
| c4_unbound | 11 / 1,054 B | 10 / 1,020 B |
| source_not_c4 | 6 | 6 |
| no_source | 5 | 5 |
| CUT walls not bound | **22 / 6,903 B** | **21 / 6,869 B** |

Only row changed: 0x005c229b c4_unbound -> bound (`cut_walls.tsv`, `cut_summary.txt`).

**The other 8 CRT walls are left** (item 3: bind only if on the load path and cheap). They are on the original's cut
(called by its libcmt printf / cvt internals), but the port runs those callers as VS2022 CRT (`MashedCrt_sprintf_004a2b60`
and the like), so no port load path reaches them: arm b2 logs 0 race-load stops, and RACE-LOAD-CRT-LIBID-BIND found every
caller a msvc-crt row. 0x004a5aaf (`__shift`) and 0x004a5bee (`__cftof2`) have no external symbol in cvt.obj. 0x004a5d92,
0x004a842d, 0x004ac953, 0x004ac985, 0x004ad0b4, 0x004b04f8 could take a `ddkcrt` line each, which would only move the wall
count (no executed path changes); 0x004a842d's fpexcept.obj is already in the object build's CRT-MATH closure
(`_ddkcrt__set_errno`), so linking it from ddkcrt_exe.lib as well needs a duplicate-symbol check first. Not done in this
attempt.

## 6. Checks

| check | result |
|---|---|
| mashed_lock.py status before each build, selftest and arm | free, except the first build and census arm r1, which queued inside build.bat / mashed_lock behind the drain-4 PRIORITY-HOLD / SOLO and started after it |
| test-slot --status / disk | printed before each build; C: 141-154 GB free, D: 597 GB |
| binder selftest --applied (merged tree) | **PASS** every profile (`binder_selftest_applied.txt`): raceload 367 / 172 / 42 (head 367 / 171 / 43), audio 468 / 93 / 69, bulk 97 / 227 / 175 (86 moved lines all named), raceframe 269 / 167 / 116, renderframe 100 / 116 / 45, gates 3 / 35 / 9: every existing profile's plan IDENTICAL; 0 pending promotions (the train applied RACE-LOAD-STOP-00563020.tsv). lib unit test PASS 15/15 |
| VS2022 build (merged tree) | Build OK (build_obj2.log, build_obj3.log); exe 180c9ea0 (9d642df10) |
| object build | Build OK, link rc 0; exe 21f0a140 (9d642df10) |
| ddkobj.py check | **IDENTICAL 2523/2650, DIFFERENT 89**, not-in-map 38, refusals 17, dual body 33. DIFFERENT list = the head's (merge train 20261201_232343 REPORT, sorted diff empty): **0 newly DIFFERENT**. 0x00564310 stays DIFFERENT (+0x2) as on the head; its call now targets `_ddkcrt_rand`. Listed unit -> 100% neighbour that fell back to its VS2022 body: none |
| rva-lint / asm-lint | NEW 0 / OK |
| match.py --bytes / relocheck | no matched source added; rand is the library object itself (bytes IDENTICAL, section 2). match vs replay-C4 (RULE 9): newly bound 0 by match, 0 replay-C4, 1 library body (0x005c229b), 1 PROVISIONAL shim (0x004a8828) |
| PROVISIONAL dup check | `git show HEAD:re/match/PROVISIONAL.tsv \| cut -f1 \| sort \| uniq -d` prints nothing |
| RULE 14 | `bindings --rva 005c229b` only, 1 updated, 0 added |
| equiv.py (merged) | 0x004a8828 shim NOT-PROVEN call-sequence (PROVISIONAL) |
| knob boot kb1, VS2022 exe, ROAUDINIT knobs, 600 frames | `WinMain 0x00492370 returned 0 after 600 frames`, Present 0x00000000, self-tests PASS |
| RO_ROLOADRWCA-v1, VS2022 exe | race not reached: AV at exe+0x1316F5 (`Rwl_StreamFindChunk`, RwWorldStream.obj, hand librw path) writing 0x001EF3C8 (inside `PortTop_Bound_00479330`'s code) after the warp pin. The object build passes this point (b1, b2). L-125: the oracle measures the object build; before this row the VS2022 exe stopped earlier at the _rand stop, so this fault was not reachable there. Reported, not chased (hand librw path, not CRT or table slot) |
| G-CTRL / B / 12x4 | not run (row kind; the train runs them) |
| frida-<hash> in %LOCALAPPDATA%\Temp | 71 before, 120 after the last harness run (49 new, created 23:49:51 .. 00:10:10 while the drain-4 train and another session ran; a 2-minute series from 00:04 on is not mine). My only Frida run is census r1 (first file 23:52:56.05): **1 deleted**, frida-d5f3a622... (created 23:52:56.37). 48 left unattributed |

## 7. Decisions and register

- log/orch/DECISIONS.md: one line `auto, class P4 | BIND-DDKCRT-ROUTE | 0x005c229b ...` (live file).
- re/orchestrator/UNCERTAIN_REGISTER.md: one line (the port's 231 calls all from PortTop_Bound_00564310).
- Greps (L-189): UNCERTAIN_REGISTER has the RACE-LOAD-CRT-LIBID-BIND caller line for 0x005c229b (section 3 answers its rand
  part for ref1); re/orchestrator/gate_verdicts_manual.tsv has no line for 0x005c229b, 0x004a8828, 0x00564310 or 0x00426030.

## 8. Unfinished scope

- **RACE-LOAD-RAND-COUNT-231** (new open row): 231 port rand calls against 202 in the load; count 0x00564c80 / 0x00564310
  per caller on both sides.
- First render frame: RW-core missing 0x00426030 (renderframe / RW-core rows).
- Load length 3 against 108 and the menu-phase compare divergence at record 0 (block 0x007f0c00 at record 1): pre-existing,
  not this row's.
- 8 CRT walls (section 5), not bound in this attempt.
- VS2022 exe fault at exe+0x1316F5 on RO_ROLOADRWCA (section 6), not chased.

## 9. Files

Committed: the route (section 1), Match/PortTop_DdkCrt.cpp, re/match/PROVISIONAL.tsv (+1 row 0x004a8828),
verify/porttop_20261108/BINDINGS.tsv (0x005c229b), re/orchestrator/UNCERTAIN_REGISTER.md (+1); this RESULT,
crt_rand_identity.py, rand_identity.txt, rand_census.py, shim/004a8828_shim.c, binder_selftest_applied.txt,
fd_ref1_RO_ROLOADRWCA-b2.md, cut_walls.tsv, cut_summary.txt, RAW_SHA256.txt. Live: log/orch/DECISIONS.md (+1), ledger row
RACE-LOAD-RAND-COUNT-231. Raw data: `D:\MashedWT\BIND-DDKCRT-ROUTE_data` (census/r1, arms/RO_ROLOADRWCA-b1/-b2/-v1,
kb/kb1.log, build logs, exes, frida lists; SHA-256 in RAW_SHA256.txt).
