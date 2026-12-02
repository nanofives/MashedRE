# First divergence: ref1 (original) vs ref2 (original)

- **anchor-aligned compare** (--align-anchor): records after each side's race anchor, tick counters re-based on the anchor tick (tick 1 = the first race record)
- alignment ref (original): race anchor at tick 300, load length dn_warp 108; records 600 in ticks.bin (meta ticks.total 600, last record tick 600); records after the anchor 300 (first index 300)
- alignment run (original): race anchor at tick 300, load length dn_warp 108; records 600 in ticks.bin (meta ticks.total 600, last record tick 600); records after the anchor 300 (first index 300)
- load-length offset declared: ref dn_warp 108 vs run dn_warp 108 = +0 clock frames inside the anchor tick; records are aligned on the anchor tick, not on the clock frame count
- records compared: 300, block 1024 B, 3245 blocks, 2304 raw words; tick counters aligned: True
- masks: re/frida/warp_normalize.tsv,re/frida/replay_masks.tsv (163 blocks wholly masked); ignore: 0x00614400-0x00614800,0x00771800-0x00771c00
- blocks differing at every record: 7; explained by mask / rule / PTR / IMGPTR dwords at tick 1 (both runs dumped): 7 ['0x616000', '0x772c00', '0x7d4000', '0x7dc800', '0x7de000', '0x7e9400', '0x912000']
- detorig_ticks.py verdict (NEW blocks): IDENTICAL-FOR-N 300 of 300
- **no divergence**: every counted block and raw word is equal at all 300 records
