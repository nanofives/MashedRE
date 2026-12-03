not met (scope done, one function short of a byte match): 6 of 6 functions sourced and listed. Byte-identical with promotion rows: 0x005b7750, 0x005b7a90, 0x005c7330 (3 by match). Admitted, EQUIV: 0x00463640, 0x005af8f0. PROVISIONAL on the ref1 replay: 0x0045efe0 (byte match not reached, section 6).

# RESULT RACE-TICK-SRC-AUDIO-62 (run 62, 2026-12-03)

Worker cmx741saa1a6upl1bi9dkgg2g (claude3, claude-opus-5-5 high), L0 = cmx72knp70x3apl1b1615lrfq.
Branch `orch/RACE-TICK-SRC-AUDIO-62` from `orch/integration` `50a1fec43`, worktree `D:\MashedWT\RACE-TICK-SRC-AUDIO-62`.
Row kind: match + race-path source row. This row does not bind: the stack worker on `orch/RACE-BIND-62` binds the
sources. No build, no ddkobj check, no game arm, no harness run in this row so far (so no frida-<hash> folders made).

Class A audio walls from RACE-TICK-MAP-62 @ 9eb2efbf2 (`verify/raceload_20261203/tickmap/classA_tickmap.tsv` on that
branch). Order given by L0: 0x00463640, 0x0045efe0, 0x005af8f0, 0x005b7750 + 0x005b7a90, 0x005c7330.

## Tools and settings

- match.py / relocheck.py / equiv.py / equiv_dyn.py run from the D: worktree with `MASHED_MATCH_MAIN` =
  `C:\Users\maria\Desktop\Proyectos\Mashed` (read-only use of its `tools\vc7ddk` and `original\MASHED.exe.unpatched`).
  The L0 brief named `.worktrees\orch-integration`, which holds no `tools\vc7ddk` (match.py: "toolchain 'ddk' not
  present"), so the main checkout is the one match.py:40-45 expects.
- equiv.py tool commit `d1a827e7d` (last commit of `re/tools/match/equiv.py` on this branch).
- VS2022 C++ check: each changed source compiled as a PortTop TU does it (`#define MATCH_PORT 1`, `extern "C" { #include }`,
  `cl /c /TP /O2`): OK.

## Prior replay evidence for these sources (grep of the VERDICTS tables, rule 16)

`verify/provinsitu_ref1_20261121/VERDICTS.tsv` (PROV-INSITU-REF1, run 53) on the sources as they stood then:

| rva | best_pct | calls_run | insitu_1111 (2,724-tick race) | verdict (600 ticks) | wleg_static |
|---|---|---|---|---|---|
| 0x00463640 | 94.3 | 10896 | IDENTICAL-FOR-2724 | IDENTICAL-FOR-600 | not-covered |
| 0x0045efe0 | 89.8 | 2724 | IDENTICAL-FOR-2724 | IDENTICAL-FOR-600 | not-covered |
| 0x005af8f0 | 90.8 | 46 | - | IDENTICAL-FOR-600 | not-covered |
| 0x005c7330 | 29.3 | 68945 | - | IDENTICAL-FOR-600 | not-covered |

`RAW_SHA256_SOURCES.txt` of that row and the last commits of the sources (0x00463640 / 0x0045efe0 `64cc344b2`
2026-11-02, 0x005af8f0 `12234ab8b` and 0x005c7330 `769f09634` 2026-11-07) show the sources unchanged since that
replay at the start of this row. `re/orchestrator/UNCERTAIN_REGISTER.md`: no row names 0x00463640, 0x0045efe0,
0x005af8f0, 0x005b7750 or 0x005b7a90.

## 1. 0x00463640 (caller 0x00466b50, 10896 calls in 600 ticks): ADMITTED, EQUIV

Source `re/match/s10/00463640.c` @ `b92975166`, sha256 `396e03863dfdba9fbc0ec53363a0dd8ab550d2316637a60d4a7c3c50cd15df0f`,
flags `/O2 /GS /Ob1`, toolchain ddk.

| check | result |
|---|---|
| match.py --bytes | 99.5% (regs 99.7%, ops 99.7%), 389/389 instructions, 12 differing unmasked bytes, first at +0x3df (was 94.3%, 370 bytes) |
| equiv.py (default) | `0x00463640 EQUIV [ENC,LAYOUT,VALUE-FLOW]`, mode strict, rules A7-stack-image, jmp-threading, switch, x87-barrier, x87-motion |
| equiv_dyn.py --runs 32 | SAME same=32 inc=0 diff=0 |
| equiv_dyn.py --runs 32 --seeded | SAME same=32 inc=0 diff=0 |
| relocheck.py | BAD checked=128 unchecked=0: the 2 BAD entries are `+0x3e2 _DAT_0069052c` and `+0x3eb _DAT_0069054c`, the two loads displaced 2 bytes by the moved `fld [edi]` (the original holds them at +0x3e4 / +0x3ed: `mov ecx,[esi*4+0x69052c]` 0x00463a21, `mov eax,[esi*4+0x69054c]` 0x00463a2a). The other 126 resolve to the original's targets, the second extern name included (case 6 store, 0x004636ad) |
| VS2022 C++ compile (MATCH_PORT) | OK |

Changes (header comment of the source has them too):
- Case 6 stores `DAT_0069055c` through a second extern name for the same address (`MGLOBAL(int, DAT_0069055c_site2,
  0x0069055c)`), with the stores in the original's order. cl then keeps the case-6 block (0x004636ad) apart from the
  2/8/9 block (0x004636c3), as the original does. Same lever as the `FUN_<va8>_site<N>` call-site alias relocheck knows.
- The rate limiter reads `DAT_0069052c[param_1]` in place in its six uses (no `g` local). cl CSEs it to
  `mov ecx,[esi*4+0x69052c]; shl ecx,2` (0x00463a21, 0x00463a32), as the original, where the `g` local gave
  `lea ecx,[eax*4]` with the state load first.

Residual (12 bytes): at 0x00463a1f the original issues `fld dword ptr [edi]` before `mov ecx,[esi*4+0x69052c]`; this
source issues it one instruction later (`mov ecx` / `fld` and `mov eax` / `fsub` swap pairs). Not moved by: 174
statement-order / named-temp / branch-polarity variants (`r`, `g`, `d = *rpm - old` as float and double, `st2`, both
polarities), 126 masks of `g` local vs in-place reads, operand order of the two compares, `switch` forms, the comma
lever, flags `/G7`, `/Ox`, `/O2 /Ob1` (no change) and `/G5`, `/Op`, `/Oy-` (worse), and two permuter runs (534 + 1414
compiles, `--walk 40` / `--walk 150`).

Why admission and not PROVISIONAL: rule 40 ranks a static equiv.py proof above the ref1 replay. The PROV-INSITU replay
above was on the 94.3% source, which this row replaced; the admission rests on equiv.py, with equiv_dyn as cross-check
only (rule 35). Row added to `re/match/ADMITTED.tsv` (one row for the RVA). Not C4 (L-126, L-128). No PROVISIONAL.tsv
row exists for 0x00463640, so none is dropped.

Variant scratch (not committed): every variant compiled in this row lived in the session scratchpad and is described
above; the committed source is the best one.

## 2. 0x005af8f0 (caller 0x005af510, 46 calls in 600 ticks): ADMITTED, EQUIV

Source `re/match/s26/005af8f0.c` unchanged (last commit `12234ab8b`), sha256
`ffb75b8779f7b26603ae229ebf4cc8b29f58b71a2854fb9489b0c75a9694f500`, flags `/O2 /Ob1 /G5`, toolchain ddk.

| check | result |
|---|---|
| match.py --bytes | 90.8% (ops 100%, 98/98 instructions), 104 differing unmasked bytes, first at +0x11: branch targets only (cl cross-jumps the fail blocks to the default-case copy, header comment of the source) |
| equiv.py (default) | `0x005af8f0 EQUIV [ENC]`, mode frame, rules A7-stack-image, call-args-all, jmp-threading |
| equiv_dyn.py --runs 32 | SAME same=32 inc=0 diff=0 |
| equiv_dyn.py --runs 32 --seeded | SAME same=32 inc=0 diff=0 |
| relocheck.py | BAD checked=7 unchecked=1 (`__imp__InterlockedExchange@8`): the 3 BAD entries are `_FUN_005b09c0` +0xa9, `_FUN_005af260` +0xbd, `_FUN_005afa00` +0xfe, offsets moved by the block layout. The original calls all three (`call 0x5b09c0` 0x005af994, `call 0x5af260` 0x005af9a8, `call 0x5afa00` 0x005af9e5) |
| VS2022 C++ compile (MATCH_PORT) | OK |
| ref1 replay (prior) | IDENTICAL-FOR-600, 46 calls executed (PROV-INSITU-REF1 VERDICTS.tsv), same source |

Row added to `re/match/ADMITTED.tsv`. Not C4.

## 3. 0x0045efe0 (caller 0x00466b50, 2724 calls) and 0x005c7330 (68946 calls): PROVISIONAL on the ref1 replay

L0 decision (Claude, 2026-12-03): list both now on their current sources, with the PROV-INSITU-REF1 lines as evidence; a
later byte match replaces the line. One `re/match/PROVISIONAL.tsv` row each (neither RVA was in the file).

| rva | source (unchanged) | match.py --bytes | equiv.py (d1a827e7d) | replay (VERDICTS.tsv) |
|---|---|---|---|---|
| 0x0045efe0 | `re/match/s10/0045efe0.c` `64cc344b2`, sha256 `73519f686d642123125e05d4937fa55596ea7efbeb6bc81c2972d70d8b9754e5` | 89.8%, 401/402 ins, 172 bytes from +0x14c | NOT-PROVEN x87-region, orig 0x0045f105 instruction 5: `fstp m4[eax+0x3c]` vs `fld st(0)` | IDENTICAL-FOR-600 (2724 calls executed), IDENTICAL-FOR-2724 on the 2026-11-11 long race |
| 0x005c7330 | `re/match/s28/005c7330.c` `769f09634`, sha256 `a588905c7737ee4e728d07fa6a1e95a95984f1e0042aa213d5b621630437bda5` | 29.3%, 89/123 ins, 237 bytes from +0x0 | NOT-PROVEN x87-region, orig 0x005c7330 instruction 3: `fld m4[esi+0x48]` vs `fstp m4[esp+0x8]` | IDENTICAL-FOR-600 (68945 calls executed) |

The PROV-INSITU-REF1 replay links the XP DDK object of each source (PREREG_PROV-INSITU-REF1.md:17, provlink.py), so it
ran exactly the code `match.py` compares here. Both units hold one function, and neither was byte-identical, so listing
them takes no IDENTICAL function out of the object build (rule 40). In the exe a provisional row keeps its VS2022 body
(ddkobj.py `load_provisional`, DDKOBJ-PROV-MIXED-UNIT).

Instructions that differ (rule 40, both below or at 90%):

- **0x0045efe0.** At 0x0045f12b the original keeps `22050.0 - sin(DAT_0069059c) * 500.0` on the x87 stack (`fld st(0)`;
  `fstp dword [eax+0x3c]`; `fstp dword [esp]` into FUN_005a6dc0 at 0x0045f13f; `fstp st(0)` on the `h == 0` path at
  0x0045f151). The source re-reads `obj->freq` (`mov edx,[eax+0x3c]; push edx`), so the same float value reaches
  FUN_005a6dc0. After that only eax/ecx/edx renaming to the end of the 0x0045f1e4 block and in the 0x590-slot SETPOS
  stores after 0x0045f279 (one obj pointer reload in another register). No arithmetic or call-order difference.
  Tried in this row (all spill the value to `fst [esp+4]`, frame 0x28, 81.8%): an `__inline` helper with a float,
  double or long double parameter, a block-scoped double local, and a local copy of the phase global under the
  double-evaluating `FREQ` macro. The global form under `FREQ` recomputes `sin` (93.8% score, 879 bytes). The original
  does double-evaluate the macro argument for the two FUN_00472650 blocks (calls at 0x0045f04d and 0x0045f07a), so the
  source's macro shape is right there.
- **0x005c7330.** (1) **Arithmetic:** the original computes `x * 0.5f + 0.5f` (`fmul dword [0x5cc32c]`;
  `fadd dword [0x5cc32c]`, 0x005c7353 / 0x005c7359; 0x5cc32c = `0000003f` = 0.5f). The DDK object of this source
  computes `(x + 1.0f) * 0.5f` (`fadd __real@3f800000`; `fmul [0x5cc32c]`): cl factors the source's `x * C + C`. The two
  forms can round differently. The replay saw no divergence over 68945 calls. [UNCERTAIN] for other inputs: one line in
  `re/orchestrator/UNCERTAIN_REGISTER.md` (test: a long-race replay of the object body, or a source that keeps
  `x * C + C` under the DDK). (2) The three float-to-int stores use `call __ftol` where the original inlines
  `fnstcw / or ah,0xc / fldcw / fistp / fldcw` (3 sites). (3) The original moves the fVar1 product and the two
  sqrt-table operands through fixed stack dwords esp+0x8 / 0x10 / 0x18 (frame `sub esp,0x1c`); this object uses
  `push ecx` / esp+4 / esp+0xc. (4) The original hoists `mov edx,0x800000` (`or ecx,edx`); this object uses an
  immediate.

Checks before the commit: `cut -f1 re/match/ADMITTED.tsv | sort | uniq -d` and
`git show HEAD:re/match/PROVISIONAL.tsv | cut -f1 | sort | uniq -d` print nothing. VS2022 C++ compile (MATCH_PORT) of
0x0045efe0: OK.

## 4. 0x005b7a90 (no row before; caller 0x005b74c0, 4 calls): BYTE-IDENTICAL, promotion row

New source `re/match/s27/005b7a90.c` (flags `/O2 /Ob1 /G5`, ddk), from the listing (`decomp_pc.py --create --callees`,
pool slot Mashed_pool10; the function is Ghidra-missed, extent 0x005b7a90..0x005b7b20 from `re/console/pc_funcs.csv`).
0x005b74c0 (audio C4) stores it in slot +0x3c of the audio-stream object (`mov [esi+0x3c],0x5b7a90` at 0x005b770d).
Body: `FUN_005b0f10(param_1, param_2)`; `*param_2 = 0`; `FUN_005b11f0(&local)` on a 0x44-byte local; 14 of the
local's first 15 dwords copied to param_2+0x1c..+0x54 (+0x4c is not written: no store to `[esi+0x4c]` in
0x005b7ab4..0x005b7b18); returns param_1. The copies are written in the original's store order
(0x1c, 0x34, 0x38, 0x24, 0x2c, 0x30, 0x28, 0x20, 0x54, 0x50, 0x3c, 0x40, 0x48, 0x44): offset order gives 45.7%.

| check | result |
|---|---|
| match.py --bytes | 100.0%, 46/46, 145 B, 0 differing unmasked bytes, BYTE-IDENTICAL |
| relocheck.py | OK checked=2 unchecked=0 |
| VS2022 C++ compile (MATCH_PORT) | OK |
| hooks.csv | C1 row added with `re/tools/c1_add.py` (re-classify skill, "C1 row for a game function that has none"), CHANGELOG `(none)->C1` |
| c4_reclass.py batch --tsv re/promotions/RACE-TICK-SRC-AUDIO-62.tsv (dry run) | `0x005b7a90 match PASS byte-identical 145 B, relocheck OK (2/0)`; 1 pass, 0 refused |

C4 count of this row so far: 1 by match (`c4=match`), 0 by replay. Rule 20: this promotion TSV merges with the binder row
that regenerates the plans (the stack branch), not alone.

## 5. 0x005b7750 (no row before; caller 0x005b74c0, 4 calls): BYTE-IDENTICAL under rw9044, promotion row

New source `re/match/s27/005b7750.c` (flags `/O2 /Ob1 /G5`, `// TOOLCHAIN rw9044`), from the listing (same
`decomp_pc.py --create` run; extent 0x005b7750..0x005b7871 from `re/console/pc_funcs.csv`). 0x005b74c0 stores it in
slot +0x28 (`mov [esi+0x28],0x5b7750` at 0x005b76f0). Body: copies the 15 dwords at param_3+0x1c..+0x54 into a 0x44-byte
local with param_1 at +0x40 and the callback 0x005b78c0 at +0x3c (0x005b77c9 / 0x005b77cd); `FUN_005b1160(param_1 +
0x7e, 0, 0)`; unlinks param_1 from its list (+0x14 / +0x18); `FUN_005b0df0` with 5 arguments pushed (0x005b7814..
0x005b7818); `FUN_005b1260(param_1 + 0x17, &local)`; stores `FUN_005ad0b0(FUN_005ad6a0(&DAT_005e6cf0), *param_1,
param_3[5], param_3[6])` at +0x58 (the arities of the matched sources of 0x005ad6a0 and 0x005ad0b0); returns param_1,
or the zero result of either call.

| step | result |
|---|---|
| first source, ddk, offset order | 68.7% |
| ddk, permuter (1495 compiles, moves) | 89.9%: c2 13.00 threads both `return 0` paths into one `xor eax,eax` epilogue. Return-type casts (void *, char *, function pointer, unsigned, short), a result variable, two variables: no change |
| rw9044 (VC6 SP5 + Processor Pack c2 9044, L-131, the RW audio range) | 96.0%, 4 bytes: c2 9044 keeps the original's two inline epilogues (0x005b7825, 0x005b7840) |
| rw9044, statements 0x28 / 0x50 swapped | **100.0%, 99/99, 290 B, 0 differing unmasked bytes, BYTE-IDENTICAL** |
| relocheck.py | OK checked=7 unchecked=0 |
| VS2022 C++ compile (MATCH_PORT) | OK |
| hooks.csv | C1 row added with `re/tools/c1_add.py` in `d4e10dea5` |
| c4_reclass.py batch --tsv re/promotions/RACE-TICK-SRC-AUDIO-62.tsv (dry run) | `0x005b7a90 match PASS byte-identical 145 B, relocheck OK (2/0)`, `0x005b7750 match PASS byte-identical 290 B, relocheck OK (7/0)`: 2 pass, 0 refused |

C4 count at that point: 2 by match (`c4=match`), 0 by replay, 2 admitted (not C4), 2 provisional (not C4). Final counts in section 7.

## 6. 0x0045efe0 byte match: not reached (stays PROVISIONAL)

The single root difference (0x0045f12b: the original keeps the double `22050.0 - sin(DAT_0069059c) * 500.0` in st0,
`fld st(0)` / `fstp dword [eax+0x3c]` / `fstp dword [esp]` into FUN_005a6dc0, `fstp st(0)` on the `h == 0` path) was
not reproduced. What was measured in this row, beyond the attempts in section 3:

- **rw9044** on the current source: 77.9% (`/O2 /GS /Ob1` and `/O2 /Ob1 /G5`), worse than ddk 89.8%. This is game
  code, not the RW range.
- **Compiler probes** (XP DDK `cl`, small test files in the session scratchpad):
  - Set-ups tried: a double local, a float local, a struct member (float or double), a one-element array, an
    `__inline` helper with a float or double parameter, and the double-evaluating macro with a file-static phase
    global (so `sin` can be CSE'd).
  - Every one stores the value once as a float temp (`fst dword [esp]`) and pushes it from memory (`mov ecx,[esp];
    push ecx`): c2 13.00.9178 CSEs the float conversion and keeps it in memory.
  - `/Op`, `/G6`, `/G7` and `/Ox /Og /Oi` did not change that.
- **Corpus scan:** `jmp +2; fstp st(0)` with `fld st(0)` occurs in 32 functions of the image. The 11 of them with a
  `re/match` source score 13.6% to 93.0%, none byte-identical, including the same-file sibling 0x00464ca0 (92.7%,
  same residual in its header).
- **[UNCERTAIN]:** the original's compiler build is not settled. These measurements do not show whether a source form
  exists for this c2 at all. Not added to the register: it blocks no milestone, the body runs PROVISIONAL.

## 7. 0x005c7330: BYTE-IDENTICAL under rw9044 (was PROVISIONAL), promotion row

L0 asked for a bounded try to keep `x * 0.5f + 0.5f`. New source `re/match/s28/005c7330.c` (`// TOOLCHAIN rw9044`,
flags `/O2 /Ob1 /G5`), rewritten from the listing:

- **Conversions:** the three float-to-int conversions are the original's inline-asm truncating sequence (`fnstcw`,
  `fld`, `or ah,0xc`, `fldcw`, `fistp`, `fldcw`), written as an `__inline` helper holding that `__asm` block. The
  function body itself is C.
- **Table sqrt:** works on the float's bits through a float / uint / ushort[2] union. The masked mantissa is written
  back (0x005c7392) and the table index (0x00633b48) is the high word read at +2 (0x005c73a0).
- **Arithmetic:** `x * 0.5f + 0.5f` as the original computes it. The multiply is a literal and the add goes through
  `DAT_005cc32c`. Both through the extern made cl factor it (the old source's `(x + 1.0f) * 0.5f`). The extern on
  `255.0f` made rw9044 load the constant first.

| step | result |
|---|---|
| old source (ddk / rw9044) | 29.3% / 29.3% |
| union + asm helper, ddk / rw9044 | 85.4% / 92.7%, 123/123, same 449 B |
| rw9044 + literals 255.0f / 0.5f / 1.0f | **100.0%, 123/123, 449 B, 0 differing unmasked bytes, BYTE-IDENTICAL** |
| relocheck.py | OK checked=12 unchecked=0 (literal bytes checked against the original operands 0x5cc32c / 0x5cc320 / 0x5cd04c) |
| VS2022 C++ compile (MATCH_PORT) | OK (x86 `__asm` accepted) |
| c4_reclass.py batch --tsv re/promotions/RACE-TICK-SRC-AUDIO-62.tsv (dry run) | `0x005c7330 match PASS byte-identical 449 B, relocheck OK (12/0)`, 3 pass, 0 refused |

- **PROVISIONAL.tsv:** the 0x005c7330 row is removed in the same commit. L0 had said a byte match replaces it; the
  drop rule's tool does not list it because no exe TU includes the source yet.
- **UNCERTAIN register:** the arithmetic line from section 3 is marked RESOLVED.
- **Replay evidence:** the PROV-INSITU-REF1 replay was on the old source. The C4 here rests on the byte match alone
  (L-93), which needs no replay.

### Final counts (this row)

| class | RVAs |
|---|---|
| C4 by match (`c4=match`, promotion TSV, applied by the train) | 0x005b7750, 0x005b7a90, 0x005c7330 |
| C4 by replay | none |
| admitted, EQUIV (not C4) | 0x00463640, 0x005af8f0 |
| PROVISIONAL (not C4) | 0x0045efe0 |

- **Not run:** `porttop_bind.py selftest --applied`, because the merge train held PRIORITY-HOLD + SOLO at the check.
  This branch ships a promotion TSV, so it merges with the stack's binder regeneration (rule 20).
- **Not done in this row:** no build, no ddkobj check, no game arm, no harness run (so no frida-<hash> folders), no
  binding.
