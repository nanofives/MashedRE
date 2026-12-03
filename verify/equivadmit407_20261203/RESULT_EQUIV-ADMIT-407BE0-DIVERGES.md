answered: case 2 (origin of the divergence). The tick-302 divergence of the admitted 0x00407be0 body is not in its write set: it
is a matrix pad word that 0x004c4a50 (under RwMatrixRotate 0x004c4d20) fills from leftover stack bytes, and the body leaves other
stack bytes than the original. Case 1 (build identity) holds; case 3: equiv.py's proof excludes the function's private frame
(assumption A1), and the live game reads dead stack, so the admission is sound for its stated observables and the replay difference
sits outside them.

# RESULT EQUIV-ADMIT-407BE0-DIVERGES (run 63, claude3, Opus 5.5 high, 2026-12-03)

Worker: the run 63 stack worker (RACE-TICK-STACK-63), on orch/RACE-BIND-63 in .worktrees\RACE-BIND-63. Data
D:/MashedWT/EQUIV-ADMIT-407BE0_data/orig (eb1, ek1, eb2, ek2), root D:/MashedWT/EQUIV-ADMIT-407BE0_root (robocopy of
D:/MashedWT/ORACLE-ALLOWED-SET-62_root; MASHED.exe sha256 b9977dab... equal; original\mashed_image.bin present). Launcher
verify/equivadmit407_20261203/run_orig.py = ORACLE's run_orig.py @ 59c339a8d with only the root, data folder and lock label changed
(rule 56a check kept: every run launched with \\.\DISPLAY5 1920x1080 the only screen). Body file: bodies_phaseB_59c339a8d.json (ORACLE's).
UNCERTAIN_REGISTER / VERDICTS hits for 0x00407be0 before this row: RESULT_ORACLE-ALLOWED-SET-62.md:222 / :259 (the demotion).

## 1. Build identity: holds

- ADMITTED.tsv row 0x00407be0: source re/match/s01/00407be0.c, flags /O2 /GS /Ob1, source_commit 98cd37687, tool_commit be32d7f80
  (equiv.py, 2026-11-11), verdict EQUIV, classes ENC,LAYOUT,VALUE-FLOW, xcheck_default same=16 inc=0 diff=0.
- The source blob is the same at the admission, in ORACLE's run and now: `git rev-parse <c>:re/match/s01/00407be0.c` =
  9d1e564fa9c87212302568c749d943b479ad19db for 98cd37687, 59c339a8d and 401e2eaa7. The file has one commit (98cd37687).
- The replayed body is the XP DDK object, not VS2022: ORACLE's body record (verify/oracle_allowed_20261203/bodies_phaseB.json @
  59c339a8d, entry 0x00407be0) was linked by re/tools/prov/provlink.py, which compiles "exactly as match.py does" (provlink.py:4-5,
  the source's // FLAGS / TOOLCHAIN); record: flags /O2 /GS /Ob1, size 224 (original 225), pct 67.6, equiv EQUIV, writes
  {frame 0, abs_in [], abs_out [], indirect [], calls 1}, one external call 0x00426090 (ext '5': 4350096). match.py today: 67.6%,
  107/108 ins, tc=ddk.
- So the replayed object is the one equiv.py proved (same source, same compiler and flags). Not the cause.

## 2. Origin of the divergence: the body's leftover stack, through a matrix pad word

- Re-run of ORACLE's pair with dumps at ticks 301..304 (eb1 = body, ek1 = control, same launcher, 19:30-19:40):
  detorig_firstdiv.py ek1 eb1 --masks '' --tick 303 (record 302; firstdiv's "tick N" is record N-1, ORACLE's "DIVERGED 302" is record
  302): block 0x00896400 differs in one dword, 0x00896548: record 301 0x00000000 on both sides, record 302 0xbd7fc180 (control)
  and 0x66746c96 (body) (fd_ek1_eb1_t303.md). Static referrers of 0x00896548: none (no absolute-operand reference). On ORACLE's own
  runs the same block differs body vs k1 at records 302 and 303, and in no control pair (k1 vs k2, k1 vs k4) at those records.
- Write watch on 0x00896548 from install (eb2 body, ek2 control, --watch-stack 8, watch.jsonl): the writes at ticks 302, 303, 304 come
  from pcs 0x004c4c1c and 0x004c4cf3 in both runs, in FUN_004c4a50 (re/console/pc_funcs.csv), with return addresses on the stack
  0x004c4db1 (FUN_004c4d20, RwMatrixRotate), 0x0044647b / 0x0044648b / 0x0044649b (FUN_00445aa0), 0x00538cb1 / 0x00538cd1
  (FUN_00538c80) and 0x00408220 / 0x00408562 (FUN_00407e20). Same writer, same call chain on both sides; the value differs. At the
  tick-302 write the body run's stack window holds 0x66746c96 (twice, after 0x0089650c) and the control's does not; 0x66746c96 is the
  value eb1 records at 0x00896548.
- 0x00896548 - 0x0089650c = 0x3c. With the matrix at 0x0089650c (the first word of the stack window at every write, ebp 0x0089652c)
  0x3c is pad m[15] of a 64-byte RwMatrix. [UNCERTAIN] the matrix base: read from the stack window, not from the decompilation; test
  in re/orchestrator/UNCERTAIN_REGISTER.md. Known behaviour that fits: memory rw-matrix-rotate-pads-are-stack-garbage (dcphys2
  2026-10-22): 0x004c4d20 leaves pads m[7] / m[11] / m[15] holding its own stack contents, they follow the caller's stack depth, and
  their reader 0x004dc410 replaces lane 3 of each row.
- So the divergence does not start in 0x00407be0's write set (it has none besides its return value and its own frame); it is first seen
  in a pad word that RwMatrixRotate fills from stack bytes earlier calls left, and the admitted body leaves different bytes there.
  [UNCERTAIN] which earlier frame left 0x66746c96 (the body's own frame, or a frame whose content its different return-time register
  values changed): the watch shows the value on the stack, not who wrote it; test = a write watch on the stack slot (esp 0x001afa2c
  area) from the body's last call before tick 302.

## 3. What equiv.py assumes that the live call violates

- equiv.py (tool_commit be32d7f80; same text at 401e2eaa7, re/tools/match/equiv.py:15-30): observables are the call sequence (targets,
  stack arguments the callee reads, registers, memory, x87 state), memory at every call and return, EAX/ECX/EDX/ST0/EBX/ESI/EDI/EBP/ESP
  at every return, the return address and ret pop count. The function's private frame (esp0 + k slots, assumption A1, equiv.py:1347-
  1349) is not an observable after the return.
- The live game reads that dead stack: FUN_004c4a50 / RwMatrixRotate copy stack leftovers into a matrix pad word that the tick hash
  records. Assumptions not involved: x87 (0x00407be0 has no x87 instruction: re/match/s01/00407be0.c is integer only), memory aliasing
  (it only reads the table 0x00426090 returns, abs_in / abs_out / indirect empty in the body record), callee model (both sides make the
  same one call to 0x00426090).
- Consequence for the 65 admissions: an EQUIV verdict holds for its observables; it does not promise equal dead-stack bytes, and any
  admitted body with a different frame layout can move a stack-garbage word that the game copies into state. Whether that word is
  ever read as a value (here the pad lane is replaced by 0x004dc410 per the memory note) decides if it matters. Options for L0 /
  ORACLE, not decided here: list RwMatrix pad words filled from stack as an allowed-set class (needs the 0x004dc410 reader evidence per
  site), or keep "dead stack may differ" as a stated limit of equiv admissions.

## Checks run

| check | result |
|---|---|
| source blob 0x00407be0 at 98cd37687 / 59c339a8d / 401e2eaa7 | 9d1e564f... on all three |
| match.py re/match/s01/00407be0.c | 67.6%, 107/108 ins, tc=ddk, /O2 /GS /Ob1 |
| eb1 / ek1 (dumps 301..304), DISPLAY5 only | rc 0 both, prov install 2 sites 0 failed, body executed (prov rows 2) |
| firstdiv ek1 vs eb1, record 302, no masks | 0x00896548: 0 -> 0xbd7fc180 (control), 0 -> 0x66746c96 (body) |
| ORACLE runs, block 0x00896400, records 301..303 | differs body vs k1 at 302 / 303; never in k1-k2, k1-k4 |
| eb2 / ek2 write watch 0x00896548 | writer pcs 0x004c4c1c / 0x004c4cf3 (FUN_004c4a50) both sides, chain via 0x004c4d20, 0x00445aa0, 0x00538c80, 0x00407e20 |

Raw files (D:/MashedWT/EQUIV-ADMIT-407BE0_data/orig): eb1, ek1, eb2, ek2 (meta.json, ticks.bin, ckpt*.data.bin, watch.jsonl), *.ctx.json, *.log.

## 4. Same check on 0x00538d60 (L0, 2026-12-03 ~20:30): the differing dwords are RwMatrix pads too

- Body record (bodies_phaseB_59c339a8d.json, 0x00538d60): frame 29, abs_in [], abs_out [], indirect writes through ebp ([ebp+0x0]@0x257,
  [ebp+0x0]@0x271, [ebp+0x10]@0x291, [ebp+0xc]@0x294, ...): unlike 0x00407be0 it has a write set.
- db1 (body) / dk1 (control), dumps at 299..302, DISPLAY5 only: firstdiv dk1 db1 --masks '' --tick 302 (record 301): the 0x0088xxxx
  blocks differ in 8 dwords, all 0x00000000 at record 300 on both sides and at record 301 0x00000000 (control) vs 0x001af89c (body):
  0x00881ee4, 0x00881f34, 0x00882be8, 0x00882c38, 0x008838ec, 0x0088393c, 0x008845f0, 0x00884640 = car records 0x008815a0 + n*0xd04
  (n = 0..3), offsets +0x944 and +0x994 (fd_dk1_db1_t302.md). +0x944 = 0x928 + 0x1c (pad m[7] of the +0x928 matrix, memory
  rw-matrix-rotate-pads-are-stack-garbage names record +0x944 / +0x954 / +0x964); +0x994 = 0x978 + 0x1c [UNCERTAIN: a matrix at
  +0x978 is read from the offset only].
- Write watch on 0x00881ee4 and 0x00881f34 (db2 / dk2): both runs write them at ticks 301 and 302 from pc 0x004c4cf1 (FUN_004c4a50),
  return 0x004c4db1 (FUN_004c4d20, RwMatrixRotate), then 0x00470621, 0x0040ee95, 0x0041016c / 0x00410311, 0x00492d8a; first stack word
  0x008815a0 (car record 0). 0x00538d60 is not on that chain. The value is a stack leftover (0x001af89c is a stack address).
  [UNCERTAIN] the 6 unwatched dwords (cars 1..3, same offsets) follow the same writer: watch covered car 0 only (2 hardware slots).
- So for 0x00538d60 too, the replay difference at record 301 is a pad word filled from leftover stack, not one of its own writes.

## 5. ORACLE follow-up (orch/ORACLE-ALLOWED-SET-62 @ 96dc06c21, RESULT_ORACLE-ALLOWED-SET-62.md section 7)

- Section 2's [UNCERTAIN] matrix base is resolved there: base 0x0089650c confirmed, 0x00896548 = +0x3c (m[15]); single-address rw watch
  hits only after the `rep movsd` at 0x004c4c1a / 0x004c4cf1 (16 dwords); no reader inside MASHED.exe in 600 ticks; rows
  RWPAD-896528/38/48 added to the allowed set; 0x00407be0 IDENTICAL-FOR-600 against 7 controls and the new refs, reinstated in ADMITTED.tsv.
- Section 4 corrected there: FUN_0046d4d0 copies one matrix to car record +0x928 (A, rep 0x0046d4f5) and +0x968 (B, 0x0046d504), so
  0x00881f34 is B +0x2c (m[11] of the +0x968 copy), not "+0x978 + 0x1c". Pad writers (14 words, cars 0..3): 0x004c4cf1/f3, 0x004c5445/47
  (RwMatrixCombine 0x004c52f0), 0x0046d4f5 / 0x0046d504/06; readers 0x004dc370 / 0x004dc410 (shufps 0xa4 drops lane 3), not whole-matrix
  copies, so these words stay out of the set. With them allowed in a trial, 0x00538d60 still diverges at record 302 in block 0x0063d800
  (dword not identified, [UNCERTAIN] in the register there): 0x00538d60 stays refused.
