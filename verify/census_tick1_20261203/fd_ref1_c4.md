# First divergence: ref1 (original) vs c4 (original)

- records compared: 600, block 1024 B, 3245 blocks, 2304 raw words; tick counters aligned: True
- masks: re/frida/warp_normalize.tsv,re/frida/replay_masks.tsv (163 blocks wholly masked); ignore: 0x00614400-0x00614800,0x00771800-0x00771c00
- blocks differing at every record: 9; explained by mask / rule / PTR / IMGPTR dwords at tick 1 (both runs dumped): 8 ['0x616000', '0x772c00', '0x773c00', '0x7d4000', '0x7dc800', '0x7de000', '0x7e9400', '0x912000']
- detorig_ticks.py verdict (NEW blocks): IDENTICAL-FOR-N 300 of 600, first NEW block 0x692400 at record 300
- **first divergent record 0** (tick 1)
- at record 0 (tick 1): 1 counted blocks differ, 0 raw words (non-PTR, unmasked)
- counted blocks differing at records 0..15: [1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1]

## Dumps
- ref tick 0: no-record (tick 0) (ckpt200.data.bin)
- ref tick 1: OK (ckpt201.data.bin)
- run tick 0: no-record (tick 0) (ckpt200.data.bin)
- run tick 1: OK (ckpt201.data.bin)

## Dwords differing at tick 1 in the 1 blocks: 2 (PTR 1, VALUE 1)

| va | ref t0 | ref t1 | run t0 | run t1 | new at t1 | file init | static writers | region |
|---|---|---|---|---|---|---|---|---|
| 0x00911f80 | 00000000 | 000002b4 | 00000000 | 00000302 | True |  - | none (abs) | other page 0x00911000 |

## Writers (watch.jsonl)
- no watch.jsonl in either run

## Re-run plan (missing evidence)
- ref (original): detorig.py --boot ... --watch 0x911f80 --watch-from install
- run (exe): MASHED_REPLAY_TRACE_WATCH=0x911f80
