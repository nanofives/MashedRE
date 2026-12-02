# RO_RFWA-u1 (RACE-TICK-SRC-00538D60): STOP REPORT, not a score (rule 29)

exe D:/MashedWT/RACE-TICK-SRC-00538D60_data/exes/ddk_454a20_2.exe = object build of e6b1724cf (sha256 3604b725313face0624a54d9e2fbfdf027a1b407b2be2fc322b67afc3c544fbb)
code_trap {'mode': 1, 'armed': True, 'off': False}  rc 1  selftest {'checks': 16647, 'fails': 0}
race {'kind': 'race', 'n': 3335, 'dn_warp': 3, 'tick': 300, 'frames_7f101c': 0, 'clk_7f0ff0': 50, 'clk_7f0ff4': 0, 'witness': []}
own-image data pages executable: no (StandaloneThunks_MapRange; L0 parent condition 3: yes until the MapRange page-protection fix merges, no after B16-GUARD-SECTION-CLASS)
stop/trap/AV lines: 2
  608: [ORIG_TOP] [REPLAY] race anchor at tick 300 (warp + 0), 1 input rows at anchor + 0
  610: [ORIG_TOP] PORT-TOP-06: first call of the bound race frame 0x004111c0 (arg 50)
  612: [ORIG_TOP] rva 0x0045BA10: race-load stop (PORT-OT-RACE), call 1, callers 0x0045be90, return 000781DC, exits
  613: [ORIG_TOP] [OT_TIMER] STOP: the matched 0x00000000 called original 0x0045BA10 (DAT_006904e8 = 1, DAT_006904ec = 0); the exe has no body for it. Return address 000781DC
race ticks completed: 0 (the stop is inside the first call of the bound race frame 0x004111c0)
full-run ref1 compare: fd_ref1_RO_RFWA-u1.md
object build: IDENTICAL 2592/2739, DIFFERENT 93 (newly DIFFERENT vs b4eccb751: none); B17 pad 0x0042F2C0. Stop moved 0x00454a20 -> 0x0045ba10 (direct call in 0x0045be90's second loop; the record loop over 0x005f99c0 runs through all 9 records).
