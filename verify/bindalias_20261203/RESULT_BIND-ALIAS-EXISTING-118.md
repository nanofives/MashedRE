# RESULT BIND-ALIAS-EXISTING-118 (run 63, claude3, Opus 5.5 medium)

state: DRAFT 12:20 local. Steps 1-8 done and committed (2a7adf988 roots + listing, 6e9fa501a write + VS2022 build + BINDINGS).
Running: object build (MASHED_DDKOBJ=1) -> ddkobj check -> porttop_bind.py selftest (--applied). Resume: re-run those three from
the worktree .worktrees/BIND-ALIAS-EXISTING-118 (branch orch/BIND-ALIAS-EXISTING-118), then fill sections 4-5.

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
8. bindings --profile bulk: the tool updated 264 and added 104 rows, re-tagging every bulk row with this step (the rule 14 drift).
   Kept the base rows and took the tool's rows only for this row's rvas (bindings_keep.py): 5 replaced (missing -> bound), 104 added,
   2 of the added are not this row's (0x00407580 SubsystemARecordKey, 0x00482140 named stop: bulk plan rows the head's BINDINGS.tsv
   lacked).
9. object build + ddkobj check: PENDING.

## 3. Binding numbers

PENDING (units reachable, pre-bound keep-alive, bindable left unbound).

## 4. ddkobj check

PENDING. Head numbers: IDENTICAL 2777, DIFFERENT 127, refusals 19.

## 5. Binder selftest

PENDING.
