not met (in progress): 1 of 6 functions done (0x00463640 admitted, EQUIV). Left: 0x0045efe0, 0x005af8f0, 0x005b7750, 0x005b7a90, 0x005c7330.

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
