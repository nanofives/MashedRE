# RO_RFWA-s63 (RACE-TICK-SRC-00538D60): STOP REPORT, not a score (rule 29)

exe D:/MashedWT/RACE-TICK-SRC-00538D60_data/exes/ddk_head_5696ba4e7.exe = object build of 5696ba4e7 (sha256 2b9e932039e888072e5b7bce170b0aae4f510ee9a4f3df4cdf93f51d8d14d862)
code_trap {'mode': 1, 'armed': True, 'off': False}  rc 1  selftest {'checks': 16647, 'fails': 0}
race {'kind': 'race', 'n': 3335, 'dn_warp': 3, 'tick': 300, 'frames_7f101c': 0, 'clk_7f0ff0': 50, 'clk_7f0ff4': 0, 'witness': []}
own-image data pages executable: no (StandaloneThunks_MapRange; L0 parent condition 3: yes until the MapRange page-protection fix merges, no after B16-GUARD-SECTION-CLASS)
stop/trap/AV lines: 2
  608: [ORIG_TOP] [REPLAY] race anchor at tick 300 (warp + 0), 1 input rows at anchor + 0
  610: [ORIG_TOP] PORT-TOP-06: first call of the bound race frame 0x004111c0 (arg 50)
  612: [ORIG_TOP] rva 0x0045BA10: race-load stop (PORT-OT-RACE), call 1, callers 0x0045be90, return 000781DC, exits
  613: [ORIG_TOP] [OT_TIMER] STOP: the matched 0x00000000 called original 0x0045BA10 (DAT_006904e8 = 1, DAT_006904ec = 0); the exe has no body for it. Return address 000781DC
race ticks completed: 0 (the stop is inside the first call of the bound race frame 0x004111c0)
full-run ref1 compare: fd_ref1_RO_RFWA-s63.md
anchor-aligned ref1 compare (--align-anchor): 0 of 0 records (no exe record after the anchor), fd_ref1_RO_RFWA-s63_aligned.md
full-run ref1 compare: IDENTICAL-FOR-N 16 of 300 (fd_ref1_RO_RFWA-s63.md)
_rand calls by the anchor: 202 (ref1 202): ddkcrt holdrand before 0xCEB0657A at the anchor pin
load length dn_warp 3 (ref1 108)
object build: IDENTICAL 2597/2744, DIFFERENT 93; B17 pad start 0x0042F300
stop: race-load stop 0x0045BA10 (caller 0x0045be90), log lines 612-613; the record loop over 0x005f99c0 runs through
