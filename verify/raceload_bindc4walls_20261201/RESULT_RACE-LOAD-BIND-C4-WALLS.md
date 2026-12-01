# RESULT RACE-LOAD-BIND-C4-WALLS (run 58, binding row, top-down kind, data only)

**Not met: c4_unbound went from 50 to 26 (target 0). 24 walls bound, 26 stay unbound with a named reason each (revision 2, after the L0 decisions: 0x0041a400, 0x0047bc90 and 0x0047bcc0 are unbound again so the rva-lint D4 burn-down stays at 4).** The knob boot did not run (the console session is locked, D3D CreateDevice fails for every exe, a known-good control exe included).**

Branch `orch/RACE-LOAD-BIND-C4-WALLS` from orch/integration 9151b7651, worktree `.worktrees\RACE-LOAD-BIND-C4-WALLS`. Worker claude-sonnet-5-5 medium. `git diff orch/integration HEAD -- re/tools/bind/porttop_bind.py` is empty (RULE 1).

## 1. The three binding numbers and the wall table

Wall table regenerated with `verify/racepiz_20261127/cut_join.py` on prov_anchor.json 4043240e0ec2b0b1 (same census, `cut_walls.tsv`, `cut_summary.txt`):

| class | before (head) | after |
|---|---|---|
| bound | 221 / 33,106 B | **245 / 36,725 B** |
| c4_unbound | 50 / 9,920 B | **26 / 6,301 B** |
| source_not_c4 | 21 | 21 (not this row) |
| no_source | 10 | 10 (not this row) |
| no_row | 1 | 1 (not this row) |
| CUT walls not bound | 82 | 58 |

Raceload plan (plan_listing.txt): bind 302 -> 326, reuse 162 -> 170, stop 30 -> 50 (the stops are the 26 below plus new callees of the newly bound bodies, each a named stop).

## 2. Bodies bound, by class (RULE 9, `scope_match.txt`, match.py --bytes + relocheck on every source the exe now includes)

| class | count | rvas |
|---|---|---|
| **match** (BYTE-IDENTICAL, relocheck OK), walls | 17 | 0x004095a0 0x00409680 0x0041f330 0x0041f360 0x0041fe10 0x00425bf0 0x00546b10 0x0055f480 0x00567630 0x00567c40 0x005687a0 0x005687d0 0x00568860 0x00568c40 0x00568c80 0x00568cf0 0x00574ac0 |
| match, new callees pulled in by 0x00546b10 (not walls) | 3 | 0x00546bf0 0x00546c50 0x00546cb0 (BYTE-IDENTICAL, relocheck OK) |
| **replay-C4** (c4=frida-replay, NOT byte-matched, counted apart from match; bound from the exact source the replay verified, RULE 13) | 4 | 0x0053e5d0 (re/match/rwl03/0053e5d0.c, 59.4%, relocheck OK), **0x00564310** (re/match/rwl05/00564310.c, 15.4%, **relocheck BAD**), 0x005672c0 (re/match/rwl06/005672c0.c, 18.8%, relocheck OK), 0x005749b0 (re/match/rwl06/005749b0.c, 8.0%, relocheck OK). Each source path equals the `source` column of verify/provinsitu_ref1_20261121/PROMOTIONS.tsv for that rva (0x00564310: row `0x00564310 ... re/match/rwl05/00564310.c`, checked). These four are exactly the four newly DIFFERENT ddkobj units. 0x00564310 is C4 by replay-L-128 only, not by match, and its source calls `_rand` (0x005c229b), bound as a named stop |
| reuse of the one existing exe body (samesrc, DUP-IN-TARGET) | 2 | 0x004e4c30 (match, RwCore/RwCore_004e4c30.cpp, `RpLightStreamRead`), 0x0053d820 (replay, RwCore/RwCore_0053d820.cpp): `alias` rules |
| reuse of the Lua 4.0 library symbol (libid, outside the port count) | 1 | 0x004bf0f0 -> `luaK_kstr` (`lib` rule; verify/c4rlibid_20261107/lua.tsv: identical lcode.obj _luaK_kstr) |

Walls bound: 17 match + 4 replay + 2 alias + 1 lib = 24 (50 -> 26). Match and replay counted apart; the 3 callees are extra match sources.

**Revision 2 (L0 decisions).** (a) The 6 untagged CROSS-TARGET lines came from 0x0041a400 (3: 0x0041a4a0 0x0041a500 0x0041a550) and 0x0047bc90 / 0x0047bcc0 (3: 0x0047bc90 0x0047bcc0 0x0047bf70). rva-lint has no class for two or more exe-only bodies plus an asi body (ORIGTOP-ONLY needs exactly one marked body, ORIGTOP-HELD / HELD-HAND are DUP-IN-TARGET only), so the dual copies were removed: roots 0x0041a400, 0x0047bc90, 0x0047bcc0 and their `prov_bind` / `not_local` rules deleted, wrappers regenerated. (c) 0x0041a400 is therefore NOT bound in this revision. Its listing would have been: PROVISIONAL.tsv row `0x0041a400 FUN_0041a400 re/match/s03/h1_0041a4a0.c /O2 /GS /Ob1 76.4 NOT-PROVEN call-args ...` and VERDICTS.tsv line `0x0041a400 ... re/match/s03/h1_0041a4a0.c ... IDENTICAL-FOR-600`; it cannot be kept next to PortTop_0041a8d0.c, which already holds the same group (0x0041a4a0 ... 0x0041ad00), without a D4 regression. It is a wall for a tool or merge row (one TU for the group).

## 3. The 26 walls still unbound (reason each; none is a tool edit this row may make)

| rvas | why |
|---|---|
| 0x0041a400 (replay-C4 via provisional), 0x0047bc90, 0x0047bcc0 (match) | removed in revision 2: binding them adds a second exe body of 0x0041a4a0 ... 0x0041ad00 (with PortTop_0041a8d0.c) and of 0x0047bc90 / 0x0047bcc0 / 0x0047bf70 (with PortTop_0047bf70.cpp), which rva-lint can only list untagged (D4 +6). One shared TU per group is the fix: a tool row |
| 0x0047be80 (replay-C4) | the verified source is `f9e024005:re/match/nsb/0047be80.c` (sha256 6b38ec8c..., on the unmerged orch/MATCH-NOSRC-B). It is a copy of re/match/s13/0047bf70.c whose 0x0047be80 body is inside `#ifndef MATCH_PORT` (line 143), so the MATCH_PORT wrapper links no definition (LNK2001 `PortTop_Bound_0047be80`, verified, then reverted: root removed, source file not kept). Needs a source or binder form that keeps the body under MATCH_PORT: a tool row |
| 0x004a5aaf 0x004a5bee 0x004a5d92 0x004a842d 0x004ac953 0x004ac985 0x004ad0b4 0x004b04f8 0x005c229b (9, libid CRT) | identical to libcmt.lib members (cvt, fpexcept, intrncvt, cfout, mantold, rand objs; crt_libcmt.tsv). No source in the tree, no `lib_root`, no `MashedCrt_<name>_<rva>` body: the `crt` route needs new hand code. 0x005c229b stays a named stop; 0x00564310 now calls it as `_rand` through an `extra_def` (`#define _rand PortTop_RLStop_005c229b`) |
| 0x004bf180 (libid Lua) | `_number_constant` is file-static in lcode.c, the `lib` route needs one non-static definition |
| 0x0055ab30 0x0055ac00 0x0055dff0 0x00563e70 0x00563f60 0x005641b0 0x005646c0 0x00564c80 0x00565120 0x005651b0 0x00565260 0x0057c210 (12, RenderWare-Physics, C4 by shadow A/B) | C4 only on hand ports (Collision/Rwp*.cpp, exe_file set, `port: body`), no matched source exists. An `alias` to those bodies would route the top-down path through frozen hand-path code (ROADMAP "Frozen until T4"), not a matched body: not done, needs Mariano or L0 |

## 4. Other changes in the tree

- Roots: +47 lines in re/tools/bind/state/raceload/roots.txt (0x0047be80, 0x0041a400, 0x0047bc90, 0x0047bcc0 removed again). rules.tsv: 2 `alias`, `lib 004bf0f0`, `extra_def 00564310`. c_hold.txt: 0x00409680 and 0x00425bf0 lines removed (now bound as C units PortTop_00409680.c, PortTop_00425bf0.c, C emit compiles).
- moved.tsv (bulk): 0x0041f330 and 0x0041fe10 moved (bulk stop/bind -> reuse of the raceload body) + totals line, via `moved --profile bulk`; BINDINGS.tsv bulk rows of those two via `bindings --profile bulk --rva`.
- Regenerated with the tool (RULE 3): wrappers and stops of raceload, bulk, raceframe, gates (0x004829d0, 0x00409710.c and the stop files changed), PortTop_BulkRefs.cpp.
- **BINDINGS.tsv (RULE 14)**: `bindings --profile raceload` updated 36 rows of other profiles' rows (and later 34 after the plan settled) and added 329 raceload rows. The foreign updates were reverted by script, the 329 added rows kept; net diff +331 / -2 (the 2 are the bulk rows above).
- dual_copy_allowlist.txt (revision 2): 9 lines added vs orch/integration, all tagged: ORIGTOP-HELD 0x0041f330 0x0041fe10 (own TU beside the held file-local copies in PortTop_00420230 / 00420420), ORIGTOP-HELD-HAND 0x0041f360, ORIGTOP-ONLY 0x00546bf0 0x00546c50 0x00546cb0 0x00564310 (exe hand copies in Collision/Rwp*) and CROSS-TARGET 0x00409680 0x00567c40 (asi hand copies). No untagged line. rva-lint: findings 679, NEW 0, **D4 burn-down 4 (unchanged)**, ORIGTOP-ONLY 663, ORIGTOP-HELD 11, HELD-HAND 1 (build_vs_7.log, `py -3.12 scripts/lint_rva_bodies.py` after restoring the integration allowlist and re-adding only these 9).

## 5. Checks run

| check | result |
|---|---|
| mashed_lock.py status before each build, check, selftest, arm | free (one HELD by FIX-0055F800-CRASH before the first build; build waited by itself) |
| test-slot --status / C: free | printed; C: 137 GB free at the object build, D: 575 GB |
| VS2022 build (`MASHED_NO_DEPLOY=1`) | Build OK (build_vs_7.log, revision 2); builds 1-6 are the lint and link iterations (rva-lint 22 NEW, then ORIGTOP class errors, then LNK on 0x0047be80 and `_rand`), all fixed with data |
| object build (`MASHED_DDKOBJ=1`) | Build OK (build_obj_3.log, revision 2) |
| `ddkobj.py check` (revision 2, build_obj_3.log) | IDENTICAL 2493/2608, DIFFERENT 89, not-in-map 26, refusals 17 (unchanged kinds), dual body 33, fn-addr refs ok 66 bad 0. Head 9151b7651: 2473/2584, DIFFERENT 85. Four newly DIFFERENT: 0x0053e5d0, 0x00564310, 0x005672c0, 0x005749b0 = exactly the four replay-C4 bodies bound here (not byte-identical by construction); no head DIFFERENT list was stored, so the other 85 are accounted by count only. Listed unit -> 100% neighbour pair that fell back to its VS2022 body: none seen in the build log |
| binder selftest | **PASS 0 FAIL**, every profile, on the revision-2 tree (selftest_7.txt = `binder_selftest.txt`). Earlier runs failed (11, then 1) until the other profiles' generated outputs, bulk moved.tsv and two bulk BINDINGS rows were regenerated |
| rva-lint | NEW 0, D4 4 (see Section 4) |
| PROVISIONAL.tsv duplicate keys (`git show HEAD:re/match/PROVISIONAL.tsv \| cut -f1 \| sort \| uniq -d`) | prints nothing; the file is not edited |
| knob boot (VS2022 exe of d50f231d4, build_vs_8.log, MASHED_ORIG_TOP=1 MASHED_DETERMINISTIC=1 MASHED_DET_FRAMES=600, test-slot outside, mashed_lock inside, root D:/MashedWT/RACE-LOAD-BIND-C4-WALLS_root2) | **PASS, kb6 (console unlocked 11:53)**: `WinMain 0x00492370 returned 0 after 600 frames`, rc 0 after 9.9 s, first run, no FATAL / AV line. Self-tests printed in the boot: portstate-image PASS (0 of 8 checks failed), OT_CODEPTR PASS (0 of 377 checks failed; 188 slots, 31 bound to an exe body, 157 stop thunks). The replay and OT_TIMER self-tests of the RO arms did not run: `MASHED_OT_TIMER` and `MASHED_OT_AUDIOTICK` are off in this knob set and no RO arm was launched (no race frame body is reached by this row). Earlier kb1..kb5 (locked console) failed in InitD3D9 hr=0x8876086C, see above |
| G-CTRL / B / 12x4 | not run (row kind) |
| frida-<hash> folders in %LOCALAPPDATA%\Temp | 2 present before (6b1a3d5c..., c7aeb958...), same 2 after; this row ran no harness, 0 deleted |

Root layout: D:/MashedWT/RACE-LOAD-BIND-C4-WALLS_root2 (original\ plus original\mashed_image.bin sha256 81CC7775...). `D:/MashedWT/RACE-LOAD-BIND-C4-WALLS_root` holds a mistaken nested `original\original` from my first prep call (a delete of it was refused by the permission layer); `mashedwt_cleanup.py clean RACE-LOAD-BIND-C4-WALLS` at the row close removes both. Raw arm logs: D:/MashedWT/RACE-LOAD-BIND-C4-WALLS_data/kb1..kb5.log (not committed).

## 6. Unfinished scope, next

1. Re-run the knob boot and the self-tests once the console is unlocked (`py -3.12 verify/porttop_20261108/knob_boot.py` with the exe built from this branch).
2. 0x0047be80: tool row for a MATCH_PORT form of the nsb source (or merge of MATCH-NOSRC-B's source).
3. CRT (9) and Lua `number_constant`: a `crt` / vendored-object route, hand code.
4. RW-Physics (12): decision, alias to frozen hand bodies or a matched source.
5. One shared TU per group for 0x0041a400 / 0x0041a8d0 and 0x0047bc90 / 0x0047bcc0 / 0x0047bf70 (tool row), then bind those three walls.
