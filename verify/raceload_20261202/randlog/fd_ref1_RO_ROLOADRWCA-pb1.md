# First divergence: ref1 (original) vs RO_ROLOADRWCA-pb1 (exe)

- records compared: 283, block 1024 B, 3245 blocks, 2304 raw words; tick counters aligned: True
- masks: re/frida/warp_normalize.tsv,re/frida/replay_masks.tsv (163 blocks wholly masked); ignore: 0x00614400-0x00614800,0x00771800-0x00771c00
- blocks differing at every record: 75; explained by mask / rule / PTR / IMGPTR dwords at tick 1 (both runs dumped): 2 ['0x603400', '0x7d7000']
- detorig_ticks.py verdict (NEW blocks): IDENTICAL-FOR-N 1 of 283, first NEW block 0x7f0c00 at record 1
- **first divergent record 0** (tick 1)
- at record 0 (tick 1): 75 counted blocks differ, 68 raw words (non-PTR, unmasked)
- counted blocks differing at records 0..15: [75, 76, 76, 76, 76, 75, 75, 75, 75, 75, 75, 75, 75, 75, 75, 75]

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
