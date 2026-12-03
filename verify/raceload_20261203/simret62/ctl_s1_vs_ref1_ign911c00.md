# First divergence: ref1 (original) vs s1 (original)

- records compared: 600, block 1024 B, 3245 blocks, 2304 raw words; tick counters aligned: True
- masks: C:\Users\maria\Desktop\Proyectos\Mashed\.worktrees\REPLAY-SIMRETURN-COMPARE-62\re\frida\warp_normalize.tsv,C:\Users\maria\Desktop\Proyectos\Mashed\.worktrees\REPLAY-SIMRETURN-COMPARE-62\re\frida\replay_masks.tsv (163 blocks wholly masked); ignore: 0x00911c00-0x00912000
- blocks differing at every record: 8; explained by mask / rule / PTR / IMGPTR dwords at tick 1 (both runs dumped): 8 ['0x616000', '0x772c00', '0x773c00', '0x7d4000', '0x7dc800', '0x7de000', '0x7e9400', '0x912000']
- detorig_ticks.py verdict (NEW blocks): IDENTICAL-FOR-N 1 of 600, first NEW block 0x771800 at record 1
- **first divergent record 1** (tick 2)
- at record 1 (tick 2): 1 counted blocks differ, 0 raw words (non-PTR, unmasked)
- counted blocks differing at records 0..15: [0, 1, 1, 0, 2, 0, 0, 0, 0, 2, 1, 2, 0, 2, 2, 2]

## Dumps
- ref tick 1: OK (ckpt201.data.bin)
- ref tick 2: missing
- run tick 1: OK (ckpt201.data.bin)
- run tick 2: missing

## Writers (watch.jsonl)
- no watch.jsonl in either run

## Re-run plan (missing evidence)
- ref (original): detorig.py --boot ... --ckpt-ticks 1,2
- run (exe): MASHED_REPLAY_TRACE_CKPT=1,2
- ref (original): detorig.py --boot ... --watch 0x771800 --watch-from install
- run (exe): MASHED_REPLAY_TRACE_WATCH=0x771800
