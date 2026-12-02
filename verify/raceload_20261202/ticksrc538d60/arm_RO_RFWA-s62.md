# RO_RFWA-s62 (RACE-TICK-SRC-00538D60): STOP REPORT, not a score (rule 29)

exe D:/MashedWT/RACE-TICK-SRC-00538D60_data/exes/ddk_head_b4eccb751.exe = object build of b4eccb751 (sha256 489e9255dec97c466a6f6056020b8137c121659cdd0cee0e04854f4a0ea59a66)
code_trap {'mode': 1, 'armed': True, 'off': False}  rc 1  selftest {'checks': 16647, 'fails': 0}
race {'kind': 'race', 'n': 3335, 'dn_warp': 3, 'tick': 300, 'frames_7f101c': 0, 'clk_7f0ff0': 50, 'clk_7f0ff4': 0, 'witness': []}
own-image data pages executable: no (StandaloneThunks_MapRange; L0 parent condition 3: yes until the MapRange page-protection fix merges, no after B16-GUARD-SECTION-CLASS)
stop/trap/AV lines: 2
  608: [ORIG_TOP] [REPLAY] race anchor at tick 300 (warp + 0), 1 input rows at anchor + 0
  610: [ORIG_TOP] PORT-TOP-06: first call of the bound race frame 0x004111c0 (arg 50)
  612: [RWC_CORE] AV at 00454A20 (exe+0x444A20) write 00454A20; eax 00000009 ecx 0ED9EAD8 edx 00000500 ebx 00000000 esi 00000001 edi 005F9A00 esp 0156FE40
  656: [code-trap] execute original 0x00454A20 slot 0x005F9A00 via "call [edi]" ret 000781C4 (ddk_head_b4eccb751.exe+0x681C4) esp 0156FE40; exit
race ticks completed: 0 (the stop is inside the first call of the bound race frame 0x004111c0)
full-run ref1 compare: fd_ref1_RO_RFWA-s62.md
anchor-aligned ref1 compare (--align-anchor): 0 of 0 records (no exe record after the anchor), fd_ref1_RO_RFWA-s62_aligned.md
full-run ref1 compare: IDENTICAL-FOR-N 16 of 300, first NEW block 0x67e800 at record 16, first divergent record 0 (tick 1)
_rand calls by the anchor: 202 (ref1 202): ddkcrt holdrand before 0xCEB0657A at the anchor pin = 202 LCG steps from 0x12345678 (rand_steps.py)
load length dn_warp 3 (ref1 108)
object build: IDENTICAL 2588/2733, DIFFERENT 93; B17 pad start 0x0042E2C0; [B16] MapRange: 15 own-image pages below the B17 pad left at their section protection, 0 disagree (log line 292); B16 thunks 3/3, MenuChromeShellA ready = YES
stop: code trap, execute original 0x00454A20 slot 0x005F9A00 via call [edi] (0x0045be90's record loop, record 1 +0), log line 656; preceded by the RWC_CORE AV line at 00454A20 (line 612). No +0x38 target is reached (the arm ends in the +0 loop).
