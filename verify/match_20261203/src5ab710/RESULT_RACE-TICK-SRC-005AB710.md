met: 0x005ab710 (617 B, 198/198 insns) and 0x005ab100 (Ghidra body 310 B = 3 members 45 + 27 + 238 B, each 100% insns) byte-identical under rw9044 /O2 /Ob1 /G5, relocheck OK; re/promotions/RACE-TICK-SRC-005AB710.tsv passes c4_reclass batch (dry run, 2 PASS). Bind not done (stack worker, orch/RACE-BIND-63).

# RESULT RACE-TICK-SRC-005AB710 (run 63, claude3, Opus 5.5 high, 2026-12-03)

state: done. 0x005ab710 handed to the stack at d947c9ced; 0x005ab100 committed after it (this file, same branch).
Branch orch/RACE-TICK-SRC-005AB710 from 758210f95. Worktree D:\MashedWT\RACE-TICK-SRC-005AB710, locked (rule 52).
Row kind: match-only. No game run, no build, no test slot, no frida harness run, no object build. match.py / relocheck / equiv /
equiv_dyn / c4_reclass ran from the D: worktree with MASHED_MATCH_MAIN = the main checkout
(C:\Users\maria\Desktop\Proyectos\Mashed, read-only: tools\vc6pp, tools\vc7ddk, original\MASHED.exe.unpatched). No .worktrees
checkout holds tools\ or original\ (checked: LIB-ROUTE-166, PAD-FIRST-LINK-LAYOUT, RACE-BIND-63, REPLAY-SIMRETURN-COMPARE-62,
STANDIN-CLASS-25-clean, orch-integration), so the main checkout is the only MASHED_MATCH_MAIN that works; the model row
RACE-TICK-SRC-005AB090 used the same.

## 0x005ab710 (44.9% -> 100%)

Head source re/match/s25/005ab710.c at 758210f95: 44.9% (regs 62.6%, ops 74.2%), 196/198 instructions, both rw9044 and ddk
(match_show_head_44.9_005ab710.txt). Final source sha256 27deb5fbd7679d51d5588a2e0d6f76c690c095a35a25822c2313be4ad56c3d02 (LF).

Source changes, each measured on rw9044 (variant files in D:\MashedWT\RACE-TICK-SRC-005AB710_data\var):

| step | change | score |
|---|---|---|
| v1 | struct-pointer form (all accesses through piVar4 = param_5 + 4), switch (param_4) { case 2 / default / case 1, 5 }, the four 0x007dd608..0x007dd614 stores in the original's order (0x005ab775..0x005ab78a: 614, 608, 60c, 610), x >= 0x800 for 0x7ff < x | 53.5 |
| v2 | param_3 copied to a local st at entry (loop uses st, default call uses param_3): original prologue `mov ecx,[esp+0xc]` ... `mov ebx,ecx` (0x005ab714, 0x005ab72a) | 59.1 |
| v5 | state-5 test as `if (piVar4[2] == 5) { piVar4[2] = 3; break; }` then the callback and return: wait block becomes the case-5 fall-through (0x005ab734 `jne 0x5ab794`, 0x005ab736 falls into WaitForSingleObject) and the case-2 / default blocks land after the 0x007dce08 arm as in the original (0x005ab791..0x005ab7b9) | 73.7 |
| g6 | 2 KB alignment as `(uint)x / 0x800 * 0x800`: `shr 0xb; shl 0xb` (0x005ab7dc, 0x005ab803, 0x005ab8d8); `(x >> 11) << 11` and `x & 0xfffff800` fold to `and` | 79.3 |
| g7 | `piVar4[3] += iVar1` before `uVar3 += iVar1` after FUN_005ab980 (0x005ab7f4..0x005ab7fe) | 81.3 |
| g8 | the 0x007dd624 node read into its own local q; in the 0x007dd624 != &0x007dd624 arm, `piVar4 = DAT_007dd608; if (piVar4 && *piVar4) q = piVar4; else piVar4 = q;` and the unlink through q (original keeps the node in eax and piVar4 in esi: 0x005ab85b..0x005ab87f). This also restores the eax/ecx/edx scratch rotation for the rest of the body (0x005ab91b..0x005ab963) | **100.0** |

Sweeps: gen6.py 24 compiles (4 alignment forms x 6 node-select forms), gen7.py 36 (12 statement orders after FUN_005ab980 x 3 unlink
forms), gen8.py 9 node/piVar4 forms (3 at 100%: both, both2, both4; the source uses both4). Scripts in the _data folder (not committed).

Semantics against the head source (read): same stores to the same addresses with the same values; the switch maps 1, 5 to the wait,
2 to the [9] store plus the state test, other values to the state test; the node selected is the same (0x007dd608 when non-NULL and
*0x007dd608 != 0, else *0x007dd624). equiv.py below confirms the final source against the original bytes.

## Checks run (0x005ab710)

| check | result |
|---|---|
| match.py --bytes re/match/s25/005ab710.c (rw9044, /O2 /Ob1 /G5) | 100.0%, 198/198 ins, 617 B whole symbol, 0 differing unmasked bytes, BYTE-IDENTICAL (match_show_final_005ab710.txt) |
| match.py --bytes --toolchain ddk (same source) | 80.3% (regs 98.0%): the bytes select rw9044 (c2 13.00.9044), consistent with L-131 for the RW audio code and with its caller 0x005ab090 |
| relocheck.py re/match/s25/005ab710.c | `0x005ab710 OK checked=27 unchecked=5` (unchecked: the __imp__ReleaseSemaphore@12 / __imp__WaitForSingleObject@8 IAT slots) |
| equiv.py (final source) | `0x005ab710 EQUIV [BYTE-IDENTICAL]` |
| equiv.py (head 44.9% source, 758210f95) | `0x005ab710 NOT-PROVEN branch-condition: region ours +0x0 / orig 0x005ab710: P1('eq',arg32(16),0x1) | P1('eq',0x0,(arg32(16)+-0x1))` |
| equiv_dyn.py --only 0x005ab710 --runs 32 (final) | SAME same=32 inc=0 diff=0, float same=57 inc=7 diff=0 (cross-check only, R49) |
| c4_reclass.py batch --tsv re/promotions/RACE-TICK-SRC-005AB710.tsv (dry run, no --apply) | `[1/1] 0x005ab710 match PASS byte-identical 617 B, relocheck OK (27/2)`; 1 pass, 0 refused |
| C++ front end (// LANG c++, rw9044) | compiles (`?FUN_005ab710@@YAXIHHHH@Z`); 53.9%, not comparable: under __cplusplus the preamble maps each global as a reference to its fixed address, so the code differs from the C object by construction. The VS2022 exe build is the stack worker's |

## 0x005ab100 (no row, no source -> C1 row + byte match by extent)

Ghidra (pc_funcs.csv:5909 `0x005ab100,0x005ab2ed,310,FUN_005ab100`; FuncRangesPC.java on Mashed_pool10, read-only, output
ghidra_extent_005ab100.txt): the function entry exists and its body is 310 B in **3 ranges**: 0x005ab100..0x005ab12c (45 B),
0x005ab130..0x005ab14a (27 B), 0x005ab200..0x005ab2ed (238 B). decomp_pc.py --create (decomp_005ab100_ghidra.txt) reports
0x005ab130 and 0x005ab200 as "not a function entry; showing containing function": Ghidra folded both tail-call targets into FUN_005ab100.

Binary facts (listing, D:\MashedWT\RACE-TICK-SRC-005AB710_data\orig listings):
- 0x005ab100..0x005ab12c: `mov ecx,[esp+0x14]; mov eax,[ecx+0x40]`, then dec/dec/dec on it: 1 -> 0x005ab123 (`mov [esp+0x14],ecx;
  jmp 0x5ab130`), 2 -> 0x005ab11a (`mov [esp+0x14],ecx; jmp 0x5ab200`), 3 -> 0x005ab110 (`mov eax,[ecx+0x48]; mov [esp+0x14],eax;
  jmp [ecx+0x44]`), other -> `ret` at 0x005ab12c. Nop padding follows at 0x005ab12d..0x005ab12f.
- 0x005ab130 starts 16-aligned after that padding and is reached only by the `jmp rel32` at 0x005ab127; 0x005ab200 starts 16-aligned
  after 0x005ab1f8..0x005ab1ff padding, has its own prologue (`push esi; push edi` at 0x005ab204) and is reached only by the `jmp rel32`
  at 0x005ab11e (whole-image scan for rel32 call/jmp targets).
- References to 0x005ab100 (whole-image scan for the absolute dword): 0x005ab0e2 (`mov [eax+0x38],0x5ab100` in FUN_005ab090 at
  0x005ab0df), 0x005ab24e (`push 0x5ab100` at 0x005ab24d, inside the 0x005ab200 range, arg 4 of 0x005ab560), 0x005ab30b
  (0x005ab30a, in 0x005ab2f0, arg 4 of 0x005ab560), 0x005ab355 (0x005ab354, in 0x005ab340, arg 4 of 0x005ab560). No rel32
  call or jmp targets it. [UNCERTAIN] which indirect call sites land on it: 0x005ab710 calls `[esi+0x34]` (context+0x38) at
  0x005ab7af and 0x005ab838, and 0x005ab090 stores 0x005ab100 at context+0x38 (register line added).

Source re/match/s25/005ab100.c (new, sha256 e9844e7162d1046d18fe05f2f74b0f6b22b26c1dbc87c8f15c19c2ab843185f4, LF): `// MATCH:` FUN_005ab100
(switch on param_5[0x10], two tail calls and the param_5[0x11] callback with arg 5 = param_5[0x12]) plus `// HIDDEN:` FUN_005ab130
and FUN_005ab200 (Ghidra's decompilation of those ranges, typed). All three matched on the first written form, no levers.
re/tools/match/extent_overrides.tsv gets the row `005ab100  re/match/s25/005ab100.c
FUN_005ab100@005ab100:45,_FUN_005ab130@005ab130:27,_FUN_005ab200@005ab200:238` (the C4R-AC80-EXTENT mechanism: member sizes =
Ghidra ranges, sum 310 = pc_funcs body_size). Without it c4_reclass refused the row ("whole symbol bytes equal but shorter than the
original body (16/27 insns, 55.6%)", because match.py's window runs to the next entry 0x005ab150 and so takes in 0x005ab130).

hooks.csv: C1 row added by `re/tools/c1_add.py --rva 0x005ab100 --subsystem audio --name FUN_005ab100 --file re/match/s25/005ab100.c`
(re-classify skill, C1 by the xrefs above; CHANGELOG line `(none)->C1`). 0x005ab130 and 0x005ab200 get no row: they are members of the
0x005ab100 row's extent, the same as the 0x0040ac80 and 0x004111c0 extents.

## Checks run (0x005ab100)

| check | result |
|---|---|
| per-member score at the extent sizes (score.py = match.score_function + match.byte_compare, rw9044) | 0x005ab100 100.0% 16/16, 45 B bad 0; 0x005ab130 100.0% 8/8, 27 B bad 0; 0x005ab200 100.0% 104/104, 238 B bad 0 (extent_members_005ab100.txt) |
| same, toolchain ddk | 0x005ab100 and 0x005ab130 identical, 0x005ab200 88.5% (237 B, 210 bad): the bytes select rw9044 |
| match.py --bytes re/match/s25/005ab100.c (rw9044) | 45 B BYTE-IDENTICAL; insn 55.6% at the pc_funcs window (16/27, the window includes 0x005ab130) (match_show_final_005ab100.txt) |
| relocheck.py re/match/s25/005ab100.c | `0x005ab100 OK checked=2 unchecked=0`; the extent gate's member run: OK (6/0) |
| equiv.py | `0x005ab100 NOT-PROVEN indirect-jump: region ours +0x10 / orig 0x005ab110` (the tail jump through param_5[0x11]; equiv.py does not prove indirect jumps). Not needed: rank 1 is the byte match |
| equiv_dyn.py --only 0x005ab100 --runs 32 | SAME same=32 inc=0 diff=0, float same=64 (cross-check only, R49) |
| c4_reclass.py batch --tsv re/promotions/RACE-TICK-SRC-005AB710.tsv (dry run) | `[1/2] 0x005ab710 match PASS byte-identical 617 B, relocheck OK (27/2)`, `[2/2] 0x005ab100 match PASS extent override: 3 members = 310 B, each byte-identical, relocheck OK (6/0)`; 2 pass, 0 refused |

## Hand-off to the stack (0x005ab100)

- Take re/match/s25/005ab100.c, the extent_overrides.tsv row, the hooks.csv C1 row and the second TSV row. Binding 0x005ab100 brings
  its two tail-call targets with it (same source file); they have no hooks.csv rows of their own. Its callees that the stack may meet as
  new stops: 0x005ab560 (from the 0x005ab200 member), 0x00550bc0, 0x005509b0, and the callback at context+0x44.

## Not run

Match-only row: no VS2022 build, no object build, no ddkobj check, no binder selftest, no arm, no replay. No frida harness, so no
frida-<hash> folders came from this row. The Ghidra pool slot (Mashed_pool10) was acquired and released by the script (read-only).

## Next stops after 0x005ab100 (L0 follow-up, 2026-12-03)

State at 758210f95 (hooks.csv, grep of re/match and the Match / RwCore TUs):

| rva | hooks.csv | exe body | outcome |
|---|---|---|---|
| 0x005ab560 | C4, c4=match (re/match/s25/005ab560.c, 185 B) | mashedmod/src/mashed_re/Match/PortTop_005ab560.cpp (bulk-bound on the stack) | C4 already: skipped |
| 0x00550bc0 | C4, c4=match (re/match/s24/00550bc0.c) | RwCore/RwCore_00550bc0.cpp | C4 already: skipped |
| 0x005509b0 | C4, c4=match (re/match/s24/005509b0.c) | RwCore/RwCore_005509b0.cpp | C4 already: skipped |
| context+0x44 callback | see below | stack: named stop PortTop_AStop_005b15e0 (orch/RACE-BIND-63, PortTop_AudioStops.cpp:47) | 0x005b15e0 left at 23.2% (no row, no committed match source); stopped on L0's instruction |

Static reading of context+0x44 (ctx44_writers.py / ctx44_writers.txt: every rel32 call of the five functions that store +0x44,
with the argument recovered from the push sequence, add-esp skips counted). The writers are 0x005ab090 (+0x44 = arg 6, store at
0x005ab0d5), 0x005ab190 (arg 4, 0x005ab1a0), 0x005ab1c0 (arg 3, 0x005ab1ce), 0x005ab2f0 (arg 5, 0x005ab30f) and 0x005ab340 (arg 3,
0x005ab34d). Of their 15 call sites, 12 pass the constant 0x005b15e0 and 3 pass 0x005b2e70 (0x005b2e5d in FUN_005b2de0, 0x005b2ee3 and
0x005b2fb5 in FUN_005b2e70). The site 0x005b184d takes its arg 4 from the pushes at 0x005b17fb / 0x005b1801 before the branch at
0x005b1806 (0x005b15e0). The stack's path calls 0x005ab090 from 0x005b1260 at 0x005b14e5 with `push 0x5b15e0` at 0x005b14d3 (arg 6).
So the callback reached through 0x005ab100 / 0x005ab130 / 0x005ab200 is 0x005b15e0 while the context was last written by the
0x005b1260 / 0x005b15e0 / 0x005b2190 paths, and 0x005b2e70 after a 0x005b2de0 / 0x005b2e70 write. [UNCERTAIN] which one runs on the ref1
race path (register line; an arm resolves it, as L0 says).

0x005b15e0 (FUN_005b15e0, pc_funcs.csv `0x005b15e0,0x005b1f50,2417`, contiguous; no hooks.csv row; 0x005b2e70 also has no row):
- Source from Ghidra's decompilation (decomp_005b15e0_005b2e70_ghidra.txt), rw9044 /O2 /Ob1 /G5: 23.8% (666/711 insns, 2171 B).
  Flag tests as Ghidra's byte reads: 21.7%. Volatile byte reads: 21.9%. 0x20000 branch flipped: 23.2% (wip_005b15e0/005b15e0_wip_23.2.c,
  sha256 dab6977d41d036ca42965daf7456cee5669e3a378e0a855aaf2902807de5e239). Whole pointer volatile: 27.1% (regs 30.8%).
  Flag sweep (rw9044 and ddk x 10 flag sets): /O2 /G5 family best; no other set closer.
- Bounded permute (match_permute.py --rounds 8 --walk 200 --time 1200, two starts): 23.2 -> 32.8 -> 36.0% and 27.1 -> 32.3% after
  1-2 rounds. Both runs were stopped by me on L0's instruction (PIDs 23516 / 21352 and their launchers), before the tool wrote its best
  variant, so the 36.0% variant is not kept; permute_logs.txt has the rounds.
- Residue classes, from the 23.2% listing against the original (orig listing 0x005b15e0..0x005b1f50):
  1. Register plan: ours keeps param_3 in ebx and a zero register in ebp (`xor ebp,ebp` at +0x20, `cmp x,ebp` throughout); the
     original keeps param_3 in ebp (0x005b15e2) and no zero register, with 0x12 / 2 held in ebx / ebp across the 0x150 ring loop
     (0x005b1656 / 0x005b165b).
  2. Flag word +0x188: the original tests memory directly (`test byte ptr [esi+0x188], imm` at 0x005b15fa, 0x005b170e, 0x005b1727,
     0x005b17b8, 0x005b1d54; `test dword ptr [esi+0x188], 0x20000` at 0x005b16e4) and reloads it for each clear or set; ours loads it
     into a register once.
  3. Ring entry +0x10: the original recomputes `idx*5` after the byte test (0x005b1674) and sets bit 2 by load / or / store
     (0x005b16a9..0x005b16ae); ours keeps the address in eax and emits `or dword ptr [eax], 4`.
  4. Block layout: the original places the 0x20000 / FUN_00550bc0 part of LAB_005b16e4 inline after the semaphore block (0x005b16e4..
     0x005b170d) and the FUN_005b8130 / FUN_005b2190 tail last (0x005b1f37..0x005b1f50); ours moves the whole label block out of line
     (c2 gives the same layout for every source structure tried).
  Length: ours 2171-2213 B against 2417 B.

Not done on 0x005b15e0: hooks.csv row (only the source's committed state would justify one), promotion, bind. 0x005b2e70 (337 B) not started.

## Greps (rule 16 / L-189)

- re/orchestrator/UNCERTAIN_REGISTER.md: 0 hits for 005ab710 and 005ab100 before this row; this row adds one line (0x005ab100's
  indirect callers and which members run on ref1).
- verify/provinsitu_ref1_20261121/VERDICTS.tsv:202: `0x005ab710 FUN_005ab710 C2 game audio 44.9 44.9 re/match/s25/005ab710.c True 33 33 2
  b3_060610_084_2 not-covered IDENTICAL-FOR-600` (the replay ran the head 44.9% source). 0 hits for 005ab100.
- re/match/PROVISIONAL.tsv, re/match/ADMITTED.tsv at 758210f95: no 0x005ab710 or 0x005ab100 row.
- hooks.csv:3942: `005ab710,FUN_005ab710,audio,C2,mapped,...` (untouched; the train applies the TSV). No 0x005ab100 row.

## Hand-off to the stack (orch/RACE-BIND-63)

- Take re/match/s25/005ab710.c and re/promotions/RACE-TICK-SRC-005AB710.tsv from this branch (rule 20: merge the TSV with the stack's
  regeneration). If the stack lists 0x005ab710 in PROVISIONAL.tsv, drop that row in the same commit
  (`py -3.12 re/tools/match/prov_drop.py --apply`, then `git show HEAD:re/match/PROVISIONAL.tsv | cut -f1 | sort | uniq -d` empty).
