not met: bound in the RACE-BIND-61 stack, no build or arm on this branch (source 0x004c52f0 100.0% BYTE-IDENTICAL 378 B + relocheck OK 7/0; first step: YES, all 104 load calls run inside the piz progress callback 0x00429290, so this row and REPLAY-PIZ-PROGRESS-CB-429290 are one piece of work)

# RESULT RACE-TICK-SRC-004C52F0 (run 61, 2026-12-02)

Worker cmx6cs4rs0fglmk1d92esm9hm (claude3, Opus 5.5 high), lead G2 (cmx6boold04svmk1drnt5qcqs). Branch
`orch/RACE-TICK-SRC-004C52F0` from `5d850fb38`, worktree `D:\MashedWT\RACE-TICK-SRC-004C52F0`. Row kind: race-path,
top-down. RVA owned: 0x004c52f0 only.

## 1. First step: is 0x004c52f0 called from the piz progress callback 0x00429290 on ref1? YES (measured)

**Answer: yes. Every one of the 104 race-load calls of 0x004c52f0 (warp -> race anchor) runs inside FUN_00429290,**
through the chain 0x00429290 -> 0x00429240 -> 0x00428d30 -> 0x00401ee0 -> 0x00401da0 -> 0x004c1480 -> 0x004c52f0,
one 0x004c52f0 call per callback call. So **REPLAY-PIZ-PROGRESS-CB-429290 and this row are one piece of work: the
follow-up is "call the original progress callback per piz read", not a mask.** On the port, 0x004c52f0's 104 load calls
are missing for the same reason the 104 callback-chain clock calls are missing
(verify/raceload_20261202/loadlen/RESULT_T2-LOADLEN-3-VS-108.md @ 0c2025552, section 3: the port's piz reader never calls
the callback that `PortTop_PizFs_SetIdle_004b6560` records). Raising 0x004c52f0's source does not add those 104 calls.
Its 10 window calls and 90225 calls in 600 ticks (census aa1257f50) are race-tick calls, outside the callback.

### Static path (Ghidra, Mashed_pool11, read only)
`graph_call_paths 0x00429290 -> 0x004c52f0` (max depth 10) gives exactly one path:
0x00429290 -> 0x00429240 -> 0x00428d30 -> 0x00401ee0 -> 0x00401da0 -> 0x004c1480 -> 0x004c52f0.
0x004c52f0 has 12 caller functions and 0x004c1480 has 43, so the static path alone does not decide the runtime caller.
The arm below does.

### The arm (c1): ordered call log of the seven chain functions on the original
- Script: `verify/raceload_20261202/src_004c52f0/cb_chain_census.py` = the ref1 recipe of
  `verify/raceload_20261202/census_norow/norow_census.py` (aa1257f50) with this row's root, data folder and lock label, and
  `--prov-count` / `--prov-rlog` over the seven chain functions (detorig.js ordered native log: rlog index, return address,
  thread id, first stack argument per call; no JS per call).
- Launch: `test-slot py -3.12 verify/raceload_20261202/src_004c52f0/cb_chain_census.py c1 30` (test-slot outside,
  mashed_lock inside, label RACE-TICK-SRC-004C52F0). Exe `D:\MashedWT\RACE-TICK-SRC-004C52F0_root\original\MASHED.exe` (the
  patched original), root made with `scripts/mashedwt_cleanup.py prep` (original\ plus original\mashed_image.bin, sha256
  81CC7775...AFCD8, rule 15). Capacity: the T2-RACETICK-CENSUS census (verify/census_20261116/census_T2-RACETICK-CENSUS.tsv,
  9172afaf3, sha256 2b4601dfadc8...f4aa91) gives 0x00401ee0, 0x00401da0, 0x00428d30, 0x004c1480 and 0x004c52f0 no boot or
  menu calls, so the 200000-record log could not fill before the load (it held 930 records at the anchor).
- Result: detorig rc 0, `prov install 14 sites, 0 failed`, `prov rows 7 executed 7`, warp at N=3524, race anchor N=3632
  **dn_warp=108** (ref1: 108), 21 checkpoints, 0 lines matching trap / stop / crash / exception / access violation in c1.log.
  Rule 29 (code trap) and rule 21 (ROAUDINIT knobs) govern port-exe knob arms; c1 runs the original MASHED.exe under detorig
  with counters and the ordered log only (0 bodies), so neither applies. This is a census arm, not a load / frame / tick result.
- Reader: `py -3.12 verify/raceload_20261202/src_004c52f0/chain_from_rlog.py D:/MashedWT/RACE-TICK-SRC-004C52F0_data/census/c1`,
  output committed as `verify/raceload_20261202/src_004c52f0/chain_c1.txt`.

### Measured (chain_c1.txt)
| function | window calls | return address (window) | inside |
|---|---|---|---|
| 0x00429290 | 104 | `0x004b6891` x97, `0x004b69e6` x7 | the piz read poll paths |
| 0x00429240 | 104 | `0x004292a9` x104 | 0x00429290 |
| 0x00428d30 | 104 | `0x0042926f` x104 | 0x00429240 |
| 0x00401ee0 | 104 | `0x00428ec2` x104 | 0x00428d30 |
| 0x00401da0 | 104 | `0x00401ef2` x104 | 0x00401ee0 |
| 0x004c1480 | 104 | `0x00401eca` x104 | 0x00401da0 |
| 0x004c52f0 | 104 | `0x004c1498` x104 | 0x004c1480 |

- The 728 window records (rlog indices 202..929) are 104 consecutive groups in the order 0x00429290, 0x00429240, ...,
  0x004c52f0 with nothing between them, all on one thread (19180). Each of the 104 0x004c52f0 calls walks back to a
  0x00429290 call with every return address inside its parent's body: 104 of 104, 0 not.
- 0x004c52f0 calls before the warp: 0 (census aa1257f50: calls_before_warp 0, calls_to_anchor 104; same here).
- Side result for UNCERTAIN_REGISTER (T2-LOADLEN-3-VS-108 section 2, "[UNCERTAIN] that the 97 group is exactly the poll loop at
  `0x004b688f` and the 7 group is a second caller ... through `0x004b305c`"): the callback's return address is `0x004b6891`
  (the instruction after the `call [0x7d3e5c]` at `0x004b688f`) for 97 calls and `0x004b69e6` for 7 calls. The 97 / 7 split
  of the callback calls is now measured. Which function holds `0x004b69e6` and its relation to `0x004b305c` is not read here.

Raw files (not committed, `D:\MashedWT\RACE-TICK-SRC-004C52F0_data\census\`), sha256 in `RAW_SHA256.txt` (this folder).

Frida temp: 9 frida-<hash> folders before the arm, 11 after. New: `frida-09f2ef65...9e16` (13:45:17, inside this arm's lock
window) deleted; `frida-cf09a323...6445` (13:46:17) was created one second after this arm released the lock, when
MATCH-RAISE-00487280 took it (mashed_lock status: HELD by MATCH-RAISE-00487280 since 13:46:16), so it is not this row's and was
left. Count deleted: 1.

### After the anchor (arm c1, rlog_end; `after_anchor.py`, output `after_anchor_c1.txt`)
155222 records after the anchor: 0x004c1480 x65101, 0x004c52f0 x90121, and **0 calls of 0x00429290, 0x00429240, 0x00428d30,
0x00401ee0 or 0x00401da0**. So none of 0x004c52f0's race-tick calls runs under the callback. 0x004c52f0 return addresses after the
anchor: `0x004c1498` x65101 (0x004c1480, whose own callers are 0x004208b3, 0x00425dda, 0x0041b19a, 0x0041c7ee x10876 each,
0x004b4417 x10635, ...), `0x0055b81f` x11870, `0x0041fd5d` x10135, `0x00551f64` x2719, `0x00470004` x296. Total calls 104 + 90121
= 90225, the census figure (aa1257f50).

## 2. Source: re/match/s19/004c52f0.c 12.6% -> 100.0% BYTE-IDENTICAL (commit c928c8a78)

0x004c52f0 is RenderWare's RwMatrixTransform (RW core, toolchain `rw9044` = VC6 SP5 cl 12.00.8804 + Processor Pack c2
13.00.9044, flags `/O2 /GS /Ob1 /G5`, the same `// TOOLCHAIN` / `// FLAGS` lines as before). Read from the disassembly
(Ghidra Mashed_pool11): `sub eax,0 / dec / dec` switch at `0x004c52f7`..`0x004c530c`; case 0 at `0x004c5451` (one `rep movsd`
transform -> matrix); case 1 at `0x004c53b5` (flags of transform in ebx, of matrix in edi); case 2 at `0x004c5340` (flags of matrix
in ebx, of transform in edi); both test against `[ [0x007d4028] + [0x007d3ff8] + 4 ] & 0x20000` (`0x004c5354`, `0x004c53c9`), copy
through the 0x40-byte local and return on an identity input (four separate exits), else share the call
`[ecx + edx + 8]` at `0x004c542d` and `and edi, ebx` / store at `0x004c5434`; default (`0x004c530e`) pushes `0x0061811c` and
`0x80000003` to `0x004d7ff0`, stores pluginID 1 and the result, calls `0x004d8480` and returns 0.

The source is the 0x004c4a50 shape (re/match/s19/004c4a50.c): `switch (combineOp)` with a return per case and RwMatrixMultiply
INLINED as a `static __forceinline` helper (flag1, flag2, ident, two identity copies, the multiply through `+8`, flags =
flag1 & flag2). It matched on the first compile.

| check | result | file (this branch) |
|---|---|---|
| match.py --bytes, raw g2s source (before) | 19.6% (regs 25.2, ops 44.1), 108/143 ins, 307 B with 260 differing bytes. The row title's 12.6% is the census figure, not re-measured here | not committed (scratch run) |
| match.py --bytes, committed source | **100.0% (regs 100.0, ops 100.0), 143/143 ins, 378 B whole symbol BYTE-IDENTICAL (relocations masked)** | verify/raceload_20261202/src_004c52f0/match_bytes.txt |
| relocheck.py | **OK, checked=7, unchecked=0** | verify/raceload_20261202/src_004c52f0/relocheck.txt |
| c4_reclass.py batch --tsv re/promotions/RACE-TICK-SRC-004C52F0.tsv (dry run) | 1 pass, 0 refused: "PASS byte-identical 378 B, relocheck OK (7/0)", C3 -> C4 route match | verify/raceload_20261202/src_004c52f0/c4_reclass_dry.txt |
| prov_drop.py (dry run) | 0x004c52f0 is in neither PROVISIONAL.tsv nor ADMITTED.tsv, so no row to drop. The 104 DROP rows it lists are other RVAs already on the head | not committed |
| `git show HEAD:re/match/PROVISIONAL.tsv \| cut -f1 \| sort \| uniq -d` | prints nothing (this branch does not touch the file) | |

match.py and relocheck ran from the D: worktree with `MASHED_MATCH_MAIN=C:\Users\maria\Desktop\Proyectos\Mashed` (L0's
authorization, re/tools/match/match.py lines 41-46), under `PROYECTOS_TEST_SLOT=off` (single compiles). The source is plain C, not
naked and not inline asm. hooks.csv already has a row for 0x004c52f0 (C3, `RwMatrixCombine`), so no c1_add row was needed.
Promotion TSV: `re/promotions/RACE-TICK-SRC-004C52F0.tsv` (route match). The train applies it. No `--apply` on this branch.

Counts: byte-matched 1 (0x004c52f0, `c4=match` once the train applies it), replay-verified 0.

## 3. What this row did not do (unfinished scope, listed)
- No build (VS2022 or object build), no ddkobj check, no binder selftest `--applied`, no bind, no knob arm, no ref1 replay on this
  branch (lead's brief: the RACE-TICK-SRC-00538D60 stack worker, orch/RACE-BIND-61, merges this branch, binds and builds). Rule 20:
  this branch ships a promotion TSV, so it must not merge alone. It needs that stack's regeneration and selftest `--applied`.
- Binding this source does not add 0x004c52f0's 104 load calls on the port. They come only from the callback (section 1), which the
  port's piz reader does not call (RO_RFWA-s2.log:163, cited in RESULT_T2-LOADLEN-3-VS-108.md section 3). That is
  REPLAY-PIZ-PROGRESS-CB-429290's work. The 90121 race-tick calls come from five other sites (section 1).
- Not read: which function holds `0x004b69e6` (the 7-call callback site) and its relation to `0x004b305c`.

## 4. Checks run (all on this branch)
1. Ghidra graph_call_paths 0x00429290 -> 0x004c52f0, function_callers of 0x004c52f0 and 0x004c1480 (Mashed_pool11, read only).
2. Arm c1 (original, detorig, rlog): rc 0, 0 failed installs, dn_warp 108, 0 trap / stop / crash lines. Raw sha256 in RAW_SHA256.txt.
3. chain_from_rlog.py: 104 of 104 chains verified, 0 not (chain_c1.txt).
4. after_anchor.py: 0 callback-chain calls after the anchor (after_anchor_c1.txt).
5. match.py --bytes: 100.0% BYTE-IDENTICAL 378 B.
6. relocheck.py: OK 7/0.
7. c4_reclass.py batch dry run: 1 pass.
8. prov_drop.py dry run and the PROVISIONAL uniq -d check: nothing for this RVA, no duplicate keys.
9. Frida temp: 1 new folder deleted (section 1).
