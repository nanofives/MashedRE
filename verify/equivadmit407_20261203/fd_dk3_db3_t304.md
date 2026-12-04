# First divergence: dk3 (original) vs db3 (original)

- records compared: 600, block 1024 B, 3245 blocks, 3328 raw words; tick counters aligned: True
- masks: none (0 blocks wholly masked); ignore: none
- blocks differing at every record: 8; explained by mask / rule / PTR / IMGPTR dwords at tick 1 (both runs dumped): 0 []
- detorig_ticks.py verdict (NEW blocks): IDENTICAL-FOR-N 9 of 600, first NEW block 0x614400 at record 9
- **first divergent record 0** (tick 1)
- reporting tick 304 (record 303) as asked
- at record 303 (tick 304): 14 counted blocks differ, 0 raw words (non-PTR, unmasked)
- counted blocks differing at records 0..15: [8, 8, 8, 8, 8, 8, 8, 8, 8, 10, 8, 10, 8, 10, 8, 9]

## Dumps
- ref tick 303: OK (ckpt204.data.bin)
- ref tick 304: OK (ckpt205.data.bin)
- run tick 303: OK (ckpt204.data.bin)
- run tick 304: OK (ckpt205.data.bin)

## Dwords differing at tick 304 in the 14 blocks: 163 (PTR 135, VALUE 28)

| va | ref t303 | ref t304 | run t303 | run t304 | new at t304 | file init | static writers | region |
|---|---|---|---|---|---|---|---|---|
| 0x00616038 | 9149f082 | 9149f082 | efcaac42 | efcaac42 | False | .data bb40e64e | 0x004a57e4 FUN_004a57e4 [boot] @0x004a5825,0x004a582d | other page 0x00616000 |
| 0x00616110 | 0db1af2f | 0db1af2f | 0da1af2f | 0da1af2f | False | .data 00000000 | none (abs) | other page 0x00616000 |
| 0x0063d8fc | 00000000 | 00000000 | 001af880 | 001af880 | False | .data (bss) 00000000 | none (abs) | other page 0x0063d000 |
| 0x0063d93c | 00000000 | 00000000 | 001af880 | 001af880 | False | .data (bss) 00000000 | none (abs) | other page 0x0063d000 |
| 0x0063d97c | 00000000 | 00000000 | 001af880 | 001af880 | False | .data (bss) 00000000 | none (abs) | other page 0x0063d000 |
| 0x0063d9bc | 00000000 | 00000000 | 001af880 | 001af880 | False | .data (bss) 00000000 | none (abs) | other page 0x0063d000 |
| 0x00772fb0 | 00960954 | 00960954 | 007003a8 | 007003a8 | False | .data (bss) 00000000 | 0x00496010 FUN_00496010 [input] @0x00496038; 0x004960a0 FUN_004960a0 [no-hooks-row] @0x004960a9 | other page 0x00772000 |
| 0x007d4104 | 00960954 | 00960954 | 007003a8 | 007003a8 | False | .data (bss) 00000000 | 0x004c7a70 _rwDeviceSystemFn [render] @0x004c7e06 | other page 0x007d4000 |
| 0x007dcae0 | 00000ae4 | 00000ae4 | 000008c4 | 000008c4 | False | .data (bss) 00000000 | none (abs) | other page 0x007dc000 |
| 0x007dcb50 | 00000bd8 | 00000bd8 | 00000be4 | 00000be4 | False | .data (bss) 00000000 | none (abs) | other page 0x007dc000 |
| 0x007dcb54 | 00000afc | 00000afc | 00000be0 | 00000be0 | False | .data (bss) 00000000 | none (abs) | other page 0x007dc000 |
| 0x007dd618 | 00000928 | 00000928 | 00000ba8 | 00000ba8 | False | .data (bss) 00000000 | none (abs) | other page 0x007dd000 |
| 0x007dd61c | 00000bf4 | 00000bf4 | 00000a5c | 00000a5c | False | .data (bss) 00000000 | none (abs) | other page 0x007dd000 |
| 0x007dd620 | 00000bb4 | 00000bb4 | 00000960 | 00000960 | False | .data (bss) 00000000 | none (abs) | other page 0x007dd000 |
| 0x007de100 | d19429c8 | d19429c8 | af1704f8 | af1704f8 | False | .data (bss) 00000000 | 0x005c2a0e ___inittime [third-party-library[msvc-crt-tail]] @0x005c2a35 | other page 0x007de000 |
| 0x007e9584 | 00960954 | 00960954 | 007003a8 | 007003a8 | False | .data (bss) 00000000 | 0x00499ba0 sub_00499ba0 [boot] @0x00499c9a | other page 0x007e9000 |
| 0x007e95a4 | 00000060 | 00000060 | 00000113 | 00000113 | False | .data (bss) 00000000 | none (abs) | other page 0x007e9000 |
| 0x007e95a8 | 80000001 | 80000001 | 00000001 | 00000001 | False | .data (bss) 00000000 | none (abs) | other page 0x007e9000 |
| 0x007e95b0 | 01b10209 | 01b10209 | 01b01f1b | 01b01f1b | False | .data (bss) 00000000 | none (abs) | other page 0x007e9000 |
| 0x00881ee4 | 00000000 | 00000000 | 001af880 | 001af880 | False | .data (bss) 00000000 | none (abs) | car records 0x008815a0 (4 x 0xd04) |
| 0x00881f34 | 00000000 | 00000000 | 001af880 | 001af880 | False | .data (bss) 00000000 | none (abs) | car records 0x008815a0 (4 x 0xd04) |
| 0x00882be8 | 00000000 | 00000000 | 001af880 | 001af880 | False | .data (bss) 00000000 | none (abs) | car records 0x008815a0 (4 x 0xd04) |
| 0x00882c38 | 00000000 | 00000000 | 001af880 | 001af880 | False | .data (bss) 00000000 | none (abs) | car records 0x008815a0 (4 x 0xd04) |
| 0x008838ec | 00000000 | 00000000 | 001af880 | 001af880 | False | .data (bss) 00000000 | none (abs) | car records 0x008815a0 (4 x 0xd04) |
| 0x0088393c | 00000000 | 00000000 | 001af880 | 001af880 | False | .data (bss) 00000000 | none (abs) | car records 0x008815a0 (4 x 0xd04) |
| 0x008845f0 | 00000000 | 00000000 | 001af880 | 001af880 | False | .data (bss) 00000000 | none (abs) | car records 0x008815a0 (4 x 0xd04) |
| 0x00884640 | 00000000 | 00000000 | 001af880 | 001af880 | False | .data (bss) 00000000 | none (abs) | car records 0x008815a0 (4 x 0xd04) |
| 0x009120fc | 00960954 | 00960954 | 007003a8 | 007003a8 | False | .data (bss) 00000000 | 0x004c7a70 _rwDeviceSystemFn [render] @0x004c81d5 | other page 0x00912000 |

| category | section | dwords | run value 0 | first va |
|---|---|---|---|---|
| FILEINIT-MISSING | .data (bss) | 12 | 0 | 0x63d8fc |
| OTHER | .data | 2 | 0 | 0x616038 |
| OTHER | .data (bss) | 14 | 0 | 0x772fb0 |

## Writers (watch.jsonl)
- no watch.jsonl in either run

## Re-run plan (missing evidence)
- ref (original): detorig.py --boot ... --watch 0x616038,0x616110 --watch-from install
- run (exe): MASHED_REPLAY_TRACE_WATCH=0x616038,0x616110
