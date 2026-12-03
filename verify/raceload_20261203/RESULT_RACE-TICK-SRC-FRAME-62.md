not met (match); 0x004b42c0 and 0x004228f0 listed PROVISIONAL on fresh in-situ ref1 replays IDENTICAL-FOR-N 600 of 600, 2 of 2 (10635 and 10135 calls per run). No byte match: 0x004b42c0 89.0% (order only), 0x004228f0 raised 79.2 -> 90.0% (order only).

# RESULT RACE-TICK-SRC-FRAME-62 (run 62, 2026-12-03)

Worker cmx73tmsn18m4pl1bx6uk2al3 (claude3, claude-opus-5-5 high), parent L0 run 62. Branch `orch/RACE-TICK-SRC-FRAME-62` from
`orch/integration` 50a1fec43, worktree D:\MashedWT\RACE-TICK-SRC-FRAME-62. Row kind: match + race-path source row. This row does
not bind (the stack worker on orch/RACE-BIND-62 binds). No build, no ddkobj check, no game arm on our exe: the only game runs are
in-situ replays inside the original (no build involved).

Scope: the two class-A walls of RACE-TICK-MAP-62 @ 9eb2efbf2 (`verify/raceload_20261203/tickmap/classA_tickmap.tsv` rows 12, 14):
0x004b42c0 (356 B, 89.0%, 10635 ref1 calls in 600 ticks, raceload + renderframe) first, then 0x004228f0 (399 B, 79.2%, renderframe).

## 1. 0x004b42c0 (re/match/s18/004b42c0.c, source unchanged)

| check | result |
|---|---|
| match.py (DDK, // FLAGS /O2 /GS /Ob1) | 89.0% (regs 89.0, ops 92.7), 109/109 instructions |
| match.py --bytes | 356 B, 59 differing unmasked bytes, first at +0x65 |
| relocheck.py | OK checked=8 unchecked=0 |
| equiv.py (tool at 50a1fec43) | NOT-PROVEN x87-region: ours +0x0 / orig 0x004b42c0 x87 instruction 33 differs: fmul m4[esp+0x48] \| fmul m4[esp+0x44] |
| byte-match attempt (about 1.5 h) | no gain: 41 hand variants, 23 DDK flag sets, 5 rw9044 flag sets, match_permute.py 2694 compiles; list and scores in `verify/raceload_20261203/srcframe62/match_attempts_004b42c0.txt` |
| in-situ ref1 replay (`srcframe62/run_arm.py` = the provinsitu ref1 recipe, `srcframe62/provlink_one.py`) | h2, h3 vs fresh controls c0, c1: **IDENTICAL-FOR-N 600 of 600, 2 of 2, 0 allowed blocks** (menu 300, race 300); c1 vs c0 IDENTICAL-FOR-N 600 of 600; install 1 site jmp_ok; **10635 calls per run, calls_to_anchor 0, so all after the race anchor**; dn_warp 108 on every run (cmp_strict_h2_c0.json, cmp_strict_h3_c1.json, cmp_strict_c1_c0.json, prov_h2.json, prov_h3.json, RAW_SHA256_4b42c0.txt) |
| earlier replay of the same source | verify/provinsitu_ref1_20261121/VERDICTS.tsv:57: IDENTICAL-FOR-600 (2026-11-21) and IDENTICAL-FOR-2724 (2026-11-11). The source is unchanged since ec5b4bd56 (2026-11-07) |
| PROVISIONAL.tsv | one new row 0x004b42c0, status provisional; `cut -f1 re/match/PROVISIONAL.tsv \| sort \| uniq -d` prints nothing |

Residual, original addresses (MASHED.exe.unpatched). Same 109 instructions and the same mnemonic multiset on both sides. Only the order differs:

- 0x004b4325 `fstp st(0)` / 0x004b4327 `mov eax,[esp+0xe4]` (after the call at 0x004b4320): ours issues the mov first.
- 0x004b4332 `fmul [eax+4]` / 0x004b4335 `lea ecx,[esp+0x18]`: ours issues the lea first.
- 0x004b436b `fsubp st(1)` / 0x004b436d `push ecx`: ours issues the push first.
- 0x004b4379..0x004b43a0, the up.x / up.y stores: the original computes up.x before `lea edx; push edx` (0x004b438b, 0x004b438f)
  and stores it after the push. Ours issues lea edx / push edx / lea eax / push eax between the up.x loads, so the
  esp-relative operand text of the later x87 loads moves by 4. This is the equiv.py x87-region finding (instruction 33): ours
  `fmul [esp+0x48]` after one push, orig `fmul [esp+0x44]` before it. equiv_rules.md:198 compares x87 operand text.
- 0x004b43ca `fstp st(0)` / 0x004b43cc `lea ecx,[esp+0x28]` (after the call at 0x004b43c5): ours issues the lea first.

Its sibling 0x004b4430 (re/match/s18/004b4430.c, 81.9%, not owned here) has the same residual: `fstp st(0)` after the first
normalize lands after the param_3 load.

UNCERTAIN_REGISTER / VERDICTS hits (L-189): re/orchestrator/UNCERTAIN_REGISTER.md names neither 0x004b42c0 nor 0x004228f0.
verify/provinsitu_ref1_20261121/VERDICTS.tsv:57 (0x004b42c0) and :63 (0x004228f0), both IDENTICAL-FOR-600 / IDENTICAL-FOR-2724,
wleg_static not-covered. Neither is in ADMITTED.tsv.

Run hygiene: mashed_lock status before every arm was free (D:/MashedWT/RACE-TICK-SRC-FRAME-62_data/insitu/lockstatus.log).
The four arms ran under test-slot (slot 1/10), with mashed_lock inside. Root D:\MashedWT\PROV-INSITU-REF1_root (ref1 binaries).
Frida temp folders: 19 before the first arm, 4 new after the last (one per arm). I deleted those 4 by name, and 19 remain.

## 2. 0x004228f0 (re/match/s05/004228f0.c, raised 79.2 -> 90.0%)

Change: the inline helper SetV_8f0 takes u as `double` (w stays `float`). Every call passes a float, and the helper stores
it to a float field, so float -> double -> float is exact and no value changes. The note in the source records it.

| check | result |
|---|---|
| match.py (DDK, // FLAGS /O2 /GS /Ob1) | 90.0% (regs 90.0, ops 96.7), 120/120 instructions (was 79.2%, regs 79.2, ops 95.8) |
| match.py --bytes | 399 B, 75 differing unmasked bytes, first at +0xaa |
| relocheck.py | OK checked=11 unchecked=1 (__chkstk) |
| equiv.py (tool at 50a1fec43) | NOT-PROVEN x87-motion: ours +0x7b / orig 0x0042296b, `mov ebp,m4[ecx-0x10]` moved across `fstp m4[eax+0x14]`. The tool joins a stack address and cannot separate the record read (0x006403e8 + i*0xf40) from the stack write. Old source: NOT-PROVEN x87-region (instruction 3) |
| byte-match attempt (about 1.5 h) | old form: 24 loop/order variants, 120 parameter orders, colour, struct-copy and loop-form variants, match_permute 2464 compiles, best 79.2. Double lever: 360 + 90 + 256 + 120 swept variants, match_permute 1864 compiles from the 90.0% source, best 90.0. List: `srcframe62/match_attempts_004228f0.txt` |
| in-situ ref1 replay, adopted 90.0% source | j2 vs c0, j3 vs c1: **IDENTICAL-FOR-N 600 of 600, 2 of 2, 0 allowed blocks**; fresh control d0 vs c0 600 of 600 (and j2 vs d0 600 of 600); install 1 site jmp_ok; **10135 calls per run, calls_to_anchor 0, so all after the race anchor** (cmp_strict_j2_c0.json, cmp_strict_j3_c1.json, cmp_strict_d0_c0.json, cmp_strict_j2_d0.json, prov_j2.json, prov_j3.json, RAW_SHA256_4228f0.txt) |
| in-situ ref1 replay, the 79.2% source | i2 vs c0, i3 vs c1: IDENTICAL-FOR-N 600 of 600, 2 of 2, 10135 calls per run (cmp_strict_i2_c0.json, cmp_strict_i3_c1.json, prov_i2.json, prov_i3.json) |
| earlier replay | verify/provinsitu_ref1_20261121/VERDICTS.tsv:63, the 79.2% source: IDENTICAL-FOR-600, IDENTICAL-FOR-2724 |
| PROVISIONAL.tsv | one new row 0x004228f0, status provisional, source = the 90.0% file; `cut -f1 \| sort \| uniq -d` prints nothing |

Residual, original addresses (loop 0x004229a0..0x00422a08). Same instructions, order only:

- 0x00422999 `lea ecx,[esi+0x14]` / 0x0042299c `lea eax,[esp+0x20]`: ours issues the lea eax first.
- 0x004229b7 `fstp [eax+0x14]` (v0.u): the original issues it after all four position moves 0x004229a3..0x004229b4. Ours issues it
  after the first pair.
- Colour stores 0x004229e6 `[eax+0x10]` and 0x004229f5 `[eax+0x34]`: ours issues them right after the v0 and v1 positions.
- 0x00422a01 `add ecx,0x3c` / 0x00422a04 `add eax,0x6c`: ours adds eax first.

No exe TU includes re/match/s05/004228f0.c at 50a1fec43 (grep of mashedmod/ finds no include), so this source change does not move
any ddkobj unit on this branch. re/tools/bind/state/renderframe/plan.json names the RVA. The stack worker regenerates plans with
the tool when it binds.

Run hygiene: mashed_lock was free before d0 / j2 / j3. The i2 arm queued behind a merge-train PRIORITY-HOLD / SOLO and started
after it (lockstatus.log). Frida temp folders: 5 new after the last arm (i2, i3, d0, j2, j3), deleted by name, 19 remain.
