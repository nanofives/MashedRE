# RESULT RACE-TICK-SRC-SLOT0038-6 (run 61, G1)

**Status: partial. 5 of 6 sources BYTE-IDENTICAL with relocheck OK (match promotion TSV, dry run below). 0x00455f50 not
closed (86.4%), equiv.py NOT-PROVEN: it needs the ref1 replay IDENTICAL-FOR-N (body executed) before it may bind as
PROVISIONAL. No build, no ddkobj check, no selftest, no arm yet (drain 4 PRIORITY-HOLD; lead releases).**

Scope: the six class-A +0x38 slot targets of the slot table 0x005f99c0 called every tick (2725 calls) through 0x0045b9b0,
census `D:/MashedWT/RACE-TICK-SRC-00454A20_data/slot_table_classes.tsv` (RACE-TICK-SRC-00454A20). None had a Ghidra
function, a hooks.csv row or a source.

## 1. Ghidra (transient create)

`py -3.12 re/tools/decomp_pc.py 0x00455f50 0x00457b70 0x0045abb0 0x0045b300 0x00454b30 0x00453690 --create --callees
--callers --json` (pool slot Mashed_pool11, acquired and released by the tool; read-only clone, nothing persisted).
Raw output `D:/MashedWT/RACE-TICK-SRC-SLOT0038-6_data/decomp6.json`
(sha256 63297aceadc4fa9d784c668939ef4e1922d86d5747781df84eab10cd0c233c0f). Created extents, added to
`re/console/pc_funcs.csv` (match.py takes the original length from it):

| RVA | size | callees |
|---|---|---|
| 0x00454b30 | 154 | 0x004770a0, 0x004c3b30, 0x004a2c48 (_ftol), 0x004b5750 |
| 0x00453690 | 133 | 0x00474d60, 0x004e6680, 0x00489910 |
| 0x00455f50 | 119 | 0x0040e350, 0x00489c30 |
| 0x0045abb0 | 101 | 0x00489910 |
| 0x0045b300 | 79 | (indirect only) |
| 0x00457b70 | 39 | 0x004770a0 |

All six call RwGlobals (DAT_007d3ff8) slot +0x20 with (8,0)/(8,1) or (6,0)/(6,1) and/or objects through their own +0x48
slot. Per-function mechanics with addresses are in each source's header comment.

## 2. Sources and match (XP DDK cl 13.00.9176 / c2 13.00.9178, /O2 /GS /Ob1, C)

| RVA | source | match.py --bytes | relocheck | src sha256 |
|---|---|---|---|---|
| 0x00454b30 | re/match/racepath/00454b30.c | 100.0%, 154 B BYTE-IDENTICAL | OK checked=12 unchecked=1 (__ftol) | 3e7448898a3c5c2a |
| 0x00453690 | re/match/racepath/00453690.c | 100.0%, 133 B BYTE-IDENTICAL | OK checked=10 unchecked=0 | 8e18ea6a2844dd9c |
| 0x00455f50 | re/match/racepath/00455f50.c | **86.4%** (regs 88.6%), 115 B vs 119 B | BAD (layout shift) | 42ff2c934f2ac449 |
| 0x0045abb0 | re/match/racepath/0045abb0.c | 100.0%, 101 B BYTE-IDENTICAL | OK checked=7 unchecked=0 | 38ba766df45c5495 |
| 0x0045b300 | re/match/racepath/0045b300.c | 100.0%, 79 B BYTE-IDENTICAL | OK checked=4 unchecked=0 | ac9827a6b407013d |
| 0x00457b70 | re/match/racepath/00457b70.c | 100.0%, 39 B BYTE-IDENTICAL | OK checked=4 unchecked=0 | 10a5c995258a7832 (C++-clean form, see 6.1) |

Byte-matched count: 5 (c4=match route). Replay-verified count: 0.

### 0x00455f50 residual
The original loads edi before esi (0x00455f5c / 0x00455f61) and pads the B-table test at 0x00455f80 to 16 bytes with
`lea esp,[esp]` (0x00455f7c), the pad cl emits for a loop head. Ours loads esi first and has no pad. Tried (each
compiled, none moved past 86.4%): init order swap, decrement order swap, index loop i = 4..0 (75.0%), top-tested while,
continue form, Ghidra int* form (61.7%), do{}while(0) around either test, while(..){..break;}, decrement-before-test
form (81.8%), permuter `match_permute.py --rounds 4 --walk 60 --jobs 8` (515 compiles, no gain; output
`D:/MashedWT/RACE-TICK-SRC-SLOT0038-6_data/perm/`).
`py -3.12 re/tools/match/equiv.py re/match/racepath/00455f50.c`: `NOT-PROVEN indirect-call-esp-reset` (the pad
`lea esp,[esp]` is read as an ESP restore from a register). Per the lead's brief this is reported, not stepped up.
[UNCERTAIN] equivalence of 0x00455f50: test = ref1 replay IDENTICAL-FOR-N with the body executed.

## 3. Trackers
C1 rows via `re/tools/c1_add.py` (re-classify skill, C1 path) for all six, subsystem render.
Promotion TSV `re/promotions/RACE-TICK-SRC-SLOT0038-6.tsv` (5 match rows), dry run in section 4.

## 4. Checks run
- match.py --bytes on all six (table above). relocheck on all six (table above).
- equiv.py on 0x00455f50: NOT-PROVEN (above).
- `py -3.12 re/tools/c4_reclass.py batch --tsv re/promotions/RACE-TICK-SRC-SLOT0038-6.tsv` (dry run): 5 pass, 0 refused, 0 skipped, by route match=5.
- c1_add.py: 6 rows (none)->C1, subsystem render.

## 5. Not done yet (listed, not implied)
- Bind (raceframe/raceload state, stacked per rule 32 on RACE-TICK-SRC-00454A20), both builds, ddkobj check,
  selftest --applied, trap-1 arm: waiting for the lead's "drain 4 ended" and the stack branch/sha.
- ref1 replay for 0x00455f50 (game run: after drain 4).
