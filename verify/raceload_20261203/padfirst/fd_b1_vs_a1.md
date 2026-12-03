# First divergence: RO_RFWAD-b1 (exe) vs RO_RFWAD-a1 (exe)

- records compared: 300, block 1024 B, 3245 blocks, 2304 raw words; tick counters aligned: True
- masks: C:\Users\maria\Desktop\Proyectos\Mashed\.worktrees\PAD-FIRST-LINK-LAYOUT\re\frida\warp_normalize.tsv,C:\Users\maria\Desktop\Proyectos\Mashed\.worktrees\PAD-FIRST-LINK-LAYOUT\re\frida\replay_masks.tsv (163 blocks wholly masked); ignore: none
- blocks differing at every record: 11; explained by mask / rule / PTR / IMGPTR dwords at tick 1 (both runs dumped): 4 ['0x772c00', '0x7dc800', '0x7e9400', '0x912000']
- detorig_ticks.py verdict (NEW blocks): IDENTICAL-FOR-N 300 of 300
- **first divergent record 0** (tick 1)
- at record 0 (tick 1): 7 counted blocks differ, 0 raw words (non-PTR, unmasked)
- counted blocks differing at records 0..15: [7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7]

## Dumps
- ref tick 0: missing
- ref tick 1: OK (ckpt00.data.bin)
- run tick 0: missing
- run tick 1: OK (ckpt00.data.bin)

## Writers (watch.jsonl)
- no watch.jsonl in either run

## Re-run plan (missing evidence)
- ref (original): detorig.py --boot ... --ckpt-ticks 0,1
- run (exe): MASHED_REPLAY_TRACE_CKPT=0,1
- ref (original): detorig.py --boot ... --watch 0x68b800 --watch-from install
- run (exe): MASHED_REPLAY_TRACE_WATCH=0x68b800
