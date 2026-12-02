not met, handoff: 0x0045ba10 PROVISIONAL source 72.9% + replay 600/600 ready; binding refused by L0 (0045bae0.c unit refusal 19->20, IDENTICAL -5); run 62: alias to the static in the DDK object

# RESULT RACE-TICK-SRC-0045BA10 (run 61, G1, race-path top-down row)

Worker claude-opus-5-5 high on claude3 (the RACE-TICK-SRC-00538D60 session). Branch `orch/RACE-TICK-SRC-0045BA10` from c5995b54c
(RACE-TICK-SRC-00454A20), worktree `.worktrees\RACE-TICK-SRC-00538D60`, arm root `D:\MashedWT\RACE-TICK-SRC-00538D60_root`, data
`D:\MashedWT\RACE-TICK-SRC-00538D60_data` (insitu/c2, h2, h3; builds; arms). Stop reached by RO_RFWA-u1 (RACE-TICK-SRC-00454A20):
race-load stop 0x0045BA10, caller 0x0045be90.

UNCERTAIN_REGISTER / VERDICTS hits (L-189): none for 0x0045ba10.

## 1. Source (re/match/racepath/0045ba10.c)

Listing 0x0045ba10..0x0045ba9b (odis.py, 140 B): `push ebx; push edi; mov edi,[esi+0xb0]` (0x0045ba12), `push 0xb4; push esi; call
0x004b6520` (0x0045ba18..0x0045ba1e, cdecl, `add esp,8` at 0x0045ba6b), `mov ebx,[esi+0xc]` after the call (0x0045ba23), 18 zero
stores (0x0045ba2d..0x0045ba65), `mov eax,[esi+0x4c]` (0x0045ba68), `or ebx,0x20003` / `or eax,0x20003` (0x0045ba6e / 0x0045ba76),
[esi+0xb0] = edi (0x0045ba70), [esi+0xc] = ebx (0x0045ba79), 0x3f800000 to +0x28 +0x14 +0x00 +0x68 +0x54 +0x40 (0x0045ba7c..0x0045ba8a),
[esi+0x4c] = eax (0x0045ba8d), [esi+0x8c] = 0x3e000000 (0x0045ba90).

The record arrives in ESI: 0x0045be90 calls it with no stack argument while its loop pointer (0x0088fbe0 + 0xb4*k, 0x0045beb2..
0x0045bec8) is in ESI, and the byte-identical re/match/s10/0045be90.c declares it `void FUN_0045ba10(void)`. The 100% copy of this
function exists only as a file-`static` with that ESI convention inside re/match/s10/0045bae0.c (compiled by the hand wrapper
Match/PortTop_0045bae0.cpp, no exported symbol), which is why RACE-TICK-BIND-C4-WALLS-A kept `stop_force 0045ba10`. The new body
reads ESI with one inline `mov` at entry (the compiled body saves ESI and stores it to its local before any write: match.py --show)
and mirrors the listing's stores, floats as dword patterns. A C frame around an `__asm` read is never C4 (CLAUDE.md, match route).

| check | result |
|---|---|
| match.py --bytes (DDK /O2 /GS /Ob1) | 72.9% (48/45 ins), 143 of 152 B differ: the frame for the asm read |
| relocheck | BAD checked=1 |
| equiv.py (tool d1a827e7d) | EQUIV-IF-CALLERS-IGNORE(EDX,ECX) [REG,LAYOUT,FRAME,VALUE-FLOW]; callers 5, ignore 1/5: 0x0045baf6 ignores, 0x0045bb07 reads, 0x0045beb7 unknown, 0x0045bee5 reads, 0x0045bf4f reads: a P3 PROVISIONAL listing, not an admission |
| in-situ ref1 replay (run_arm.py, provlink_45ba10.py) | h2, h3 vs c0, c1 and a fresh control c2: **IDENTICAL-FOR-N 600 of 600, 2 of 2**, 0 allowed blocks; c2 vs c0 600 of 600; install 1 site jmp_ok; **14 calls per run** (8 at boot, 6 after the anchor). The body is installed at boot, so every caller, the three "reads" callers included, ran on it (src_0045ba10/cmp_strict_*.json, prov_h2.json) |

## 2. Binding

PROVISIONAL.tsv row (one row; `uniq -d` empty), `prov_bind 0045ba10` (state/_shared/rules.tsv), the C4-WALLS-A `stop_force 0045ba10`
dropped from state/raceload/rules.tsv (comment left). Plan raceload 439/227/53 -> 440/227/52; the wrapper Match/PortTop_0045ba10.cpp
binds it, its callee 0x004b6520 reuses Orig_004b6520, and 0x0045be90's C unit (Match/PortTop_0045be90.c) now calls
PortTop_Bound_0045ba10. rva-lint: the pair (Match/PortTop_0045ba10.cpp, Match/PortTop_0045bae0.cpp) is the ORIGTOP-HELD class
(both TUs ORIGTOP-ONLY, one a held static); the allowlist line is added by hand with its citation, as the 24 earlier ORIGTOP-HELD
lines (`sync` adds ORIGTOP-ONLY lines only). rva-lint OK, NEW 0. externs 0. selftest --applied PASS.

## 3. Builds

Object build of 96b99f69b (MASHED_DDKOBJ=1, also links the VS2022 exe): Build OK, IDENTICAL 2587/2734, DIFFERENT 93, B17 pad
0x0042E2C0; against e6b1724cf (IDENTICAL 2592/2739): refusals 19 -> 20, the new one fail:externalized-static-register-convention on re/match/s10/0045bae0.c (the unit that holds the 100% file-static copy of 0x0045ba10 with the ESI convention), so its 5 functions
run their VS2022 bodies in the object build (IDENTICAL -5).

## 4. Arms and L0 decision

Scored trap-1 arm on the committed head 5696ba4e7 (drain 5), RO_RFWA-s63 (ticksrc538d60/arm_RO_RFWA-s63.md, 5057bc54f): STOP REPORT,
stop 0x0045ba10 (caller 0x0045be90), race ticks completed 0, anchor-aligned 0 of 0, full-run IDENTICAL-FOR-N 16 of 300, _rand by the
anchor 202, dn_warp 3, object build IDENTICAL 2597/2744 DIFFERENT 93, B17 pad 0x0042F300, own-image data pages executable: no.

L0 decision (DECISIONS.md, run 61): the bind does not merge this run: one 72.9% PROVISIONAL body for 5 byte-identical functions of
s10/0045bae0.c is a net loss for the object build the replay oracle measures. Run 62: bind 0x0045ba10 to the static in the DDK
object of 0045bae0.c (alias), keeping that unit IDENTICAL.

## 5. Branch state at handoff

orch/RACE-TICK-SRC-0045BA10 = c5995b54c + source 6a576796c + bind 96b99f69b + RESULT, then merges of orch/integration 5696ba4e7
(7c69fd3de, PROVISIONAL.tsv union only) and the s63 record (2ead7f1de). The generated bind files were NOT regenerated after the
5696ba4e7 merge (stopped by L0): a run-62 row that reuses this branch regenerates with the tool first. The source, the PROVISIONAL row
and the replay evidence (src_0045ba10/) stand on their own.
