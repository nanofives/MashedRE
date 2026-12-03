# RESULT REF-REFRESH-ON-NEW-BOARD (run 63, claude3, Opus 5.5 high)

**Met.** ref1 / ref2 are re-captured on this board (D:/MashedWT/RO-REF-NEWBOARD_data, boot 12:41:25, layout: DISPLAY5 the only screen).
Three fresh controls pass the rule 56a launch check and match them on all three scorers: c1 (13:15), c4 (18:04), c5 (18:05). Every pair
among ref1 / ref2 / c1 / c4 / c5 is IDENTICAL-FOR-N 600 of 600 (ticks, 10 of 10), IDENTICAL-FOR-600 (strict, 10 of 10), and prov_compare
600 of 600 for each control against the ref pair (3 of 3). A whole-image word diff of ref1 vs c1 / c4 / c5 at every checkpoint has no
differing word outside MASK rows and heap-pointer pairs (final_words_raw.tsv). The candidate refs are promoted to the run's reference in
REFERENCE_REF-REFRESH-ON-NEW-BOARD.json, with the launch-check word set read from the new refs. c2 / c3 (TV display came up about 13:20) fail
the launch check and are kept only as cross-display evidence. Not covered: a pure cross-boot pair on the reference layout. That needs a
control after the next reboot with DISPLAY5 the only screen (section 4).

state (2026-12-03 18:12): done. c4 / c5 captured after L0's display release (DISPLAY1 detached about 17:50), launch check passed, final
tables committed, pointer promoted.

## 0. Final control table (reference layout, same boot 12:41:25)

| control | launched | screens at launch | tick-1 0x00911f80 / 0x00911f8c / 0x00616028 / 0x007d40b0 | ticks vs ref1 / ref2 | strict vs ref1 / ref2 | prov vs (ref1, ref2) |
|---|---|---|---|---|---|---|
| c1 | 13:15:49 | DISPLAY5 only | 0x12 / 0x3c / 0x400 / 0x780 | 600 / 600 | IDENTICAL-FOR-600 / IDENTICAL-FOR-600 | 600 of 600 |
| c4 | 18:04:26 | DISPLAY5 only | 0x12 / 0x3c / 0x400 / 0x780 | 600 / 600 | IDENTICAL-FOR-600 / IDENTICAL-FOR-600 | 600 of 600 |
| c5 | 18:05:43 | DISPLAY5 only | 0x12 / 0x3c / 0x400 / 0x780 | 600 / 600 | IDENTICAL-FOR-600 / IDENTICAL-FOR-600 | 600 of 600 |

Files: final_prov.tsv, final_ticks.tsv, final_strict_pairs.tsv, final_words_raw.tsv, runs/c1.md, runs/c4.md, runs/c5.md.
Launch-check words (ref1 = ref2 = c5, tick 1): 0x00911f80 0x12, 0x00911f8c 0x3c, 0x00616028 0x400, 0x0061602c 0x300, 0x00616114 0xf00,
0x007d40b0 0x780, 0x007d40b4 0x438, 0x007d40b8 0x3c, 0x007d4128 0x13. c1 at 13:15 and c4 / c5 at 18:04 are 5 hours apart in one boot and
still identical.

## 1. What was captured (all from D:\MashedWT\RO-REF-FIXED-LOAD_root, the ref recipe; records in runs/)

| run | when (local) | Windows boot | --tick-raw | display at launch (probe) | tick-1 words 0x00911f80 / 0x00911f8c / 0x00616028 / 0x007d40b0 | use |
|---|---|---|---|---|---|---|
| p1..p3 | 12:20-12:24 | 2026-12-01 18:08:52 | old (RO-REF-NAME) | not probed (probe added later) | 0x302 / 0x78 / 0x280 / 0xf00 | pre-reboot controls, hash scorers |
| p4..p6 | 12:27-12:31 | 2026-12-01 18:08:52 | extended | not probed | 0x302 / 0x78 / 0x280 / 0xf00 | pre-reboot controls, all scorers |
| ref1, ref2 | 13:01-13:10 | 2026-12-03 12:41:25 | extended | DISPLAY5 only (runs/display_ref1_ref2.json, taken 13:06) | 0x12 / 0x3c / 0x400 / 0x780 | **new refs (candidate)** |
| c1 | 13:15-13:18 | 2026-12-03 12:41:25 | extended | DISPLAY5 only | 0x12 / 0x3c / 0x400 / 0x780 | valid control |
| c2 | 13:18-13:26 | 2026-12-03 12:41:25 | extended | DISPLAY5 only at the probe; the TV came up during launch | 0x302 / 0x78 / 0x280 / 0xf00 | fails 56a, not a control |
| c3 | 13:26-13:31 | 2026-12-03 12:41:25 | extended | DISPLAY1 1536x864 primary (TV, RTX 3840x2160@60), DISPLAY5 secondary | 0x302 / 0x78 / 0x280 / 0xf00 | fails 56a, not a control |

Every run: rc 0, race.dn_warp 108, bootlen qpc 222, root hashes unchanged by the run (ctx before / after). Old refs (2026-11-16):
0x00911f80 = 0x2b4.

**The refs hold for this display configuration only** (\\.\DISPLAY5 1920x1080, the usbmmidd virtual monitor, as the one active
screen). 0x00911f80 (writer FUN_004c7a70, stores 0x004c7eb4 / 0x004c7ee5, per ORACLE-ALLOWED-SET-62; set at game start from the
attached display) is a per-boot / per-display allowed-set entry of ORACLE-ALLOWED-SET-62, not a ref property.

## 2. The recipe change and the pointer

- `--tick-raw` (79059c515): RAW_OLD = the RO-REF-NAME 7 ranges; RAW_NEW = those + 0x0068bc00-0x0068c000, 0x00773c00-0x00774000,
  0x00911c00-0x00912000, 0x00912800-0x00912c00 (ORACLE-ALLOWED-SET-62 383bcccde). Every run compared with the new refs must use
  RAW_NEW (prov_compare asserts equal recw). ref_arms.py `RAWSET=old` selects the old list.
- Pointer (86b6a187b): `verify/refrefresh_20261203/REFERENCE_REF-REFRESH-ON-NEW-BOARD.json` (status candidate, dir_ref
  D:/MashedWT/RO-REF-NEWBOARD_data/ref1, control ref2, tick_raw, root, hashes, boot, display); `verify/ro_20261116/REFERENCE_RO-REF-NAME.json`
  gets `superseded_by` naming the old (D:/MashedWT/RO-REF-NAME_data/ref1, ref2) and new paths. That old file was already invalid JSON before
  this row (unescaped backslashes in "root"); left as is.
- Old refs kept: D:/MashedWT/RO-REF-NAME_data/ref1, ref2 untouched (54 of 54 sha256 OK against raw_sha256_RO-REF-NAME.txt), dated copies
  ref1_board1_20261116, ref2_board1_20261116 (54 of 54 OK).

## 3. Measurements (three scorers)

Scorers: **ticks** = re/frida/detorig_ticks.py with the RO-REF-NAME control rule (pairs_ticks.py; ends N only on NEW blocks);
**strict** = verify/match_20261203/src53dea0/repeatability.py (every record, allowed set = blocks the given ref1 / ref2 differ on);
**prov** = re/frida/prov_compare.py from orch/ORACLE-ALLOWED-SET-62 20aba9d30 (not merged; run from a git-archive copy), RUN REF_A REF_B.

| pair | ticks | strict | prov | file |
|---|---|---|---|---|
| new ref1 vs new ref2 | 600 of 600 | IDENTICAL-FOR-600 | 600 of 600 both ways, 0 allowed blocks | post_refs_*.tsv |
| c1 vs new ref1 / ref2 | 600 of 600 | IDENTICAL-FOR-600 (both) | IDENTICAL-FOR-N 600 of 600 | cross_*.tsv |
| c2, c3 vs new ref1 | 600 of 600 (11 constant blocks) | DIFFERENT from record 0 | DIVERGED 0 of 600 | cross_*.tsv |
| c2 vs c3 (same boot, TV display) | 600 of 600 | IDENTICAL-FOR-600 | 600 of 600 | cross_*.tsv |
| p4..p6 vs each other (pre-reboot) | 3 of 3 600 of 600 | 3 of 3 IDENTICAL-FOR-600 | 3 of 3 600 of 600 | pre_prov.tsv, pre456_ticks.tsv, cross_strict_pairs.tsv |
| p1..p3 vs each other (old RAW) | 3 of 3 600 of 600 | 3 of 3 IDENTICAL-FOR-600 | n/a (old RAW) | pre_ticks.tsv, pre_strict_pairs.tsv |
| p4..p6 vs new ref1 | 600 of 600 | DIFFERENT from record 0 (3 of 3) | DIVERGED 0 of 600 (3 of 3) | cross_*.tsv |

Against ORACLE_REPEATABILITY.md @ 731a7ab36 (old refs): control vs ref1 was 0 of 10 strict, control vs control 28 of 45. Now: control
vs new ref1 **1 of 1** strict and prov on the matching display (c1), and same-display same-boot pairs repeat on every pair measured
(ref1:ref2, ref1:c1, ref2:c1, c2:c3, p4:p5, p4:p6, p5:p6, p1:p2, p1:p3, p2:p3: 10 of 10 strict). The run-62 28 of 45 mixed two roots
(d / c controls from REPLAY-SIMRETURN-COMPARE-62_oroot, x1 / refs from others); every run here uses one root.

## 4. Cross-boot table (dword level, cross_words_raw.tsv, pre_words_raw.tsv; PTR heap-pointer pairs left out)

| address | pre-reboot p4 (TV display) | post c2 (TV display) | post ref1 / c1 (usbmmidd only) | varies with | writer |
|---|---|---|---|---|---|
| 0x00773d60 | 0x74b3e8c0 | 0x75fae8c0 | 0x75fae8c0 | **Windows boot only** (equal across displays in one boot) | CRT startup, replay_masks.tsv:396 MASK:os (kernel32 pointer) |
| 0x00773410 | 0x1 | 0x2 | 0x1 | differs c2 vs p4 (same display kind) and c2 vs ref1; equal ref1 vs p4 | [UNCERTAIN]: not traced in this row |
| 0x00912b34 / b44 / b54 / bb4 / bc4 / bd4 | 4 / 0x1b / 0x3e (x2) | 0 | 4 / 0x1b / 0x3e (x2) | c2 / c3 only, same root as the others | FUN_00552e40 rep movsd 0x00552f60, FUN_004c4600 via 0x00552f90 (per ORACLE-ALLOWED-SET-62; RwMatrix pads 0x00912b18 / 0x00912b98); why c2 / c3 hold 0 is [UNCERTAIN] |
| 0x0068bc0c, 0x0068bc1c | 0, 0 | 0x0429008c, 0x0f5f6000 | 0, 0 | c2 / c3 only | [UNCERTAIN] |
| 0x007d40b8 | 0x78 | 0x3c | (equal to c2's 0x3c; see ref1:p4 row 0x3c vs 0x78) | TV refresh at game start (0x78 = 120, 0x3c = 60) [UNCERTAIN: reading] | [UNCERTAIN] |
| 0x00911f80 | 0x302 | 0x302 | 0x12 | display at game start | FUN_004c7a70 (per ORACLE) |
| 0x00911f8c | 0x78 | 0x78 | 0x3c | display at game start | [UNCERTAIN] |
| 0x00616028 / 0x0061602c | 0x280 / 0x1e0 | 0x280 / 0x1e0 | 0x400 / 0x300 | display at game start (640x480 vs 1024x768) | [UNCERTAIN] |
| 0x00616114 | 0xf02 | 0xf02 | 0xf00 | display at game start | [UNCERTAIN] |
| 0x007d40b0 / 0x007d40b4 | 0xf00 / 0x870 | 0xf00 / 0x870 | 0x780 / 0x438 | display at game start (3840x2160 vs 1920x1080) | [UNCERTAIN] |
| 0x007d4128 | 0x4f | 0x4f | 0x13 | display at game start | [UNCERTAIN] |

The only word that differs **only** across boots is 0x00773d60, and it is already a MASK:os row. Its block 0x00773c00 is now raw-covered by
RAW_NEW, so prov_compare decides it per dword. Everything else that moved is display state at game start (rule 56 / 56a) or [UNCERTAIN]
c2 / c3-only words. The pre vs post same-display-kind pair (p4 vs c2) is confounded: the TV ran at 120 Hz before the reboot (0x007d40b8
0x78) and 60 Hz after. So this row cannot show a pure cross-boot pair on the TV display. A clean pure cross-boot pair needs the next
reboot with usbmmidd as the only screen.

## 5. Checks run

- sha256 of old refs and of their dated copies: 54 of 54 each.
- Root re-fill (mashedwt_cleanup.py prep rc 0) and root file hashes before / after every run: unchanged.
- 13 runs launched (p1..p6, ref1, ref2, c1..c5), all rc 0, dn_warp 108. One test-slot queue at 12:48 hung and never launched a game.
  I stopped its PIDs by PID.
- Rule 56a post-check: ref1, ref2, c1, c4, c5 pass. c2, c3 fail.
- c4 / c5: screens probed right before the batch (DISPLAY5 only) and recorded in each ctx at launch. c4's tick-1 words went to L0 before
  c5 launched.
- Frida c4 / c5: 4 new folders after c4 / c5. 2 carry a timestamp 3 s after a launch of mine (18:04:29, 18:05:45) and were deleted. 2
  (18:06:54, 18:07:06) came after c5 ended and were left alone.
- Frida folders: p1..p3 left 3 new folders (deleted), p4..p6 left 3 (deleted). **Slip:** after ref1 / ref2 I deleted 14 new folders,
  of which about 2 were this row's. The rest belonged to other post-reboot sessions (all deletes succeeded, so none held a locked agent
  DLL). For c1..c3 I deleted none: 18 folders carry timestamps inside 13:15-13:31 and other sessions were running, so they cannot be
  attributed by time alone.
- Not run: no build, no gates (original-side capture + text row). No tracker change.

## Raw (D:, not committed; sha256 lists in runs/RAW_SHA256_<label>.txt)

D:/MashedWT/RO-REF-NEWBOARD_data/{ref1,ref2} (protected RO-REF- prefix), D:/MashedWT/REF-REFRESH-ON-NEW-BOARD_data/{p1..p6,c1..c3}.
