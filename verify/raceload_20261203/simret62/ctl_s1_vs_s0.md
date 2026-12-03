# First divergence: s0 (original) vs s1 (original)

- records compared: 600, block 1024 B, 3245 blocks, 2304 raw words; tick counters aligned: True
- masks: C:\Users\maria\Desktop\Proyectos\Mashed\.worktrees\REPLAY-SIMRETURN-COMPARE-62\re\frida\warp_normalize.tsv,C:\Users\maria\Desktop\Proyectos\Mashed\.worktrees\REPLAY-SIMRETURN-COMPARE-62\re\frida\replay_masks.tsv (163 blocks wholly masked); ignore: none
- blocks differing at every record: 4; explained by mask / rule / PTR / IMGPTR dwords at tick 1 (both runs dumped): 3 ['0x616000', '0x7dc800', '0x7de000']
- detorig_ticks.py verdict (NEW blocks): IDENTICAL-FOR-N 1 of 600, first NEW block 0x614400 at record 1
- **first divergent record 0** (tick 1)
- at record 0 (tick 1): 2 counted blocks differ, 0 raw words (non-PTR, unmasked)
- counted blocks differing at records 0..15: [2, 3, 2, 2, 2, 2, 2, 2, 4, 2, 2, 2, 4, 2, 4, 2]

## Dumps
- ref tick 0: no-record (tick 0) (ckpt200.data.bin)
- ref tick 1: OK (ckpt201.data.bin)
- run tick 0: no-record (tick 0) (ckpt200.data.bin)
- run tick 1: OK (ckpt201.data.bin)

## Dwords differing at tick 1 in the 2 blocks: 17 (PTR 8, RULE:HWND 1, RULE:WINMSG 2, VALUE 6)

| va | ref t0 | ref t1 | run t0 | run t1 | new at t1 | file init | static writers | region |
|---|---|---|---|---|---|---|---|---|
| 0x00912b34 | 00000000 | 00000000 | 00000000 | 00000004 | True |  - | none (abs) | other page 0x00912000 |
| 0x00912b44 | 00000000 | 00000000 | 00000000 | 0000001b | True |  - | none (abs) | other page 0x00912000 |
| 0x00912b54 | 00000000 | 00000000 | 00000000 | 0000003e | True |  - | none (abs) | other page 0x00912000 |
| 0x00912bb4 | 00000000 | 00000000 | 00000000 | 00000004 | True |  - | none (abs) | other page 0x00912000 |
| 0x00912bc4 | 00000000 | 00000000 | 00000000 | 0000001b | True |  - | none (abs) | other page 0x00912000 |
| 0x00912bd4 | 00000000 | 00000000 | 00000000 | 0000003e | True |  - | none (abs) | other page 0x00912000 |

## Writers (watch.jsonl)
- no watch.jsonl in either run

## Re-run plan (missing evidence)
- ref (original): detorig.py --boot ... --watch 0x912b34,0x912b44 --watch-from install
- run (exe): MASHED_REPLAY_TRACE_WATCH=0x912b34,0x912b44
