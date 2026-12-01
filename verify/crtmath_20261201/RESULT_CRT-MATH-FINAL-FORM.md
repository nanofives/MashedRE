# RESULT CRT-MATH-FINAL-FORM (2026-12-01, run 58)

Row: L-190 (1), the final form of L-120 (CRT math on the top-down path = the DDK bodies). Branch `orch/CRT-MATH-FINAL-FORM`,
based on `orch/integration` @ 9151b7651. Row kind: binding row, top-down (object build). No G-CTRL, no B, no 12 captures.

## Verdict

GREEN on every measured leg except the knob boots. **The knob boots did not run: this PC's D3D9 fails machine-wide.**
Since about 08:29 every `mashed_re` boot on this PC fails at InitD3D9 with `CreateDevice hr=0x8876086C` in all 8
modes. That includes a VS2022 control exe this row does not change, and other rows' boots (RACE-LOAD-BIND-C4-WALLS kb1-5
at 08:29-08:30, RO-AUDIOINIT-45D460-REACH-7 at 08:31, `mtrain_root` at 08:34). The last good boot was
T2-COURSE-STATE-OWNER at 08:12. Cause, per L0 through the lead: the console is locked (LogonUI on session 1), and
Mariano has been asked to unlock it. The boots are re-run only on the lead's "console unlocked". **HANDOFF-pending-boot.**
Section 7 lists the two boots still owed.

- **Self-test result: `ddkobj.py selftest` = OK, 0 failures, 53 PASS** (3 new checks for this row, section 5).
- **Binder selftest (`porttop_bind.py selftest`) = PASS, 0 failures.** No generated file changed (`git status` shows only
  this row's files).
- **`ddkobj.py check` = IDENTICAL 2473/2584, DIFFERENT 85, not-in-map 26.** These equal the head numbers (9151b7651:
  IDENTICAL 2473/2584, DIFFERENT 85). The DIFFERENT and not-in-map RVA sets are identical, element by element, to a
  head build in another worktree (RO-AUDIOINIT-45D460-REACH-7, `ddkobj_summary.json` of 08:12). **Newly DIFFERENT: none.**
  No listed unit fell back to its VS2022 body because of this row.

## 1. What the original's CRT math is (identity, `re/tools/ddkobj/mathprobe/crtmath_identity.py`)

The tool compares each original entry point with the XP DDK **libcmt.lib** member symbol. Relocation fields are masked,
and a body runs to the next external symbol of its section. Output: `CRTMATH_IDENTITY.tsv`.

| rva | DDK libcmt symbol (member) | verdict | bytes |
|---|---|---|---|
| 0x004a2d30 | `_pow` (pow.obj) | IDENTICAL | 64 |
| 0x004a3090 | `_floor` (floor_pentium4.obj) | IDENTICAL | 64 |
| 0x004a767c | `__floor_default` (floor.obj) | IDENTICAL | 209 |
| 0x004a3384 | `_acos` (acos.obj) | IDENTICAL | 183 |
| 0x004a3620 | `__CIatan` (atan.obj) | IDENTICAL | 59 |
| 0x004a7940 | `__CIatan_pentium4` (atan_pentium4.obj) | IDENTICAL | 24 |
| 0x004a3907 | `__finite` (ieeemisc.obj) | IDENTICAL | 21 |
| 0x004a39d4 | `_asin` (asin.obj) | IDENTICAL | 183 |
| 0x004a70d5 | `__fload_withFB` (common.obj) | IDENTICAL | 67 |
| 0x004a7118 | `__checkTOS_withFB` (common.obj) | IDENTICAL | 22 |
| 0x005c1cb7 | `__hypot` (hypot.obj) | IDENTICAL | 29 |
| 0x004a371d | `__CIsin` (sin.obj) | **DIFFERENT at +0x0** | 20 |
| 0x004a37cd | `__CIcos` (cos.obj) | **DIFFERENT at +0x0** | 20 |

Resolved ambiguities:
- **0x004a3090.** Its masked bytes equal both `_floor` (floor_pentium4.obj) and `_ceil` (ceil_pentium4.obj). Its jumps
  at +0x9 and +0x3a go to 0x004a767c. That body is identical to floor.obj `__floor_default`, and ceil.obj `__ceil_default`
  differs at +0x50. So 0x004a3090 is `_floor`.
- **0x004a3620.** Its masked bytes equal both `__CIatan` and `__CIpow`. Its jump at +0x37 goes to 0x004a7940. That body
  is identical to `__CIatan_pentium4`, and `__CIpow_pentium4` differs at +0x5. So 0x004a3620 is `__CIatan`.

The scan over 31 math members found no DDK member identical to the original's `__CIsin` / `__CIcos` (`--scan`). The
original (0x004a371d) starts `push edx / fwait / fnstcw [esp]`, while DDK sin.obj starts `sub esp,0xc`. **The
DDKOBJ-CRTMATH premise "DDK sin/cos = the original's" does not hold at the CRT entry.** No DDK object references either
of them: cl 13.00 at /O2 inlines `fsin` / `fcos`, as DDKOBJ-CRTMATH section 3 found. They are left unbound.

**Library: libcmt, not libc.** The libid table matches 0x004a842d / 0x004a8520 / 0x004a8573 / 0x004a8482 to the DDK
libcmt.lib fpexcept.obj (`__set_errno`, `__handle_qnan1/2`, `__umatherr`), all identical. `--locate` finds the libc
versions of those functions nowhere in the image. So the members now come from libcmt.lib (DDKOBJ-CRTMATH used libc.lib).

**Closure coverage (`CLOSURE_LOCATE.tsv`):** 72 of the 97 code symbols in the 26 linked members are byte-identical
somewhere in the original .text. The 25 others are:
- 12 asm fragments under 6 bytes, which cannot be anchored.
- 9 member functions the original does not link: `__chgsign __scalb __logb __nextafter __isnan __cabs __add_exp
  __set_bexp __fFEXP`.
- 4 error-path routines that differ from the original's: `__87except` (0x004ae17b), `__except1` (0x004a85d2),
  `__except2` (0x004a8690) and `___libm_error_support` (0x004a73e8). libid finds the difference at +0x5 / +0x6 as an
  operand/constant. These run only on a domain or range error. [UNCERTAIN] Whether their outputs match the original's on
  those inputs is not measured. Test: re/orchestrator/UNCERTAIN_REGISTER.md, CRT-MATH-FINAL-FORM line.

## 2. The SSE2 dispatch flag (why the data object sets it to 1)

The original's `pow`, `floor`, `atan` entries test `[0x008aa6a4]` and take the SSE2 body when it is nonzero (0x004a2d32,
0x004a3092, 0x004a3622 read it). The original CRT initializer 0x004a60a6 is reached through the initializer table entry
at 0x005ea048. It clears 0x008aa6a8 and 0x008aa6a4 (0x004a60cc / 0x004a60d3), and when CPUID.1:EDX bit 26 is set
(`test byte [ebp-1],4` at 0x004a60da) and 0x004a6071 (`_has_osfxsr_set`, libid identical) returns nonzero, it stores 1
into **both** (0x004a60eb / 0x004a60f1).

The DDK libcmt `___sse2_available_init` (cpu_disp.obj) stores 1 into `___sse2_available` only, which is why libid reports
a difference at +0x39. So under the DDK's own init, the DDK bodies would take the x87 path where the original takes SSE2.
DDKOBJ-CRTMATH left the flag as an unresolved common, which made it 0.

This row renames `___use_sse2_mathfcns` and `___sse2_available` in the DDK objects and defines both as 1 in a writable
`ddkcrt_data.obj`. The exe is built /arch:SSE2 (mashedmod/build.bat:347), so every CPU that runs it has CPUID.1:EDX
bit 26. [UNCERTAIN] OSFXSR is not probed: the claim that every OS that runs the exe sets it rests on reading. Test: the
same register line. cpu_disp.obj is not linked.

## 3. The binding (the three numbers)

`ddkobj.py build` now does the following:
- It extracts the 26 libcmt members (the DDKOBJ-CRTMATH 7 plus `pow pow_pentium4 powhlp floor_pentium4 floor frnd acos
  asin atan atan_pentium4 atan_table ieeemisc hypot sqrt ldexp util 87tran fpexcept libm_error`). The closure is cut at
  `___fastflag __fltused __matherr __errno` and the kernel32 import, all of which resolve in the VS2022 CRT, and at the two
  SSE2 flags (section 2).
- It renames 150 definitions in 27 objects (26 members plus `ddkcrt_data.obj`) to `_ddkcrt<name>`.
- It rechecks `crtmath_bind.tsv` on every build. A DDK object's reference to `FUN_<rva>` binds to `_ddkcrt<symbol>` only
  when the row is IDENTICAL now (class `ddkcrt-rva`, ahead of the wrapper binding). The DDK object's call site is
  byte-checked by `check`, so on these paths caller and callee are both the original's bytes. VS2022 callers keep their
  existing exe bindings (`MashedCrt_acos_004a3384`, `PortTop_BulkStop_004a3907`, VS2022 `floor`).

**Binding numbers:**
1. **11 of 13** table rows are bindable (IDENTICAL). `__CIsin` / `__CIcos` are not (section 1).
2. **4 DDK units / 5 functions now call DDK CRT bodies:**
   - `FUN_004a3384` → `_ddkcrt_acos` in 3 units: 0x004783f0, 0x004252c0, 0x0046d570 (6 symbol rewrites).
   - `FUN_004a3907` → `_ddkcrt__finite` in 0x00472820 (2 symbol rewrites). Before this row, this call went to
     `PortTop_BulkStop_004a3907`.
   - `_floor` → `_ddkcrt_floor` in 0x00422470 (unit 0x004223f0 + 0x00422470), by name, through the existing ddkcrt path.
     Before this row it stayed on the VS2022 floor (`crt_math_still_vs2022 {'_floor': 1}`).
3. **0** CRT math references left on the VS2022 CRT (`crt_math_still_vs2022` empty). 0 table rows refused for a missing
   definition.

For the object build, the [UNCERTAIN] acos edge path of RACE-LOAD-004E99B0 (UNCERTAIN_REGISTER.md:117: `|x| >= 1` and
NaN go to the exe CRT) no longer applies to DDK-object callers. They run `_acos`, byte-identical to 0x004a3384. The
VS2022 build keeps that line open.

Not bound and outside this row's ownership: `__ftol2` (0x004a2c48, a CRT helper owned by BIND-CRT-HELPERS). It is
byte-identical to libcmt ftol2.obj (117 B). DDK objects still reach VS2022's `__ftol`, which differs from the DDK version
on out-of-range inputs only (DDKOBJ-CRTMATH section 4). Follow-up: route DDK-object `__ftol` / `__ftol2` to the DDK body.

## 4. Match and relocheck per affected source (RULE 9, `match.log`)

This row adds no `re/match` source to the exe. The five sources whose DDK objects now call DDK CRT bodies were re-run:

| source | rva | match.py --bytes | relocheck | hooks.csv route |
|---|---|---|---|---|
| re/match/s11/00472820.c | 0x00472820 | 100%, BYTE-IDENTICAL | OK | c4=match |
| re/match/s11/0046d570.c | 0x0046d570 | 100%, BYTE-IDENTICAL | OK | c4=match |
| re/match/s05/00422470.c | 0x004223f0 | 100%, BYTE-IDENTICAL | OK | c4=match |
| re/match/s05/00422470.c | 0x00422470 | 100%, BYTE-IDENTICAL | OK (unchecked `__ftol`, `_floor`) | c4=match |
| re/match/pilot/a4_004783f0.c | 0x004783f0 | 90.8% | BAD (below 100%) | c4=frida-replay |
| re/match/s05/004252c0.c | 0x004252c0 | 87.7% | BAD (below 100%) | c4=frida-replay |

Counted apart: **4 functions C4 by match** and **2 replay-C4**. The 2 replay-C4 bodies were already in the head's
DIFFERENT list, and their units are unchanged.

RULE 13: 0x004783f0 links from `re/match/pilot/a4_004783f0.c`, the source in
`verify/provinsitu_ref1_20261121/PROMOTIONS.tsv`. 0x004252c0 (`verify/provwsprom_20261112`) links from the unit it
already used.

Also linked: the CRT bodies themselves. These are libid-route rows: 0x004a2d30, 0x004a3090, 0x004a767c, 0x004a7940,
0x004a3907, 0x004a70d5, 0x004a7118 and 0x005c1cb7 are C4 `c4=libid` in hooks.csv. 0x004a3384 (acos), 0x004a3620
(atan) and 0x004a39d4 (asin) are C2. This row's identity shows each of them identical to one libcmt member
(atan once its jump target resolves it), but no libmatch TSV exists, so there is no promotion here (follow-up).

## 5. Self-test checks added (`ddkobj.py selftest`)

- Fixture `mathrva` (0x004000d0) calls `FUN_004a3090`. The reference becomes class `ddkcrt-rva`, renamed `_ddkcrt_floor`.
- The rva table marks 0x004a3090 bound (IDENTICAL) and 0x004a371d not bound (DIFFERENT).
- `ddkcrt_data.obj` defines `_ddkcrt___use_sse2_mathfcns` = 1 in a writable section.

The DDKOBJ-CRTMATH `math` fixture still passes. Its references now appear as `_sin` / `_cos` → `_ddkcrt_sin` /
`_ddkcrt_cos`.

## 6. The functions not in the link map (RUN43_REPORT.md:17), `re/tools/ddkobj/notinmap.py`, `NOT_IN_MAP.tsv`

Today's check has 26 not-in-map rows. **All 26 are cause `opt-ref`**: the DDK body sits in a COMDAT, and no section that
survived the link references it, so `/OPT:REF` removed it and the image has no body to compare. A section counts as
surviving when one of its symbols is in `mashed_re_ddk.map`. 0 rows had `KEPT-REF`.

Run 43's 15 not-in-map rows (12 left unclassified there):
- **8 still not-in-map, all `opt-ref`:** 0x0041cb10, 0x0041d6e0, 0x00427680 (the RwCore copy
  `___ddkreg_00427680_RwCore_00427680`), 0x004277a0 (RwCore copy), 0x00458080, 0x0048cee0, 0x004cbad0, 0x005555b0.
- **4 now linked and IDENTICAL:** 0x0045bac0, 0x0045bba0, 0x0045bf30, 0x0052ddc0.
- Of the 3 run 43 explained: 0x00405420 and 0x00405430 are still `opt-ref`, and 0x004053d0 is now linked and IDENTICAL.

The 16 new rows, all `opt-ref`: 0x004103a0, 0x0041a4a0, 0x0041a500, 0x0041a550, 0x0041a5b0, 0x0041a5d0, 0x0041a840,
0x0041a9d0, 0x0041aac0, 0x0041ac60, 0x0041ad00, 0x004215e0, 0x00427840 (the PortTop copy), 0x00472740, 0x0048aff0,
0x0048b230.

## 7. Checks run

| check | result |
|---|---|
| `mashed_lock.py status` before each build, check, selftest and boot | free every time |
| default build `MASHED_NO_DEPLOY=1 mashedmod\build.bat` | Build OK, `mashed_re.exe` sha256 111da4b9... |
| object build `MASHED_DDKOBJ=1` | rc 0, link rc 0, units 2749, DDK objects 2459, `mashed_re_ddk.exe` sha256 f6211142... |
| `ddkobj.py check` | IDENTICAL 2473/2584, DIFFERENT 85 (same set as head), not-in-map 26, refusals 17 (externalized-static-register-convention 12, static-global-unmapped 1, wrapper-redefines-globals 4) |
| `ddkobj.py selftest` | OK, 0 failures, 53 PASS |
| `porttop_bind.py selftest` | PASS, 0 failures |
| `match.py --bytes` + `relocheck.py`, 5 sources | section 4 |
| `crtmath_identity.py --scan --locate` | section 1 |
| `PROVISIONAL.tsv` duplicate check at HEAD | prints nothing |
| knob boot OFF (`MASHED_DET_FRAMES=3000`), object exe | **not completed**: rc 3 after 0.4 s, InitD3D9 CreateDevice 0x8876086C x8 |
| knob boot ON (`MASHED_ORIG_TOP=1`), object exe | **not completed**: same failure at RwEngineStart |
| control: VS2022 exe, knob OFF, same root | the same failure (environment) |
| Frida | not run (no harness runs in this row, so no frida folders to list) |

**Unfinished scope:**
- The two knob boots of `mashed_re_ddk.exe` (OFF and ON, 3000 frames, `D:/MashedWT/CRT-MATH-FINAL-FORM_root`, prepared
  with `original\` and `original\mashed_image.bin`). They are owed once D3D9 device creation works on the PC again.
  Command: `KNOB_EXE=<wt>/mashedmod/build/ddkobj/mashed_re_ddk.exe PORTTOP_OUT=D:/MashedWT/CRT-MATH-FINAL-FORM_data
  test-slot py -3.12 re/orchestrator/mashed_lock.py run --label CRT-MATH-FINAL-FORM -- py -3.12
  verify/porttop_20261108/knob_boot.py crt_on D:/MashedWT/CRT-MATH-FINAL-FORM_root 600 MASHED_ORIG_TOP=1
  MASHED_DET_FRAMES=3000` (and `crt_off` with `MASHED_DET_FRAMES=3000` only).
- Follow-ups, not filed as rows by a worker: route DDK-object `__ftol` to the DDK body (BIND-CRT-HELPERS owner); libid
  promotion of 0x004a3384 / 0x004a3620 / 0x004a39d4 (needs a libmatch TSV); the original `__CIsin` / `__CIcos` source
  CRT.
- `BIND-CRT-MATH` in the ledger still reads "HELD by L-120". It belongs to the lead to close or re-note against this
  RESULT.

## 8. Files

Committed:
- `re/tools/ddkobj/ddkobj.py`, `re/tools/ddkobj/coffedit.py` (`build_data_obj(..., writable=)`)
- `re/tools/ddkobj/mathprobe/ddkcrt_rename.py` (`MATH_MEMBERS`, `LIBNAME`, `EXTRA_DATA`)
- `re/tools/ddkobj/mathprobe/crtmath_bind.tsv`, `re/tools/ddkobj/mathprobe/crtmath_identity.py`
- `re/tools/ddkobj/notinmap.py`
- `re/orchestrator/UNCERTAIN_REGISTER.md` (one line)
- this RESULT, plus `CRTMATH_IDENTITY.tsv`, `CLOSURE_LOCATE.tsv`, `NOT_IN_MAP.tsv`, `BYTECHECK.tsv` and
  `ddkobj_summary.json`

The default build is untouched: no file under `mashedmod/` changed.

Raw (not committed), `D:/MashedWT/CRT-MATH-FINAL-FORM_data`, sha256:
- `build_vs.log` 3d0f8cd43029b2f43b260411a63ac4e20026e105dcc285f25fa0c5321dc81320
- `build_ddk.log` 33de2d67c2e0ed1a4cff6f4a4303b940eb14d113bcf693ca3847296d0a18f564
- `ddkobj_check.log` 7cea18cef6b3a26e42e5afe2b14d1269aa3fbb11e83c53eeb56abec5dd2dc4db
- `ddkobj_selftest.log` 89e20b59536d52f37840d69f3bdd2e9b1582c763b2ba6837e7ba88f48c5a1ea9
- `bind_selftest.log` 877363a0b0ae6702d65e895f20ac4f804b76aedd1ebb4971f3ea8b003dd1c768
- `match.log` a456726707614dcb7721bfcebe69f7f38cdf2c3313e12bff3d570c7207162364
- `crt_off.log` 0fd7c984602886bf67d64529f44eb62767955f96f4d4cae94ca0e49f5ebcc32b
- `crt_on.log` 1603a293beace4b10b9de3f38ccfe905ff2ca4f7f290223e955b34731059aeb2
- `ctrl_vs_off.log` d5e35d749a18622c04547a6f86a5899e2883362bb6f53c5691083644b976855b
