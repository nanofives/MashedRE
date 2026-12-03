# First divergence: ref1 (original) vs RO_RFWAD-x3 (exe)

- **anchor-aligned compare** (--align-anchor): records after each side's race anchor, tick counters re-based on the anchor tick (tick 1 = the first race record)
- alignment ref (original): race anchor at tick 300, load length dn_warp 108; records 600 in ticks.bin (meta ticks.total 600, last record tick 600); records after the anchor 300 (first index 300)
- alignment run (exe): race anchor at tick 300, load length dn_warp 3; records 301 in ticks.bin (meta ticks.total 301, last record tick 301); records after the anchor 1 (first index 300)
- load-length offset declared: ref dn_warp 108 vs run dn_warp 3 = +105 clock frames inside the anchor tick; records are aligned on the anchor tick, not on the clock frame count
- records compared: 1, block 1024 B, 3245 blocks, 2304 raw words; tick counters aligned: True
- masks: C:\Users\maria\Desktop\Proyectos\Mashed\.worktrees\RACE-BIND-63\re\frida\warp_normalize.tsv,C:\Users\maria\Desktop\Proyectos\Mashed\.worktrees\RACE-BIND-63\re\frida\replay_masks.tsv (163 blocks wholly masked); ignore: none
- blocks differing at every record: 230; explained by mask / rule / PTR / IMGPTR dwords at tick 1 (both runs dumped): 1 ['0x603400']
- detorig_ticks.py verdict (NEW blocks): IDENTICAL-FOR-N 1 of 1
- **first divergent record 0** (tick 1)
- at record 0 (tick 1): 229 counted blocks differ, 66 raw words (non-PTR, unmasked)
- counted blocks differing at records 0..15: [229]

## Dumps
- ref tick 0: missing
- ref tick 1: OK (ckpt205.data.bin)
- run tick 0: missing
- run tick 1: OK (ckpt03.data.bin)

## Writers (watch.jsonl)
- no watch.jsonl in either run

## Re-run plan (missing evidence)
- ref (original): detorig.py --boot ... --ckpt-ticks 0,1
- run (exe): MASHED_REPLAY_TRACE_CKPT=0,1
- ref (original): detorig.py --boot ... --watch 0x5f3400 --watch-from install
- run (exe): MASHED_REPLAY_TRACE_WATCH=0x5f3400
