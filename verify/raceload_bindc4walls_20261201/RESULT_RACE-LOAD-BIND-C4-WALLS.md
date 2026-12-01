# RESULT RACE-LOAD-BIND-C4-WALLS (run 58, binding row, top-down kind, data only)

**Not met: c4_unbound went from 50 to 23 (target 0). 27 walls bound, 23 stay unbound with a named reason each. The knob boot did not run (the console session is locked, D3D CreateDevice fails for every exe, a known-good control exe included).**

Branch `orch/RACE-LOAD-BIND-C4-WALLS` from orch/integration 9151b7651, worktree `.worktrees\RACE-LOAD-BIND-C4-WALLS`. Worker claude-sonnet-5-5 medium. `git diff orch/integration HEAD -- re/tools/bind/porttop_bind.py` is empty (RULE 1).

## 1. The three binding numbers and the wall table

Wall table regenerated with `verify/racepiz_20261127/cut_join.py` on prov_anchor.json 4043240e0ec2b0b1 (same census, `cut_walls.tsv`, `cut_summary.txt`):

| class | before (head) | after |
|---|---|---|
| bound | 221 / 33,106 B | **248 / 37,348 B** |
| c4_unbound | 50 / 9,920 B | **23 / 5,678 B** |
| source_not_c4 | 21 | 21 (not this row) |
| no_source | 10 | 10 (not this row) |
| no_row | 1 | 1 (not this row) |
| CUT walls not bound | 82 | 55 |

Raceload plan (plan_listing.txt): bind 302 -> 329, reuse 162 -> 170, stop 30 -> 47 (the stops are the 23 below plus new callees of the newly bound bodies, each a named stop).

## 2. Bodies bound, by class (RULE 9, `scope_match.txt`, match.py --bytes + relocheck on every source the exe now includes)

| class | count | rvas |
|---|---|---|
| **match** (BYTE-IDENTICAL, relocheck OK), walls | 19 | 0x004095a0 0x00409680 0x0041f330 0x0041f360 0x0041fe10 0x00425bf0 0x0047bc90 0x0047bcc0 0x00546b10 0x0055f480 0x00567630 0x00567c40 0x005687a0 0x005687d0 0x00568860 0x00568c40 0x00568c80 0x00568cf0 0x00574ac0 |
| match, new callees pulled in by 0x00546b10 (not walls) | 3 | 0x00546bf0 0x00546c50 0x00546cb0 (BYTE-IDENTICAL, relocheck OK) |
| **replay-C4** (c4=frida-replay, bound from the source the replay verified, RULE 13) | 4 | 0x0053e5d0 (re/match/rwl03, 59.4%), 0x00564310 (rwl05, 15.4%, relocheck BAD), 0x005672c0 (rwl06, 18.8%), 0x005749b0 (rwl06, 8.0%): source column of verify/provinsitu_ref1_20261121/PROMOTIONS.tsv per rva, same path |
| **replay-C4 via a listed provisional body** | 1 | 0x0041a400, `prov_bind` + the existing PROVISIONAL.tsv row, source re/match/s03/h1_0041a4a0.c (76.4%, NOT-PROVEN, relocheck BAD) = the `source` column of verify/provinsitu_ref1_20261121/VERDICTS.tsv (IDENTICAL-FOR-600). Never C4 by that status alone |
| reuse of the one existing exe body (samesrc, DUP-IN-TARGET) | 2 | 0x004e4c30 (match, RwCore/RwCore_004e4c30.cpp, `RpLightStreamRead`), 0x0053d820 (replay, RwCore/RwCore_0053d820.cpp): `alias` rules |
| reuse of the Lua 4.0 library symbol (libid, outside the port count) | 1 | 0x004bf0f0 -> `luaK_kstr` (`lib` rule; verify/c4rlibid_20261107/lua.tsv: identical lcode.obj _luaK_kstr) |

Walls bound: 19 match + 4 replay + 1 replay-provisional + 2 alias + 1 lib = 27 (50 -> 23). Match 19 and replay 5 counted apart; the 3 callees are extra match sources.

## 3. The 23 walls still unbound (reason each; none is a tool edit this row may make)

| rvas | why |
|---|---|
| 0x0047be80 (replay-C4) | the verified source is `f9e024005:re/match/nsb/0047be80.c` (sha256 6b38ec8c..., on the unmerged orch/MATCH-NOSRC-B). It is a copy of re/match/s13/0047bf70.c whose 0x0047be80 body is inside `#ifndef MATCH_PORT` (line 143), so the MATCH_PORT wrapper links no definition (LNK2001 `PortTop_Bound_0047be80`, verified, then reverted: root removed, source file not kept). Needs a source or binder form that keeps the body under MATCH_PORT: a tool row |
| 0x004a5aaf 0x004a5bee 0x004a5d92 0x004a842d 0x004ac953 0x004ac985 0x004ad0b4 0x004b04f8 0x005c229b (9, libid CRT) | identical to libcmt.lib members (cvt, fpexcept, intrncvt, cfout, mantold, rand objs; crt_libcmt.tsv). No source in the tree, no `lib_root`, no `MashedCrt_<name>_<rva>` body: the `crt` route needs new hand code. 0x005c229b stays a named stop; 0x00564310 now calls it as `_rand` through an `extra_def` (`#define _rand PortTop_RLStop_005c229b`) |
| 0x004bf180 (libid Lua) | `_number_constant` is file-static in lcode.c, the `lib` route needs one non-static definition |
| 0x0055ab30 0x0055ac00 0x0055dff0 0x00563e70 0x00563f60 0x005641b0 0x005646c0 0x00564c80 0x00565120 0x005651b0 0x00565260 0x0057c210 (12, RenderWare-Physics, C4 by shadow A/B) | C4 only on hand ports (Collision/Rwp*.cpp, exe_file set, `port: body`), no matched source exists. An `alias` to those bodies would route the top-down path through frozen hand-path code (ROADMAP "Frozen until T4"), not a matched body: not done, needs Mariano or L0 |

## 4. Other changes in the tree

- Roots: +50 lines in re/tools/bind/state/raceload/roots.txt (0x0047be80 removed again). rules.tsv: `prov_bind 0041a400`, 2 `alias`, `lib 004bf0f0`, `extra_def 00564310`, `not_local 0047bc90 0047be80`, `not_local 0047bcc0 0047be80`. c_hold.txt: 0x00409680 and 0x00425bf0 lines removed (now bound as C units PortTop_00409680.c, PortTop_00425bf0.c, C emit compiles).
- moved.tsv (bulk): 0x0041f330 and 0x0041fe10 moved (bulk stop/bind -> reuse of the raceload body) + totals line, via `moved --profile bulk`; BINDINGS.tsv bulk rows of those two via `bindings --profile bulk --rva`.
- Regenerated with the tool (RULE 3): wrappers and stops of raceload, bulk, raceframe, gates (0x004829d0, 0x00409710.c and the stop files changed), PortTop_BulkRefs.cpp.
- **BINDINGS.tsv (RULE 14)**: `bindings --profile raceload` updated 36 rows of other profiles' rows (and later 34 after the plan settled) and added 329 raceload rows. The foreign updates were reverted by script, the 329 added rows kept; net diff +331 / -2 (the 2 are the bulk rows above).
- dual_copy_allowlist.txt: 28 lines added or retargeted. 15 ORIGTOP-HELD and 1 ORIGTOP-HELD-HAND lines, 6 ORIGTOP-ONLY lines (hand copies in the exe or asi), and **6 CROSS-TARGET lines with no tag** (0x0041a4a0 0x0041a500 0x0041a550 0x0047bc90 0x0047bcc0 0x0047bf70: two or more exe-only TUs plus one asi TU is no ORIGTOP-ONLY class, the lint refuses the tag). Consequence: **rva-lint D4 burn-down 4 -> 10**, ORIGTOP-ONLY 657, ORIGTOP-HELD 24, HELD-HAND 1, findings 692, NEW 0. L0 decides whether the 6 are worth a tool-side class.

## 5. Checks run

| check | result |
|---|---|
| mashed_lock.py status before each build, check, selftest, arm | free (one HELD by FIX-0055F800-CRASH before the first build; build waited by itself) |
| test-slot --status / C: free | printed; C: 137 GB free at the object build, D: 575 GB |
| VS2022 build (`MASHED_NO_DEPLOY=1`) | Build OK (build_vs_6.log); builds 1-5 are the lint and link iterations (rva-lint 22 NEW, then ORIGTOP class errors, then LNK on 0x0047be80 and `_rand`), all fixed with data |
| object build (`MASHED_DDKOBJ=1`) | Build OK (build_obj_2.log) |
| `ddkobj.py check` | IDENTICAL 2496/2623, DIFFERENT 89, not-in-map 38, refusals 17 (unchanged kinds), dual body 33, fn-addr refs ok 66 bad 0. Head 9151b7651: 2473/2584, DIFFERENT 85. Four newly DIFFERENT: 0x0053e5d0, 0x00564310, 0x005672c0, 0x005749b0 = exactly the four replay-C4 bodies bound here (sources 59.4 / 15.4 / 18.8 / 8.0%), not byte-identical by construction; no head DIFFERENT list was stored, so the 85 others are accounted by count only (no fresh ddkobj run of the integration head). Listed unit -> 100% neighbour pair that fell back to its VS2022 body: none seen in the build log |
| binder selftest | **PASS 0 FAIL**, every profile (selftest_5.txt = `binder_selftest.txt`). Two earlier runs failed (11, then 1) until the other profiles' generated outputs, bulk moved.tsv and two bulk BINDINGS rows were regenerated |
| rva-lint | NEW 0 |
| PROVISIONAL.tsv duplicate keys (`git show HEAD:re/match/PROVISIONAL.tsv \| cut -f1 \| sort \| uniq -d`) | prints nothing; the file is not edited |
| knob boot (VS2022 exe, MASHED_ORIG_TOP=1 MASHED_DETERMINISTIC=1 MASHED_DET_FRAMES=600) | **not run to completion**: kb1..kb5 stop at `RwEngineStart: exe InitD3D9 FAILED`, every CreateDevice variant hr=0x8876086C, rc 0xC0000005 after 0.4-0.7 s. Control: the exe of BIND-0048AE00-CALLEES (D:/MashedWT/BIND-0048AE00-CALLEES_data/mashed_re_vs.exe, a build that booted on 2026-11-27) fails the same way in the same root (kb5), and the worktree object-build exe too (kb4). `quser` shows the console session with LogonUI running (screen locked), so no D3D device can be created. This is the environment, not this row's change; the arm and the replay / OT_TIMER self-tests inside the boot are therefore **not run** |
| G-CTRL / B / 12x4 | not run (row kind) |
| frida-<hash> folders in %LOCALAPPDATA%\Temp | 2 present before (6b1a3d5c..., c7aeb958...), same 2 after; this row ran no harness, 0 deleted |

Root layout: D:/MashedWT/RACE-LOAD-BIND-C4-WALLS_root2 (original\ plus original\mashed_image.bin sha256 81CC7775...). `D:/MashedWT/RACE-LOAD-BIND-C4-WALLS_root` holds a mistaken nested `original\original` from my first prep call (a delete of it was refused by the permission layer); `mashedwt_cleanup.py clean RACE-LOAD-BIND-C4-WALLS` at the row close removes both. Raw arm logs: D:/MashedWT/RACE-LOAD-BIND-C4-WALLS_data/kb1..kb5.log (not committed).

## 6. Unfinished scope, next

1. Re-run the knob boot and the self-tests once the console is unlocked (`py -3.12 verify/porttop_20261108/knob_boot.py` with the exe built from this branch).
2. 0x0047be80: tool row for a MATCH_PORT form of the nsb source (or merge of MATCH-NOSRC-B's source).
3. CRT (9) and Lua `number_constant`: a `crt` / vendored-object route, hand code.
4. RW-Physics (12): decision, alias to frozen hand bodies or a matched source.
5. 6 CROSS-TARGET untagged lines (D4 +6).
