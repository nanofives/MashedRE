not met: phase A (allowed set as data, writers, compare tool, offline repeat and plant tests) is done; phase B (at least 3 controls per verdict on the new refs, re-judge of the run-62 replay PROVISIONAL binds) waits for REF-REFRESH-ON-NEW-BOARD's new ref1 / ref2.

Parent conditions (L0 relay, 2026-12-03 after the 12:41 reboot); no verdict uses the set until all three hold:
- Condition 1 (every range justified by measured control-vs-control variance or a named per-boot / per-path writer): MET, section 0.
  The IOBUF entry is out of the active set (see condition 2); every active range has its justification there.
- Condition 2 (neighbour word on both sides of each range caught): MET. Checkpoint path: plant_allowed.txt, 26 of 26 neighbours
  DIVERGED in their block, entry words IDENTICAL. Raw path (RAW_NEW, base p4 vs p5): plant_raw.txt, 26 of 26 neighbours DIVERGED,
  5 of 5 entries IDENTICAL. IOBUF-7DCE08 made inactive (commented in the file): its neighbours 0x007dce04 / 0x007dd400 lie inside
  MASK:audio (warp_normalize.tsv:36), so no plant can catch them through this set; it changed no verdict.
- Condition 3 (re-judge against the new refs and the old refs, both columns): NOT MET yet, the new refs have not landed. Section 6.

state: (2026-12-03 13:00 local, claude3, Opus 5.5 high, boot of 12:41) branch orch/ORACLE-ALLOWED-SET-62, worktree
D:\MashedWT\ORACLE-ALLOWED-SET-62 (locked). Row root D:\MashedWT\ORACLE-ALLOWED-SET-62_root (robocopy of the refs' root
RO-REF-FIXED-LOAD_root, MASHED.exe sha256 equal); data D:\MashedWT\ORACLE-ALLOWED-SET-62_data. Arm script
verify/oracle_allowed_20261203/run_orig.py (ref1 recipe, RAW_NEW). In flight: watch run wa (0x00911f80, 0x00912b34, from install,
stack 16); bodies_phaseB.json (33 bodies) being linked. Next: watch run wb (0x00912bb4, 0x0068bcec), 3 controls + 33 body runs on this
boot, the 0x005ab090 write-log run, then both columns once L0 forwards the new ref paths. frida-* folders before the first harness
run: 78 (D:/MashedWT/ORACLE-ALLOWED-SET-62_data/frida_before.txt).

## 0. Justification per active range (parent condition 1)

| entry | range | justification | kind |
|---|---|---|---|
| BOOT-EXEPATH | 0x00773c40..0x00773d43 | named per-path writer: GetModuleFileNameA at 0x004abeb0 fills the 0x104-byte buffer 0x00773c40 (esi at 0x004abea9) with the install path, which carries the root folder name; measured: 0x00773c4c..0x00773c80 differ in every control vs ref1 / ref2 (ORACLE_REPEATABILITY.md s2), root-dependent, not run-dependent | per-path writer |
| BOOT-K32PTR | 0x00773d60 | named per-boot writer: 0x004ae2d8 stores the GetProcAddress result (a kernel32 address, fixed per machine boot); measured: changed at the 2026-11-12 and 2026-12-01 reboots (RESULT_RO-CONTROL-DRIFT, RESULT_RACE-LOAD-STOP-00574920.md:91), and 75d8e8c0 (refs) vs 74b3e8c0 (controls) | per-boot writer |
| BOARD-MODECOUNT | 0x00911f80 | named writer, per game start (follows the display attached when the game starts, L0 2026-12-03): FUN_004c7a70 sums the eax of [0x007d4108] vtable +0x18 over 3 formats (stores 0x004c7eb4/0x004c7ee5 or 0x004c8070/0x004c80a1); measured: 0x2b4 on the old board (ref1, ref2, p1..p3 vs old refs), 0x302 on this board in every control (ORACLE_REPEATABILITY.md s2; REF-REFRESH pre_strict_pairs.tsv) | per game start, follows the attached display |
| PAD-68BC | 0x0068bc0c, 0x0068bc1c, 0x0068bcec, 0x0068bcfc | measured control-vs-control variance: 0x0068bcec / 0x0068bcfc differ between no-body controls d2 and the 9 others (ORACLE_REPEATABILITY.md s2; repeat_allowed.tsv OLD column: 9 control pairs DIVERGED at 0x0068bc00); 0x0068bc0c / 0x0068bc1c: 160 vs 35 of 195 recorded runs (RO-CTL-68BC0C) | measured control-vs-control |
| FONTPAD-912B | 0x00912b34, b44, b54, bb4, bc4, bd4 | measured control-vs-control variance: x1 (no body, counter only) holds 4 / 0x1b / 0x3e and the 9 plain controls 0, all from one root (repeat_allowed.tsv OLD column: 9 pairs DIVERGED at 0x00912800); REF-REFRESH: root-dependent as well (p1..p3 and the old refs 4/0x1b/0x3e) | measured control-vs-control |

Narrowed: BOOT-EXEPATH keeps the whole 0x104-byte buffer, not only the measured 0x00773c4c..0x00773c80, because the named writer
fills the whole buffer from the path (a longer or shorter root moves the terminator). No range rests on "ref1 differs there" alone.

# ORACLE-ALLOWED-SET-62 (run 63)

Row: define the replay oracle's allowed set from measured run variance (ORACLE_REPEATABILITY.md @ 731a7ab36), each entry with its
writer or [UNCERTAIN], encode it as a committed data file the compare tool reads, raise controls per verdict to at least 3, re-judge
run 62's replay-based PROVISIONAL binds. Kind: replay-oracle tooling + evidence. Account check: CLAUDE_CONFIG_DIR =
C:\Users\maria\.claude-account3.

## 1. The allowed set: re/frida/oracle_allowed_set.tsv

One row per (entry, 1 KiB tick-hash block). prov_compare.py reads it at import (load_allowed_set) and reports the file's sha256 in
every verdict JSON (`allowed_set`). Nothing in prov_compare hard-codes an address of the set any more. The three pre-run-63 constants
(BOOT_WORDS, PAD_WORDS) are rows of the file with the same rule.

| entry | block | words | rule | writer (address) | status |
|---|---|---|---|---|---|
| BOOT-EXEPATH | 0x00773c00 | 0x00773c40..0x00773d43 | VARIANT | 0x004abeb0 `call [0x005cc1e4]` GetModuleFileNameA, buffer esi = 0x00773c40 set at 0x004abea9 | WRITER |
| BOOT-K32PTR | 0x00773c00 | 0x00773d60 | VARIANT | 0x004ae2d8 `mov [0x00773d60], eax` (FUN_004ae29f), fallback 0x004ae2e6; reader 0x004ae2ab | WRITER |
| BOARD-MODECOUNT | 0x00911c00 | 0x00911f80 | VARIANT, ptr_eq | FUN_004c7a70 (_rwDeviceSystemFn): 0x004c7eb4 = 0 then 0x004c7ee5 += (loop 0x004c7ebf..0x004c7eeb), or 0x004c8070 = 0 then 0x004c80a1 += (loop 0x004c807b..0x004c80a7); each += is the eax of `call [edx+0x18]` on [0x007d4108] for one format dword of 0x005d8b80..0x005d8b8b. Readers 0x004c90a9, 0x004c9237 (FUN_004c90a0, the mode-list builder) | UNCERTAIN (which path; the slot's identity) |
| PAD-68BC | 0x0068bc00 | 0x0068bc0c, 0x0068bc1c, 0x0068bcec, 0x0068bcfc | VARIANT, ptr_eq | 0x0045a736 rep movsd in FUN_0045a6b0 (ecx = 0x10 at 0x0045a72c): the LTM of FUN_004c0ed0 into the 0x68-byte records of 0x0068bb60 at +0x28. 0x0068bcec / 0x0068bcfc = record 3 (0x0068bc98) +0x54 / +0x64; the store of 0 by pc 0x0045a736 was measured (w1, x2) | UNCERTAIN (who writes 4 into the source LTM pad) |
| FONTPAD-912B | 0x00912800 | 0x00912b34, b44, b54 | VARIANT, ptr_eq | 0x00552f60 rep movsd in FUN_00552e40 (FontCtx_FlushMatrix; ecx = 0x10 at 0x00552f4c, edi = 0x00912b18 at 0x00552f55) from the stack local [esp+0x44]: pads +0x1c/+0x2c/+0x3c of RwMatrix 0x00912b18 | UNCERTAIN (stack residue, root-dependent) |
| FONTPAD-912B | 0x00912800 | 0x00912bb4, bc4, bd4 | VARIANT, ptr_eq | FUN_004c4600 (RwMatrixMultiply) called at 0x00552f90, dest 0x00912b98: pads of RwMatrix 0x00912b98 (identity path rep movsd 0x004c4636 or the general multiply) | UNCERTAIN (which path) |
| IOBUF-7DCE08 | 0x007dcc00, 0x007dd000 | 0x007dce08..0x007dd3ff | IOBUF:1 | static 0x800-byte read buffer 0x007dce08..0x007dd607: target set by FUN_005ab710 at 0x005ab914 (`mov [esi+0x30], 0x7dce08`), read issued at 0x005ab943 (call 0x00550950: 0x800 x 1 into [esi+0x30], file [esi+0x1c]; 0x00550950 calls the RtFS slot [[file+0x38]+0x30] at 0x0055096d); copied out at 0x005ab9b1 (FUN_005ab980, lea at 0x005ab9a8) | UNCERTAIN (OS read) |

How each writer was found: `absrange_scan.py` (capstone over original\MASHED.exe.unpatched, every absolute operand in a VA range) ->
scan_9119_912b.tsv, scan_7dcc_7dd0.tsv; each cited site disassembled (instructions quoted in the file's writer column). The census
note verify/census_tick1_20261203/fd_ref1_c4.md:21 says "static writers: none (abs)" for 0x00911f80; the scan finds four absolute
stores (0x004c7eb4, 0x004c7ee5, 0x004c8070, 0x004c80a1), so that column of the census tool missed them.

Rules (prov_compare.py):
- VARIANT: hash-only block decided by the checkpoint dumps outside the entry's words plus "the hash moves at the same ticks"
  (the RO-BOOT-BLOCK-MASK rule, now table-driven); a raw-covered block is decided per dword with the words dropped.
- IOBUF:k (new): words dropped where raw; a hash-only block allowed at record i only when a raw word of the entry differs at i and
  the block hash is equal again within k records. It is applied after the MASK test, so today it is dormant: the MASK:audio row
  0x007dc948 + 5816 B (warp_normalize.tsv:36) already drops blocks 0x007dcc00 / 0x007dd000 in prov_compare (unchanged from 1bd70d44b,
  plant row below). The row names the buffer's writer and takes over if that MASK row is ever narrowed.
- Not listed: block 0x007dd400 (the buffer's last 0x208 bytes): no measured difference.

Changes to prov_compare.py besides the table: ptr_eq per row (the tick hash already counts heap pointers as 0, detorig.is_ptr), and the
checkpoint index parse: `int(f.name[4:6])` read ckpt200..ckpt206 (the race-tick dumps) all as 20, so only ckpt206 of them was compared.
It reads the whole number now (22 checkpoints per run instead of 16).

## 2. Register and VERDICTS grep (rule 16 / L-189)

- re/orchestrator/UNCERTAIN_REGISTER.md before this row: one hit, PROV-INSITU-REF1-WS2 (0x00912b34..bd4 read 0 under --prov-wlog 0,
  cause unknown). No hit for 0x00773c4c..0x00773c80, 0x00773d60, 0x00911f80, 0x007dcc00, 0x007dd000, 0x0068bcec.
- VERDICTS tables (verify/provinsitu_ref1_20261121/VERDICTS.tsv, verify/replayfb8_20261121/VERDICTS_fb8.tsv + VERDICTS_nosrc.tsv,
  verify/provinsitu_20261111/PROV_VERDICTS.tsv, verify/provfix9_20261112/REPLAY_VERDICTS.tsv, verify/provcrash_20261112/CRASH_VERDICTS.tsv,
  re/orchestrator/gate_verdicts_manual.tsv, verify/equivadmitrw_20261113/verdicts.tsv): one hit, PROV_VERDICTS.tsv:194, 0x00442e00
  DIVERGED@1132 "first 0x898000, 0x912800 (confirmed in 2 runs)". That is block 0x00912800 at tick 1132 on a run-56 recipe; which
  words is not recorded there, so it is not re-judged by this row.
- Added: five lines ORACLE-ALLOWED-SET-62 (BOARD-MODECOUNT, PAD-68BC value source, FONTPAD-912B residue, FONTPAD-912B multiply path,
  IOBUF-7DCE08 writer), each with its test.

## 3. Offline repeat matrix (no game run): repeat_allowed.py -> repeat_allowed.tsv, repeat_allowed.tsv.summary.txt

The ORACLE_REPEATABILITY runs (ref1, ref2 = D:/MashedWT/RO-REF-NAME_data; s0 = REPLAY-SIMRETURN-COMPARE-62_data/orig/s0; c0, c1,
d1..d6, x1 = RACE-TICK-SRC-0053DEA0_data/orig) scored by prov_compare at 1bd70d44b (OLD) and on this branch (NEW). "strict" =
verdict(a, b, b): no reference-pair allowed blocks, only the mask files and the allowed set. "refpair" = the oracle's use, (ref1, ref2).

| pairs | n | OLD IDENTICAL-FOR-600 | NEW IDENTICAL-FOR-600 |
|---|---|---|---|
| ref1 vs ref2 | 1 | 1 | 1 |
| control vs control | 45 | 28 | 45 |
| control vs ref1 | 10 | 0 | 10 |
| control vs ref2 | 10 | 0 | 10 |
| control vs (ref1, ref2) | 10 | 0 | 10 |

Every NEW verdict against ref1 / ref2 still carries the existing BOOT-CLASS note (0x00773d60 74b3e8c0 vs 75d8e8c0: "verdict not body
evidence"). That guard keys on the kernel32 pointer, which changes at every reboot, so phase B runs must be on the same boot as the
new refs (or L0 drops 0x00773d60 from BOOT_CLASS, a separate question; not changed here).

## 4. Plant test: plant_allowed.py -> plant_allowed.txt: PLANT TEST PASS

Base c0 vs c1 IDENTICAL-FOR-600. For each VARIANT block (copies of c0 under D:/MashedWT/ORACLE-ALLOWED-SET-62_data/plant/):

| block | entry words xored (in) | one outside word xored (out) | in + hash moved at record 300 alone (timing) |
|---|---|---|---|
| 0x0068bc00 | IDENTICAL-FOR-600 | DIVERGED 0 (ckpt00 0x0068bc00) | DIVERGED 300 |
| 0x00773c00 | IDENTICAL-FOR-600 | DIVERGED 0 (ckpt00 0x00773c00) | DIVERGED 300 |
| 0x00911c00 | IDENTICAL-FOR-600 | DIVERGED 0 (ckpt00 0x00911c00) | DIVERGED 300 |
| 0x00912800 | IDENTICAL-FOR-600 | DIVERGED 0 (ckpt00 0x00912800) | DIVERGED 301 (the block moves at 300 in both runs; caught at the next record) |

0x007dcc00 hash changed at record 303 alone: IDENTICAL-FOR-600 (MASK:audio drops the block, as at 1bd70d44b). iobuf_ok unit checks
4 of 4 (blip with raw diff and equal next record allowed; blip without raw diff, two-record difference at k = 1, difference at the last
record refused).

prov_ticks_all.py (execs verdict's source) still runs: d2 vs c1 0 diverging ticks; the 0x00912800 "out" plant 562 diverging ticks.

## 5. Input from REF-REFRESH (L0 message 2026-12-03) and the pick for its item 2

- 0x00773c40 and 0x00773d60 are also MASK:os rows (replay_masks.tsv:395-396), and the strict scorers (repeatability.py,
  detorig_firstdiv) still count block 0x00773c00 because it is hash-only. Pick: add raw ranges for the four hash-only VARIANT blocks
  (0x00773c00-0x00774000, 0x00911c00-0x00912000, 0x00912800-0x00912c00, 0x0068bc00-0x0068c000) to the ref1-recipe --tick-raw list
  for the new refs and every phase B run. Reason: the alternative, "drop a hash-only block whose only differing words are MASK", needs
  the words, and a hash-only block has words only at checkpoint ticks, which is the VARIANT checkpoint rule above. With the raw ranges
  prov_compare decides those blocks per dword at every tick, and the checkpoint rule stays as the fallback for runs without them.
  prov_compare asserts equal recw, so refs, controls and body runs must share one RAW list. Sent to L0 at about 12:25.
- FONTPAD-912B: REF-REFRESH measured 4 / 0x1b / 0x3e in p1..p3 (the old refs' root) and in the old refs, 0 in the run-62 controls
  from another root, 4 in x1 from that root. The entry stays (no absolute reader of the six words, scan_9119_912b.tsv), marked
  root-dependent [UNCERTAIN]. Phase B runs all from one root.

## 5b. Watch run wa (12:59-13:04, this boot, row root, RAW_NEW; watch/wa_watch.jsonl, watch/wa.ctx.json)

--watch 0x00911f80,0x00912b34 --watch-from install --watch-stack 16, 2000 hits (pc = the instruction after the store):
- 0x00911f80: 16 stores, all at the install / boot (tick 0, record 0), one thread (tid 3916): 0x004c7eb4 = 0 then 0x004c7ee5 three
  times (9, 0x12, 0x12) once; 0x004c8070 = 0 then 0x004c80a1 three times (9, 0x12, 0x12), three times. Both paths of FUN_004c7a70
  run. Value 0x12 on this boot (0x302 in the pre-reboot controls, 0x2b4 on the old board): the value follows the display attached at
  boot, not only the board. Correction (L0): FUN_004c7a70 runs at GAME start, so the word is per game start and follows the display
  attached then (wa ran on the usbmmidd virtual monitor \.\DISPLAY5, plugged 12:53:15 per scripts/logs/ensure-display.log); it can change
  between two game runs inside one Windows boot when the display changes. No store after game start.
- 0x00912b34: 1984 stores to tick 300, every one by the rep movsd at 0x00552f60 (FUN_00552e40), value 4 in 1983 and 0 in the first.
  Writer measured; the source stack slot's writer is still [UNCERTAIN] (register line).

Watch run wb (13:10-13:15, same root / RAW / display; watch/wb_watch.jsonl): 0x00912bb4 stored only by the rep movsd at 0x004c464e
(FUN_004c4600's second identity path, a whole copy of src1 0x00912b18), 1999 stores, value 4 (0 in the first). 0x0068bcec: one store,
of 0, by 0x0045a736 (this run is in the 0 class, so the store of 4 is still not caught).

## 5c. L0 ask on 0x00911f80's readers: CASE A (no reader matters, the mask is enough)

- Static readers of 0x00911f80 (scan_9119_912b.tsv): only FUN_004c90a0, 0x004c90a9 and 0x004c9237. It sizes the mode-list
  allocation ((n*5+5)*4 at 0x004c90bd / 0x004c90d7) and gates the final realloc (0x004c923e). The list [0x007d4130] and its count
  0x007d4128 are read by RenderWare code only (FUN_004c7a70's device switch 0x004c7aab..0x004c7ca3, FUN_004c90a0, FUN_004c8c70).
  Game-side callers of the RW mode API: FUN_00402750 / FUN_004921d0 / FUN_00493710 / FUN_00498c00 / FUN_00499170 / FUN_00499400;
  FUN_00402750 and FUN_004921d0 take their dimensions from 0x00498bc0 / 0x00498bd0, which the patched original forces to 640x480.
- Read watch wr (watch/wr_watch.jsonl; --watch 0x00911f80,0x007d4128 --watch-mode rw from install, same root / RAW / display):
  every game access to either word is at game start (tick 0): FUN_004c7a70 pcs 0x004c7ab1, 0x004c7bf4, 0x004c7c2a, 0x004c7eba,
  0x004c7eda, 0x004c7eeb, 0x004c8076, 0x004c8096, 0x004c80a7 and FUN_004c90a0 pcs 0x004c90ae .. 0x004c923d. The only accesses during
  the race (pcs 0x041e0259 / 0x041e05ec, 23 hits) are outside the image: the harness's own per-tick raw copy of the watched block.
- Cross-display compare (cross_display.py -> cross_display.tsv): this boot's DISPLAY5 runs (k1, new ref1 / ref2: 0x00911f80 =
  0x12, 0x00911f8c = 0x3c) against REF-REFRESH p4..p6 (pre-reboot display: 0x302, 0x78), same root, same RAW: 9 of 9 pairs
  IDENTICAL-FOR-600 with the set; 9 of 9 DIVERGED at tick 0 in block 0x00911c00 with the BOARD row removed. The only two compared
  dwords that differ across the two displays are 0x00911f80 and 0x00911f8c.
- 0x00911f8c is new in the set (BOARD-MODECOUNT row): the RefreshRate field (+8) of the D3DDISPLAYMODE at 0x00911f84 that call
  [vtbl+0x20] on [0x007d4108] fills (push 0x911f84 at 0x004c7ef8 / 0x004c80b4); its only absolute reader is 0x004c7f4c in
  FUN_004c7a70. Plants for its neighbours 0x00911f88 / 0x00911f90 are caught on both paths (plant_allowed.txt, plant_raw.txt PASS).
- Verdict: case A. The display reaches no compared state outside these two words, and no game reader of 0x00911f80 runs after game
  start. Runs on different displays compare under the set. Recommended all the same (not required): keep refs, controls and scored arms
  on DISPLAY5, which this row's records name (ctx.json "display").

## 5d. FONTPAD source, closed (L0 hint)

The matrix FUN_00552e40 copies into 0x00912b18 (rep movsd 0x00552f60) is its stack local at S+0x24 (S = esp after `sub esp, 0x64`),
built by RwMatrixMultiply 0x004c4600 (call 0x00552e87, dest S+0x24), RwMatrixScale 0x004c5010 mode 2 (0x00552ec1, 0x00552f04) and
RwMatrixTranslate 0x004c51a0 (0x00552f43). Static store scan: Scale and Translate store only the flags word +0xc of a matrix, never the
pads +0x1c / +0x2c / +0x3c; Multiply either copies a whole matrix (0x004c4636 / 0x004c464e) or calls the backend through a pointer. So
no builder in the chain computes the pads: they hold what the slot or a copied source held, the stack-depth class of memory note
rw-matrix-rotate-pads-are-stack-garbage (there for RwMatrixRotate 0x004c4d20). That is the justification of FONTPAD-912B and explains
its root / instrumentation dependence. The register line is closed with this (L0: no further hunt).

## 5e. Rule 56 (display at game start), 13:27 onward

- L0 (13:27): the game reads the PRIMARY display's mode at game start; at 13:27 the primary was DISPLAY1 1536x864 (NVIDIA, PHL monitor,
  the TV) and DISPLAY5 secondary. Case A above stands for COMPARED state (9 of 9 cross-display pairs IDENTICAL-FOR-600 outside
  0x00911f80 / 0x00911f8c), but resolution-class words in masked blocks follow the display too, so this row runs only on DISPLAY5
  (rule 56) and scores no run whose display words differ from the refs'.
- Display words at the tick-1 dump (ckpt201.data.bin, offset = va - 0x005ea000; 0x00616028 is offset 0x2c028):
  | run | 0x00616028 / 2c | 0x007d40b0 / b4 | 0x00911f80 / 8c |
  |---|---|---|---|
  | new ref1, ref2, k1..k3, wa, wb, wr | 0x400 / 0x300 (1024 x 768) | 0x780 / 0x438 (1920 x 1080) | 0x12 / 0x3c |
  | MISMATCH_wl_5ab090 (launched 13:23:30, DISPLAY5 primary at launch) | 0x280 / 0x1e0 (640 x 480) | 0xf00 / 0x870 (3840 x 2160) | 0x302 / 0x78 |
  | old ref1 (2026-11-16) | 0x280 / 0x1e0 | 0xf00 / 0x870 | 0x2b4 / - |
  The original-side refs hold 0x400 at 0x00616028; 0x280 is the TV class (and the value the stack reads on its own runs).
- Gate: run_orig.py refuses (rc 3) unless the primary is DISPLAY5 1920x1080 at launch; phaseB_batch.py stops at the first refusal;
  phaseB_score.py scores only runs whose four display words equal the refs' (a mismatch is set aside as MISMATCH_*, re-run, never a
  finding). wl_5ab090 passed a launch check but read the TV class (the primary changed during its start), so the post-check is required.
  b_005a75b0 started 13:28:10 on DISPLAY1 before the gate was saved; its game (pid 19520, this row's) was stopped; set aside.
- Batch paused at 13:29 (every launch refused: DISPLAY1 primary). Runs kept: k1, k2, k3 (each IDENTICAL-FOR-600 vs the new refs).

## 6. Phase B

Update (L0, 2026-12-03): 0x005ab090 is a byte match (orch/RACE-TICK-SRC-005AB090 @ 799b1821e), bound c4=match by the stack with its
PROVISIONAL row dropped: removed from this list (32 binds now), and its write-log run is not run.


Waits for: new ref1 / ref2 paths from L0 (REF-REFRESH-ON-NEW-BOARD), recorded after the reboot, with the RAW list of section 5.
Plan: at least 3 no-body controls on the new refs (same root, same boot, same RAW), scored with this branch's prov_compare; then for
each replay-based PROVISIONAL bind of run 62 (re/match/PROVISIONAL.tsv rows whose evidence is a ref1 replay: 0x0045efe0, 0x004b42c0,
0x004228f0, 0x004cca80, 0x0053dba0, 0x0053dea0 and the 17 replay binds of BULK cp1) a body run against the new refs and the 3
controls: IDENTICAL-FOR-N per bind, kept / demoted, demotion list for the stack worker. R49: equiv_dyn never decides.

Added by L0 (2026-12-03, after phase A): **0x005ab090**, the stack's next named stop under 0x005b1260 (orch/RACE-BIND-63 @ 420079325),
source re/match/s25/005ab090.c at 85.7%. Grep: VERDICTS.tsv (verify/provinsitu_ref1_20261121/VERDICTS.tsv:252) has an old-board in-situ
ref1 replay IDENTICAL-FOR-600 (run b1_023950_014_6, 4 calls, write-set column "not-covered"); no UNCERTAIN_REGISTER hit, no PROVISIONAL.tsv
row on 1bd70d44b. Its stores are all through its pointer arguments (disassembly 0x005ab09f..0x005ab0eb: [esi], [esi+4], [esi+8] and
[eax+0x00..0x48], with eax+0x38 = 0x005ab100 and the read-completion callback 0x005ab710 pushed for the call 0x00550670 at 0x005ab0ee).
FUN_005ab710 is the function that owns the IOBUF buffer of section 1. Phase B check for this bind besides IDENTICAL-FOR-N with 3 controls:
the write-set (store addresses of the body run) must fall outside every MASK row. If they land in MASK:audio (0x007dc948 + 5816 B), the
replay does not compare them and "kept" cannot rest on the replay alone; it is then reported as such.

## Checks run

| check | result | file |
|---|---|---|
| static writer scan (capstone) | 765 refs in 0x00911ac0..0x00912000 / 0x00912800..0x00912c00, 821 in 0x007dc800..0x007dd800 | scan_9119_912b.tsv, scan_7dcc_7dd0.tsv |
| allowed set loads, every word inside its block (assert) | 6 entries, 8 rows, sha256 in plant_allowed.txt | re/frida/oracle_allowed_set.tsv |
| offline repeat matrix OLD vs NEW | section 3 | repeat_allowed.tsv(.summary.txt), repeat_allowed.log |
| plant test | PASS | plant_allowed.txt |
| prov_ticks_all.py compatibility | runs | section 4 |
| builds, game arms, Frida harness | none (reboot pending, static work only) | |

frida-<hash> folders: this row ran no harness; %LOCALAPPDATA%\Temp held 76 frida-* folders at 12:31, none created by this row, none
deleted.

## Open

- Phase B (section 6).
- The five [UNCERTAIN] lines (register), each settled by one --watch-write or ReadFile-hook run after the reboot. None of them
  changes what the compare drops.
