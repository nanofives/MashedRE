# RESULT DDKOBJ-SPLIT-PROV-STATIC (RED)

Row kind: top-down (object build + ddkobj check). Base: `orch/integration` 9a44eee36. One attempt.
Question (from `verify/ddkobj_20261115/RESULT_DDKOBJ-PROV-UNIT.md:32`, [UNCERTAIN]): does moving the provisional
static body (0x00401690 in `re/match/s01/00401690.c`, 0x00498810 in `re/match/s16/00498810.c`) to its own file keep the
matched callers 0x004025f0 and 0x00498860 at 100% under the recorded DDK toolchain?

Answer: **no.** Every split form tested changes the caller's bytes. No source change is shipped, so the [UNCERTAIN] at
`RESULT_DDKOBJ-PROV-UNIT.md:32` is closed by this test (the split does not keep either caller at 100%).

## Base (unchanged sources, `match.py --bytes`, flags `/O2 /GS /Ob1`, tc=ddk) - `match_base.txt`

| rva | score | bytes |
|---|---|---|
| 0x004025f0 | 96.2% (Ghidra size stops before `add esp,0x34 / ret`) | 211 B, 0 differing -> BYTE-IDENTICAL |
| 0x00401690 | 60.2% | 1280 B, 713 differing |
| 0x00498860 | 100.0% | 171 B, 0 differing -> BYTE-IDENTICAL |
| 0x00498810 | 86.7% | 69 B, 4 differing |

## Split variants (sources in `variants/*.c.txt`, renamed so no scanner reads their MATCH markers, scores in `match_variants.txt`)

Each variant removes the provisional static body from the unit (the body would live in its own file) and keeps the
matched caller text unchanged.

| variant | unit form | caller | bytes |
|---|---|---|---|
| a1_A | `void FUN_00401690(Slot *s);` extern, cdecl | 0x004025f0 88.7% | 31 of 211 B differ (first +0x84) |
| a1_B | `void __fastcall FUN_00401690(Slot *s);` extern | 0x004025f0 92.5% | 28 of 211 B differ (first +0x87) |
| a1_C | static thunk `{ FUN_00401690_prov(s); }` kept in the unit, body extern | 0x004025f0 90.6% | 31 of 211 B differ (first +0x84) |
| h5_A | `void FUN_00498810(Camera*, char*);` extern, cdecl | 0x00498860 89.6% | 31 of 172 B differ (first +0x81) |
| h5_B | `__fastcall` extern | 0x00498860 87.2% | 35 of 173 B differ (first +0x81) |
| h5_C | static thunk kept in the unit, body extern | 0x00498860 89.4% | 29 of 170 B differ (first +0x81) |

Mechanism shown by the diffs: the original passes the slot pointer to 0x00401690 in ESI with no push (0x004025f0, the
call site inside the loop) and the camera in EAX to 0x00498810 (0x00498860). The DDK compiler gives a static callee that
private register convention only when the static's own body is in the same unit. An extern call pushes (a1_A, h5_A) or
uses ECX/EDX (a1_B, h5_B), and a thunk body changes the convention 9176 picks (a1_C passes in EAX, `mov eax, esi`;
h5_C drops a push). The callers' bytes depend on the static's body, so the static cannot leave the unit while the caller
stays byte-identical. [UNCERTAIN] whether some other thunk body reproduces the exact ESI / EAX convention; only the three
forms above per unit were tested (one attempt).

## Builds, ddkobj check, knob boot

Not run: no source or tool file changed on this branch (the RESULT, `variants/` and two score extracts are the only
files committed, none under `mashedmod/` or `re/match/`), so both builds, `ddkobj.py check` and the knob boot would
measure the base 9a44eee36 unchanged. Base object-build figures stand as recorded in
`verify/ddkobj_20261115/RESULT_DDKOBJ-PROV-UNIT.md:40` (refusals externalized-static-register-convention=7, which include
these two units). relocheck not run: no touched source. G-CTRL / B not run (top-down row, nothing changed).

## What it takes to run 0x004025f0 / 0x00498860 as DDK bodies

Unchanged from the previous RESULT: match the provisional static (0x00401690: vertex-loop unroll x8 vs x4, class (a)
compiler-version candidate; 0x00498810: 4 bytes, edx/eax vs eax/ecx on two loads), or admit it through `equiv.py`
(L-126), or a decision to link the provisional static as DDK code inside the matched unit. The last one is a decision
row, not filed here (the parent decides whether to file it).
