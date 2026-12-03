# First divergence: dk1 (original) vs db1 (original)

- records compared: 600, block 1024 B, 3245 blocks, 3328 raw words; tick counters aligned: True
- masks: none (0 blocks wholly masked); ignore: none
- blocks differing at every record: 8; explained by mask / rule / PTR / IMGPTR dwords at tick 1 (both runs dumped): 0 []
- detorig_ticks.py verdict (NEW blocks): IDENTICAL-FOR-N 3 of 600, first NEW block 0x614400 at record 3
- **first divergent record 0** (tick 1)
- reporting tick 302 (record 301) as asked
- at record 301 (tick 302): 15 counted blocks differ, 1 raw words (non-PTR, unmasked)
- counted blocks differing at records 0..15: [8, 8, 8, 10, 10, 10, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8]

## Dumps
- ref tick 301: OK (ckpt204.data.bin)
- ref tick 302: OK (ckpt205.data.bin)
- run tick 301: OK (ckpt204.data.bin)
- run tick 302: OK (ckpt205.data.bin)

## Dwords differing at tick 302 in the 15 blocks: 100 (PTR 75, VALUE 25)

| va | ref t301 | ref t302 | run t301 | run t302 | new at t302 | file init | static writers | region |
|---|---|---|---|---|---|---|---|---|
| 0x006147d8 | 00000000 | 00000001 | 00000001 | 00000000 | False | .data 00000001 | no-function @0x00493eeb; 0x004944c0 FUN_004944c0 [util] @0x0049479a | other page 0x00614000 |
| 0x00616038 | 941aa04c | 941aa04c | f1a687da | f1a687da | False | .data bb40e64e | 0x004a57e4 FUN_004a57e4 [boot] @0x004a5825,0x004a582d | other page 0x00616000 |
| 0x00616110 | 0db8ae5f | 0db8aec7 | 0db5ae5f | 0db5aec7 | False | .data 00000000 | none (abs) | other page 0x00616000 |
| 0x00771a00 | 00000001 | 00000000 | 00000000 | 00000001 | False | .data (bss) 00000000 | no-function @0x00493ef0; 0x004944c0 FUN_004944c0 [util] @0x00494794 | other page 0x00771000 |
| 0x00772fb0 | 003c03a8 | 003c03a8 | 008507ca | 008507ca | False | .data (bss) 00000000 | 0x00496010 FUN_00496010 [input] @0x00496038; 0x004960a0 FUN_004960a0 [no-hooks-row] @0x004960a9 | other page 0x00772000 |
| 0x007d4104 | 003c03a8 | 003c03a8 | 008507ca | 008507ca | False | .data (bss) 00000000 | 0x004c7a70 _rwDeviceSystemFn [render] @0x004c7e06 | other page 0x007d4000 |
| 0x007dcae0 | 00000bc4 | 00000bc4 | 00000be8 | 00000be8 | False | .data (bss) 00000000 | none (abs) | other page 0x007dc000 |
| 0x007dcb50 | 00000944 | 00000944 | 00000924 | 00000924 | False | .data (bss) 00000000 | none (abs) | other page 0x007dc000 |
| 0x007dcb54 | 00000960 | 00000960 | 00000bb4 | 00000bb4 | False | .data (bss) 00000000 | none (abs) | other page 0x007dc000 |
| 0x007dd618 | 00000b60 | 00000b60 | 00000bac | 00000bac | False | .data (bss) 00000000 | none (abs) | other page 0x007dd000 |
| 0x007dd61c | 00000b54 | 00000b54 | 00000668 | 00000668 | False | .data (bss) 00000000 | none (abs) | other page 0x007dd000 |
| 0x007dd620 | 00000b28 | 00000b28 | 00000a88 | 00000a88 | False | .data (bss) 00000000 | none (abs) | other page 0x007dd000 |
| 0x007de100 | d4c70b64 | d4c70b64 | b17b077a | b17b077a | False | .data (bss) 00000000 | 0x005c2a0e ___inittime [third-party-library[msvc-crt-tail]] @0x005c2a35 | other page 0x007de000 |
| 0x007e9584 | 003c03a8 | 003c03a8 | 008507ca | 008507ca | False | .data (bss) 00000000 | 0x00499ba0 sub_00499ba0 [boot] @0x00499c9a | other page 0x007e9000 |
| 0x007e95a0 | 005f03ee | 005f03ee | 003403c0 | 003403c0 | False | .data (bss) 00000000 | none (abs) | other page 0x007e9000 |
| 0x007e95b0 | 0189c50d | 0189c50d | 0188de66 | 0188de66 | False | .data (bss) 00000000 | none (abs) | other page 0x007e9000 |
| 0x00881ee4 | 00000000 | 00000000 | 00000000 | 001af89c | True | .data (bss) 00000000 | none (abs) | car records 0x008815a0 (4 x 0xd04) |
| 0x00881f34 | 00000000 | 00000000 | 00000000 | 001af89c | True | .data (bss) 00000000 | none (abs) | car records 0x008815a0 (4 x 0xd04) |
| 0x00882be8 | 00000000 | 00000000 | 00000000 | 001af89c | True | .data (bss) 00000000 | none (abs) | car records 0x008815a0 (4 x 0xd04) |
| 0x00882c38 | 00000000 | 00000000 | 00000000 | 001af89c | True | .data (bss) 00000000 | none (abs) | car records 0x008815a0 (4 x 0xd04) |
| 0x008838ec | 00000000 | 00000000 | 00000000 | 001af89c | True | .data (bss) 00000000 | none (abs) | car records 0x008815a0 (4 x 0xd04) |
| 0x0088393c | 00000000 | 00000000 | 00000000 | 001af89c | True | .data (bss) 00000000 | none (abs) | car records 0x008815a0 (4 x 0xd04) |
| 0x008845f0 | 00000000 | 00000000 | 00000000 | 001af89c | True | .data (bss) 00000000 | none (abs) | car records 0x008815a0 (4 x 0xd04) |
| 0x00884640 | 00000000 | 00000000 | 00000000 | 001af89c | True | .data (bss) 00000000 | none (abs) | car records 0x008815a0 (4 x 0xd04) |
| 0x009120fc | 003c03a8 | 003c03a8 | 008507ca | 008507ca | False | .data (bss) 00000000 | 0x004c7a70 _rwDeviceSystemFn [render] @0x004c81d5 | other page 0x00912000 |

| category | section | dwords | run value 0 | first va |
|---|---|---|---|---|
| FILEINIT-MISSING | .data | 1 | 1 | 0x6147d8 |
| FILEINIT-MISSING | .data (bss) | 9 | 0 | 0x771a00 |
| OTHER | .data | 2 | 0 | 0x616038 |
| OTHER | .data (bss) | 13 | 0 | 0x772fb0 |

## Writers (watch.jsonl)
- no watch.jsonl in either run

## Re-run plan (missing evidence)
- ref (original): detorig.py --boot ... --watch 0x6147d8,0x616038 --watch-from install
- run (exe): MASHED_REPLAY_TRACE_WATCH=0x6147d8,0x616038
