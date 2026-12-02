# First divergence: ref1 (original) vs RO_ROLOADRWCA-b2 (exe)

- **anchor-aligned compare** (--align-anchor): records after each side's race anchor, tick counters re-based on the anchor tick (tick 1 = the first race record)
- alignment ref (original): race anchor at tick 300, load length dn_warp 108; records 600 in ticks.bin (meta ticks.total 600, last record tick 600); records after the anchor 300 (first index 300)
- alignment run (exe): race anchor at tick 300, load length dn_warp 3; records 283 in ticks.bin (meta ticks.total 300, last record tick 283); records after the anchor 0 (first index 283)
- load-length offset declared: ref dn_warp 108 vs run dn_warp 3 = +105 clock frames inside the anchor tick; records are aligned on the anchor tick, not on the clock frame count
- records compared: 0, block 1024 B, 3245 blocks, 2304 raw words; tick counters aligned: True
- **no record to compare**: run has no record after the race anchor; IDENTICAL-FOR-N 0 of 0
