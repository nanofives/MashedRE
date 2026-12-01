# RESULT RACE-LOAD-CRT-LIBID-BIND (run 58, binding row, top-down kind, data only)

**Not met: 0 of the 9 CRT libid walls bound. c4_unbound stays 16 (3,889 B), CUT walls not bound stay 33.** No data-only route
exists for them. The binder has no `_ddkcrt` route, the VS2022 build links no DDK libcmt member, and 8 of the 9 are called only
by other CRT bodies. Each wall is now a named stop with its measured reason (`stop_reason` lines). The bind needs a tool row
(section 4).

Branch `orch/RACE-LOAD-CRT-LIBID-BIND` from orch/integration 37f88e7f3, worktree `.worktrees\RACE-LOAD-CRT-LIBID-BIND`, claude2,
Opus 5.5 medium. `git diff orch/integration HEAD -- re/tools/bind/porttop_bind.py` is empty (RULE 1). No promotions shipped, so
RULE 19 does not apply.

## 1. Which of the 9 are still unbound on the head

The wall table on 37f88e7f3 (`cut_join.py` on prov_anchor.json 4043240e0ec2b0b1, `cut_walls.tsv`, `cut_summary.txt`) equals
the REBIND table (verify/raceload_rebind_20261201/cut_walls.tsv). The `rva class` columns show no diff. **All 9 are still
c4_unbound:** 0x004a5aaf 0x004a5bee 0x004a5d92 0x004a842d 0x004ac953 0x004ac985 0x004ad0b4 0x004b04f8 0x005c229b. REBIND and
PHYS-CRT bound none of them.

| class | head 37f88e7f3 | this branch |
|---|---|---|
| bound | 270 / 44,827 B | 270 / 44,827 B |
| c4_unbound | 16 / 3,889 B | 16 / 3,889 B |
| source_not_c4 | 11 | 11 |
| no_source | 6 | 6 |
| no_row | 0 | 0 |
| CUT walls not bound | 33 / 12,345 B | 33 / 12,345 B |

Raceload plan: bind 351, reuse 170, stop 49 (unchanged counts). The 9 walls are roots in raceload/roots.txt (lines 203-210, 242)
and planned `stop`.

## 2. Why the CRT-MATH-FINAL-FORM route does not bind them (measured)

CRT-MATH-FINAL-FORM's route is inside `ddkobj.py build` only. It extracts the `MATH_MEMBERS` of libcmt.lib
(`re/tools/ddkobj/mathprobe/ddkcrt_rename.py:31-38`, code), renames them `_ddkcrt<name>`, and binds a **DDK object's**
reference `FUN_<rva>` to `_ddkcrt<symbol>` when `crtmath_bind.tsv` lists the rva and the body is IDENTICAL. Three facts stop it
from binding these walls with data:

1. **The binder has no such route.** `porttop_bind.py` decides "bound" (bind / reuse in a plan.json, which is what `cut_join.py`
   counts). Its routes are `crt` (hand bodies `MashedCrt_<name>_<rva>` in `Match/PortTop_Crt*.cpp`, `crt_bodies()` at
   porttop_bind.py:256), `lib` (a non-static definition in a vendored **source** tree, `resolve_libs()` at :298) and `alias` (an
   existing exe symbol). There is no CRT source tree (`tools/vc7ddk` holds bin, inc, lib, _cab only), the `crt` route is hand
   code (the brief forbids it), and no exe symbol is the libcmt body.
2. **The VS2022 build links no DDK libcmt member.** The `_ddkcrt` objects exist in the object build only.
3. **No exe code calls 8 of the 9.** A byte scan of MASHED.exe.unpatched (E8/E9 rel32 and absolute dwords, `xref_scan.py`,
   `xrefs.txt`) gives these referencing sites. Every caller is a `third-party-library[msvc-crt-main]` row
   (`waived-platform-crt`, L-67) in hooks.csv:

| wall | libcmt member / symbol (crt_libcmt.tsv) | referenced from |
|---|---|---|
| 0x004a5aaf | cvt.obj `__shift` | 0x004a5acc (__cftoe2), 0x004a5bee |
| 0x004a5bee | cvt.obj `__cftof2` | 0x004a5c8a (__cftof), 0x004a5cf2 (__cftog): both **differ** from libcmt at +0x5 |
| 0x004a5d92 | cvt.obj `__cfltcvt` | only the absolute store at 0x004a2bf8 (in 0x004a2bf7, the `_cfltcvt_tab` fill). The port runs printf as `MashedCrt_sprintf_004a2b60` (VS2022) |
| 0x004a842d | fpexcept.obj `__set_errno` | 0x004a8482, 0x004a85d2, 0x004a8690, 0x004ae17b (the last three differ from libcmt). The object build already links this body as `_ddkcrt__set_errno` inside the CRT-MATH closure (fpexcept.obj is a MATH_MEMBER) |
| 0x004ac953 | intrncvt.obj `__ZeroTail` | 0x004ac9d2 |
| 0x004ac985 | intrncvt.obj `__IncMan` | 0x004ac9d2 |
| 0x004ad0b4 | cfout.obj `___dtold` | 0x004ad16e |
| 0x004b04f8 | mantold.obj `___shr_12` | 0x004b0a43, 0x004b2bdd |
| 0x005c229b | rand.obj `_rand` | **0x00564310** (RW-Physics, the only non-CRT caller) and 0x004c03b4 (no pc_funcs.csv or hooks.csv row) |

Member symbol dumps (`crt_members.py`, `crt_members.txt`, vc7ddk `link /dump /symbols`):
- `__shift` and `__cftof2` are **not external** in cvt.obj, so no linker symbol exists to bind to.
- cvt.obj also needs `___decimal_point`, `__fltused`, `__atoflt`, `__fptostr` and `__fltout2`. These come from the DDK CRT's
  locale and conversion state.
- rand.obj needs `__getptd` (the libcmt per-thread data), which the VS2022 CRT does not define.

[UNCERTAIN] The caller lists rest on a byte scan, which cannot see an indirect call through a computed pointer. Test: one line in
re/orchestrator/UNCERTAIN_REGISTER.md (Ghidra to-refs per rva).

None of the 9 stop thunks fired in the three knob boots (0 log lines naming them in kb1, kb2 and kb3).

## 3. What the row changed (data only)

- `re/tools/bind/state/raceload/rules.tsv`: one comment line and 9 `stop_reason` lines, one per wall, with the reason from
  section 2.
- Regenerated with the tool (RULE 3): `porttop_bind.py write --profile raceload` changed only
  `Match/PortTop_RaceLoadStops.cpp` (the 9 stop comments) and `raceload/plan.json` (the 9 `stop` entries carry the reason).
- **BINDINGS.tsv (RULE 14):** `bindings --profile raceload` updated 72 rows and added 9. None of them was this row's: the 9 walls
  already had rows. The added rows were 0x0055f520 0x0055f670 0x00567350 0x005676f0 0x00569140 0x005697f0 0x0056a450 0x0056adb0
  0x0056b310, owned by FIX / other rows. Everything was reverted with `bindings_rule14.py`, so the net diff of BINDINGS.tsv is 0
  (`bindings_rule14.txt`).
- `re/orchestrator/UNCERTAIN_REGISTER.md`: one line.
- Not changed: hooks.csv, PROVISIONAL.tsv, dual_copy_allowlist.txt, c_hold.txt, moved.tsv, and other profiles' state.

## 4. What binding them needs (tool rows, not this row's)

1. A binder route (tool row, RULE 2), `ddkcrt <rva> <member> <symbol>`. It plans `('reuse', _ddkcrt<symbol>, 'ddkcrt:<member>')`
   when crtmath_identity finds the body IDENTICAL. It also needs `MATH_MEMBERS` extended with cvt / intrncvt / cfout / mantold /
   rand, and the VS2022 build linking the renamed members (build.bat, which a claude2 worker may not edit).
2. Even with that route, 0x004a5aaf and 0x004a5bee have no external symbol. Their only callers (`__cftof` / `__cftog`) differ
   from libcmt, and `_rand` needs the DDK `__getptd` thread data. So the route binds at most 0x004a5d92, 0x004a842d, 0x004ac953,
   0x004ac985, 0x004ad0b4 and 0x004b04f8. None of those has a caller outside the CRT, so binding them changes no executed path.
3. The one wall with a runtime effect is **0x005c229b `_rand`**. 0x00564310 calls it through `extra_def`
   `#define _rand PortTop_RLStop_005c229b` (raceload/rules.tsv:275), and that stop returns 0. Binding it needs a `rand` body
   whose holdrand state equals the original's. That is either the DDK rand.obj with a `__getptd` shim (tool row) or a decision
   to alias the VS2022 `rand` (not byte-identical). It is a technical question for L0 (RULE 16).

## 5. Checks run

| check | result |
|---|---|
| mashed_lock.py status before each build, check, selftest, boot | free every time |
| test-slot --status / disk | printed. C: 131 GB free, D: 586 GB free |
| binder selftest (`porttop_bind.py selftest`) | **PASS, 0 failures, every profile** (`binder_selftest.txt`) |
| VS2022 build (`MASHED_NO_DEPLOY=1`) | Build OK twice (build_vs.log, build_vs2.log) |
| rva-lint | 694 findings, **NEW 0, D4 burn-down 4**, ORIGTOP-ONLY 678, ORIGTOP-HELD 11, HELD-HAND 1 |
| object build (`MASHED_DDKOBJ=1`) | Build OK (build_obj.log) |
| `ddkobj.py check` | **IDENTICAL 2518/2633, DIFFERENT 89**, not-in-map 26, refusals 17 (externalized-static-register-convention 12, static-global-unmapped 1, wrapper-redefines-globals 4), dual body 33, fn-addr refs ok 66 bad 0. These equal the head numbers 2518/2633 / 89. Classified by count, since only stop comments changed: newly DIFFERENT none. Listed unit -> 100% neighbour that fell back to its VS2022 body: none |
| knob boot kb1 (VS2022 exe from the object-build pass), `MASHED_ORIG_TOP=1 MASHED_DETERMINISTIC=1 MASHED_DET_FRAMES=600`, test-slot outside, mashed_lock inside | rc 0 after 9.9 s, `WinMain 0x00492370 returned 0 after 600 frames`, 0 FATAL / AV. portstate-image self-test PASS (0 of 8), OT_CODEPTR self-test PASS (0 of 383) |
| knob boot kb2 (VS2022 exe of build_vs2, sha256 30f90a09...) | rc 0 after 7.6 s, 600 frames, 0 FATAL, self-tests PASS (0 of 8, 0 of 383) |
| knob boot kb3 (object exe `mashed_re_ddk.exe`, sha256 0cf374f0...) | rc 0 after 9.1 s, 600 frames, 0 FATAL, self-tests PASS (0 of 8, 0 of 383) |
| match.py --bytes / relocheck | not run: the row adds no source to the exe (no bind) |
| PROVISIONAL.tsv duplicate keys at HEAD | prints nothing. The file is not edited |
| G-CTRL / B / 12x4 | not run (row kind) |
| frida-<hash> folders in %LOCALAPPDATA%\Temp | 216 before, 216 after. No harness run, 0 deleted |

Root: `D:/MashedWT/RACE-LOAD-CRT-LIBID-BIND_root/original` is the MASHED_ROOT. It holds `original\` with
`original\mashed_image.bin` (sha256 81CC7775...). The prep call nested one level, and a stray copy of mashed_image.bin sits at
the root level. `mashedwt_cleanup.py clean` at close removes both.

Raw (not committed), D:/MashedWT/RACE-LOAD-CRT-LIBID-BIND_data, sha256:
- build_vs.log e9cf5ea475e702776978e4c9f87a2f3a6f78b1fa14219fbedf10cf6d7e0135ad
- build_obj.log da4288e3d1d87d2de87571dee0eb2141248106956efdc129c593fb7a2e96bf73
- build_vs2.log e7b8ab15a25d88f4b9ff10437a517e6e668980ef13134dfb3f8986198b78f4cb
- ddkobj_check.log f6ae587ff7d1075e5e5999280c978b80596d93d597e7c2e7c511f684a0a228d5
- kb1.log cba13f729a719a8ccd53069b7cae37bb0a395a2d4f924c0c57c2050efd099bb5
- kb2.log 1b70fe3bacc0f9d07129f925f23bfeaf99bdc053278bf6b8dd627d92a335f574
- kb3.log ab7196744ac542fe79eca3144256ea7a705d8f83dffa7f93689027fd2cfbb079

## 6. Unfinished scope

- All 9 binds (section 4). They need the binder `ddkcrt` route plus the build.bat link (a tool row) and, for `_rand`, an L0
  decision on the rand body.
- The raceload state is shared with FIX-0055F800-CRASH-2 and LINT-EXEONLY-ASI-CLASS. If either merges first, this branch rebases
  and regenerates (RULE 3) before GREEN. The rules.tsv diff is append-only, so the rebase is mechanical.
