# First divergence: ref1 (original) vs RO_ROAUDINIT-pr1 (exe)

- records compared: 600, block 1024 B, 3245 blocks, 2304 raw words; tick counters aligned: True
- masks: C:\Users\maria\Desktop\Proyectos\Mashed\.worktrees\RO-AUDIOINIT-45D460-REACH-8\re\frida\warp_normalize.tsv,C:\Users\maria\Desktop\Proyectos\Mashed\.worktrees\RO-AUDIOINIT-45D460-REACH-8\re\frida\replay_masks.tsv (163 blocks wholly masked); ignore: none
- blocks differing at every record: 104; explained by mask / rule / PTR / IMGPTR dwords at tick 1 (both runs dumped): 2 ['0x603400', '0x90d800']
- detorig_ticks.py verdict (NEW blocks): IDENTICAL-FOR-N 17 of 600, first NEW block 0x898c00 at record 17
- **first divergent record 0** (tick 1)
- at record 0 (tick 1): 104 counted blocks differ, 78 raw words (non-PTR, unmasked)
- counted blocks differing at records 0..15: [104, 104, 104, 104, 104, 103, 103, 103, 103, 103, 103, 103, 103, 103, 103, 103]

## Dumps
- ref tick 0: no-record (tick 0) (ckpt200.data.bin)
- ref tick 1: OK (ckpt201.data.bin)
- run tick 0: missing
- run tick 1: OK (ckpt00.data.bin)

## Writers (watch.jsonl)
- no watch.jsonl in either run

## Re-run plan (missing evidence)
- ref (original): detorig.py --boot ... --ckpt-ticks 0,1
- run (exe): MASHED_REPLAY_TRACE_CKPT=0,1
- ref (original): detorig.py --boot ... --watch 0x5f3400 --watch-from install
- run (exe): MASHED_REPLAY_TRACE_WATCH=0x5f3400
