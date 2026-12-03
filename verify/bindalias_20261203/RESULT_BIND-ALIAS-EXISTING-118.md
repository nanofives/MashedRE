# RESULT BIND-ALIAS-EXISTING-118 (run 63, claude3, Opus 5.5 medium)

state: DONE 12:30 local. Steps 1-9 and the selftest ran; every check green. Commits 2a7adf988 (roots + listing), 6e9fa501a
(write + VS2022 build), then this commit (moved.tsv, BINDINGS.tsv in the selftest's form, object build, ddkobj check, selftest).
GREEN: 130 of 130 bound (plan `reuse`), ddkobj IDENTICAL 2778 / DIFFERENT 127 (same 127 rvas as the head) / refusals 19,
binder selftest --applied PASS. No arm, no G-CTRL / B (top-down binding row).

Row kind: top-down binding, data rows only (rule 1: porttop_bind.py not edited). Base 1bd70d44b.

## 1. What was bound

Input: verify/tick1_distance_20261203/race526_reconcile.tsv @ d326eb381, category `never attempted` with lane A dry-run `reuse`
(118 rvas, 60 with an RW core body), plus tick1_states.tsv rows not bound on the stack with an RW core body or a `_ddkcrt` member in
the 5808ab292 object map (12 rvas: 3 RW core 0x004b5300 / 0x004dc410 / 0x004e4440, 9 libcmt members). Lists: roots_118.tsv,
tick1_12.tsv (lists.py). The other 8 tick-1 rows with "not linked" members (__chkstk, __lock_file2, __stbuf, __isatty, _write_char,
__ftbuf, __unlock_file2, __SEH_epilog) have no exe body and are out of scope.

Route: profile `bulk` (binds only its listed roots, `reuse_any`, `rwcore_fallback`). 128 rvas appended to
re/tools/bind/state/bulk/roots.txt in census order (tick1_ordered.tsv first_order 14, ticks1_300_set.tsv 95, rest by rva 21; 2 were
already bulk roots; order.tsv, add_roots.py). Rules added to re/tools/bind/state/bulk/rules.tsv (merge=union):
- 8 `ddkcrt` lines (XP DDK libcmt members, identity IDENTICAL against MASHED.exe.unpatched, ddkcrt_lib.py):
  0x004a7047 genexcep.obj __startOneArgErrorHandling 60 B, 0x004a70a5 common.obj __load_CW 23 B, 0x004a70d5 common.obj __fload_withFB
  67 B, 0x004a713b common.obj __math_exit 42 B, 0x004a820b fpexcept.obj __handle_exc 546 B, 0x004a842d fpexcept.obj __set_errno 40 B,
  0x004a877a fpctrl.obj __ctrlfp 36 B, 0x004a879e fpctrl.obj __set_statfp 89 B. Members from hooks.csv libid notes. Externals left to
  the VS2022 link: __87except __d_inf __d_max __decomp __errno __fltused __imp__RaiseException@16 __matherr (the VS2022 build links).
- 1 `alias`: 0x004a8828 (tidtable.obj __getptd, a PROVISIONAL.tsv row) -> ddkcrt__getptd, the shim Match/PortTop_DdkCrt.cpp the
  ddkcrt route already links for rand.obj (L-126 provisional, never C4; the shim models [ptd+0x14] only, a 0x88-byte TLS block).
- No alias line was needed for the 118 + 3 RW core rvas: the planner found each exe body itself.

Plan (plan_bulk_listing.txt): all 130 `reuse`. Exe bodies by kind: RwCore_* 62, ddkcrt 9 (8 members + shim), Orig_* 6 and
FUN_* 9 (matched wrapper names), PortTop_Local/Bound/Body 12, named exe bodies 32. Bulk profile totals with the new roots: before the
rules.tsv lines reuse 478 / bind 254 / stop 250 (first plan run, 2a7adf988), after them reuse 487 / bind 254 / stop 241. Non-C4 bodies among them: 0x004dc410 (C2 row, PROVISIONAL per
tick1_states) and 0x004b5300 (source_not_c4) reuse their RW core TUs, already compiled in both builds.

Callers that changed from a named stop to an exe body (generated wrappers): 0x00416250 -> 0x00415020 AiLastPlaceFrustration,
0x00459000 -> 0x00458920 PK_458920, 0x0045c010 -> 0x0045bfa0 PortTop_Bound_0045bfa0 (exported from Match/PortTop_0045baa0.cpp, the
existing double-#define C4005 form the head already has in PortTop_004218b0.cpp / PortTop_00421a90.cpp / PortTop_00414030.c).
PortTop_BulkStops.cpp lost the stops of the bound rvas. PortTop_BulkRefs.cpp gained /include:_PortTop_Keep_0045bfa0.

## 2. Checkpoint steps

1. plan listing: committed (plan_bulk_listing.txt).
2. samesrc --profile bulk: total 0.
3. write --profile bulk, refs --profile raceload: 6 generated files changed (section 1).
4. externs --profile bulk: 0 unguarded.
5. sync --profile bulk: rsp +0 -0, allowlist +0 -0 (no new TU: every body already compiles).
6. VS2022 build: OK (build_vs2022.log, 2 min 23 s, 0 errors).
7. prune --profile bulk: allowlist -0.
8. bindings --profile bulk: with `--step` the tool re-tags every bulk row (264, the rule 14 drift), so the committed file is the
   selftest's own form, `bindings --profile bulk` with no `--step` on the base file: updated 6 (missing -> bound: 0x00415020,
   0x00458920, 0x0045bfa0, 0x004a842d, 0x004a8828, and 0x00420870 whose row was a raceframe named stop and now names the bulk
   reuse of Match/PortTop_00420870.cpp; the raceframe plan itself is unchanged, selftest IDENTICAL), added 104 (102 of this row's
   rvas, plus 0x00407580 SubsystemARecordKey and 0x00482140 named stop, new bulk listing lines). bindings_keep.py is the discarded
   first attempt.
9. Object build (MASHED_DDKOBJ=1, build_ddkobj.log, 8 min 10 s, Build OK) and ddkobj check (ddkobj_check.log): section 4.
moved.tsv: the selftest names every listing line that moved from cp1's last_plan.txt. 136 lines appended (moved_add.py from the
selftest log): 129 of this row's roots (- or stop -> reuse), 6 new
listing lines that are not roots of this row (0x00407580, 0x00420870, 0x00465ca0, 0x00482140, 0x004950b0, 0x00496930, all absent
from the head plan; cause written as that, without naming a caller), and the totals line. Only rows for these rvas changed.

## 3. Binding numbers

- Bound (plan `reuse`): 130 of 130 (118 race526 + 12 tick-1). Bindable rows of the list left unbound: 0.
- Executing or reachable from a bound caller on the top-down path, newly: 3 call sites changed from a named stop to the exe body
  (0x00416250 -> 0x00415020, 0x00459000 -> 0x00458920, 0x0045c010 -> 0x0045bfa0). The other 127 already had their exe body
  compiled and called by name from the exe code that uses them; this row records them in a plan (state `bound` for
  wall_states.py), it adds no new body. No knob arm was run (top-down binding row; no game run in scope), so no execution count.
- Pre-bound keep-alive (PortTop_BulkRefs.cpp): +1 (_PortTop_Keep_0045bfa0); bulk refs 288 caller-less bound bodies (raceload refs
  selftest IDENTICAL).
- ddkcrt: the 8 FP members are linked in the object build (mashed_re_ddk.map: _ddkcrt__set_errno, _ddkcrt__handle_exc,
  _ddkcrt__ctrlfp, ... present through the existing CRT closure). The VS2022 build pulls no member (mashed_re.map: 0 hits): no
  VS2022 exe object calls them, their callers are CRT bodies (raceload rules.tsv:313 for 0x004a842d). They are plan rows there.
- Non-C4 bodies bound: 0x004a8828 (PROVISIONAL row, shim, never C4), 0x004dc410 (C2 row, RW core TU), 0x004b5300 (source_not_c4,
  RW core TU).

## 4. ddkobj check (ddkobj_check.log, object build of the 6e9fa501a sources)

IDENTICAL 2778/2957 (head 2777), DIFFERENT 127 (head 127), not-in-map 52 (head 53), refusals 19 (head 19: register-convention 14,
static-global-unmapped 1, wrapper-redefines-globals 4), units linked 2789/3118, provisional kept VS2022 310 units + 8 fns, dual body
39, fn-addr refs ok 66 bad 0. Head reference: the run 62 drain pass 1 (D:/MashedWT/mtrain_data/drain_20261203_111017/
pass1.result.json, IDENTICAL 2777/2957, DIFFERENT 127). The DIFFERENT rva list is the same 127 rvas (sorted diff empty): no newly
DIFFERENT unit, so no pair "listed unit -> 100% neighbour that fell back to its VS2022 body" is added by this row. The +1 IDENTICAL
is 0x0045bfa0 (_PortTop_Bound_0045bfa0, 48 B, BYTECHECK.tsv), now exported from Match/PortTop_0045baa0.cpp (was file-local, not in
the map). The build ran incremental in this worktree (not a scored arm, so rule 45 does not apply).

## 5. Binder selftest (selftest_applied.log)

`py -3.12 re/tools/bind/porttop_bind.py selftest --applied`: PASS (0 pending promotion files, the tree is its own applied copy).
Plans IDENTICAL for raceload (bind 477 reuse 257 stop 49), audio, bulk (roots 660: bind 254 reuse 487 stop 241), raceframe,
renderframe, gates; BINDINGS.tsv from audio and bulk IDENTICAL; bulk listing moves all named.

## 6. Other checks

- PROVISIONAL.tsv not touched; `git show HEAD:re/match/PROVISIONAL.tsv | cut -f1 | sort | uniq -d` prints nothing.
- No re/match source, hooks.csv or tracker changed; no promotion TSV. porttop_bind.py not edited.
- No harness or game run: no frida-<hash> folders created (count 0).
- R48 / merge: the branch changes only bulk state (roots.txt, rules.tsv: merge=union; moved.tsv, plan.json, disposition.json),
  six generated wrappers / stop / refs files and BINDINGS.tsv; nothing under state/raceload. On a merged head with the stack
  regenerate with `write --profile bulk`, `refs --profile raceload`, `bindings --profile bulk` (no --step).
- The 8 tick-1 rows whose member is "not linked" (__chkstk, __lock_file2, __stbuf, __isatty, _write_char, __ftbuf, __unlock_file2,
  __SEH_epilog) are not in this row's 12 and stay unbound.
