not met as a race number (match-only row, no arm run): 0x005b0f70 BYTE-IDENTICAL 17 B, relocheck OK; the stack's stop at the code
trap on original 0x005B0F70 is not re-measured here

state: (2026-12-03 18:20) source, pc_funcs row, C1 row, promotion TSV and register line committed on
orch/RACE-TICK-SRC-005B0F70 (stacked on ec3f95f64). Nothing left to run for the match. Binding is the stack's job.

# RESULT RACE-TICK-SRC-005B0F70 (run 63, worker)

Worker claude-opus-5-5 medium on claude3 (CLAUDE_CONFIG_DIR C:\Users\maria\.claude-account3). Row kind: match-only (no build,
no gates, no arm). Worktree D:\MashedWT\RACE-TICK-SRC-005B0F70 (locked), branch orch/RACE-TICK-SRC-005B0F70 from ec3f95f64.
match.py / relocheck / c4_reclass ran from D: with MASHED_MATCH_MAIN = the main checkout (read-only use of tools\vc7ddk and
original\MASHED.exe.unpatched).

## 1. The function

- 0x005b0f70, 17 B, 0x005b0f70..0x005b0f80, followed by 0x90 pad from 0x005b0f81 to 0x005b0f8f; 0x005b0f90 is the next pc_funcs
  entry. Ghidra has no function there (`decomp_pc.py 0x005b0f70`: "undefined bytes (never disassembled)", xrefs none). Decompiled
  with `decomp_pc.py --create` (transient, nothing written).
- Bytes: `8b 44 24 04 / 8b 48 20 / 8b 51 28 / 8b 4c 24 0c / 89 11 / c3` = mov eax,[esp+4]; mov ecx,[eax+0x20]; mov edx,[ecx+0x28];
  mov ecx,[esp+0xc]; mov [ecx],edx; ret. eax still holds arg 1 at the ret.
- Source: `re/match/racepath/005b0f70.c`, `int FUN_005b0f70(int p1, undefined4 p2, undefined4 *p3) { *p3 = *(*(p1+0x20)+0x28);
  return p1; }`, FLAGS /O2 /Ob1 /G5, toolchain ddk. The `void` form from the decompiler scored 66.7% (regs 83.3%): the DDK reused
  eax for p3. Returning p1 keeps eax live, so p3 goes to ecx as in the original. The neighbour 0x005b0f10 (re/match/s26) has
  the same `return param_1` shape.
- pc_funcs.csv row added: `0x005b0f70,0x005b0f80,17,FUN_005b0f70` (match.py refuses a size it cannot read).

## 2. Who writes the slot that AudioTableDispatchAt8 calls (step 4)

0x005b10e0 (hand body AudioTableDispatchAt8, Audio/AudioTableDispatch.cpp) calls `*(*(holder+8) + idx*8)` with the u16 at entry+4
as arg 2. Its three callers pass holder = `*(obj + 0x58)`: 0x005b1110 (query wrapper, idx = arg 3), 0x005b1030 (idx 1, also
`*(obj+0x28)`), 0x005be790 (`param_1[0xce] + 0x58`, idx 0) (decomp_pc.py --callers).

Writers, from the original's code (byte facts; capstone on MASHED.exe.unpatched):

| step | address | instruction | what |
|---|---|---|---|
| obj+0x58 | 0x005b7867 | mov [edi+0x58],eax | in FUN_005b7750 (C4, re/match/s27/005b7750.c): `param_1[0x16] = FUN_005ad0b0(FUN_005ad6a0(&DAT_005e6cf0, *param_1, ...), ...)`, right after the 0x005b1260 call |
| holder+8 | 0x005ad178 | mov [esi+8],edx | in 0x005ad0b0: edx = esi+0x1c + count(+0x14)*8, the second sub-table of the heap record it allocates (0x005aea00 or the caller's allocator) |
| entry u16 | 0x005ad27c | mov [ecx+ebp+4],bx | index of the matching static record |
| entry fn | 0x005ad28b | mov [ecx+ebp],edx | edx = `[edi+eax+0x14]`, the +0x14 word of the 0x18-stride static record whose GUID (+0) 0x005adf30 matched |

0x005b0f70's address appears in the image only as the +0x14 word of three static .data records: 0x006348f0 (slot 0x00634904),
0x006357e0 (slot 0x006357f4), 0x00636160 (slot 0x00636174). Record 0x006348f0 = {GUID* 0x005e6e10, 0, 0, GUID* 0x005e650c, 1,
fn 0x005b0f70}. The class whose constructor 0x005b74c0 sets obj+0x54 = &DAT_00634924 and obj+0x28 = 0x005b7750 sits in the same
.data block (0x00634924 follows these records).

So the bound function that writes the slot is **0x005ad0b0** (port body: PROVISIONAL `re/match/s26/005ad0b0.c`, 44.3%,
NOT-PROVEN, IDENTICAL-FOR-2724, PROVISIONAL.tsv:27). It copies the original's code address 0x005b0f70 out of the original's mapped
.data record, which is why the port calls original code there. The pointer reaches obj+0x58 through 0x005b7750 at 0x005b7867.

[UNCERTAIN] That the trapped call reads an entry written at 0x005ad28b, and which idx / record it was, is read from the code,
not run. Test (one line in re/orchestrator/UNCERTAIN_REGISTER.md, "RACE-TICK-SRC-005B0F70 (slot writer)"): one race-load arm
with MASHED_REPLAY_TRACE_WATCH (write) on the entry the trap reads, printing the writer pc; expected 0x005ad28b. Not run: this
row is match-only, and rule 55/56a arm conditions were not set up here.

## 3. Register / VERDICTS grep (L-189)

| RVA | UNCERTAIN_REGISTER | VERDICTS |
|---|---|---|
| 0x005b0f70 | none (before this row) | none |
| 0x005b10e0 | none | none |
| 0x005b7750 | none | none |
| 0x005ad0b0 | :119 RO-AUDIOINIT-45D460-REACH-7 (watch leg): same copy of record fn words into the heap table, for records 0x006350c0 / 0x006350f0 | verify/provinsitu_ref1_20261121/VERDICTS.tsv:220 (56.2, CRASH, IDENTICAL-FOR-600; the source has since been fixed by PROV-FIX-9) |

## Checks run

| check | result |
|---|---|
| `match.py re/match/racepath/005b0f70.c --bytes` | 100.0% (regs 100, ops 100), 6/6 ins, 17 B whole symbol, 0 differing unmasked bytes, BYTE-IDENTICAL |
| `relocheck.py re/match/racepath/005b0f70.c` | `0x005b0f70 OK checked=0 unchecked=0` |
| `c4_reclass.py batch --tsv re/promotions/RACE-TICK-SRC-005B0F70.tsv --strict` (dry run) | 1 pass, 0 refused (`c4_reclass_dry.txt`) |
| `tag_lint.py --quiet` | 4374 files, 0 untagged, 0 misplaced |
| flag sweep (void form) | /O2, /O2 /G6, /O2 /G7, /O2 /GB: 66.7% regs 100; /O2 /Ob1 /G5: 66.7% regs 83.3; /O1 50.0; rw9044 the same or lower |

Trackers: hooks.csv C1 row and CHANGELOG (none)->C1 line added (same shape as RACE-TICK-SRC-SLOT0038-6, fe5ba63ed). C1->C4 is in
`re/promotions/RACE-TICK-SRC-005B0F70.tsv`, for the train; no `--apply` on the branch. No PROVISIONAL.tsv / ADMITTED.tsv change.

## Not done (scope left)

- Binding 0x005b0f70 into the stack (raceload / raceframe profiles), the object build and the arm that moves the stop: the stack
  worker's job (rule 39). Rule 20: this promotion TSV needs a binder regeneration with it, so it should not merge alone.
- The trace-watch test of section 2.
- Records 0x006357e0 and 0x00636160 make 0x005b0f70 the target of two more classes' tables (the 0x00635810 descriptor, set by
  0x005bce80 at obj+0x54, and the 0x0063619x block used near 0x005c9268). Their runtime use is not measured.
