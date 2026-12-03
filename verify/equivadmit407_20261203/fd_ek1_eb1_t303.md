# First divergence: ek1 (original) vs eb1 (original)

- records compared: 600, block 1024 B, 3245 blocks, 3328 raw words; tick counters aligned: True
- masks: none (0 blocks wholly masked); ignore: none
- blocks differing at every record: 8; explained by mask / rule / PTR / IMGPTR dwords at tick 1 (both runs dumped): 0 []
- detorig_ticks.py verdict (NEW blocks): IDENTICAL-FOR-N 1 of 600, first NEW block 0x771800 at record 1
- **first divergent record 0** (tick 1)
- reporting tick 303 (record 302) as asked
- at record 302 (tick 303): 12 counted blocks differ, 2 raw words (non-PTR, unmasked)
- counted blocks differing at records 0..15: [8, 9, 9, 9, 8, 9, 8, 8, 8, 10, 8, 10, 8, 10, 8, 10]

## Dumps
- ref tick 302: OK (ckpt203.data.bin)
- ref tick 303: OK (ckpt204.data.bin)
- run tick 302: OK (ckpt203.data.bin)
- run tick 303: OK (ckpt204.data.bin)

## Dwords differing at tick 303 in the 12 blocks: 90 (PTR 69, VALUE 21)

| va | ref t302 | ref t303 | run t302 | run t303 | new at t303 | file init | static writers | region |
|---|---|---|---|---|---|---|---|---|
| 0x006147d8 | 00000001 | 00000000 | 00000000 | 00000001 | False | .data 00000001 | no-function @0x00493eeb; 0x004944c0 FUN_004944c0 [util] @0x0049479a | other page 0x00614000 |
| 0x00616038 | e7e86da2 | e7e86da2 | 2dfcb8e7 | 2dfcb8e7 | False | .data bb40e64e | 0x004a57e4 FUN_004a57e4 [boot] @0x004a5825,0x004a582d | other page 0x00616000 |
| 0x00616110 | 0d99aec7 | 0d99af2f | 0db7aec7 | 0db7af2f | False | .data 00000000 | none (abs) | other page 0x00616000 |
| 0x00771a00 | 00000000 | 00000001 | 00000001 | 00000000 | False | .data (bss) 00000000 | no-function @0x00493ef0; 0x004944c0 FUN_004944c0 [util] @0x00494794 | other page 0x00771000 |
| 0x00772fb0 | 003b0a82 | 003b0a82 | 00290406 | 00290406 | False | .data (bss) 00000000 | 0x00496010 FUN_00496010 [input] @0x00496038; 0x004960a0 FUN_004960a0 [no-hooks-row] @0x004960a9 | other page 0x00772000 |
| 0x0077391c | 00000001 | 00000001 | 00000000 | 00000000 | False | .data (bss) 00000000 | 0x00499820 sub_00499820 [boot] @0x0049985e | other page 0x00773000 |
| 0x007d4104 | 003b0a82 | 003b0a82 | 00290406 | 00290406 | False | .data (bss) 00000000 | 0x004c7a70 _rwDeviceSystemFn [render] @0x004c7e06 | other page 0x007d4000 |
| 0x007dcae0 | 00000934 | 00000934 | 00000a70 | 00000a70 | False | .data (bss) 00000000 | none (abs) | other page 0x007dc000 |
| 0x007dcb50 | 00000bc4 | 00000bc4 | 000009c8 | 000009c8 | False | .data (bss) 00000000 | none (abs) | other page 0x007dc000 |
| 0x007dcb54 | 00000b1c | 00000b1c | 000009b0 | 000009b0 | False | .data (bss) 00000000 | none (abs) | other page 0x007dc000 |
| 0x007dd618 | 00000b2c | 00000b2c | 00000ad0 | 00000ad0 | False | .data (bss) 00000000 | none (abs) | other page 0x007dd000 |
| 0x007dd61c | 000008c8 | 000008c8 | 00000a9c | 00000a9c | False | .data (bss) 00000000 | none (abs) | other page 0x007dd000 |
| 0x007dd620 | 00000b08 | 00000b08 | 00000b14 | 00000b14 | False | .data (bss) 00000000 | none (abs) | other page 0x007dd000 |
| 0x007de100 | a735e865 | a735e865 | 6d217bec | 6d217bec | False | .data (bss) 00000000 | 0x005c2a0e ___inittime [third-party-library[msvc-crt-tail]] @0x005c2a35 | other page 0x007de000 |
| 0x007e9584 | 003b0a82 | 003b0a82 | 00290406 | 00290406 | False | .data (bss) 00000000 | 0x00499ba0 sub_00499ba0 [boot] @0x00499c9a | other page 0x007e9000 |
| 0x007e95a0 | 003603a8 | 003603a8 | 00360754 | 00360754 | False | .data (bss) 00000000 | none (abs) | other page 0x007e9000 |
| 0x007e95a4 | 00000060 | 00000060 | 00000113 | 00000113 | False | .data (bss) 00000000 | none (abs) | other page 0x007e9000 |
| 0x007e95a8 | 80000001 | 80000001 | 00000001 | 00000001 | False | .data (bss) 00000000 | none (abs) | other page 0x007e9000 |
| 0x007e95b0 | 01822276 | 01822276 | 01809d0f | 01809d0f | False | .data (bss) 00000000 | none (abs) | other page 0x007e9000 |
| 0x00896548 | 00000000 | bd7fc180 | 00000000 | 66746c96 | True | .data (bss) 00000000 | none (abs) | other page 0x00896000 |
| 0x009120fc | 003b0a82 | 003b0a82 | 00290406 | 00290406 | False | .data (bss) 00000000 | 0x004c7a70 _rwDeviceSystemFn [render] @0x004c81d5 | other page 0x00912000 |

| category | section | dwords | run value 0 | first va |
|---|---|---|---|---|
| BOOT-WRITE | .data | 1 | 0 | 0x6147d8 |
| BOOT-WRITE | .data (bss) | 2 | 2 | 0x771a00 |
| OTHER | .data | 2 | 0 | 0x616038 |
| OTHER | .data (bss) | 16 | 0 | 0x772fb0 |

## Writers (watch.jsonl)
- no watch.jsonl in either run

## Re-run plan (missing evidence)
- ref (original): detorig.py --boot ... --watch 0x6147d8,0x616038 --watch-from install
- run (exe): MASHED_REPLAY_TRACE_WATCH=0x6147d8,0x616038
