# LIB-ROUTE-166: library route for the 166 libid race_run rows (run 63, 2026-12-03)

state: DONE (12:32). Every check in section 7 ran and is green. Branch orch/LIB-ROUTE-166, pushed. Nothing left in flight;
the worktree holds no uncommitted work. After the merge: py -3.12 scripts/diag.py wt-remove for the worktree and
D:\MashedWT\LIB-ROUTE-166_root (R51).

Verdict: 78 of 166 bound by a library rule (29 ddkcrt, 49 lib qhull-2002.1), 1 already bound (0x005c24e0, RACE-BIND-62),
87 refused with a reason each. One bound caller reaches a library body today (0x004820e0 -> ddkcrt__hypot for 0x005c1cb7);
the other 77 plan as `reuse` with no bound caller yet.

Row kind: top-down binding (library route), data rows only (rule 1). Worktree .worktrees\LIB-ROUTE-166, branch
orch/LIB-ROUTE-166 from 1bd70d44b, locked (rule 52). Account: claude3 (CLAUDE_CONFIG_DIR = C:\Users\maria\.claude-account3).

## 1. The 166 rows

Source: verify/tick1_distance_20261203/race526_reconcile.tsv @ d326eb381, category "no re/match source: library
identity", census order. Per-row identity from hooks.csv notes: `libid166.py` -> `libid166.tsv` (rva, library, member,
symbol, flags, evidence).

| library (hooks.csv subsystem) | rows | identity recorded | route | bound by a rule | refused |
|---|---:|---|---|---:|---:|
| msvc-crt-main + msvc-crt-tail | 47 | libcmt member + symbol (DDK) | ddkcrt (BIND-DDKCRT-ROUTE) | 29 | 17 (+1 already bound) |
| qhull-2002.1 + continuation | 53 | qhull obj + symbol | lib qhull-2002.1 (BIND-LIB-ROUTE, L-97) | 49 | 4 |
| directshow-baseclasses | 22 | DX 9.0b SDK BaseClasses C++ method | none | 0 | 22 |
| RenderWare-Physics-3.7 | 44 | none (C4 by the frida route, not libid) | none | 0 | 44 |
| total | 166 | | | 78 | 87 + 1 |

## 2. CRT rows (ddkcrt route)

- Identity: `ddkcrt_lib.py --check` on all 47 candidate rules: 47 IDENTICAL against original/MASHED.exe.unpatched,
  relocations masked (`ddkcrt_check_1.txt`).
- Link: each libcmt member renamed alone (`ddkcrt_rename.build`, shim `__getptd`) and linked into a VS2022 /MT stub that
  takes the address of every bound symbol (`ddkcrt_linktest.py`, `linktest.tsv`; scratch output not committed).
  19 members link, 7 do not, sehprolg.obj fails ddkcrt_lib.py step 5 (SEH handler).
- Refused, 17 rows, reason per row in `ddkcrt_refused.tsv`: malloc.obj (2, DDK heap internals `__crtheap`,
  `___sbh_alloc_block`, `__lock`), output.obj (3, file-static `_write_*`), cvt.obj (5, `___decimal_point`, `__fltout2`,
  `__fptostr`; two file-static), _file.obj (2, `__lock`/`__unlock`/`__exitflag`), _sftbuf.obj (2, `__flush`),
  cfout.obj (1, `_$I10_OUTPUT`), tidtable.obj 0x004a8828 (its bound name `ddkcrt__getptd` is the exe shim
  Match/PortTop_DdkCrt.cpp:23, PROVISIONAL), sehprolg.obj 0x004a59bf (SEH).
- 0x005c24e0 `_qsort`: already bound by raceload's rule (RACE-BIND-62, rules.tsv:377); no second rule.
- Bound, 29 rows: `final_rules.tsv` (ddkcrt lines).

## 3. qhull rows (lib route)

- lib_root `qhull-2002.1` = mashedmod/deps/qhull-2002.1, globs = the 12 files build_qhull.bat compiles; 53 lib rules,
  symbol = the libid symbol less the leading underscore.
- Refused, 4 rows: the binder's lib resolver counts a definition under each `#if` branch, so the symbol has 2 non-static
  definitions: 0x00581170 qh_nextridge3d, 0x00584070 qh_premerge, 0x0058f140 qh_meminit (src/mem.c:231, :419),
  0x0058f360 qh_memsize (`plan_bulk.log` before the drop). Fix = a binder tool row (preprocessor-aware definition count),
  not data.
- Bound, 49 rows.
- Flags: the vendored qhull is built by build_qhull.bat with VS2022 `/Ox /fp:precise /arch:IA32`, in BOTH builds. The
  recorded flags of the libid (`/Og /Oi /Ot /Oy /Ob2 /GF /G5`, XP DDK cl 13.00.9176) have no qhull library build yet
  (Lua has lua_4_0_ddk.lib for the object build; qhull has none). So the object build runs the VS2022 qhull body, not the
  original's code. Follow-up tool row: a DDK qhull lib on the object build link (the Lua shape).

## 4. Refused without a route

- directshow-baseclasses, 22 rows: C++ methods (`?Receive@CBaseRenderer@@...`, __thiscall, mangled). The source is the
  DX 9.0b SDK under tools/dxsdk9 (main checkout, gitignored, L-94), not vendored: vendoring it is a new dependency
  (only Lua, qhull, libpng, zlib are answered: L-97, L-177), and the lib route binds a C symbol by name, not a C++ member.
- RenderWare-Physics-3.7, 44 rows: no library identity. hooks.csv carries no libid for any of them: they are C4 by the
  frida route with hand-path bodies (Collision/*.cpp, frozen until T4). No RWP 3.7 source or object exists to vendor.
  Route = a re/match source per function (a match row).

## 5. Overlap with open rows

- MATCH-NOSRC-CRTRANGE (0x004a3384, 0x004a5984, 0x004a9410, 0x004ac560, 0x004a34b0, 0x004acd00, 0x004a2d18, 0x004ac570,
  0x004aaf90): none of the 9 is among the 166. Nothing folded; that row stays open.
- LIB-VENDOR-PNG-ZLIB: no libpng or zlib row among the 166. Nothing folded; that row stays open.

## 6. Plans (dry run, `plan_<profile>.txt`, `plandiff.tsv`)

- The 78 rule rvas were added to state/bulk/roots.txt (census order): bulk plans all 78 as `reuse` (ddkcrt / qh_).
- Changed call sites: 0x004820e0 (bulk) now calls `ddkcrt__hypot` for 0x005c1cb7 instead of PortTop_BulkStop_005c1cb7.
  Stops removed: bulk 10 (0x004a4da0 0x004a842d 0x004ac3ab 0x004b044b 0x004b046c 0x004b04ca 0x004b04f8 0x005c1cb7
  0x005c1f1c 0x005c2470), raceload 2 (0x004a842d, 0x004b04f8; their raceload stop_reason lines are now dead text in a
  profile this row does not own). audio / raceframe / renderframe / gates: no plan change.
- No qhull rva is reached by a bound caller in any profile today.

## 7. Checks (skill checkpoint steps 1-9, selftest, knob boots)

| step | command | result |
|---|---|---|
| 1 plan | `plan --profile <p> --listing plan_<p>.txt`, all 6 profiles | rc 0; bulk 78 reuse lib, 0 changes outside the 166 |
| 2 samesrc | `samesrc --profile bulk` / `raceload` | bulk total 0; raceload total 17 (the same pre-existing pairs; no new source in this row) |
| 3 write | `write --profile raceload`, `write --profile bulk`; `refs --profile raceload` | 1 wrapper changed (PortTop_004820e0.cpp), stops: bulk -10, raceload -2; PortTop_BulkRefs.cpp unchanged |
| 4 externs | `externs --profile bulk` / `raceload` | 0 unguarded extern data |
| 5 sync | `sync --profile raceload` / `bulk` | rsp + 0, allowlist + 0 |
| 6 VS2022 build | `set MASHED_NO_DEPLOY=1&& mashedmod\build.bat` | Build OK; map: `_ddkcrt__hypot ddkcrt_exe:hypot.obj` (pulls fpexcept/util/fpctrl renamed members) |
| 7 prune | `prune --profile bulk` / `raceload` (dry) | allowlist - 0 |
| 8 bindings | `bindings --profile bulk` (no --step, the selftest's form) | updated 10, added 65. A `--step LIB-ROUTE-166` run retagged 263 rows of other rows (the BINDINGS drift): reverted, not committed |
| moved | `moved --profile bulk --cause "LIB-ROUTE-166 ..."` | 78 lines + totals in state/bulk/moved.tsv |
| 9 object build + check | `set MASHED_DDKOBJ=1` build, `ddkobj.py check` (`ddkobj_check.txt`) | IDENTICAL 2777/2957, DIFFERENT 127, not-in-map 53, refusals 19 (14 externalized-static-register-convention, 1 static-global-unmapped, 4 wrapper-redefines-globals): equal to the head numbers (preamble). The only rebuilt bound unit 0x004820e0 is IDENTICAL (BYTECHECK.tsv). No newly DIFFERENT unit, no listed unit -> 100% neighbour fallback |
| selftest | `porttop_bind.py selftest --applied` (`selftest_applied.txt`) | PASS (0). First run FAIL 80 (moved lines not named + BINDINGS.tsv), fixed by `moved` and `bindings` above |
| knob boot (object) | knob_boot.py kb_ddk, ORIG_TOP + DETERMINISTIC + DET_FRAMES=600 + CODE_TRAP=1, root D:\MashedWT\LIB-ROUTE-166_root | PASS: rc 0 after 11.4 s, code-trap self-test PASS (0 of 7), `WinMain 0x00492370 returned 0 after 600 frames`, 0 stop lines |
| knob boot (VS2022) | kb_vs, same env | PASS: rc 0 after 11.8 s, same lines |
| PROVISIONAL dups | `git show HEAD:re/match/PROVISIONAL.tsv \| cut -f1 \| sort \| uniq -d` | empty (file not touched) |

Exes (worktree builds of the committed binding 686699c49, built in this worktree, not a git-archive clean build: labelled
"worktree build, not scored evidence"; no arm here is scored):
- mashedmod/build/mashed_re.exe sha256 c6710700a1084934801469f9e432cd23a2598e67b6d21bde603620cf422771ac
- mashedmod/build/ddkobj/mashed_re_ddk.exe sha256 745c017ea828eca4ec8f97356eedf731e2e8735a5a497b44ab99f70dbb146b4a
- logs: D:/MashedWT/LIB-ROUTE-166_data/kb_ddk.log sha256 d4fbc401adc82c804c89b08133049b215d9814a643b5f02e0a1e2cf2a80177ce,
  kb_vs.log sha256 347a9f8b46161518830db895ca27a56c80d7419fb141bfad905357ac3db2422e; extracts knob_boot_kb_{ddk,vs}.txt.

Binding numbers: executing or reachable from a bound caller 1 (0x005c1cb7, caller 0x004820e0); pre-bound in the plan with
no bound caller 77 (no keep-alive anchor: a library body has nothing to compile); bindable rows left unbound 0 (every
unbound row is refused with its reason above). Execution count of the 0x005c1cb7 call on a race arm: not measured (no race
arm in this row; rule 55 window). Dual-body count: 39 (ddkobj summary, unchanged).

No G-CTRL / B (top-down row). No tracker change (no promotion: the 78 rows are already C4 by libid in hooks.csv).
Frida temp folders: this row ran no Frida harness; 75 before, 76 after, 3 new names not from this row, none deleted.

## 8. Follow-ups for L0

- qhull on the object build: a DDK qhull lib built with the recorded flags (Lua shape, build_qhull.bat + ddkobj link) is a
  tool row; until then the object build runs the VS2022 qhull for any bound qhull caller.
- Binder lib resolver counts both `#if` branches (4 qhull refusals): tool row.
- DirectShow BaseClasses (22) needs a dependency decision and a C++ member route; RWP 3.7 (44) needs re/match sources.
- raceload rules.tsv stop_reason lines for 0x004a842d / 0x004b04f8 are dead text now (raceload's owner may drop them).
- UNCERTAIN_REGISTER: two lines added (qhull lib state; ddkcrt hypot error path, beside CRT-MATH-FINAL-FORM).

## Merge of 758210f95 (BIND-ALIAS-EXISTING-118 + STANDIN-CLASS-25), 2026-12-03

Train set the branch aside on generated bulk files (log D:\MashedWT\mtrain_data\20261203_132938\merge_train.log).
- PortTop_BulkStops.cpp, state/bulk/plan.json: took the integration side, then regenerated on the merged tree:
  `write --profile bulk` (254 bind + 232 stops, BulkStops changed), `refs --profile raceload` (0 changed),
  `bindings --profile bulk`, no --step (updated 0 added 0). Bulk plan totals: reuse 557, bind 254, stop 232.
- moved.tsv: union of both sides, no duplicate lines, plus one totals line for the merged plan.
- VS2022 build: OK, 0 errors (merge_build_vs2022.log). Object build: OK (merge_build_ddkobj.log).
- ddkobj check (merge_ddkobj_check.txt): IDENTICAL 2787/2966, DIFFERENT 127, refusals 20 = the head numbers.
- selftest --applied (merge_selftest_applied.txt): PASS.
- No game launched (display rule 56a; regeneration-only merge).
