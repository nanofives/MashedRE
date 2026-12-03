# Sim-return record compare: D:\MashedWT\REPLAY-SIMRETURN-COMPARE-62_data\orig63\s63a\simret (original) vs D:\MashedWT\REPLAY-SIMRETURN-COMPARE-62_data\orig63\s63b\simret (original)

- original simret: tick 300 N 3632; call site return 0x492d8a (inside 0x00492d30), arg0 50, calls entered after the anchor 1, phase byte 0x00771968 = 3
- exe simret: tick 300 N 3634; None, wrapper return 0x492d8a = no map, arg0 50, phase 3
- N differs by scope (exe N = the knob's wrapped clock reads, detorig N = every main-thread clock call): compare with --n-ok
- code_trap (exe): None
- blocks: 3245 x 1024 B; fully masked (left out) 163; hash differs 11; differs and not fully masked 10
- raw words: 3328; differing 29 {'VALUE': 8, 'PTR': 20, 'IMGPTR': 0, 'MASK': 1}
- original dump ckpt200.data.bin re-hashed against its record: 0 block(s) differ
- exe dump ckpt200.data.bin re-hashed against its record: 0 block(s) differ
- divergent blocks explained (only MASK / PTR / IMGPTR dwords): 5; with VALUE dwords: 5
- record at the same tick: original index 299 (tick 300), exe index 299 (tick 300); blocks equal at that record on both sides 3234 of 3245
- blocks the sim call moved (record at that tick -> sim return): original 566, exe 566
- VALUE blocks **new at the sim return** (equal at the tick record, different at the return): 0; already different at the tick record: 5
- **verdict: DIVERGENT**, first divergent block with a VALUE dword 0x00616000..0x00616400, first VALUE dword 0x00616028 original 0x00000400 exe 0x00000280

## Divergent blocks with VALUE dwords

| block | state at the tick record | moved by the call (orig / exe) | VALUE | PTR | IMGPTR | MASK | first VALUE dword (orig / exe) |
|---|---|---|---|---|---|---|---|
| 0x00616000 | already | True / True | 3 | 1 | 0 | 2 | 0x00616028: 0x00000400 / 0x00000280 |
| 0x00773400 | already | False / False | 1 | 1 | 0 | 0 | 0x00773410: 0x00000001 / 0x00000002 |
| 0x007d4000 | already | True / True | 3 | 18 | 0 | 2 | 0x007d40b0: 0x00000780 / 0x00000f00 |
| 0x00911c00 | already | False / False | 2 | 1 | 0 | 0 | 0x00911f80: 0x00000012 / 0x00000302 |
| 0x00912800 | already | True / True | 6 | 8 | 0 | 0 | 0x00912b34: 0x00000004 / 0x00000000 |

## Blocks new at the sim return: VALUE dwords

| va | original | exe |
|---|---|---|

## Raw-word differences (VALUE only)

- 0x00911f80 original 0x00000012 exe 0x00000302
- 0x00911f8c original 0x0000003c exe 0x00000078
- 0x00912b34 original 0x00000004 exe 0x00000000
- 0x00912b44 original 0x0000001b exe 0x00000000
- 0x00912b54 original 0x0000003e exe 0x00000000
- 0x00912bb4 original 0x00000004 exe 0x00000000
- 0x00912bc4 original 0x0000001b exe 0x00000000
- 0x00912bd4 original 0x0000003e exe 0x00000000
