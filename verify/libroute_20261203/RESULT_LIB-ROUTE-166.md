# LIB-ROUTE-166: library route for the 166 libid race_run rows (run 63, 2026-12-03)

state: DRAFT. Rules and roots written, plans regenerated (write raceload/bulk, refs raceload, sync raceload/bulk). Evidence
commit b9f7877e8 pushed. Next: VS2022 build (running 12:18), commit the binding, object build + ddkobj check, selftest
--applied, knob boot. Reboot pending: no build ending after 13:40.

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

## 7. Checks

(pending)
