# First divergence: ref1 (original) vs RO_ROLOADRWCAQLATW-w2 (exe)

- records compared: 283, block 1024 B, 3245 blocks, 2304 raw words; tick counters aligned: True
- masks: re/frida/warp_normalize.tsv,re/frida/replay_masks.tsv (163 blocks wholly masked); ignore: 0x00614400-0x00614800,0x00771800-0x00771c00
- blocks differing at every record: 72; explained by mask / rule / PTR / IMGPTR dwords at tick 1 (both runs dumped): 17 ['0x5f3400', '0x5f9800', '0x618800', '0x623c00', '0x624000', '0x632800', '0x632c00', '0x634400']
- detorig_ticks.py verdict (NEW blocks): IDENTICAL-FOR-N 16 of 283, first NEW block 0x67e800 at record 16
- **first divergent record 0** (tick 1)
- at record 0 (tick 1): 58 counted blocks differ, 68 raw words (non-PTR, unmasked)
- counted blocks differing at records 0..15: [58, 58, 58, 58, 58, 57, 57, 57, 57, 57, 57, 57, 57, 57, 57, 57]

## Dumps
- ref tick 0: no-record (tick 0) (ckpt200.data.bin)
- ref tick 1: OK (ckpt201.data.bin)
- run tick 0: missing
- run tick 1: OK (ckpt00.data.bin)

## Writers (watch.jsonl)
- no watch.jsonl in either run
- run:0x7f0ffc: 0 hits, 0 in the frame tick 0 -> 1 (tick == 0); last writer none at or before that frame
- run:0x7f1030: 0 hits, 0 in the frame tick 0 -> 1 (tick == 0); last writer none at or before that frame

## Re-run plan (missing evidence)
- ref (original): detorig.py --boot ... --ckpt-ticks 0,1
- run (exe): MASHED_REPLAY_TRACE_CKPT=0,1
- ref (original): detorig.py --boot ... --watch 0x616000 --watch-from install
- run (exe): MASHED_REPLAY_TRACE_WATCH=0x616000
