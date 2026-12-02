original window: records 0..564 of 564 (564 events); port window: records 11..575 of 576 (564 events), srand pins at [10, 575]
port srand calls (record, seed, caller): [(0, '12345678', '?InitSelfTest@?A0xb02fe1c4@@YAXXZ+2d7'), (9, '00000001', '?InitSelfTest@?A0xb02fe1c4@@YAXXZ+39f'), (10, '12345678', '?PinRngs@?A0xb02fe1c4@@YAXPBD@Z+25'), (575, '12345678', '?PinRngs@?A0xb02fe1c4@@YAXPBD@Z+25')]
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
| 00564310 | 00564de3 | 58 | 58 |
| 00564310 | 00565053 | 84 | 84 |
| 00564c80 | 00559d20 | 36 | 36 |
| 00564c80 | 0055ab7f | 24 | 24 |
| 005c229b | 0056431c | 202 | 202 |

ordered (callee, caller site) sequences: identical for the first 564 events (original 564, port 564)
  original events 560..570:
      560 00564310 <- 00565053 arg0 001afc24 tid 10328
      561 005c229b <- 0056431c arg0 0000001b tid 10328
      562 00564310 <- 00565053 arg0 001afc24 tid 10328
      563 005c229b <- 0056431c arg0 0000001d tid 10328
  port events 560..570:
      560 00564310 <- 00565053 arg0 0156fc14 tid 19976
      561 005c229b <- 0056431c arg0 0000001b tid 19976
      562 00564310 <- 00565053 arg0 0156fc14 tid 19976
      563 005c229b <- 0056431c arg0 0000001d tid 19976

rand-path subsequence: identical for the first 524 events (original 524, port 524)
  original events 520..530:
      520 00564310 <- 00565053 arg0 001afc24 tid 10328
      521 005c229b <- 0056431c arg0 0000001b tid 10328
      522 00564310 <- 00565053 arg0 001afc24 tid 10328
      523 005c229b <- 0056431c arg0 0000001d tid 10328
  port events 520..530:
      520 00564310 <- 00565053 arg0 0156fc14 tid 19976
      521 005c229b <- 0056431c arg0 0000001b tid 19976
      522 00564310 <- 00565053 arg0 0156fc14 tid 19976
      523 005c229b <- 0056431c arg0 0000001d tid 19976
