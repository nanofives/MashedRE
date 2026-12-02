0x0045ba10: 72.9% / never C4 / P3 PROVISIONAL (ref1 600/600 2 of 2, 14 calls), bound in raceload; next stop and race ticks: see section 4 (not yet measured on the merged head).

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

See section 4 for the object build of 96b99f69b and, after drain 5, the rebased tree.

## 4. Arms

Pending.
