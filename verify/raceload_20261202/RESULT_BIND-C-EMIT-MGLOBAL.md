**Met for linking: the 23 staffed walls (state c4_unbound_blocked_BIND-C-EMIT-MGLOBAL) all compile, link and are bound: raceload binds 22 as C units and reuses 1 (0x00414060), and raceframe / renderframe reuse all 23 instead of a named stop. Two of the 23 (0x00413a00, 0x004194f0) are refused by the object build and keep their VS2022 body there. Executing on a race tick: 0 measured (no race-tick arm run). PROMOTE-RACETICK-4-SOURCED: 3 of 4 promoted by match; 0x0046b1c0 not met (97.7%), ownership moved to the 538D60 stack worker (G1 lead).**

# RESULT BIND-C-EMIT-MGLOBAL + PROMOTE-RACETICK-4-SOURCED (run 61, binder tool row + data promotions)

Branch `orch/BIND-C-EMIT-MGLOBAL` from orch/integration 5d850fb38, worktree `.worktrees\BIND-C-EMIT-MGLOBAL`, claude3 Opus 5.5 medium.
Base stays orch/integration (L0 via G1 lead: tool row, merges first; not rebased on the 538D60 stack).

## 1. Tool change (`re/tools/bind/porttop_bind.py`, rule 2)

| change | why (evidence) |
|---|---|
| `cunit_preamble(src)`: a C unit whose source declares globals with `MGLOBAL` / `MGLOBALA` gets its preamble replaced in the wrapper (`#define MATCH_PREAMBLE 1`, the source preamble's typedefs taken as C, `MGLOBAL` -> `enum { mglobal_##n }`) and each global becomes `#define n (*(T *)0x<a>u)` at the source's own address. Skipped when a rule already defines `MATCH_PREAMBLE` (the RACE-LOAD-LUA / -LUA-2 hand rows, unchanged). Exits on a preamble directive or MGLOBAL line it cannot parse. | 20 walls linked `_DAT_` / `_PTR_FUN_` unresolved (RESULT_RACE-TICK-BIND-C4-WALLS-A section 3, build_vs_3.log). Same form as `verify/racelua2_20261122/cunit_preamble.py`; `ddkobj.py` reads it (MGLOBAL_ENUM_RE + DEFABS_RE). 3961 re/match sources carry the one canonical preamble (2 carry a shorter one, also handled). |
| `unwrap_hidden` also takes a prototype of any name (`PROTO_ANY_PAT`) | 0x00413a00 / 0x0041b4d0 sources hide `Ext_004128f0(...)` / `RpClumpDestroy(...)` prototypes in the `#ifndef MATCH_PORT` block, so the block was not unwrapped and C2065 followed |
| `EXTERN_PAT` takes trailing array dims (`[4][5]`, `[][5]`), the address define keeps them | s03/h1_00413f20.c `DAT_0063bc60[4][5]`, s03/h2_00413c70.c `DAT_0063bc60[][5]` |
| callee scan skips `PTR_FUN_<addr>` (`(?<!PTR_)FUN_`) | s09/0045b990.c / s10/0045be90.c `PTR_FUN_005f99c0` / `005f99b8` were planned as callees 0x005f99c0 / 0x005f99b8 (data). Audio drops two such bogus stops (0x00635850, 0x00635a28) |
| rule kind `unclean_reuse <rva>`: in a `c_emit: false` profile a cpp-unclean rva reuses its `alias` or the C-unit body another profile links, else it stays the cpp-unclean stop | raceframe / renderframe (written before C units) kept the walls as named stops although raceload now links the bodies. Per rva, not the profile-wide `bound_wins` flip (decision C, breadth held) |

## 2. Data (state files; rows owned per the G1 lead's claim)

- `state/raceload/rules.tsv`: the 30 `stop_force` / `stop_reason` pairs RACE-TICK-BIND-C4-WALLS-A added for the C-emit stops are removed (60 lines). New: `alias 00414060 Race89a360Compute Match/MatchS03_00414060.cpp` and `alias 00413fa0 Calc413fa0 Match/MatchS03_00413fa0.cpp` (samesrc: that TU already compiles the byte-matched source and binds the .rdata constants to named statics, so the source is not port-guarded); `not_local 004194f0 004197e0`, `not_local 004194f0 00419100` (DDK stand-ins under `#ifndef MATCH_PORT`, s03/h1_00418a30.c lines 261-282; the original calls 0x004197e0 at 0x0041a197 and 0x00419100 at 0x0041a1c5); `extra_pre 0041b4d0 #define RpClumpDestroy RwCore_004e6e00` (0x0041b444 call 0x4e6e00, L-124 RW core body); `not_local 00413a00 004128f0`.
- `state/raceframe/rules.tsv`: `unclean_reuse` for 00413f20 00414060 004194f0 0041b4d0 0045be90, `alias` 00414060 / 004194f0 / 0041b4d0 (group sources are not in the exe body index). `state/renderframe/rules.tsv`: `unclean_reuse` for the 20 renderframe walls.
- Call targets cited above read with capstone from `original\MASHED.exe.unpatched` (SHA-256 anchor file).
- **Source edits** (DDK view unchanged, every one `match.py --bytes` BYTE-IDENTICAL after the edit, `scope_match.txt`): `externs --apply` unwrapped / port-guarded the hidden extern blocks of 10 sources (s03 h1_00413f20, h1_00418a30, h1_00418e70, h1_00419ff0, h1_grp_0041ad60, h2_00412130, h2_00413a00, h2_00413c70, raw_00418e50, raw_00419fd0). s03/h2_00413a00.c also had a DDK **stand-in** `static FUN_004128f0` ("not the original body", source lines 4-10) visible to the port: binding it would have run fabricated code as 0x004128f0. It now sits under `#ifndef MATCH_PORT`, with a port prototype; 0x004128f0 (C2, no source) is a named stop. relocheck OK checked=5.
- `re/promotions/BIND-C-EMIT-MGLOBAL-refresh.tsv`: 27 C4-by-match rows whose note `src sha256` the edits made stale (`c4_reclass.py refresh` dry run: 27 would-refresh, 0 refused).

## 3. The binding numbers (plan listings committed in `verify/raceload_20261202/cemit/`)

| profile | head 5d850fb38 bind / reuse / stop | this branch |
|---|---|---|
| raceload | 384 / 187 / 80 | **424 / 213 / 55** (`plan_listing.txt`) |
| raceframe | 269 / 169 / 114 | 269 / 177 / 106 (`plan_listing_raceframe.txt`) |
| renderframe | 103 / 116 / 44 | 103 / 136 / 24 (`plan_listing_renderframe.txt`) |
| audio | 468 / 93 / 69 | 468 / 95 / 65 |
| gates | 3 / 35 / 9 | 3 / 37 / 7 |
| bulk | unchanged (selftest IDENTICAL) | |

- **Staffed walls (23, `restack/run61_staffing.tsv`)**: raceload 22 bind + 0x00414060 reuse; raceframe 5 and renderframe 20 rows of them (and 0x00412130 / 0x004194f0) now `reuse`, none a stop. Reachable-and-executing on a race tick: **0 measured**.
- Of the 30 released stop_force rvas: 29 bind, 1 reuse (0x00414060). New raceload binds: **40** (38 match, 2 replay-C4: 0x00458b10, 0x00499d90).
- Named stops this row adds: 0x004128f0, 0x004197e0, 0x00419100 (C2, no matched source; called by 0x00413a00 and by 0x0041a180 in the 0x004194f0 group).
- 0x00538c80 (listed in the A-walls RESULT section 3) was already bound at the head (`PortTop_00538c80.cpp`).

## 4. Bodies bound (RULE 9 / 13, `cemit/scope_match.txt`, tool `cemit/scope_match.py`)

`match.py --bytes --only <rva>` and `relocheck.py` on every newly bound rva: **40 rvas, 38 BYTE-IDENTICAL + relocheck OK (match), 2 replay-C4** (0x00458b10 69.1%, 0x00499d90 43.9%: `c4=frida-replay`, IDENTICAL-FOR-2724 / IDENTICAL-FOR-600; rule 13: each binds from the replay's source, `verify/provinsitu_20261111/PROV_VERDICTS.tsv:200` re/match/s09/00458b10.c and `verify/provinsitu_ref1_20261121/PROMOTIONS.tsv:47` re/match/s16/00499d90.c, both unchanged since 2026-11-02, before the replays).

## 5. PROMOTE-RACETICK-4-SOURCED

`re/promotions/PROMOTE-RACETICK-4-SOURCED.tsv` (route match, reearn 1; dry run `c4_reclass.py batch`: 3 pass, 0 refused):

| rva | source | result |
|---|---|---|
| 0x0046c7b0 | re/match/s11/0046c7b0.c | BYTE-IDENTICAL 26 B, relocheck OK checked=1 |
| 0x0046cbb0 | re/match/s11/0046cbb0.c | BYTE-IDENTICAL 48 B, relocheck OK checked=2 |
| 0x00487df0 | re/match/s14/00487df0.c | BYTE-IDENTICAL 11 B, relocheck OK checked=1 |
| 0x0046b1c0 | re/match/s11/0046b1c0.c | **not promoted**: 97.7%, 137 differing bytes from +0x4d (x87 order of the first midpoint: `fadd [eax+0x9c]` one store early, `fstp [esp+8]; fxch; fmul [0x5cc32c]` later), relocheck BAD on the shifted bytes. Its note records a 589-compile permuter run with no gain; x87 order is never admitted. No replay run here. Ownership moved to the 538D60 stack worker (G1 lead, 2026-12-02). |

The three promotions turn stops into reuses in raceframe (3), audio (2) and gates (2).

## 6. Checks run

| check | result |
|---|---|
| mashed_lock status before every build, check, selftest, arm | free or HELD by other rows; no PRIORITY-HOLD / SOLO seen |
| test-slot --status / disk | C: 158 GB free at start, D: 585 GB |
| VS2022 build | build_vs_1 LNK2019 x4 (Ext_004128f0, two h1_00418a30 stand-ins, RpClumpDestroy): fixed by the data and source edit above; build_vs_2 and **build_vs_3 (final tree) Build OK**. Warnings in the new C units: 2 x C4013, both on named stops (PortTop_RLStop_004197e0 / 00419100) |
| object build (`MASHED_DDKOBJ=1`) | **Build OK** (build_obj_2) |
| `ddkobj.py check` | **IDENTICAL 2572/2716, DIFFERENT 91, not-in-map 53** (`cemit/ddkobj_check.txt`). Head (RESTACK-RUN60-END @ 43f79b020): 2540/2667, DIFFERENT 89. Newly DIFFERENT: 0x00458b10 and 0x00499d90, both replay-C4 bodies (not byte matches, section 4), expected class. No pair "listed unit -> 100% neighbour fell back to VS2022". Refusals 19 (externalized-static-register-convention 14, static-global-unmapped 1, wrapper-redefines-globals 4); this row's two: **0x00413a00 and 0x004194f0** (externalized-static-register-convention: they call the original's register-convention statics 0x004128f0 / 0x004197e0 / 0x00419100, now named stops), which keep their VS2022 body. not-in-map among new binds: 0x00418e70, 0x00419fd0, 0x00419ff0 (called only by the static 0x0041a180 inside the refused 0x004194f0 unit) and 0x00454130, 0x00456c30 (callees of 0x0045b990 in the plan, but the 0x0045b990 DDK object's undefined-symbol list in ddkobj_build.json names neither) |
| binder `selftest --applied` | **PASS** (`cemit/binder_selftest_applied.txt`) on every profile after regenerating raceload, raceframe, renderframe, audio, gates with `write` / `externs` / `sync` (+ `refs --profile raceload`). Earlier runs: FAIL 1 (RESULT path missing), FAIL 26 (other profiles not yet regenerated) |
| rva-lint (VS2022 build) | 728 findings, **NEW 0** (`cemit/rva_lint.txt`) |
| clean archive (`scripts/lan_release/archive_lint.py --ref <branch sha>`) **OK** on 3edb0fc07: include-closure 0 unresolved, rva-lint NEW 0, asm-lint OK (`cemit/archive_lint.txt`; rsp changed: merge-bar dry build). `selftest --applied` re-run on the committed tree: PASS |
| RULE 14 | `bindings --profile raceload` rewrote 117 rows / added 23: reverted every row whose rva's raceload plan this row did not change; kept 29 rewritten + 18 added |
| PROVISIONAL.tsv | not edited; `git show HEAD:re/match/PROVISIONAL.tsv \| cut -f1 \| sort \| uniq -d` prints nothing |
| knob boot | object-build exe (`mashedmod/build/ddkobj/mashed_re_ddk.exe`), `MASHED_ORIG_TOP=1 MASHED_DETERMINISTIC=1 MASHED_DET_FRAMES=600 MASHED_CODE_TRAP=1`, root D:/MashedWT/BIND-C-EMIT-MGLOBAL_root (original\ + mashed_image.bin sha256 81CC7775...), test-slot outside, mashed_lock inside: **PASS**, `WinMain 0x00492370 returned 0 after 600 frames`, exit 0, code trap armed (self-test PASS), no trap, no stop line (`cemit/knob_boot_1.txt`) |
| G-CTRL / B / 12x4 | not run (row kind) |
| frida-<hash> folders | 10 before, 15 after; this row ran no Frida harness, the 6 new ones are other sessions': 0 deleted |

Raw (not committed): D:/MashedWT/BIND-C-EMIT-MGLOBAL_data/ build_vs_1..3.log, build_obj_1..2.log, BYTECHECK.tsv, kb1.log (sha256 e8740c3785c8595b89daa87ada9156c352f44e1304b0e91ab43828de5d6e537c).

## 7. Unfinished scope, next

1. Execution count on a race tick: needs a race-tick arm (trap 1, ROAUDINIT knobs) after merge.
2. 0x0046b1c0: match raise or ref1 replay for PROVISIONAL, now the 538D60 stack worker's.
3. 0x004128f0, 0x004197e0, 0x00419100: no matched source (C2); register-convention statics, so their callers stay VS2022 bodies in the object build until they match.
4. 0x00454130 / 0x00456c30 are bound but not-in-map in the object link (no DDK object references them); how 0x0045b990 reaches them in the original was not read here.
