# First divergence: ref1 (original) vs RO_RFWASR-e1 (exe)

- records compared: 300, block 1024 B, 3245 blocks, 2304 raw words; tick counters aligned: True
- masks: C:\Users\maria\Desktop\Proyectos\Mashed\.worktrees\REPLAY-SIMRETURN-COMPARE-62\re\frida\warp_normalize.tsv,C:\Users\maria\Desktop\Proyectos\Mashed\.worktrees\REPLAY-SIMRETURN-COMPARE-62\re\frida\replay_masks.tsv (163 blocks wholly masked); ignore: none
- blocks differing at every record: 78; explained by mask / rule / PTR / IMGPTR dwords at tick 1 (both runs dumped): 22 ['0x5f3400', '0x5f9800', '0x614400', '0x618800', '0x623c00', '0x624000', '0x632800', '0x632c00']
- detorig_ticks.py verdict (NEW blocks): IDENTICAL-FOR-N 16 of 300, first NEW block 0x67e800 at record 16
- **first divergent record 0** (tick 1)
- at record 0 (tick 1): 59 counted blocks differ, 68 raw words (non-PTR, unmasked)
- counted blocks differing at records 0..15: [59, 59, 59, 59, 59, 58, 58, 58, 58, 58, 58, 58, 58, 58, 58, 58]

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
- ref (original): detorig.py --boot ... --watch 0x616000 --watch-from install
- run (exe): MASHED_REPLAY_TRACE_WATCH=0x616000
