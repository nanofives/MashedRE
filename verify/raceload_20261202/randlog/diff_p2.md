original window: records 0..564 of 564 (564 events); port window: records 11..633 of 634 (622 events), srand pins at [10, 633]
port srand calls (record, seed, caller): [(0, '12345678', '?InitSelfTest@?A0xb02fe1c4@@YAXXZ+2d7'), (9, '00000001', '?InitSelfTest@?A0xb02fe1c4@@YAXXZ+39f'), (10, '12345678', '?PinRngs@?A0xb02fe1c4@@YAXPBD@Z+25'), (633, '12345678', '?PinRngs@?A0xb02fe1c4@@YAXPBD@Z+25')]
port calls before the warp pin by callee: {'005c228e': 3, '005c229b': 8}

| callee | caller site | original | port |
|---|---|---|---|
| 0047d080 | 004801ce | 24 | 24 |
| 0047fad0 | 0041208b | 6 | 6 |
| 0047fad0 | 004120c0 | 6 | 6 |
| 0047fc40 | 0048067b | 1 | 1 |
| 0047ff70 | 004806be | 2 | 2 |
| 00480100 | 00480704 | 1 | 1 |
| 00559c40 | 0047fc14 | 12 | 12 |
| 00559c40 | 0047fdb4 | 15 | 15 |
| 00559c40 | 004800b6 | 9 | 9 |
| 0055ab30 | 0048026b | 24 | 24 |
| 00564310 | 00564d91 | 60 | 60 |
| 00564310 | 00564de3 | 58 | 72 **differs** |
| 00564310 | 00565053 | 84 | 99 **differs** |
| 00564c80 | 00559d20 | 36 | 36 |
| 00564c80 | 0055ab7f | 24 | 24 |
| 005c229b | 0056431c | 202 | 231 **differs** |

ordered (callee, caller site) sequences: identical for the first 133 events (original 564, port 622)
  original events 129..139:
      129 00564310 <- 00564de3 arg0 001afadc tid 10328
      130 005c229b <- 0056431c arg0 001afadc tid 10328
      131 00564310 <- 00564de3 arg0 001afadc tid 10328
      132 005c229b <- 0056431c arg0 001afadc tid 10328
      133 00559c40 <- 0047fdb4 arg0 0fb0baa0 tid 10328
      134 00564c80 <- 00559d20 arg0 0fb16790 tid 10328
      135 00564310 <- 00564d91 arg0 001afadc tid 10328
      136 005c229b <- 0056431c arg0 001afadc tid 10328
      137 00559c40 <- 0047fdb4 arg0 0fb0baa0 tid 10328
      138 00564c80 <- 00559d20 arg0 0fb16790 tid 10328
      139 00564310 <- 00564d91 arg0 001afadc tid 10328
  port events 129..139:
      129 00564310 <- 00564de3 arg0 0156facc tid 12392
      130 005c229b <- 0056431c arg0 0156facc tid 12392
      131 00564310 <- 00564de3 arg0 0156facc tid 12392
      132 005c229b <- 0056431c arg0 0156facc tid 12392
      133 00564310 <- 00565053 arg0 0156facc tid 12392
      134 005c229b <- 0056431c arg0 00000013 tid 12392
      135 00564310 <- 00565053 arg0 0156facc tid 12392
      136 005c229b <- 0056431c arg0 0000000a tid 12392
      137 00564310 <- 00565053 arg0 0156facc tid 12392
      138 005c229b <- 0056431c arg0 00000000 tid 12392
      139 00564310 <- 00565053 arg0 0156facc tid 12392

rand-path subsequence: identical for the first 130 events (original 524, port 582)
  original events 126..136:
      126 00564310 <- 00564de3 arg0 001afadc tid 10328
      127 005c229b <- 0056431c arg0 001afadc tid 10328
      128 00564310 <- 00564de3 arg0 001afadc tid 10328
      129 005c229b <- 0056431c arg0 001afadc tid 10328
      130 00559c40 <- 0047fdb4 arg0 0fb0baa0 tid 10328
      131 00564c80 <- 00559d20 arg0 0fb16790 tid 10328
      132 00564310 <- 00564d91 arg0 001afadc tid 10328
      133 005c229b <- 0056431c arg0 001afadc tid 10328
      134 00559c40 <- 0047fdb4 arg0 0fb0baa0 tid 10328
      135 00564c80 <- 00559d20 arg0 0fb16790 tid 10328
      136 00564310 <- 00564d91 arg0 001afadc tid 10328
  port events 126..136:
      126 00564310 <- 00564de3 arg0 0156facc tid 12392
      127 005c229b <- 0056431c arg0 0156facc tid 12392
      128 00564310 <- 00564de3 arg0 0156facc tid 12392
      129 005c229b <- 0056431c arg0 0156facc tid 12392
      130 00564310 <- 00565053 arg0 0156facc tid 12392
      131 005c229b <- 0056431c arg0 00000013 tid 12392
      132 00564310 <- 00565053 arg0 0156facc tid 12392
      133 005c229b <- 0056431c arg0 0000000a tid 12392
      134 00564310 <- 00565053 arg0 0156facc tid 12392
      135 005c229b <- 0056431c arg0 00000000 tid 12392
      136 00564310 <- 00565053 arg0 0156facc tid 12392
