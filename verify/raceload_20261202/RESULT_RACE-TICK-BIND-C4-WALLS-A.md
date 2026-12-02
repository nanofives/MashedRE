**Not met: class-A c4_unbound walls went from 40 to 34 (6 bound of the 38 bindable by data; target 0). No race-tick arm was run, so 0 of the 6 are measured executing.**

# RESULT RACE-TICK-BIND-C4-WALLS-A (run 60, binding row, top-down kind, data only)

Branch `orch/RACE-TICK-BIND-C4-WALLS-A` from orch/integration ff689c541, worktree `.worktrees\RACE-TICK-BIND-C4-WALLS-A`, claude2 Sonnet 5.5 medium (no move_self). `git diff orch/integration HEAD -- re/tools/bind/porttop_bind.py` is empty (RULE 1). The class-A table is `verify/raceload_20261202/classA_walls.tsv` (copied from `orch/RACE-FRAME-WALL-00426030 @ 5366cef9b`, 57 rows, 40 `c4_unbound`).

## 1. Scope

40 c4_unbound class-A walls minus 0x00426030 (the frame-wall worker binds it, its s05 prototype fix aab80fc99 was NOT cherry-picked, my plans do not need the s05 source) minus 0x004a842d (already a raceload root and a libid CRT member with no body route: `cfout`, see RACE-LOAD-BIND-C4-WALLS section 3) = **38 roots** added to `state/raceload/roots.txt`. None of the excluded RVAs (0x00487280, 0x004721e0, 0x00484360, 0x004b42c0, 0x004228f0, 0x004c52f0, 0x00559ee0, rand, the 11 slot targets) is among them.

## 2. The three binding numbers

| number | value |
|---|---|
| units executing or reachable from a bound caller on the race-tick path | **0 measured** (no race-tick arm run, no race frame body executed). Reachable by plan: 6 walls (0x00406130 0x00413a40 0x00413f50 0x00418990 0x004189c0 0x00487de0) |
| pre-bound units (keep-alive only, PortTop_BulkRefs.cpp) | 144 caller-less bound bodies (`refs`, selftest IDENTICAL); 0x00406130 is one of them (own) |
| bindable rows left unbound, with a reason each | **32** of the 38 roots, section 3 |

Raceload plan after the row: bind 374, reuse 176, stop 77 (`tick_plan_listing.txt`).

## 3. The 32 roots that stay named stops

| rvas | count | reason |
|---|---|---|
| 0x00404320 0x00412190 0x0046b1c0 0x0046c7b0 0x0046cbb0 0x00487df0 | 6 | binder finds no source: their hooks.csv rows carry no `c4=match` / replay-with-source note (frida C4 or hand `impl`). Sources exist for 0x0046b1c0 (97.7%), 0x0046c7b0, 0x0046cbb0, 0x00487df0 (100%) but a promotion through re-classify is needed (`c4_reclass.py`), not a data edit |
| 0x00412130 0x00413a00 0x00413f20 0x00414060 0x004194f0 0x0041b4d0 | 6 | cpp-unclean (C++ compile fails) and the C emit also fails: C2065 on the `DAT_` globals the source declares only under `#ifndef MATCH_PORT` (build_vs_2.log). Rules `stop_force` + `stop_reason` in state/raceload/rules.tsv. Fix: a source or binder C-emit row |
| 0x0040df20 0x00412100 0x0041ebb0 0x00421560 0x00457610 0x0045b990 0x0045be90 0x004725c0 0x00475e50 0x00486f50 0x004891f0 0x0048ad50 0x0048baf0 0x0048fce0 0x0048fd10 0x0048fd40 0x0048fd70 0x00490490 0x004914b0 0x00538c80 | 20 | cpp-unclean C units whose source declares globals with `MGLOBAL` (a static reference to the original address under `__cplusplus` only) or `PTR_FUN_`: the C emit leaves `_DAT_` / `_PTR_FUN_` unresolved at link (LNK2019/2001, 45 symbols, build_vs_3.log). Named stops. Fix: a binder C-emit row that defines MGLOBAL for .c units |

Also stopped by data: callees 0x0045ba10 and 0x00476710 (`stop_force`): the matched source of each is already compiled by a committed exe TU (PortTop_0045bae0.cpp, PortTop_00476650.cpp) with no exported symbol to alias, so binding them gave rva-lint UNTAGGABLE two-body lines (0x0045ba10 0x0045bac0 0x0045bae0 0x0045bba0 0x0045bf30 0x004764e0 0x004764f0). Plus 3 callees (0x00413c70 0x00418e70 0x00419ff0) in the C2065 group.

## 4. Bodies bound (RULE 9, `scope_match.txt`)

`scope.py` ran `match.py --bytes` and `relocheck.py` on every source the new wrappers include: 7 sources, **7 BYTE-IDENTICAL, 7 relocheck OK**, all **match** (re/match/s01/raw/00406130.c, s03/perm_00413a40.c, s03/raw_00413f50.c, s03/h1_00418990.c, s03/raw_004189c0.c, s14/00487de0.c, s07/0042fe50.c (callee, not a wall)). **replay-C4 count: 0.** 3 sources got `externs --apply` guards (00406130, perm_00413a40, raw_00413f50), each BYTE-IDENTICAL after the edit; the other 3 guarded by the first pass were reverted (unused).

## 5. Checks run

| check | result |
|---|---|
| mashed_lock status before every build, ddkobj check, selftest, arm | free or HELD by other rows' runs, no PRIORITY-HOLD / SOLO wait seen; one PRIORITY-LINGER (build waited by itself) |
| test-slot --status, C: free | printed; C: 116 GB free at the builds, D: 593 GB |
| VS2022 build | build_vs_1 failed (C2632, C2664, C2440 as C++ -> `unclean` step, 39 units); build_vs_2 failed (C2065 in 9 C units); build_vs_3 failed (LNK2019/2001, 45 unresolved, 22 TUs); **build_vs_4 Build OK** (all fixed with data: `stop_force` rules) |
| object build (`MASHED_DDKOBJ=1`) | build_obj_1 **Build OK** |
| `ddkobj.py check` | **IDENTICAL 2530/2657, DIFFERENT 89, not-in-map 38** (ddkobj_check.txt). Head ff689c541 (frame-wall's branch, per lead): 2526/2653, DIFFERENT 89, 38 unchanged kinds. +4 IDENTICAL, 0 newly DIFFERENT. Pairs "listed unit -> 100% neighbour fell back to its VS2022 body": none reported by the check |
| binder `selftest --applied` | **PASS 0** on every profile (binder_selftest_applied.txt). First run FAIL 2 (BINDINGS.tsv audio / bulk plan DIFFERENT): my helper wrote BINDINGS.tsv with LF in a CRLF file, the tool then split it wrongly; rewritten CRLF, then PASS |
| rva-lint | 711 findings, NEW 0, D4 burn-down 2, no untagged line (rva_lint.txt) |
| PROVISIONAL.tsv duplicate keys | `git show HEAD:re/match/PROVISIONAL.tsv \| cut -f1 \| sort \| uniq -d` prints nothing; file not edited |
| promotion TSVs | none shipped (RULE 20), no plan stale |
| RULE 14 | `bindings --profile raceload` rewrote 104 rows of other profiles' BINDINGS.tsv rows: reverted, only the 13 new raceload rows kept (net +13 / -0) |
| G-CTRL / B / 12x4 | not run (row kind) |
| frida-<hash> folders in %LOCALAPPDATA%\Temp | 2 before (ea99cbed..., f6c9f2aa...), 6 after (4a89749e, 8fba0286, 202c4023, 43696988, 1de66faa, 6227d6eb are present; ea99/f6c9 are gone, other sessions' runs); this row ran no harness (knob boot is not Frida), 0 deleted |
| knob boot | see section 6 |

## 6. Knob boot

Object-build exe of this tree, `MASHED_ORIG_TOP=1 MASHED_DETERMINISTIC=1 MASHED_DET_FRAMES=600 MASHED_CODE_TRAP=1`, root D:/MashedWT/RACE-TICK-BIND-C4-WALLS-A_root (original\ plus original\mashed_image.bin sha256 81CC7775...), test-slot outside, mashed_lock inside (queued 54 s slot + lock wait behind RACE-TICK-SRC-00487280): **PASS**, `WinMain 0x00492370 returned 0 after 600 frames`, first run, exit 0, no FATAL / AV line (knob_boot_1.txt). The replay / OT_TIMER arms were not run (no race frame body is reached by this row). Raw log: D:/MashedWT/RACE-TICK-BIND-C4-WALLS-A_data/kb1.log, not committed.

## 7. Unfinished scope, next

1. Binder C-emit row: define `MGLOBAL` / `MGLOBALA` and the `PTR_FUN_` forms for .c units, and `DAT_` address defines under `#ifndef MATCH_PORT` externs: unblocks 26 of the 32 stops (20 + 6 in section 3). Then re-run this row's roots.
2. Promotions through re-classify for 0x0046b1c0 (97.7%), 0x0046c7b0, 0x0046cbb0, 0x00487df0 (100%) so the binder finds a `c4=match` source.
3. 0x00404320, 0x00412190: no source in the tree at the binder's level.
4. 0x0045ba10 / 0x00476710: one shared TU per group (tool row), like RACE-LOAD-BIND-C4-WALLS section 3.
5. Execution counts: no race-tick arm was run here (decision C: none of the bound bodies is a gate body). Any later arm carries `MASHED_CODE_TRAP=1` and the ROAUDINIT knobs.
