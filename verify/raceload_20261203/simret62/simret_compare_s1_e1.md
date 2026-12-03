# Sim-return record compare: D:\MashedWT\REPLAY-SIMRETURN-COMPARE-62_data\orig\s1\simret (original) vs D:\MashedWT\REPLAY-SIMRETURN-COMPARE-62_data\arms\RO_RFWASR-e1\simret (exe)

- original simret: tick 300 N 3632; call site return 0x492d8a (inside 0x00492d30), arg0 50, calls entered after the anchor 1, phase byte 0x00771968 = 3
- exe simret: tick 300 N 3331; exe:PortTop_RaceFrame_004111c0 after PortTop_Bound_004111c0, wrapper return 0x15a7a = _Orig_00492d30+0x5a, arg0 50, phase 3
- N differs by scope (exe N = the knob's wrapped clock reads, detorig N = every main-thread clock call): compare with --n-ok
- code_trap (exe): {'mode': 1, 'armed': True, 'off': False}
- blocks: 3245 x 1024 B; fully masked (left out) 163; hash differs 387; differs and not fully masked 254
- raw words: 2304; differing 86 {'VALUE': 64, 'PTR': 6, 'IMGPTR': 8, 'MASK': 8}
- original dump ckpt200.data.bin re-hashed against its record: 0 block(s) differ
- exe dump ckpt00.data.bin re-hashed against its record: 0 block(s) differ
- divergent blocks explained (only MASK / PTR / IMGPTR dwords): 23; with VALUE dwords: 231
- record at the same tick: original index 299 (tick 300), exe index 299 (tick 300); blocks equal at that record on both sides 3039 of 3245
- blocks the sim call moved (record at that tick -> sim return): original 566, exe 366
- VALUE blocks **new at the sim return** (equal at the tick record, different at the return): 173; already different at the tick record: 58
- **first VALUE block new at the sim return: 0x0060cc00..0x0060d000**, first VALUE dword 0x0060cce8 original 0x00000000 exe 0x006d0000 (moved by the call: original True, exe True)
- **verdict: DIVERGENT**, first divergent block with a VALUE dword 0x0060cc00..0x0060d000, first VALUE dword 0x0060cce8 original 0x00000000 exe 0x006d0000

## Divergent blocks with VALUE dwords

| block | state at the tick record | moved by the call (orig / exe) | VALUE | PTR | IMGPTR | MASK | first VALUE dword (orig / exe) |
|---|---|---|---|---|---|---|---|
| 0x0060cc00 | new | True / True | 2 | 0 | 0 | 0 | 0x0060cce8: 0x00000000 / 0x006d0000 |
| 0x00616000 | already | True / False | 12 | 0 | 0 | 2 | 0x006160d8: 0x004a5d92 / 0x004ad1e0 |
| 0x00616400 | already | False / False | 16 | 0 | 1 | 1 | 0x00616408: 0x00773a08 / 0x00000000 |
| 0x00616800 | already | False / False | 1 | 0 | 0 | 0 | 0x00616b90: 0x00000002 / 0x00000001 |
| 0x00616c00 | already | False / False | 1 | 0 | 3 | 0 | 0x00616f84: 0x00000001 / 0x00000000 |
| 0x00618000 | already | True / False | 5 | 6 | 7 | 2 | 0x00618258: 0xbde7ff58 / 0xbe0b32cf |
| 0x00618400 | already | False / False | 2 | 12 | 16 | 12 | 0x00618744: 0x00000003 / 0x00000002 |
| 0x00636400 | already | False / False | 60 | 12 | 3 | 0 | 0x006365b8: 0x0fedb900 / 0x00000000 |
| 0x00636800 | already | True / True | 74 | 7 | 0 | 0 | 0x00636828: 0x0ff7f27c / 0x00000000 |
| 0x0063bc00 | already | True / True | 30 | 9 | 0 | 0 | 0x0063bd98: 0x049642d8 / 0x00000000 |
| 0x0063c000 | already | True / True | 29 | 0 | 0 | 0 | 0x0063c020: 0x3d4ccccd / 0x00000000 |
| 0x0063c400 | already | True / True | 32 | 0 | 0 | 0 | 0x0063c608: 0x0fedb4bc / 0x00000000 |
| 0x0063c800 | new | True / True | 36 | 77 | 0 | 0 | 0x0063c804: 0x00020003 / 0x00000000 |
| 0x0063cc00 | already | True / True | 85 | 0 | 0 | 0 | 0x0063cc14: 0x0fedb628 / 0x00000000 |
| 0x0063d000 | already | True / True | 100 | 0 | 0 | 0 | 0x0063d000: 0x0ff4a150 / 0x00000000 |
| 0x0063d400 | already | True / True | 153 | 8 | 0 | 0 | 0x0063d4a8: 0x0ff58018 / 0x00000000 |
| 0x0063d800 | already | True / False | 96 | 0 | 0 | 0 | 0x0063d800: 0x64412f73 / 0x00000000 |
| 0x0063dc00 | new | True / True | 165 | 0 | 0 | 0 | 0x0063dc10: 0x3e600d1b / 0x00000000 |
| 0x0063e000 | new | True / True | 116 | 0 | 0 | 0 | 0x0063e004: 0x15314598 / 0x00000000 |
| 0x0063e400 | already | True / True | 28 | 5 | 0 | 0 | 0x0063e414: 0x3e600d1b / 0x00000000 |
| 0x0063fc00 | new | True / False | 33 | 0 | 0 | 0 | 0x0063fc8c: 0x0063fb90 / 0x00000000 |
| 0x00640000 | new | True / False | 28 | 0 | 0 | 0 | 0x0064009c: 0x0063ffa0 / 0x00000000 |
| 0x00641000 | new | True / False | 11 | 0 | 0 | 0 | 0x006412e8: 0x0f6c8010 / 0x00000000 |
| 0x00642000 | new | True / False | 12 | 0 | 0 | 0 | 0x00642228: 0x0f6c8010 / 0x00000000 |
| 0x00643000 | new | True / False | 12 | 0 | 0 | 0 | 0x00643168: 0x0f6c8010 / 0x00000000 |
| 0x00644000 | new | True / True | 12 | 1 | 0 | 0 | 0x006440a8: 0x0f6c8010 / 0x00000000 |
| 0x0065d400 | new | True / True | 4 | 0 | 0 | 0 | 0x0065d4b0: 0x3e6362bf / 0x3e644948 |
| 0x00663400 | new | True / True | 62 | 0 | 0 | 0 | 0x00663670: 0x401150a0 / 0x00000000 |
| 0x00663800 | new | True / True | 147 | 0 | 0 | 0 | 0x00663800: 0xc1a7d658 / 0x00000000 |
| 0x00663c00 | new | True / True | 126 | 0 | 0 | 0 | 0x00663c00: 0xb95ca34b / 0xb95ca34a |
| 0x0067d800 | already | True / True | 14 | 9 | 0 | 0 | 0x0067d828: 0x00000000 / 0x000000ff |
| 0x0067dc00 | already | True / True | 10 | 0 | 0 | 0 | 0x0067dcb4: 0x69686576 / 0x63617274 |
| 0x0067e000 | already | True / True | 4 | 0 | 0 | 0 | 0x0067e1a8: 0x61766441 / 0x74786574 |
| 0x0067e400 | already | True / True | 4 | 0 | 0 | 0 | 0x0067e6a8: 0x72626564 / 0x2e796b73 |
| 0x0067e800 | already | True / True | 1 | 0 | 0 | 0 | 0x0067e9f8: 0x00000001 / 0x00000000 |
| 0x0067ec00 | already | False / False | 14 | 0 | 0 | 0 | 0x0067ed78: 0x005f6900 / 0x00000000 |
| 0x0067f000 | already | True / True | 1 | 2 | 0 | 0 | 0x0067f1ac: 0x3e99999a / 0x00000000 |
| 0x0068b800 | already | True / True | 3 | 27 | 0 | 0 | 0x0068bba4: 0x00000000 / 0x45454545 |
| 0x0068bc00 | already | False / False | 8 | 4 | 0 | 0 | 0x0068bc0c: 0x00000000 / 0xc8bababa |
| 0x0068ec00 | new | True / True | 2 | 0 | 0 | 0 | 0x0068ecd0: 0x00000000 / 0x006d0000 |
| 0x0068f800 | new | True / False | 1 | 128 | 0 | 0 | 0x0068fa94: 0x3f640869 / 0x19ff5618 |
| 0x0068fc00 | new | True / True | 2 | 43 | 0 | 2 | 0x0068fc8c: 0x3f800000 / 0x00000000 |
| 0x00690400 | new | True / True | 1 | 4 | 0 | 1 | 0x006904fc: 0x00000000 / 0x00000001 |
| 0x00692800 | already | False / True | 15 | 0 | 0 | 0 | 0x00692824: 0x0fd927e8 / 0x00000000 |
| 0x006bfc00 | new | True / True | 56 | 0 | 0 | 0 | 0x006bfd38: 0xc0b78057 / 0x00000000 |
| 0x006c1000 | new | True / True | 28 | 0 | 0 | 0 | 0x006c12b8: 0xc0b78057 / 0x00000000 |
| 0x006c1400 | new | True / True | 28 | 0 | 0 | 0 | 0x006c1410: 0x40c6ae3a / 0x00000000 |
| 0x006c3400 | new | True / True | 55 | 0 | 0 | 0 | 0x006c3670: 0xbf218fdf / 0xbebad302 |
| 0x006c3800 | new | True / True | 146 | 0 | 0 | 0 | 0x006c3800: 0xbed12997 / 0xbea31c87 |
| 0x006c3c00 | new | True / True | 18 | 0 | 0 | 0 | 0x006c3c00: 0xbf2be599 / 0xbf8eb608 |
| 0x006c7400 | new | True / True | 7 | 57 | 0 | 0 | 0x006c754c: 0x3f80005d / 0x3f80005c |
| 0x006c7800 | new | True / True | 3 | 15 | 0 | 0 | 0x006c7890: 0x3622d100 / 0x3622d101 |
| 0x006cb400 | new | True / True | 12 | 0 | 0 | 0 | 0x006cb68c: 0x00000000 / 0x4a4a4a81 |
| 0x006cb800 | new | True / True | 12 | 0 | 0 | 0 | 0x006cb80c: 0x00000000 / 0x4a4a4a81 |
| 0x006ce800 | already | False / False | 81 | 0 | 0 | 0 | 0x006ce8c4: 0x00000002 / 0x00000000 |
| 0x006cec00 | already | False / False | 84 | 0 | 0 | 0 | 0x006cecc4: 0x00613328 / 0x00000000 |
| 0x00720000 | already | False / False | 52 | 0 | 0 | 0 | 0x00720040: 0x0000080c / 0x00000000 |
| 0x00771800 | already | True / True | 3 | 14 | 1 | 1 | 0x00771984: 0x000249ee / 0x00021ef6 |
| 0x00771c00 | already | False / False | 1 | 1 | 0 | 0 | 0x00771e58: 0x00911fa0 / 0x00000000 |
| 0x00772c00 | already | False / False | 2 | 2 | 0 | 1 | 0x00772fbc: 0x00000000 / 0x01761000 |
| 0x00773000 | already | False / False | 30 | 1 | 0 | 0 | 0x00773078: 0x092dba40 / 0x00417658 |
| 0x00773400 | already | False / False | 3 | 0 | 0 | 0 | 0x00773408: 0x042da858 / 0x00000000 |
| 0x00773800 | already | False / False | 49 | 0 | 0 | 4 | 0x00773988: 0x00000003 / 0x00000000 |
| 0x00773c00 | already | False / False | 2 | 0 | 0 | 20 | 0x00773d48: 0x00000001 / 0x00000000 |
| 0x007d4000 | already | True / False | 3 | 18 | 0 | 2 | 0x007d40d0: 0x00000000 / 0xffffffff |
| 0x007d4400 | already | False / False | 1 | 15 | 2 | 1 | 0x007d45cc: 0x007dc838 / 0x0091213c |
| 0x007d5000 | already | True / False | 6 | 0 | 0 | 0 | 0x007d5168: 0x00000016 / 0x00000007 |
| 0x007d5400 | new | True / False | 5 | 0 | 0 | 0 | 0x007d54cc: 0x00000001 / 0x00000000 |
| 0x007d5800 | new | True / False | 7 | 0 | 0 | 0 | 0x007d5834: 0x00000000 / 0x00000001 |
| 0x007d6800 | new | True / False | 1 | 1 | 0 | 0 | 0x007d6b18: 0x00000002 / 0x00000001 |
| 0x007d6c00 | new | True / False | 1 | 3 | 0 | 0 | 0x007d6c14: 0x00000001 / 0x00000003 |
| 0x007d7000 | already | True / False | 2 | 26 | 0 | 11 | 0x007d709c: 0x000000e8 / 0x00000148 |
| 0x007dc400 | already | True / False | 6 | 19 | 0 | 26 | 0x007dc798: 0x007dc85c / 0x00000000 |
| 0x007dc800 | already | True / True | 8 | 3 | 0 | 32 | 0x007dc804: 0x007dc798 / 0x00000000 |
| 0x007e9400 | already | False / False | 2 | 0 | 1 | 7 | 0x007e95c4: 0x6279654b / 0x00000000 |
| 0x007f0c00 | new | True / True | 1 | 0 | 0 | 0 | 0x007f0ffc: 0x00030d40 / 0x0002e248 |
| 0x007f1000 | already | True / True | 9 | 0 | 0 | 0 | 0x007f1010: 0x42e4e0f8 / 0x42e0dfd8 |
| 0x00803000 | already | True / True | 1 | 1 | 0 | 0 | 0x00803344: 0x3f400000 / 0x00000000 |
| 0x00881400 | new | True / True | 40 | 0 | 0 | 0 | 0x00881630: 0x3e600d1b / 0x00000000 |
| 0x00881800 | new | True / True | 4 | 0 | 0 | 0 | 0x00881a44: 0x3f2d93d1 / 0x3ee8a2d2 |
| 0x00881c00 | new | True / True | 11 | 0 | 0 | 0 | 0x00881c1c: 0x4002f7c0 / 0x00000000 |
| 0x00882000 | new | True / True | 40 | 0 | 0 | 0 | 0x00882334: 0x3e600d1b / 0x00000000 |
| 0x00882400 | new | True / True | 1 | 0 | 0 | 0 | 0x00882748: 0x3f2d93d1 / 0x3ee8a2d2 |
| 0x00882800 | new | True / True | 14 | 0 | 0 | 0 | 0x00882860: 0x3fe8ce63 / 0x00000000 |
| 0x00883000 | new | True / True | 40 | 0 | 0 | 0 | 0x00883038: 0x3e600d1b / 0x00000000 |
| 0x00883400 | new | True / True | 12 | 0 | 0 | 0 | 0x0088344c: 0x3f2d93d1 / 0x3ee8a2d2 |
| 0x00883800 | new | True / True | 3 | 0 | 0 | 0 | 0x00883824: 0x3ff1c375 / 0x00000000 |
| 0x00883c00 | new | True / True | 40 | 0 | 0 | 0 | 0x00883d3c: 0x3e600d1b / 0x00000000 |
| 0x00884000 | new | True / True | 8 | 0 | 0 | 0 | 0x00884150: 0x3f2d93d1 / 0x3ee8a2d2 |
| 0x00884400 | new | True / True | 7 | 0 | 0 | 0 | 0x00884428: 0x4014c7d8 / 0x00000000 |
| 0x00898800 | already | True / False | 35 | 0 | 0 | 0 | 0x00898a20: 0x43a00000 / 0x42a00000 |
| 0x00898c00 | already | False / False | 39 | 0 | 0 | 0 | 0x00898c00: 0x43340000 / 0x00000000 |
| 0x00899000 | already | True / True | 11 | 20 | 0 | 0 | 0x0089900c: 0x00001000 / 0x00000000 |
| 0x008a9400 | already | True / True | 2 | 0 | 0 | 0 | 0x008a94a8: 0x049ab008 / 0x00000000 |
| 0x008aa000 | already | True / False | 24 | 2 | 0 | 1 | 0x008aa310: 0x0000001e / 0x00000000 |
| 0x008aa400 | already | False / False | 61 | 0 | 0 | 2 | 0x008aa400: 0x10101000 / 0x00000000 |
| 0x008ab400 | already | True / True | 24 | 0 | 0 | 0 | 0x008ab6c0: 0x00000200 / 0x00000000 |
| 0x008ab800 | already | True / False | 8 | 0 | 0 | 0 | 0x008ab800: 0x00000000 / 0x0000007a |
| 0x008ad800 | already | True / True | 17 | 0 | 0 | 148 | 0x008ad860: 0x00000004 / 0x00000000 |
| 0x008cd800 | already | True / True | 119 | 1 | 0 | 112 | 0x008cda24: 0x474e5089 / 0x13269901 |
| 0x008cdc00 | new | True / True | 256 | 0 | 0 | 0 | 0x008cdc00: 0x7841587c / 0xbf800000 |
| 0x008ce000 | new | True / True | 256 | 0 | 0 | 0 | 0x008ce000: 0xc771dc40 / 0xbf800000 |
| 0x008ce400 | new | True / True | 256 | 0 | 0 | 0 | 0x008ce400: 0x41981d3f / 0xbf800000 |
| 0x008ce800 | new | True / True | 256 | 0 | 0 | 0 | 0x008ce800: 0x7686251a / 0xbf800000 |
| 0x008cec00 | new | True / True | 256 | 0 | 0 | 0 | 0x008cec00: 0x3edc126d / 0xbf800000 |
| 0x008cf000 | new | True / True | 256 | 0 | 0 | 0 | 0x008cf000: 0x3727b642 / 0x00000000 |
| 0x008cf400 | new | True / True | 256 | 0 | 0 | 0 | 0x008cf400: 0xa59be184 / 0xbf800000 |
| 0x008cf800 | new | True / True | 256 | 0 | 0 | 0 | 0x008cf800: 0x115878c6 / 0x41700000 |
| 0x008cfc00 | new | True / True | 256 | 0 | 0 | 0 | 0x008cfc00: 0x3349aeec / 0xbf800000 |
| 0x008d0000 | new | True / True | 256 | 0 | 0 | 0 | 0x008d0000: 0x8f95d018 / 0xbf800000 |
| 0x008d0400 | new | True / True | 256 | 0 | 0 | 0 | 0x008d0400: 0x9d7f4803 / 0xbf800000 |
| 0x008d0800 | new | True / True | 256 | 0 | 0 | 0 | 0x008d0800: 0xe34539da / 0x00000000 |
| 0x008d0c00 | new | True / True | 256 | 0 | 0 | 0 | 0x008d0c00: 0x35132517 / 0xbf800000 |
| 0x008d1000 | new | True / True | 256 | 0 | 0 | 0 | 0x008d1000: 0x7fdfd6df / 0xbf800000 |
| 0x008d1400 | new | False / True | 256 | 0 | 0 | 0 | 0x008d1400: 0x00000000 / 0xbf800000 |
| 0x008d1800 | new | True / True | 256 | 0 | 0 | 0 | 0x008d1800: 0x00000000 / 0xbf800000 |
| 0x008d1c00 | new | True / True | 256 | 0 | 0 | 0 | 0x008d1c00: 0x7a3b5579 / 0xbf800000 |
| 0x008d2000 | new | True / True | 256 | 0 | 0 | 0 | 0x008d2000: 0x12b27216 / 0x00000000 |
| 0x008d2400 | new | True / True | 256 | 0 | 0 | 0 | 0x008d2400: 0xb6e0a6c7 / 0x40200000 |
| 0x008d2800 | new | True / True | 256 | 0 | 0 | 0 | 0x008d2800: 0x2f6956be / 0xbf800000 |
| 0x008d2c00 | new | True / True | 256 | 0 | 0 | 0 | 0x008d2c00: 0x2c53fe45 / 0xbf800000 |
| 0x008d3000 | new | True / True | 256 | 0 | 0 | 0 | 0x008d3000: 0x47f21061 / 0xbf800000 |
| 0x008d3400 | new | True / True | 256 | 0 | 0 | 0 | 0x008d3400: 0x07400386 / 0xbf800000 |
| 0x008d3800 | new | True / True | 256 | 0 | 0 | 0 | 0x008d3800: 0x41f367e3 / 0x00000000 |
| 0x008d3c00 | new | True / True | 256 | 0 | 0 | 0 | 0x008d3c00: 0xb82890b6 / 0xbf800000 |
| 0x008d4000 | new | True / True | 256 | 0 | 0 | 0 | 0x008d4000: 0x02403559 / 0xbf800000 |
| 0x008d4400 | new | True / True | 256 | 0 | 0 | 0 | 0x008d4400: 0x60ea100b / 0xbf800000 |
| 0x008d4800 | new | True / True | 256 | 0 | 0 | 0 | 0x008d4800: 0xa4ac093f / 0xbf800000 |
| 0x008d4c00 | new | True / True | 222 | 0 | 0 | 0 | 0x008d4c00: 0xa09a87be / 0xbf800000 |
| 0x008d5000 | new | True / True | 119 | 0 | 0 | 0 | 0x008d5224: 0x474e5089 / 0x13269901 |
| 0x008d5400 | new | True / True | 256 | 0 | 0 | 0 | 0x008d5400: 0x7b385274 / 0xbf800000 |
| 0x008d5800 | new | True / True | 256 | 0 | 0 | 0 | 0x008d5800: 0xd4dcdd74 / 0xbf800000 |
| 0x008d5c00 | new | True / True | 256 | 0 | 0 | 0 | 0x008d5c00: 0x61300413 / 0xbf800000 |
| 0x008d6000 | new | True / True | 256 | 0 | 0 | 0 | 0x008d6000: 0x5baee208 / 0xbf800000 |
| 0x008d6400 | new | True / True | 256 | 0 | 0 | 0 | 0x008d6400: 0x51ef37db / 0xbf800000 |
| 0x008d6800 | new | True / True | 256 | 0 | 0 | 0 | 0x008d6800: 0x0a3d3d3d / 0x00000000 |
| 0x008d6c00 | new | True / True | 256 | 0 | 0 | 0 | 0x008d6c00: 0x030302e3 / 0xbf800000 |
| 0x008d7000 | new | True / True | 256 | 0 | 0 | 0 | 0x008d7000: 0x17181c4e / 0x41700000 |
| 0x008d7400 | new | True / True | 256 | 0 | 0 | 0 | 0x008d7400: 0xc8ac0696 / 0xbf800000 |
| 0x008d7800 | new | True / True | 256 | 0 | 0 | 0 | 0x008d7800: 0xda5a5731 / 0xbf800000 |
| 0x008d7c00 | new | True / True | 229 | 0 | 0 | 0 | 0x008d7c00: 0xe3e3e7b1 / 0xbf800000 |
| 0x008d8000 | new | True / True | 119 | 0 | 0 | 0 | 0x008d8224: 0x474e5089 / 0x13269901 |
| 0x008d8400 | new | True / True | 256 | 0 | 0 | 0 | 0x008d8400: 0x74395478 / 0xbf800000 |
| 0x008d8800 | new | True / True | 256 | 0 | 0 | 0 | 0x008d8800: 0xabc7ba47 / 0xbf800000 |
| 0x008d8c00 | new | True / True | 256 | 0 | 0 | 0 | 0x008d8c00: 0xd200012f / 0xbf800000 |
| 0x008d9000 | new | True / True | 256 | 0 | 0 | 0 | 0x008d9000: 0x34e5c000 / 0xbf800000 |
| 0x008d9400 | new | True / True | 256 | 0 | 0 | 0 | 0x008d9400: 0xe702e6ec / 0xbf800000 |
| 0x008d9800 | new | True / True | 256 | 0 | 0 | 0 | 0x008d9800: 0x5ed7639b / 0x00000000 |
| 0x008d9c00 | new | True / True | 256 | 0 | 0 | 0 | 0x008d9c00: 0x61186400 / 0xbf800000 |
| 0x008da000 | new | True / True | 256 | 0 | 0 | 0 | 0x008da000: 0xddfcd9bd / 0xbf800000 |
| 0x008da400 | new | True / True | 256 | 0 | 0 | 0 | 0x008da400: 0xf573f028 / 0xbf800000 |
| 0x008da800 | new | True / True | 256 | 0 | 0 | 0 | 0x008da800: 0x3ddee149 / 0xbf800000 |
| 0x008dac00 | new | True / True | 256 | 0 | 0 | 0 | 0x008dac00: 0x13dbde22 / 0xbf800000 |
| 0x008db000 | new | True / True | 256 | 0 | 0 | 0 | 0x008db000: 0x09de000b / 0x00000000 |
| 0x008db400 | new | True / True | 256 | 0 | 0 | 0 | 0x008db400: 0x0b09cdb1 / 0xbf800000 |
| 0x008db800 | new | True / True | 256 | 0 | 0 | 0 | 0x008db800: 0x7d02120b / 0x41700000 |
| 0x008dbc00 | new | True / True | 256 | 0 | 0 | 0 | 0x008dbc00: 0x72365378 / 0xbf800000 |
| 0x008dc000 | new | True / True | 256 | 0 | 0 | 0 | 0x008dc000: 0x0b9bab7b / 0xbf800000 |
| 0x008dc400 | new | True / True | 256 | 0 | 0 | 0 | 0x008dc400: 0x29a997d1 / 0xbf800000 |
| 0x008dc800 | new | True / True | 256 | 0 | 0 | 0 | 0x008dc800: 0x2914bfa0 / 0x00000000 |
| 0x008dcc00 | new | True / True | 256 | 0 | 0 | 0 | 0x008dcc00: 0xa09f9a2d / 0xbf800000 |
| 0x008dd000 | new | True / True | 256 | 0 | 0 | 0 | 0x008dd000: 0x611708a4 / 0x41700000 |
| 0x008dd400 | new | True / True | 256 | 0 | 0 | 0 | 0x008dd400: 0x276bdff3 / 0xbf800000 |
| 0x008dd800 | new | True / True | 256 | 0 | 0 | 0 | 0x008dd800: 0xdf0edcec / 0xbf800000 |
| 0x008ddc00 | new | True / True | 256 | 0 | 0 | 0 | 0x008ddc00: 0x1afc48c0 / 0xbf800000 |
| 0x008de000 | new | True / True | 256 | 0 | 0 | 0 | 0x008de000: 0x28c93828 / 0x00000000 |
| 0x008de400 | new | True / True | 256 | 0 | 0 | 0 | 0x008de400: 0x80000920 / 0xbf800000 |
| 0x008de800 | new | True / True | 256 | 0 | 0 | 0 | 0x008de800: 0x87c3e1f4 / 0xbf800000 |
| 0x008dec00 | new | True / True | 256 | 0 | 0 | 0 | 0x008dec00: 0x8468da32 / 0xbf800000 |
| 0x008df000 | new | True / True | 256 | 0 | 0 | 0 | 0x008df000: 0x8e0937c2 / 0xbf800000 |
| 0x008df400 | new | True / True | 256 | 0 | 0 | 0 | 0x008df400: 0x7642587b / 0xbf800000 |
| 0x008df800 | new | True / True | 256 | 0 | 0 | 0 | 0x008df800: 0x1d4d1d69 / 0x00000000 |
| 0x008dfc00 | new | True / True | 256 | 0 | 0 | 0 | 0x008dfc00: 0x0e3e86ae / 0xbf800000 |
| 0x008e0000 | new | True / True | 256 | 0 | 0 | 0 | 0x008e0000: 0xe5b041ba / 0xbf800000 |
| 0x008e0400 | new | True / True | 256 | 0 | 0 | 0 | 0x008e0400: 0xfcea2294 / 0xbf800000 |
| 0x008e0800 | new | True / True | 256 | 0 | 0 | 0 | 0x008e0800: 0xda691993 / 0xbf800000 |
| 0x008e0c00 | new | True / True | 256 | 0 | 0 | 0 | 0x008e0c00: 0x340f3bd2 / 0xbf800000 |
| 0x008e1000 | new | True / True | 256 | 0 | 0 | 0 | 0x008e1000: 0x1b991fcb / 0x00000000 |
| 0x008e1400 | new | True / False | 256 | 0 | 0 | 0 | 0x008e1400: 0x1b1a365f / 0x00000000 |
| 0x008e1800 | new | True / False | 256 | 0 | 0 | 0 | 0x008e1800: 0x45c65b49 / 0x00000000 |
| 0x008e1c00 | new | True / False | 256 | 0 | 0 | 0 | 0x008e1c00: 0x48f47918 / 0x00000000 |
| 0x008e2000 | new | True / False | 256 | 0 | 0 | 0 | 0x008e2000: 0x715ebaff / 0x00000000 |
| 0x008e2400 | new | True / False | 75 | 0 | 0 | 0 | 0x008e2400: 0x67b35a57 / 0x00000000 |
| 0x008e2800 | new | True / False | 119 | 0 | 0 | 0 | 0x008e2a24: 0x474e5089 / 0x00000000 |
| 0x008e2c00 | new | True / False | 256 | 0 | 0 | 0 | 0x008e2c00: 0x4b243350 / 0x00000000 |
| 0x008e3000 | new | True / False | 256 | 0 | 0 | 0 | 0x008e3000: 0xea3d1f0d / 0x00000000 |
| 0x008e3400 | new | True / False | 256 | 0 | 0 | 0 | 0x008e3400: 0x6d697b5f / 0x00000000 |
| 0x008e3800 | new | True / False | 256 | 0 | 0 | 0 | 0x008e3800: 0xf4da83eb / 0x00000000 |
| 0x008e3c00 | new | True / False | 256 | 0 | 0 | 0 | 0x008e3c00: 0xf7eba191 / 0x00000000 |
| 0x008e4000 | new | True / False | 256 | 0 | 0 | 0 | 0x008e4000: 0xf21ed414 / 0x00000000 |
| 0x008e4400 | new | True / False | 256 | 0 | 0 | 0 | 0x008e4400: 0x147ec5c5 / 0x00000000 |
| 0x008e4800 | new | True / False | 256 | 0 | 0 | 0 | 0x008e4800: 0xa5a5a765 / 0x00000000 |
| 0x008e4c00 | new | True / False | 256 | 0 | 0 | 0 | 0x008e4c00: 0xe8d6d68d / 0x00000000 |
| 0x008e5000 | new | True / False | 256 | 0 | 0 | 0 | 0x008e5000: 0x762c2c5a / 0x00000000 |
| 0x008e5400 | new | True / False | 256 | 0 | 0 | 0 | 0x008e5400: 0x40f29d43 / 0x00000000 |
| 0x008e5800 | new | True / False | 256 | 0 | 0 | 0 | 0x008e5800: 0x73bc75fd / 0x00000000 |
| 0x008e5c00 | new | True / False | 256 | 0 | 0 | 0 | 0x008e5c00: 0x16acf829 / 0x00000000 |
| 0x008e6000 | new | True / False | 256 | 0 | 0 | 0 | 0x008e6000: 0x484e4445 / 0x00000000 |
| 0x008e6400 | new | True / False | 256 | 0 | 0 | 0 | 0x008e6400: 0x13d729a9 / 0x00000000 |
| 0x008e6800 | new | True / False | 156 | 0 | 0 | 0 | 0x008e6800: 0x2e9cbd86 / 0x00000000 |
| 0x008e6c00 | new | True / False | 256 | 0 | 0 | 0 | 0x008e6c00: 0x4a27354f / 0x00000000 |
| 0x008e7000 | new | True / False | 256 | 0 | 0 | 0 | 0x008e7000: 0xff1051d3 / 0x00000000 |
| 0x008e7400 | new | True / False | 256 | 0 | 0 | 0 | 0x008e7400: 0x9ab1a124 / 0x00000000 |
| 0x008e7800 | new | True / False | 256 | 0 | 0 | 0 | 0x008e7800: 0x256dcab6 / 0x00000000 |
| 0x008e7c00 | new | True / False | 256 | 0 | 0 | 0 | 0x008e7c00: 0xded624c2 / 0x00000000 |
| 0x008e8000 | new | True / False | 256 | 0 | 0 | 0 | 0x008e8000: 0x1c2aad8d / 0x00000000 |
| 0x008e8400 | new | True / False | 256 | 0 | 0 | 0 | 0x008e8400: 0x1c1e7f3d / 0x00000000 |
| 0x008e8800 | new | True / False | 256 | 0 | 0 | 0 | 0x008e8800: 0x5e164cec / 0x00000000 |
| 0x008e8c00 | new | True / False | 256 | 0 | 0 | 0 | 0x008e8c00: 0x79fb8b21 / 0x00000000 |
| 0x008e9000 | new | True / False | 256 | 0 | 0 | 0 | 0x008e9000: 0x622212c0 / 0x00000000 |
| 0x008e9400 | new | True / False | 256 | 0 | 0 | 0 | 0x008e9400: 0xe2de1ec9 / 0x00000000 |
| 0x008e9800 | new | True / False | 256 | 0 | 0 | 0 | 0x008e9800: 0x83c78beb / 0x00000000 |
| 0x008e9c00 | new | True / False | 256 | 0 | 0 | 0 | 0x008e9c00: 0x2576870b / 0x00000000 |
| 0x008ea000 | new | True / False | 256 | 0 | 0 | 0 | 0x008ea000: 0xc3659e10 / 0x00000000 |
| 0x008ea400 | new | True / False | 214 | 0 | 0 | 0 | 0x008ea400: 0x96b5ebe4 / 0x00000000 |
| 0x008ea800 | new | True / False | 119 | 0 | 0 | 0 | 0x008eaa24: 0x474e5089 / 0x00000000 |
| 0x008eac00 | new | True / False | 249 | 0 | 0 | 0 | 0x008eac00: 0x522b3a58 / 0x00000000 |
| 0x008eb000 | new | True / False | 256 | 0 | 0 | 0 | 0x008eb000: 0xfe4dc29e / 0x00000000 |
| 0x008eb400 | new | True / False | 256 | 0 | 0 | 0 | 0x008eb400: 0x63129e41 / 0x00000000 |
| 0x008eb800 | new | True / False | 256 | 0 | 0 | 0 | 0x008eb800: 0x0f24c7df / 0x00000000 |
| 0x008ebc00 | new | True / False | 256 | 0 | 0 | 0 | 0x008ebc00: 0x61f6e309 / 0x00000000 |
| 0x008ec000 | new | True / False | 256 | 0 | 0 | 0 | 0x008ec000: 0xcfcdf4f8 / 0x00000000 |
| 0x008ec400 | new | True / False | 256 | 0 | 0 | 0 | 0x008ec400: 0xf0a8222e / 0x00000000 |
| 0x008ec800 | new | True / False | 256 | 0 | 0 | 0 | 0x008ec800: 0x4d62c2ec / 0x00000000 |
| 0x008ecc00 | new | True / False | 256 | 0 | 0 | 0 | 0x008ecc00: 0x3ba03ebd / 0x00000000 |
| 0x008ed000 | new | True / False | 256 | 0 | 0 | 0 | 0x008ed000: 0xf363b000 / 0x00000000 |
| 0x008ed400 | new | True / False | 256 | 0 | 0 | 0 | 0x008ed400: 0xa147e6cc / 0x00000000 |
| 0x008ed800 | new | True / False | 137 | 1 | 0 | 0 | 0x008ed800: 0xf57bcdfd / 0x00000000 |
| 0x00911c00 | already | False / False | 4 | 1 | 0 | 0 | 0x00911f90: 0x00000017 / 0x00000016 |
| 0x00912000 | already | False / False | 3 | 1 | 24 | 1 | 0x009120e8: 0x00000017 / 0x00000016 |
| 0x00912800 | already | True / False | 22 | 8 | 0 | 0 | 0x00912b18: 0xbde7ff58 / 0xbe0b32cf |

## Blocks new at the sim return: VALUE dwords

| va | original | exe |
|---|---|---|
| 0x0060cce8 | 0x00000000 | 0x006d0000 |
| 0x0060ccec | 0x00000000 | 0x0ec14758 |
| 0x0063c804 | 0x00020003 | 0x00000000 |
| 0x0063c80c | 0x3f800000 | 0x00000000 |
| 0x0063c820 | 0x3f800000 | 0x00000000 |
| 0x0063c838 | 0x3f800000 | 0x00000000 |
| 0x0063c844 | 0x00020003 | 0x00000000 |
| 0x0063c84c | 0x3f800000 | 0x00000000 |
| 0x0063c860 | 0x3f800000 | 0x00000000 |
| 0x0063cb68 | 0x0ff0f300 | 0x00000000 |
| 0x0063cb6c | 0x0ff0f190 | 0x00000000 |
| 0x0063cb70 | 0x0ff0dee0 | 0x00000000 |
| 0x0063cb74 | 0x0ff0f248 | 0x00000000 |
| 0x0063cb78 | 0x0ff0df98 | 0x00000000 |
| 0x0063cb7c | 0x0ff0f0d8 | 0x00000000 |
| 0x0063cb80 | 0x0ff0f020 | 0x00000000 |
| 0x0063cb84 | 0x0ff0ef68 | 0x00000000 |
| 0x0063cb88 | 0x0ff0eeb0 | 0x00000000 |
| 0x0063cb8c | 0x0ff0edf8 | 0x00000000 |
| 0x0063cb90 | 0x0ff0ed40 | 0x00000000 |
| 0x0063cb94 | 0x0ff0ec88 | 0x00000000 |
| 0x0063cb98 | 0x0ff0ebd0 | 0x00000000 |
| 0x0063cb9c | 0x0ff0eb18 | 0x00000000 |
| 0x0063cba0 | 0x0ff0ea60 | 0x00000000 |
| 0x0063cba4 | 0x0ff0e9a8 | 0x00000000 |
| 0x0063cba8 | 0x0ff0e8f0 | 0x00000000 |
| 0x0063cbc0 | 0x0ff0e838 | 0x00000000 |
| 0x0063cbc4 | 0x0ff0e780 | 0x00000000 |
| 0x0063cbc8 | 0x0ff0e6c8 | 0x00000000 |
| 0x0063cbcc | 0x0ff0e610 | 0x00000000 |
| 0x0063cbd0 | 0x0ff0e558 | 0x00000000 |
| 0x0063cbd4 | 0x0ff0e4a0 | 0x00000000 |
| 0x0063cbd8 | 0x0ff0e3e8 | 0x00000000 |
| 0x0063cbdc | 0x0ff0e330 | 0x00000000 |
| 0x0063cbe0 | 0x0ff0e278 | 0x00000000 |
| 0x0063cbe4 | 0x0ff0e1c0 | 0x00000000 |
| 0x0063cbe8 | 0x0ff0e108 | 0x00000000 |
| 0x0063cbec | 0x0ff0e050 | 0x00000000 |
| 0x0063dc10 | 0x3e600d1b | 0x00000000 |
| 0x0063dc14 | 0x3e9e00d2 | 0x00000000 |
| 0x0063dc18 | 0x3ee85879 | 0x00000000 |
| 0x0063dc1c | 0xbe600d1b | 0x00000000 |
| 0x0063dc20 | 0x3d1930be | 0x00000000 |
| 0x0063dc24 | 0xbf05f6fd | 0x00000000 |
| 0x0063dc2c | 0x3e20ebee | 0x00000000 |
| 0x0063dc30 | 0xbd24a8c4 | 0x00000000 |
| 0x0063dc34 | 0x3f088c2d | 0x00000000 |
| 0x0063dc3c | 0x3e20ebee | 0x00000000 |
| 0x0063dc40 | 0xbd24a8c4 | 0x00000000 |
| 0x0063dc44 | 0x3f088c2d | 0x00000000 |
| 0x0063dc48 | 0x005f3ac0 | 0x00000000 |
| 0x0063dc4c | 0x0ff80594 | 0x00000000 |
| 0x0063dc50 | 0x00000047 | 0x00000000 |
| 0x0063dc54 | 0x3f800000 | 0x00000000 |
| 0x0063dc58 | 0x0f6c9b70 | 0x00000000 |
| 0x0063dc5c | 0x0ff31b78 | 0x00000000 |
| 0x0063dc74 | 0x0000000e | 0x00000008 |
| 0x0063dc80 | 0x0ff6ba44 | 0x00000000 |
| 0x0063dc84 | 0x0ff31fb0 | 0x00000000 |
| 0x0063dc88 | 0x0f6c8010 | 0x00000000 |
| 0x0063dc8c | 0x153135c8 | 0x00000000 |
| 0x0063dc90 | 0x15313510 | 0x00000000 |
| 0x0063dc94 | 0x15313680 | 0x00000000 |
| 0x0063dc98 | 0x15313738 | 0x00000000 |
| 0x0063dc9c | 0x153130c0 | 0x00000000 |
| 0x0063dca0 | 0x15313008 | 0x00000000 |
| 0x0063dca4 | 0x15312f50 | 0x00000000 |
| 0x0063dca8 | 0x15312e98 | 0x00000000 |
| 0x0063dcac | 0x152732e0 | 0x00000000 |
| 0x0063dcb0 | 0x15273228 | 0x00000000 |
| 0x0063dcb4 | 0x15273170 | 0x00000000 |
| 0x0063dcb8 | 0x152730b8 | 0x00000000 |
| 0x0063dcbc | 0x15273000 | 0x00000000 |
| 0x0063dcc0 | 0x15272f48 | 0x00000000 |
| 0x0063dcc4 | 0x15272e90 | 0x00000000 |
| 0x0063dcc8 | 0x15272dd8 | 0x00000000 |
| 0x0063dccc | 0x15272d20 | 0x00000000 |
| 0x0063dcd0 | 0x15270c10 | 0x00000000 |
| 0x0063dcd4 | 0x153137f0 | 0x00000000 |
| 0x0063dcd8 | 0x15313178 | 0x00000000 |
| 0x0063dcdc | 0x15272c68 | 0x00000000 |
| 0x0063dce0 | 0x15270aa0 | 0x00000000 |
| 0x0063dce4 | 0x15271c98 | 0x00000000 |
| 0x0063dcec | 0x15270b58 | 0x00000000 |
| 0x0063dcf0 | 0x15272258 | 0x00000000 |
| 0x0063dcf4 | 0x152721a0 | 0x00000000 |
| 0x0063dcf8 | 0x152720e8 | 0x00000000 |
| 0x0063dcfc | 0x15272030 | 0x00000000 |
| 0x0063dd00 | 0x15271be0 | 0x00000000 |
| 0x0063dd04 | 0x152719b8 | 0x00000000 |
| 0x0063dd08 | 0x15271a70 | 0x00000000 |
| 0x0063dd0c | 0x15271b28 | 0x00000000 |
| 0x0063dd10 | 0x15313458 | 0x00000000 |
| 0x0063dd14 | 0x153133a0 | 0x00000000 |
| 0x0063dd18 | 0x153132e8 | 0x00000000 |
| 0x0063dd1c | 0x15313230 | 0x00000000 |
| 0x0063dd20 | 0x15272bb0 | 0x00000000 |
| 0x0063dd24 | 0x15272af8 | 0x00000000 |
| 0x0063dd28 | 0x15272a40 | 0x00000000 |
| 0x0063dd2c | 0x15272988 | 0x00000000 |
| 0x0063dd30 | 0x152728d0 | 0x00000000 |
| 0x0063dd34 | 0x15272818 | 0x00000000 |
| 0x0063dd38 | 0x15272760 | 0x00000000 |
| 0x0063dd3c | 0x152726a8 | 0x00000000 |
| 0x0063dd40 | 0x152725f0 | 0x00000000 |
| 0x0063dd44 | 0x15272538 | 0x00000000 |
| 0x0063dd48 | 0x15272480 | 0x00000000 |
| 0x0063dd4c | 0x152723c8 | 0x00000000 |
| 0x0063dd50 | 0x15272310 | 0x00000000 |
| 0x0063dd58 | 0x15271790 | 0x00000000 |
| 0x0063dd5c | 0x152716d8 | 0x00000000 |
| 0x0063dd60 | 0x15271900 | 0x00000000 |
| 0x0063dd64 | 0x15271848 | 0x00000000 |
| 0x0063dd68 | 0x15271d50 | 0x00000000 |
| 0x0063dd6c | 0x15271e08 | 0x00000000 |
| 0x0063dd70 | 0x15271ec0 | 0x00000000 |
| 0x0063dd74 | 0x15271f78 | 0x00000000 |
| 0x0063dd78 | 0x152714b0 | 0x00000000 |
| 0x0063dd7c | 0x15271568 | 0x00000000 |
| 0x0063dd80 | 0x15271620 | 0x00000000 |
| 0x0063dd84 | 0x152713f8 | 0x00000000 |
| 0x0063ddcc | 0x15271340 | 0x00000000 |
| 0x0063ddd0 | 0x15271288 | 0x00000000 |
| 0x0063ddd4 | 0x152711d0 | 0x00000000 |
| 0x0063ddf4 | 0x15271118 | 0x00000000 |
| 0x0063ddf8 | 0x15271060 | 0x00000000 |
| 0x0063ddfc | 0x15270fa8 | 0x00000000 |
| 0x0063de1c | 0x15270cc8 | 0x00000000 |
| 0x0063de20 | 0x15270d80 | 0x00000000 |
| 0x0063de24 | 0x15270e38 | 0x00000000 |
| 0x0063de28 | 0x15270ef0 | 0x00000000 |
| 0x0063debc | 0x3e600d1b | 0x00000000 |
| 0x0063dec0 | 0x3e9e00d2 | 0x00000000 |
| 0x0063dec4 | 0x3ee85879 | 0x00000000 |
| 0x0063dec8 | 0xbe600d1b | 0x00000000 |
| 0x0063decc | 0x3d1930be | 0x00000000 |
| 0x0063ded0 | 0xbf05f6fd | 0x00000000 |
| 0x0063ded8 | 0x3e20ebee | 0x00000000 |
| 0x0063dedc | 0xbd24a8c4 | 0x00000000 |
| 0x0063dee0 | 0x3f088c2d | 0x00000000 |
| 0x0063dee8 | 0x3e20ebee | 0x00000000 |
| 0x0063deec | 0xbd24a8c4 | 0x00000000 |
| 0x0063def0 | 0x3f088c2d | 0x00000000 |
| 0x0063def4 | 0x005f3ac0 | 0x00000000 |
| 0x0063def8 | 0x0ff805c8 | 0x00000000 |
| 0x0063defc | 0x00000047 | 0x00000000 |
| 0x0063df00 | 0x3f800000 | 0x00000000 |
| 0x0063df04 | 0x0f6c9b70 | 0x00000000 |
| 0x0063df08 | 0x0ff31c2c | 0x00000000 |
| 0x0063df1c | 0x00000001 | 0x00000000 |
| 0x0063df20 | 0x0000000e | 0x00000008 |
| 0x0063df2c | 0x0ff6ba44 | 0x00000000 |
| 0x0063df30 | 0x0ff31fb0 | 0x00000000 |
| 0x0063df34 | 0x0f6c8010 | 0x00000000 |
| 0x0063df38 | 0x153168d0 | 0x00000000 |
| 0x0063df3c | 0x15316818 | 0x00000000 |
| 0x0063df40 | 0x15316988 | 0x00000000 |
| 0x0063df44 | 0x15316a40 | 0x00000000 |
| 0x0063df48 | 0x153163c8 | 0x00000000 |
| 0x0063df4c | 0x15316310 | 0x00000000 |
| 0x0063df50 | 0x15316258 | 0x00000000 |
| 0x0063df54 | 0x153161a0 | 0x00000000 |
| 0x0063df58 | 0x153160e8 | 0x00000000 |
| 0x0063df5c | 0x15316030 | 0x00000000 |
| 0x0063df60 | 0x15315f78 | 0x00000000 |
| 0x0063df64 | 0x15315ec0 | 0x00000000 |
| 0x0063df68 | 0x15315e08 | 0x00000000 |
| 0x0063df6c | 0x15315d50 | 0x00000000 |
| 0x0063df70 | 0x15315c98 | 0x00000000 |
| 0x0063df74 | 0x15315be0 | 0x00000000 |
| 0x0063df78 | 0x15315b28 | 0x00000000 |
| 0x0063df7c | 0x15313a18 | 0x00000000 |
| 0x0063df80 | 0x15316af8 | 0x00000000 |
| 0x0063df84 | 0x15316480 | 0x00000000 |
| 0x0063df88 | 0x15315a70 | 0x00000000 |
| 0x0063df8c | 0x153138a8 | 0x00000000 |
| 0x0063df90 | 0x15314aa0 | 0x00000000 |
| 0x0063df98 | 0x15313960 | 0x00000000 |
| 0x0063df9c | 0x15315060 | 0x00000000 |
| 0x0063dfa0 | 0x15314fa8 | 0x00000000 |
| 0x0063dfa4 | 0x15314ef0 | 0x00000000 |
| 0x0063dfa8 | 0x15314e38 | 0x00000000 |
| 0x0063dfac | 0x153149e8 | 0x00000000 |
| 0x0063dfb0 | 0x153147c0 | 0x00000000 |
| 0x0063dfb4 | 0x15314878 | 0x00000000 |
| 0x0063dfb8 | 0x15314930 | 0x00000000 |
| 0x0063dfbc | 0x15316760 | 0x00000000 |
| 0x0063dfc0 | 0x153166a8 | 0x00000000 |
| 0x0063dfc4 | 0x153165f0 | 0x00000000 |
| 0x0063dfc8 | 0x15316538 | 0x00000000 |
| 0x0063dfcc | 0x153159b8 | 0x00000000 |
| 0x0063dfd0 | 0x15315900 | 0x00000000 |
| 0x0063dfd4 | 0x15315848 | 0x00000000 |
| 0x0063dfd8 | 0x15315790 | 0x00000000 |
| 0x0063dfdc | 0x153156d8 | 0x00000000 |
| 0x0063dfe0 | 0x15315620 | 0x00000000 |
| 0x0063dfe4 | 0x15315568 | 0x00000000 |
| 0x0063dfe8 | 0x153154b0 | 0x00000000 |
| 0x0063dfec | 0x153153f8 | 0x00000000 |
| 0x0063dff0 | 0x15315340 | 0x00000000 |

## Raw-word differences (VALUE only)

- 0x00618258 original 0xbde7ff58 exe 0xbe0b32cf
- 0x0061826c original 0x3de7ff58 exe 0x3e0b32cf
- 0x00618288 original 0xbd323e20 exe 0xffffffff
- 0x0061828c original 0xbefb2267 exe 0xffffffff
- 0x00618290 original 0x00000000 exe 0xffffffff
- 0x00773988 original 0x00000003 exe 0x00000000
- 0x0077399c original 0x00000002 exe 0x00000000
- 0x007739a0 original 0x000023f0 exe 0x00000000
- 0x007739a4 original 0x00000602 exe 0x00000000
- 0x007739a8 original 0x00000006 exe 0x00000000
- 0x007739ac original 0x00000002 exe 0x00000000
- 0x007739bc original 0x042d1f78 exe 0x00000000
- 0x00773a08 original 0xffffffff exe 0x00000000
- 0x00773a0c original 0xffffffff exe 0x00000000
- 0x00773a1c original 0x00000fa0 exe 0x00000000
- 0x00773a20 original 0xffffffff exe 0x00000000
- 0x00773a24 original 0xffffffff exe 0x00000000
- 0x00773a34 original 0x00000fa0 exe 0x00000000
- 0x00773a38 original 0xffffffff exe 0x00000000
- 0x00773a3c original 0xffffffff exe 0x00000000
- 0x00773a4c original 0x00000fa0 exe 0x00000000
- 0x00773a50 original 0xffffffff exe 0x00000000
- 0x00773a54 original 0xffffffff exe 0x00000000
- 0x00773a64 original 0x00000fa0 exe 0x00000000
- 0x00773a68 original 0xffffffff exe 0x00000000
- 0x00773a6c original 0xffffffff exe 0x00000000
- 0x00773a7c original 0x00000fa0 exe 0x00000000
- 0x00773a80 original 0xffffffff exe 0x00000000
- 0x00773a84 original 0xffffffff exe 0x00000000
- 0x00773a94 original 0x00000fa0 exe 0x00000000
- 0x00773a98 original 0xffffffff exe 0x00000000
- 0x00773a9c original 0xffffffff exe 0x00000000
- 0x00773aac original 0x00000fa0 exe 0x00000000
- 0x00773ab0 original 0xffffffff exe 0x00000000
- 0x00773ab4 original 0xffffffff exe 0x00000000
- 0x00773ac4 original 0x00000fa0 exe 0x00000000
- 0x00773ac8 original 0xffffffff exe 0x00000000
- 0x00773acc original 0xffffffff exe 0x00000000
- 0x00773adc original 0x00000fa0 exe 0x00000000
- 0x00773ae0 original 0xffffffff exe 0x00000000
- 0x00773ae4 original 0xffffffff exe 0x00000000
- 0x00773af4 original 0x00000fa0 exe 0x00000000
- 0x00773af8 original 0xffffffff exe 0x00000000
- 0x00773afc original 0xffffffff exe 0x00000000
- 0x00773b0c original 0x00000fa0 exe 0x00000000
- 0x00773b10 original 0xffffffff exe 0x00000000
- 0x00773b14 original 0xffffffff exe 0x00000000
- 0x00773b24 original 0x00000fa0 exe 0x00000000
- 0x00773b28 original 0xffffffff exe 0x00000000
- 0x00773b2c original 0xffffffff exe 0x00000000
- 0x00773b3c original 0x00000fa0 exe 0x00000000
- 0x00773b40 original 0xffffffff exe 0x00000000
- 0x00773b44 original 0xffffffff exe 0x00000000
- 0x00773b54 original 0x00000fa0 exe 0x00000000
- 0x007f0ffc original 0x00030d40 exe 0x0002e248
- 0x007f1010 original 0x42e4e0f8 exe 0x42e0dfd8
- 0x007f1030 original 0x142741d5 exe 0x141af759
- 0x007f10a8 original 0x00000001 exe 0x00000000
- 0x007f10f4 original 0x00000001 exe 0x00000000
- 0x007f1140 original 0x00000001 exe 0x00000000
- 0x007f118c original 0x00000001 exe 0x00000000
- 0x007f11d8 original 0x00000001 exe 0x00000000
- 0x007f1224 original 0x00000001 exe 0x00000000
- 0x007f1270 original 0x00000001 exe 0x00000000
