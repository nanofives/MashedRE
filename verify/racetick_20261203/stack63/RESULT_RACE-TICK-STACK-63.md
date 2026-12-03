not met (draft): no stop moved yet; race ticks completed 0 (unchanged from run 62, RO_RFWAD-u1 on the clean build of 3c41d1181,
verify/raceload_20261203/RESULT_RACE-TICK-BIND-0045BA10-STATIC.md section 0j)

state: (2026-12-03 12:25 local, reboot pending by ~13:50, rule 55) static work only. Worktree .worktrees\RACE-BIND-63 on
orch/RACE-BIND-63, cut at 1bd70d44b, locked ("RACE-TICK-STACK-63 run 63 live"). Done: the tick-1 "no exe body" set (35) checked
against the tree, section 1: all 35 have an exe body or sit under a stand-in, so nothing in it is left to bind. Waiting on: the
merges of BIND-ALIAS-EXISTING-118 and LIB-ROUTE-166 (R48), and the 0x005b1260 source from RACE-TICK-SRC-005B1260 (run 62 left it
at 86.1% rw9044, no replay, orch/RACE-TICK-SRC-005B1260 @ e4ca896e2). No build, no arm, no frida run yet (frida-<hash> folders
not touched). Resume: read this file, then `git log origin/orch/RACE-BIND-63`.
L0 (12:35): add the printf and acos stand-ins to the placeholder census (done statically, section 2), then AFTER the reboot: clean
object build of the branch head (code = 1bd70d44b = 3c41d1181), census RO_RFWA / RO_RFWAD with targets_crt_*.tsv, build_table for
both (PLACEHOLDERS_RFWA.tsv regenerated + PLACEHOLDERS_RFWAD.tsv), then the RFWAD baseline arm (trap 1, ROAUDINIT) = start-of-run
score; then wait for ALIAS-118 / LIB-166 merges and the 005B1260 sha (L0 forwards).

# RESULT RACE-TICK-STACK-63 (run 63, stack worker, orch/RACE-BIND-63)

Worker claude-opus-5-5 high on claude3 (CLAUDE_CONFIG_DIR C:\Users\maria\.claude-account3). Row kind: top-down + race-path binding.

## 1. The 35 tick-1 functions with no exe body (TICK1-DISTANCE-62 @ d326eb381, endrun re-join on 0376fbbbd)

`py -3.12 verify/racetick_20261203/stack63/tick1_bodies.py verify/raceload_20261203/endrun/tick1_states_0376fbbbd.tsv
verify/racetick_20261203/stack63/tick1_bodies_1bd70d44b.tsv` on the tree 1bd70d44b (the binder plans, exe_sources.rsp and the
TUs it lists). Input rows: state not bound, no RW core TU, no linked ddkcrt member (35, the list in
verify/tick1_distance_20261203/TICK1_DISTANCE.md section 1).

TICK1-DISTANCE-62 counts an rva as having a body only when it is a key of a binder plan. That misses three kinds of exe body,
which cover 24 of the 35:

| kind | n | what it is |
|---|---|---|
| plan_local | 13 | a file-local callee (plan.json entry field 4) of a `bind` entry: the bound TU compiles it. 0x00418a30, 0x00418de0, 0x00418e30, 0x004190f0 (raceload 0x004194f0, re/match/s03/h1_00418a30.c), 0x0041adb0 (raceload 0x0041b4d0), 0x0041c380 (raceframe 0x0041cb80), 0x00421c50 (raceframe 0x00422120), 0x00454fa0 / 0x00454ff0 (raceload 0x00455030), 0x00454bd0 (bulk 0x00454c60), 0x0045b810 (bulk 0x0045b360), 0x004773f0 (raceframe 0x00477730 and 0x004777d0), 0x004a4fc1 (bulk 0x004a504f) |
| rsp_define | 6 | an exe_sources.rsp TU maps `FUN_<rva>` to an exe symbol defined in an rsp TU (the L-111 step 1 hand wrappers, which no binder plan lists): 0x00413fa0 Calc413fa0, 0x0042fe80 GetRaceEndFlag, 0x00454e40 Orig_00454e40, 0x00458360 Orig_00458360, 0x00474d30 Orig_00474d30, 0x004b64e0 MemsetInline |
| rsp_static | 5 | a static of a re/match source that an rsp TU includes: 0x00454170 / 0x004547c0 (Match/PortTop_004548a0.cpp), 0x00457ba0 / 0x00458020 (Match/PortTop_00458360.cpp), 0x00454c00 (Match/PortTop_00454e40.cpp) |
| under_standin | 8 | the only ref1 caller chain is printf 0x004a2cbd, whose exe body is the hand stand-in PortTop_Crt_004a2cbd (Match/PortTop_00493710.cpp:95: vsnprintf into a stack buffer + PortTop93_Log). The exe never calls them: 0x004a5984, 0x004a59bf, 0x004a5f4a, 0x004a5fbf, 0x004ac3ab, 0x004a6047, 0x004a2d18, 0x004a5f9c |
| linked_crt | 2 | 0x004a3440 = __chkstk, compiler-inserted, the exe links LIBCMT:chkstk.obj (VS2022) at 0001:003252c0; 0x004ae17b = __87except (libid differs at +0x6), the object build links _ddkcrt__87except at 0001:00078e22 (map of the clean object build of 3c41d1181, sha256 0cd3152c7d9ecb85...) |
| inside_crt_fn | 1 | 0x004a338d is not a call target: 0x004a3388 `call 0x004a70d5` returns to it inside acos 0x004a3384 (capstone on MASHED.exe.unpatched); the census return 0x00487c2f is the return of `call 0x4a3384` at 0x00487c2a |

So the stack has no tick-1 function left to bind from this list. None of the 35 is in the placeholder inventory
(verify/raceload_20261203/endrun/PLACEHOLDERS_RFWAD-x4.tsv, 0 hits).

### The four rvas with ledger rows (task item 4)

- 0x004773f0 (MATCH-TU-HELDPAIR-MERGE): exe body exists, file-local of raceframe 0x00477730 (re/match/s12/00477730.c) and of
  0x004777d0 (re/match/s12/00477490.c), two copies. The row covers 4 more rvas and a byte-match goal: left open.
- 0x004a3440 (RO-PIZFS-COUNTER-READERS-RUN): __chkstk, linked from VS2022 LIBCMT. The row is an evidence run about the 0x004b6cd0
  counters: left open.
- 0x004a5984 and 0x004a2d18 (MATCH-NOSRC-CRTRANGE): under the printf stand-in, the exe never calls them. The row covers 7 more
  rvas: left open.
No row is closed by this section.

### Two hand stand-ins on tick 1 that the placeholder inventory does not list (rule 46)

- printf 0x004a2cbd -> PortTop_Crt_004a2cbd (above). Ref1 calls it once in tick 1 (census first caller ~0x0040fc00). The original
  writes through the stdout FILE (_stbuf / _ftbuf / __lock_file2 under it); the exe writes mashed_re.log.
- acos 0x004a3384 -> MashedCrt_acos_004a3384 (Match/PortTop_CrtMath.cpp:21, hand x87 body for |x| < 1, std::acos otherwise).
  Ref1 tick 1: 24 calls of 0x004a3384 (caller 0x00487280), 24 of 0x004a713b, 24 of 0x004a7047, 24 of 0x004ae17b (__87except) and
  24 of 0x004a842d (_set_errno, caller 0x004ae17b) (verify/census_tick1_20261203/tick1_ordered.tsv). The exe body does not run
  that error path. [UNCERTAIN] what the original's error path changes (result and errno): registered as CRT-MATH-FINAL-FORM
  (re/orchestrator/UNCERTAIN_REGISTER.md:122) and the RACE-LOAD-004E99B0 acos line.
Both are `hand` bodies by the inventory's own classes; neither rva appears in PLACEHOLDERS_RFWAD-x4.tsv, so "placeholders on path"
is at least 2 higher on tick 1 than the census counts.

## 2. Placeholder census: the CRT hand stand-ins added (L0 2026-12-03)

- `verify/raceload_20261203/placeholders/build_table.py`: two ROWS entries, `PortTop_Crt_004a2cbd` (printf, hand,
  Match/PortTop_00493710.cpp:95) and `MashedCrt_acos_004a3384` (acos, hand, Match/PortTop_CrtMath.cpp:21, cites
  UNCERTAIN_REGISTER.md:122 for the __87except path). Check: the edited and the HEAD build_table.py on the run 62 x4 inputs
  (RO_RFWAD-x4.json, RO_ROLOAD-c2.json, ref1_r1..r4, the 0376fbbbd map) write the same 113 rows (those census runs had no
  counter on either symbol, so neither row can appear).
- `verify/racetick_20261203/stack63/targets_crt.py`: appends every map symbol `MashedCrt_<name>_<rva>` / `PortTop_Crt_<rva>`
  as kind `crt` to the census target list, so census_exe.py counts them. On the clean object map of 3c41d1181 (code identical to
  1bd70d44b, `git diff --stat 3c41d1181 1bd70d44b -- mashedmod re/match re/tools/bind/state` empty): targets.py 752 rows,
  targets_ext.py 1018, targets_crt.py 1032 (14 CRT routes: acos, aulldiv, ctime64, fclose, fopen, fputs, fread, free, malloc,
  sprintf, strchr, strncmp, printf 0x004a2cbd, 0x004a42c5). Files targets_3c41d1181.tsv, targets_ext_3c41d1181.tsv,
  targets_crt_3c41d1181.tsv. Only printf and acos are rows of the inventory (hand stand-ins); the other 12 are routes to the exe
  CRT, counted in the census json only.
- Count before: RFWAD 41, RFWA 42 (run 62 x4, endrun/ENDRUN.md "Second pass"). Count after: needs the census arms (after the
  reboot).

## 3. 0x005b1260 bound from its byte match (static checkpoint; builds after the reboot)

Merge of orch/RACE-TICK-SRC-005B1260 @ c397b3db4 (re/match/s27/005b1260.c byte-identical, promotion
re/promotions/RACE-TICK-SRC-005B1260.tsv; rule 20: it merges with this regeneration). Binder checkpoint, profile audio:
1. `plan --profile audio --listing stack63/plan_audio_005b1260.txt`: bind 482, reuse 102, stop 63. Against the HEAD plan.json 4
   rvas change: 0x005b1260 stop -> bind (c4=match from the pending promotion), new under it 0x005ab090 stop, 0x005b15e0 stop,
   0x005b8040 reuse (PortTop_Bound_005b8040, Match/PortTop_005b8040.cpp).
2. `samesrc --profile audio`: the same 4 pre-existing entries (0x00407600, 0x00411350, 0x0044b000, 0x0047d150), none new.
3. `write --profile audio`: 3 files changed: Match/PortTop_005b1260.cpp (new), Match/PortTop_005b7750.cpp
   (`#define FUN_005b1260 PortTop_Bound_005b1260`, was the named stop at :14), Match/PortTop_AudioStops.cpp
   (PortTop_AStop_005b1260 gone, PortTop_AStop_005ab090 and PortTop_AStop_005b15e0 added).
4. `externs --profile audio`: sources with unguarded extern data 0.
5. `sync --profile audio --step RACE-TICK-STACK-63`: rsp +1 (the new TU), allowlist +0.
7. `prune --profile audio`: allowlist -0.
8. `bindings --profile audio`: 0x005b1260 -> matched PortTop_Bound_005b1260 (--step RACE-TICK-STACK-63 --rva 005b1260);
   0x005ab090 / 0x005b15e0 named-stop rows with the profile's own tag (--rva, no --step, as selftest rebuilds them).
- `refs --profile raceload`: Match/PortTop_BulkRefs.cpp drops the keep include of 0x005b8040 (it has a bound caller now).
- `verify/portorigtop_20261109/codeptr_inventory.py --write`: no slot change (the files differed only in line ends; restored).
- `selftest --applied`: PASS (stack63/binder_selftest_applied_3.txt). The first two runs failed on the BINDINGS rows of the two new
  stops and on PortTop_BulkRefs.cpp (binder_selftest_applied_1.txt, _2.txt), fixed as above.
- match.py --bytes re/match/s27/005b1260.c: 100.0%, 663 B, 0 differing unmasked bytes, BYTE-IDENTICAL (rw9044 /O2 /Ob1 /G5);
  relocheck OK checked=19 unchecked=0; c4_reclass batch --tsv (dry run) 1 pass, 0 refused (stack63/match_005b1260.txt).
- Steps 6 and 9 (VS2022 build, object build + ddkobj check) wait for the reboot (rule 55).

New stops under 0x005b1260 (callee list of the source's RESULT, verify/match_20261203/src5b1260/RESULT_RACE-TICK-SRC-005B1260.md):
- 0x005ab090: hooks.csv C2, re/match/s25/005ab090.c 85.7% (match_ledger.tsv), no PROVISIONAL / ADMITTED row;
  verify/provinsitu_ref1_20261121/VERDICTS.tsv: in-situ ref1 replay IDENTICAL-FOR-600 (body run). UNCERTAIN_REGISTER: no hit.
  A PROVISIONAL bind (rule 33, class P4) only once an arm reaches the stop.
- 0x005b15e0: no hooks.csv row, no source; 0x005b1260 passes its address to 0x005ab090 (re/match/s27/005b1260.c:145), it is
  not called there. UNCERTAIN_REGISTER / VERDICTS: no hit.
- 0x005b1240 / 0x005b1250 (stored as addresses, :99 / :102) stay named stops as before.

## Checks run

| check | result |
|---|---|
| tick1_bodies.py on 1bd70d44b | 35 rows: plan_local 13, rsp_define 6, rsp_static 5, under_standin 8, linked_crt 2, inside_crt_fn 1, none 0 |
| UNCERTAIN_REGISTER / VERDICTS grep (L-189) | 0x004ae17b: UNCERTAIN_REGISTER.md:122 (CRT-MATH-FINAL-FORM). 0x004a3440, 0x004a5984, 0x004a2d18, 0x004773f0, 0x004a338d, 0x004a2cbd: none |

## Not done yet (scope left)

- R48 merges (BIND-ALIAS-EXISTING-118, LIB-ROUTE-166), the 0x005b1260 bind, the binder checkpoint, both clean builds, ddkobj
  check, selftest --applied, the RFWAD scored arm, the anchor-aligned compare, the placeholder census.
