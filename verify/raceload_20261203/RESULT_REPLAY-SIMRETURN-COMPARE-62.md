# RESULT REPLAY-SIMRETURN-COMPARE-62 (run 62, claude3, Opus 5.5 medium, 2026-12-03)

<!-- run63-state -->
## Run 63 (claude3, Opus 5.5 medium, 2026-12-03): re-run on RFWAD, merged head, new-board refs

**Run 63 result: DIVERGENT at the sim return, same first block as run 62. First divergent block 0x0060cc00..0x0060d000,
dword 0x0060cce8 (original 0x00000000, exe 0x00450000; 0x00ba0000 in the watch repeat), writer 0x0045de80 on both sides
(original pc 0x0045def5, exe `_PortTop_Bound_0045de80+0xb4`).** The port arm is a stop report, not a score (rule 29): it
writes the sim-return record, then stops at the known OT_TIMER call of 0x005b1260. This row moves no stop.

state (18:25): done. Nothing is running. The worktree stays locked until the merge.

### R63.1 Builds (rule 45)

- Branch = 1bd70d44b merged (48de576f9). One conflict, in re/frida/detorig.py: the --simret and --census-sites blocks were
  both additions, so both are kept; py_compile and node --check OK.
- Stack verify/savelink_20261023/stacks/RFWADSR.txt = @RFWAD + MASHED_REPLAY_TRACE_SIMRET=1 (46f4c8da6).
- VS2022 worktree build of 232e2cf8d: Build OK, rva-lint NEW=0 (incremental, not evidence).
- Clean object build of 8691b82b7 (git archive, simret62/clean_build.py): rc 0. ddkobj IDENTICAL 2777/2957, DIFFERENT 127,
  not-in-map 53, units linked 2789/3118, refusals 19, dual body 39, fn-addr refs ok 66 bad 0. These equal the head
  numbers (preamble), so there is no newly DIFFERENT unit. rva-lint NEW=0.
- Object exe D:/MashedWT/REPLAY-SIMRETURN-COMPARE-62_data/exes/ddk_clean_8691b82b7.exe, sha256
  5b305c7a78ffec2baeb158118d29d211eb11d0cd8d9d1434659e275fabf780bf.
- Log: D:/MashedWT/REPLAY-SIMRETURN-COMPARE-62_data/builds/clean_8691b82b7.log.
- RACE-BIND-63 is not merged: L0 has not forwarded it as built. The arm ran on the head plus this row's knob.

### R63.2 Original side

Script simret63/run_orig.py runs the ref_arms.py @ 86b6a187b recipe: RAW_NEW (11 ranges), root D:\MashedWT\RO-REF-FIXED-LOAD_root,
Windows boot 2026-12-03 12:41:25 (the new refs' boot). Display state is recorded in <label>.ctx.json.

| run | args | screens at launch | 0x00911f80 / 0x00911f8c / 0x00616028 / 0x007d40b0 | prov_compare vs new ref1+ref2 (allowed set 74bae96b2) |
|---|---|---|---|---|
| s63a 13:17 | --simret 0x004111c0 | DISPLAY5 only | 0x12 / 0x3c / 0x400 / 0x780 (= ref1) | IDENTICAL-FOR-N 600 of 600, allowed blocks 12 (pc_s63a.json) |
| s63b 13:20 | --simret 0x004111c0 | DISPLAY5 + DISPLAY1 primary at game boot (L0) | 0x302 / 0x78 / 0x280 / 0xf00 | DIVERGED at tick 0 on 0x00911c00 / 0x00773400: display mismatch, not a finding (rule 56) |
| s63w 18:15 | --simret 0x004111c0 --watch 0x0060cce0,0x0060cce8 --watch-from install | DISPLAY5 only | 0x12 / - / 0x400 / 0x780 | watch run, not scored |

- Allowed set: orch/ORACLE-ALLOWED-SET-62 @ 74bae96b2, re/frida/oracle_allowed_set.tsv, sha256
  8b1b60c98def2070a40561e086e161b3e1e4a5f9c185747cf52b248a0b321a73. prov_compare and detorig were run from a git archive of
  that commit (D:/MashedWT/REPLAY-SIMRETURN-COMPARE-62_data/allowed/tree_74bae96b2).
- s63a sim return: tick 300, N 3632, return 0x00492d8a (inside 0x00492d30), arg 50, 1 call after the anchor, phase 3.

### R63.3 Port arm (trap 1, ROAUDINIT knobs via @RFWAD, clean build)

| arm | record | result |
|---|---|---|
| RO_RFWADSR-h1 18:11 | simret63/arm_RO_RFWADSR-h1.md, RO_RFWADSR-h1.ctx.json | STOP REPORT |
| RO_RFWADSR-hw1 18:15 | arm_RO_RFWADSR-hw1.md (watch on 0x0060cce0/e8/ec from tick 299) | STOP REPORT |

**RO_RFWADSR-h1**
- Arm checks: code_trap mode 1 armed, trap self-test PASS, trace self-test 22196 checks 0 fails, own-image data pages
  executable: no.
- Race anchor at tick 300 (dn_warp 3). First call of the bound race frame 0x004111c0 has arg 50.
- Sim-return record: tick 300, N 3335, wrapper return 0x15a7a = _Orig_00492d30+0x5a.
- After the record: `[OT_TIMER] STOP: ... called original 0x005B1260`, exit code 0x5B1260. This is the head's known stop
  (preamble). Placeholders on path: not counted (stop report, not a score).

**Display gate (rule 56a):**
- One screen at launch and after the run on both arms: \\.\DISPLAY5 1920x1080 at 0,0.
- 0x007d40b0 = 0x780, so the gate passes.
- 0x00911f80 = 0x12 on every port dump (L0 expected 0x9, RO-PORT-BOARDWORD-911F80). Recorded, not gated.
- 0x00911f8c = 0x3c.
- 0x00616028 = 0x280 on the port against 0x400 on the original, as L0 expected.

### R63.4 Block compare s63a vs RO_RFWADSR-h1

Files: simret63/simret_compare_s63a_h1.md; json on D:, sha256 in RAW_SHA256_orig63.txt.

Tool: simret63/simret_compare.py, the simret62 tool changed only so the raw words of the two record layouts can differ. The
original carries RAW_NEW (11 ranges), the exe its 7-range list. Blocks are compared in full (same 3245 x 1 KiB layout);
raw words only on the 2304 VAs both lists hold.

Record and dump checks:
- Both dumps re-hash to their own record (0 blocks differ).
- Tick 300 on both sides.
- 3051 of 3245 blocks are equal at the tick-300 record.
- Blocks the call moved: original 566, exe 378.

Divergence:
- 363 block hashes differ, 234 not fully masked, 212 with VALUE dwords.
- Of those 212, 166 are new at the sim return and 46 already differed at the tick-300 record.
- Raw words: 84 differ (VALUE 63, PTR 6, IMGPTR 8, MASK 7).
- **First divergent block (lowest address with a VALUE dword, also the lowest new one): 0x0060cc00.** 0x0060cce8 original
  0x00000000 / exe 0x00450000, 0x0060ccec likewise. Twin 0x0068ec00 (0x0068ecd0) has the same pair.
- 0x00616000 (0x00616028 0x400 / 0x280) is the second divergent block. It already differs at the tick-300 record, before
  the sim call, so it is not the first.

Against run 62 (RFWA, 231 VALUE / 173 new):
- RFWAD has 212 VALUE / 166 new.
- 0x0063c800, 0x0063fc00, and 0x00640000..0x00644000 are gone from the new list (group A, the 0x0040d110 subtree that
  MASHED_OT_RL_D110 now runs).
- 0x0063dc00, 0x0063e000, 0x0063e400, 0x0065d400 and 0x00663400..0x00663c00 remain.

**Writer of 0x0060cce8 (this build, this boot):**
- Original s63w (watch_orig_s63w.jsonl): 8 byte stores, all at pc 0x0045def5 in 0x0045de80, tick 300 rec 300, N 3590,
  before the 0x004111c0 call (N 3632). 0x0060cce0 ends at 0x69617274 ("trai"). 0x0060cce8 stays 0.
- Exe RO_RFWADSR-hw1 (watch_exe_RO_RFWADSR-hw1.jsonl): dword stores at `_PortTop_Bound_0045de80+0xb4` (pc 0x259aa4,
  mashed_re_ddk.map of 8691b82b7), tick 300 rec 300. 0x0060cce0 = 0x69617274, 0x0060cce8 = 0x00ba0000,
  0x0060ccec = 0x0fc28248 (h1 had 0x00450000: the value changes run to run).
- So the writer is the same as run 62 section 9: 0x0045de80 copies 16 bytes of 0x00462950's stack `char name[16]`. The
  bytes after the NUL of "training" are 0 on the original and stack residue on the exe.
- Bodies: 0x0045de80 is PROVISIONAL (PROVISIONAL.tsv:1003, 43.0%, NOT-PROVEN). 0x00462950 is PROVISIONAL
  (PROVISIONAL.tsv:938, 88.8%, NOT-PROVEN).

### R63.5 Checks run (run 63)

| check | result |
|---|---|
| merge 1bd70d44b | 1 conflict resolved (both kept), py_compile / node --check OK |
| VS2022 build 232e2cf8d | OK, rva-lint NEW=0 (incremental) |
| clean object build 8691b82b7 | rc 0, ddkobj = head numbers, rva-lint NEW=0 |
| original s63a vs new ref1/ref2, prov_compare + allowed set 74bae96b2 | IDENTICAL-FOR-N 600 of 600 |
| original run-to-run s63a vs s63b at the sim return | ctl_simret_s63a_s63b.md: only display-mode blocks (s63b display mismatch) |
| port arm display gate (rule 56a) | single screen before and after, 0x007d40b0 = 0x780 |
| port trace self-test | 22196 checks 0 fails |
| sim-return block compare | DIVERGENT, first block 0x0060cc00 |
| write watch both sides | writer 0x0045de80 on both |
| frida-<hash> folders | 83 at the start; 13 new during 18:06-18:25 while other rows ran original captures (REF c4). Mine are s63a, s63b, s63w; not attributable by name, none deleted (L0) |

Not done:
- Merge of orch/RACE-BIND-63 and a re-run on its built sha (not forwarded).
- A full-run ref1 compare of the port arm. The exe record carries the 7-range raw list and the new refs the 11-range one,
  and prov_compare asserts equal record width.
- G-CTRL / B (race-path harness row with a default-off knob).
<!-- run63-state -->

**DIVERGENT: the first sim-return compare of race state (original vs exe) differs in 231 non-masked blocks with VALUE dwords
(173 of them equal at the tick-300 record and different at the sim return). First divergent block 0x0060cc00..0x0060d000,
dword 0x0060cce8 (original 0x00000000, exe 0x006d0000), writer 0x0045de80 on both sides, source bytes = uninitialised
stack bytes of 0x00462950's `char name[16]`.** This row adds a record; it moves no stop (the render-frame AV of RO_RFWA-d1
stays, section 3).

Branch orch/REPLAY-SIMRETURN-COMPARE-62, based on orch/RACE-BIND-62 110a3fbd9 (contains cce4a49a3).

## 1. What was added (row kind: race-path harness, trace knob, exe only, default OFF; original-side capture option)

- **Exe:** `MASHED_REPLAY_TRACE_SIMRET=1` (Match/PortTop_ReplayTrace.cpp `ReplayTrace_SimRet`, read only with
  MASHED_REPLAY_TRACE on). Called from Match/PortTop_RaceFrameKnob.cpp right after `PortTop_Bound_004111c0` returns
  (the exe's call site of 0x004111c0 from the matched 0x00492d30). No bind-state file touched, no raceframe rule needed.
  It writes ONE record in the ticks.bin format (same blocks, FNV-1a, heap rule, raw ranges, [tick, N] = the last tick
  record's) at the first return after the race anchor, into `<trace dir>/simret/` (meta.json with `"simret"` marker,
  ticks.bin, ckpt00.data.bin = the image at that moment), adds `"simret"` to the main meta.json, re-hashes the dump
  against the record (counts in the main self-test), and writes watch.jsonl at that point (6a0e24f6e: the trace finish is
  not reached when the frame faults).
- **Original:** `re/frida/detorig.py --simret 0x004111c0` (detorig.js `cfg.simret`): a native CModule onEnter/onLeave
  listener attached at the race anchor (so boot, menu and load run with no listener), which at the return of the first
  call entered after the anchor stores the same record ([tick counter, N, block hashes, raw words], same code as the tick
  listener) and copies the image. Written to `<out>/simret/` (meta.json, ticks.bin, ckpt200.data.bin). ref1's argv is
  unchanged, the option is additive; ref1 is not replaced.
- Stack `verify/savelink_20261023/stacks/RFWASR.txt` = `@RFWA` + `MASHED_REPLAY_TRACE_SIMRET=1` (RO_RFWA-d1's stack).
- Scripts (copies, folder names changed): `simret62/clean_build.py` (bind62), `simret62/arm_report.py` (bind62),
  `simret62/run_orig.py` (verify/provinsitu_ref1_20261121/run_arm.py: argv unchanged). New: `simret62/simret_compare.py`
  (block-by-block compare of the two one-record directories on detorig_firstdiv.py's loader, masks, PTR and IMGPTR rules).

## 2. Builds (rule 45: clean build = git archive of the commit into a fresh folder)

| commit | object exe sha256 | ddkobj | rva-lint |
|---|---|---|---|
| dce52ee7c | 7080153e638aa588f551e58e879b5b64af4fdd5f3f4e18e6bbfce3580847168e | IDENTICAL 2610/2758, DIFFERENT 96, not-in-map 52, refusals 19 | NEW=0 |
| 6a0e24f6e | 554c41dcfad1c5eafb50a07ad0aaad5bee4c212755aaf6971344f4a993ee2d44 | IDENTICAL 2610/2758, DIFFERENT 96, not-in-map 52, refusals 19 | NEW=0 |

Logs: D:/MashedWT/REPLAY-SIMRETURN-COMPARE-62_data/builds/clean_{dce52ee7c,6a0e24f6e}.log. Same DIFFERENT count as the
stack's f0e790892 (96); IDENTICAL +1 = the base's 0x00401da0 hand-off. This row adds no unit.

## 3. Exe arms (trap 1, ROAUDINIT knobs via @RFWA -> @ROLOADRWCA, object build, clean build)

| arm | exe | record | stop |
|---|---|---|---|
| RO_RFWASR-e1 | dce52ee7c, 7080153e, clean build | simret62/arm_RO_RFWASR-e1.md | AV exe+0x39F5E (render frame), same as RO_RFWA-d1. STOP REPORT |
| RO_RFWASR-w2 | 6a0e24f6e, 554c41dc, clean build | simret62/arm_RO_RFWASR-w2.md | same AV; watch 0x0060cce0/e8/ec from tick 299 |

Both: code_trap mode 1 armed, self-test 22196 checks 0 fails, own-image data pages executable: no, race anchor tick 300
(dn_warp 3). Log line order (e1): anchor at tick 300 (:619), first call of the bound race frame (arg 50) (:621), simret
record tick 300 N 3331 phase 3 (:623), AV (:625). e1's ticks.bin against ref1: IDENTICAL-FOR-N 16 of 300, first NEW
0x67e800 at record 16 (fd_ref1_RO_RFWASR-e1.md), the same as RO_RFWA-d1: the knob does not move the tick records.
Not a score (rule 29): the run ends in the AV. RO_RFWASR-w1 (dce52ee7c with the watch) wrote no watch.jsonl (finish not
reached), which 6a0e24f6e fixed.

## 4. Original-side captures (ref1 recipe, private root D:/MashedWT/REPLAY-SIMRETURN-COMPARE-62_oroot = robocopy of PROV-INSITU-REF1_root)

| run | extra args | simret |
|---|---|---|
| s1 | `--simret 0x004111c0` | tick 300, N 3632, return 0x00492d8a (inside 0x00492d30), arg 50, 1 call after the anchor, phase 3 |
| s0 | none (control) | - |
| sw2 | `--simret 0x004111c0 --watch 0x0060cce0,0x0060cce8 --watch-from install` | same call site, N 3634 |
| sw1 | as sw2 with the watch from the anchor | no hit after the anchor |

**Control (ref1 reproduced up to and past the anchor):** `prov_compare.py s1 s0 ref1`: IDENTICAL-FOR-N 600 of 600 (menu
300, race 300; allowed blocks 15) (simret62/ctl_s1_s0_ref1.json). Against ref1/ref2 alone, s1 and s0 both DIVERGE at
tick 0 in block 0x00911c00 only (s0 also 0x00912800) (ctl_s1_ref1_ref2.json, ctl_s0_ref1_ref2.json): one VALUE dword,
0x00911f80 = 0x302 here, 0x2b4 in ref1 and ref2. Every original-side ckpt201 on D: written since 2026-12-01 holds 0x302
(25 runs of 7 rows listed), those of 2026-11-21 hold 0x2b4: an environment value of this machine since the board move,
not the --simret option (s0 has it too). [UNCERTAIN] what writes 0x00911f80: not watched in this row.

The exe and original call sites agree: the original's first post-anchor 0x004111c0 call returns to 0x00492d8a in
0x00492d30, the exe's to `_Orig_00492d30+0x5a` (wrapper return 0x15a7a, mashed_re_ddk.map), arg 50 on both.

## 5. Compare (simret62/simret_compare_s1_e1.md / .json)

`py -3.12 verify/raceload_20261203/simret62/simret_compare.py <orig s1>/simret <exe e1>/simret --exe-map
mashed_re_ddk.map --ref-main <s1> --run-main <e1>`

- record layout equal (3245 blocks x 1024 B, 2304 raw words); both dumps re-hash to their own record (0 blocks differ).
- tick 300 on both sides; N 3632 (original) vs 3331 (exe): N scopes differ (exe N = the knob's wrapped clock reads).
- block hashes differ: 387; fully masked left out; 254 remain; 23 of them explained (only MASK / PTR / IMGPTR dwords,
  e.g. 0x005f3400 and 0x005f9800 hold code pointers, original 0x00451280 / exe 0x000767e0); **231 blocks carry VALUE dwords**.
- raw words: 86 differ (VALUE 64, PTR 6, IMGPTR 8, MASK 8).
- split on the record at tick 300 (the last tick record before the call, index 299 on both sides): 3039 of 3245 blocks
  equal there. Of the 231 VALUE blocks, **173 are equal at that record and different at the sim return**, 58 already
  differed. The call window (tick-300 record -> sim return) moved 566 blocks on the original and 366 on the exe.
- **first divergent block: 0x0060cc00..0x0060d000** (lowest address with a VALUE dword; it is also the lowest of the 173
  new ones). 2 VALUE dwords: 0x0060cce8 original 0x00000000 / exe 0x006d0000, 0x0060ccec 0x00000000 / 0x0ec14758. Its
  twin 0x0068ec00 has the same pair at 0x0068ecd0 / 0x0068ecd4.
- next new VALUE blocks (address order): 0x0063c800, 0x0063dc00, 0x0063e000, 0x0063fc00, 0x00640000, 0x00641000,
  0x00642000, 0x00643000, 0x00644000, 0x0065d400, 0x00663400; 11 new blocks are in the car records 0x008815a0.
  Many are nonzero on the original and 0 on the exe (table in the .md). Writers for these were not looked for in this row.

### Writer of the first divergent block

- Original (sw2 watch, watch_orig_sw2.jsonl): 8 stores, all at pc 0x0045def5 (the instruction after the store), byte
  stores, tick 300 after record 300, N 3592 (before the anchor N 3632, so in the frame before the 0x004111c0 call):
  0x0060cce0 goes 0x74, 0x7274, 0x617274, 0x69617274 ("trai"), then 4 stores into 0x0060cce8 that leave it 0.
- Exe (RO_RFWASR-w2 watch, watch_exe_RO_RFWASR-w2.jsonl): 3 dword stores, all at `_PortTop_Bound_0045de80+0xb4`, tick
  300 rec 300: 0x0060cce0 = 0x69617274, 0x0060cce8 = 0x002a0000, 0x0060ccec = 0x100b74f0 (e1 had 0x006d0000 / 0x0ec14758:
  the values differ run to run).
- Source: re/match/s10/0045de80.c:81-84 copies 16 bytes `param_1[i]` into `t->name` (t = PTR_DAT_00612f30[param_2]) and
  into DAT_0068ecc8. Its one caller in re/match, 0x00462950 (re/match/s10/00462950.c:85, :95-96, :171), passes a stack
  `char name[16]` filled by FUN_004a2b60(name, "") and strcat(name, FUN_0041e980(param_1)): bytes after the NUL of
  "training" are not written by that code. The original's stack bytes there are 0, the exe's are not.
  (Settled in section 9 on the disassembly and the watch values.) Originally [UNCERTAIN]: that the bytes are stack residue rested on reading 00462950.c; test: watch the stack slot of `name` on both
  sides, or dump param_1[0..15] at the entry of 0x0045de80 (one line in UNCERTAIN_REGISTER.md).
- Bodies: 0x0045de80 is PROVISIONAL (re/match/PROVISIONAL.tsv:1004, 43.0%, NOT-PROVEN, c4=frida-replay in
  RACE-LOAD-WALLS-RW-3) and 0x00462950 is PROVISIONAL (PROVISIONAL.tsv:939, 88.8%, NOT-PROVEN). VERDICTS.tsv:283 (0x0045de80
  DIVERGED@300 before its memset fill fix), :284 (0x00462950 IDENTICAL-FOR-600 in situ). UNCERTAIN_REGISTER.md:51 cites
  0x00462950 (relocheck BAD at +0x252, RACE-COURSELUA-BODIES).

## 6. Checks run

| check | result |
|---|---|
| clean object build dce52ee7c, 6a0e24f6e | rc 0, ddkobj as section 2, rva-lint NEW=0 |
| exe trace self-test (dump vs record, simret included) | 22196 checks, 0 fails (e1, w2) |
| exe knob does not move the tick records | e1 vs ref1 = RO_RFWA-d1's numbers (16 of 300, 0x67e800 @16) |
| original control s1 vs s0 + ref1 | IDENTICAL-FOR-N 600 of 600 |
| original s0 / s1 vs ref1 + ref2 | DIVERGED at tick 0, block 0x00911c00 (0x00911f80 environment value), section 4 |
| simret compare | DIVERGENT, section 5 |
| original / exe write watch | section 5 |
| node --check detorig.js, py_compile detorig.py | OK |
| frida-<hash> folders | 4 new (s1, s0, sw1, sw2), 4 deleted; 19 before and after |

Not run: VS2022-only arm (not needed: the compare is on the object build), G-CTRL / B (race-path harness row, knob
default off), binder selftest (no bind state touched).

## 7. Raw files (D:/MashedWT/REPLAY-SIMRETURN-COMPARE-62_data)

sha256 lists: simret62/RAW_SHA256_RO_RFWASR-e1.txt, RAW_SHA256_RO_RFWASR-w2.txt (exe arms), RAW_SHA256_orig.txt
(orig/s1, s0, sw2 and logs). Exe arm data under arms/, original runs under orig/, exes under exes/.

## 9. Writers of the new blocks, by group (L0 follow-up, 2026-12-03)

Write watches on both sides: exe arms RO_RFWASR-wa1 / wa2 / wb1 (6a0e24f6e, 554c41dc, clean build, trap 1, watch from tick 299,
hits written at the sim return), original runs oa1 / oa2 / oa3 / ob1 / ob2 (ref1 argv + `--simret 0x004111c0 --watch <2 VAs>
--watch-from install`). Window = after record 300 and at or before the sim return (original: rec 300 and N <= the run's simret N;
exe: every hit, the file is written at the sim return). One representative dword per block; the 0x00641000..0x00644000 blocks
carry the same value pattern (0x0f6c8010 x n), so 0x006412e8 and 0x006440a8 stand for them. Table builder:
simret62/watch_table.py (reads the watch.jsonl files; the full-run table is simret62/watch_groups_AB.md). Raw hits:
simret62/watch_exe_RO_RFWASR-{wa1,wa2,wb1}.jsonl, simret62/watch_orig_{oa1,oa2,oa3,ob1,ob2}.jsonl.

### Group A: 0x0063c800..0x00644000 (9 new VALUE blocks: 0x0063c800, 0x0063dc00, 0x0063e000, 0x0063fc00, 0x00640000, 0x00641000, 0x00642000, 0x00643000, 0x00644000)

| dword | original writer in the window (N, anchor = simret N) | value | exe |
|---|---|---|---|
| 0x0063c804 | 0x0041a942 in 0x0041a8d0 (N 3624, anchor 3633) | 0x00020003 | no write from tick 299 on, 0 |
| 0x0063dc10 | 0x004223c1 in 0x004223b0, then 0x004c1894 in 0x004c1840 x6 (N 3605); stack 0x004c1840 <- 0x004222f0 <- RpClumpForAllAtomics 0x004e66d0 <- 0x004223b0 <- 0x0041fe10 | 0x3e600d1b | no write, 0 |
| 0x0063e004 | 0x00420608 in 0x00420420 (N 3615, anchor 3631) | 0x153434a0 | no write, 0 |
| 0x0063fc8c | 0x00421aa4 in 0x00421a90 (N 3623) | 0x0063fb90 | no write, 0 |
| 0x006412e8, 0x006440a8 | 0x00422503 in 0x004224d0 MenuSlotInit <- 0x00420420 (N 3604 / 3622, anchor 3632) | 0x0f731070 | no write, 0 |

(Zero fills by 0x004b6520 -> 0x004b64e0 also hit these words; zero on both sides, no divergence from them.)

- Every original store is in the tick-300 frame BEFORE the race anchor (N 3595..3624 < anchor 3631..3633), i.e. in the end
  of the race load, not in 0x004111c0.
- Static callers (re/match sources): 0x00420420 <- 0x0040d110 (and 0x0041fe10); 0x0041fe10 <- 0x00420420; 0x0041a8d0 <-
  0x0040d110 (and 0x0041a4a0); 0x00421a90 <- 0x004220d0 <- 0x0040d110; 0x0040d110 <- 0x0040d270 (Course::Finish).
- **Exe class: stand-in.** On the RFWA stack, 0x0040d110 is the PORT-OT-RACE counting stand-in
  (Match/PortTop_StandInsRL.cpp:46, :87; e1 log line 609 "rva 0x0040d110: stand-in (PORT-OT-RACE)"): `MASHED_OT_RL_D110` is
  not in the stack (RUNLOG env), so the byte-matched PortTop_Bound_0040d110 does not run and none of 0x00420420, 0x0041a8d0,
  0x004220d0 / 0x00421a90, 0x0041fe10 / 0x004223b0 / 0x004c1840 runs. The exe makes no store to any of the six dwords in the
  window (wa1, wa2: 0 hits on them).

### Group B: car records 0x008815a0 (11 new VALUE blocks, 4 cars x 0xd04)

Watched: car 0 +0x90 (0x00881630), +0x4a4 (0x00881a44), +0x5bc (0x00881b5c), +0x67c (0x00881c1c), car 1 +0x90 (0x00882334).
The other cars' new blocks hold the same offsets and the same original values (e.g. 0x3e600d1b at +0x90 of every car).

| dword | original writer (in 0x004111c0: N = simret N, ob2 stack 0x0046b540 <- 0x004111c0) | orig value | exe writer (tick 300, rec 300) | exe value |
|---|---|---|---|---|
| car0 +0x90 | 0x0046b1e9 in 0x0046b1c0 VehicleSlotAabbExpand | 0x3e600d1b | `_PortTop_Bound_0046b1c0+0x34` | 0x00000000 |
| car1 +0x90 | same | 0x3e600d1b | same | 0x00000000 |
| car0 +0x4a4 | 0x0046ba06 in 0x0046b540 VehicleSpawnInit | 0x3f2d93d1 | `_PortTop_Bound_0046b540+0x4c6` | 0x3ee8a2d2 |
| car0 +0x5bc | 0x0046b968 in 0x0046b540 | 0x3fe8ce63 | `_PortTop_Bound_0046b540+0x42b` | 0x00000000 |
| car0 +0x67c | 0x0046b968 in 0x0046b540 | 0x4002f7c0 | `_PortTop_Bound_0046b540+0x42b` | 0x00000000 |

- Same writer RVAs on both sides, inside the race frame (re/match/t01g/004111c0.c:472-474: `FUN_0041f000(i, buf);
  FUN_0046b1c0(i, buf); FUN_0046b540(i);`).
- **Exe classes:** 0x0046b1c0 = PROVISIONAL body, VS2022 compile (re/match/PROVISIONAL.tsv, 97.7%, NOT-PROVEN; not in the
  object build's BYTECHECK.tsv). 0x0046b540 = DDK object linked, ddkobj DIFFERENT (BYTECHECK.tsv: 961 differing bytes from
  +0xae, re/match/s11/0046b540.c; hooks.csv c4=frida-replay). Neither is a stand-in or a stop.
- **Input of +0x90:** 0x0046b1c0 writes `r->p[4].x = param_2[0]` (re/match/s11/0046b1c0.c:48), and `param_2` = `buf`, filled by
  0x0041f000 TimerSlotDataCopy (exe: byte-matched, BYTECHECK IDENTICAL), which copies the 24-byte field +0x230 of record
  DAT_0063d9e0[car] (re/match/s04/0041f000.c:44-49; car 0: 0x0063d9e0 + 0x230 = 0x0063dc10). 0x0063dc10 is group A: original 0x3e600d1b (written in the load tail by 0x004c1840), exe 0. The original's
  car +0x90 value 0x3e600d1b equals its 0x0063dc10 value. So group B +0x90 is group A's 0x0063dc10 table read through the
  byte-matched 0x0041f000: the divergence enters at the 0x0040d110 stand-in, not in 0x0046b1c0.
- [UNCERTAIN] 0x0046b540's +0x4a4 / +0x5bc / +0x67c read the points 0x0046b1c0 wrote (re/match/s11/0046b540.c:198-217 reads
  c->pts / c->center); rests on reading the source. Test: the same compare with 0x0063dc10.. filled on the exe
  (MASHED_OT_RL_D110 path bound), or a watch on the point reads.

### name[16] (0x0045de80 / 0x00462950), settled on the disassembly and the watch values

- The copy: original 0x0045ded8..0x0045defc loads `param_1` from [esp+0x1c] and copies 16 bytes one at a time into t->name and
  0x0068ecc8 (`mov bl,[eax]; mov [ecx+eax],bl; mov bl,[eax]; mov [esi+eax],bl`, edi = 0x10). The watch values are therefore
  param_1's bytes: original param_1[8..11] = 0 (sw2 hits 5..8 at 0x0060cce8 leave 0), param_1[12..15] = 0 (simret dump
  0x0060ccec = 0, no other writer); exe param_1[8..15] = 00 00 6d 00 58 47 c1 0e (e1) / 00 00 2a 00 f0 74 0b 10 (w2).
- The fill: original 0x00462950 (sub esp,0x98) zero-fills only `path` (byte [esp+0x24] = 0 at 0x0046296d, then rep stosd
  0x1f dwords + stosw + stosb from esp+0x25: 128 bytes, 0x00462972..0x00462986). `name` is at esp+0x14 (0x004629c7, after
  `add esp,0x18` at 0x004629b7) and gets only sprintf(name, "") (0x004629a5, 0x004a2b60 with 0x005cc4de "") and the inline
  strcat of FUN_0041e980's string (0x004629c0..0x004629e7). Bytes after the copied NUL are never written by 0x00462950 on the
  original. Its zeros there are what earlier frames left at that stack position.
- **Which body fills it on the exe:** 0x00462950 = PROVISIONAL body, VS2022 compile (re/match/PROVISIONAL.tsv:939, 88.8%,
  NOT-PROVEN, relocheck BAD at +0x252 per UNCERTAIN_REGISTER.md:51), NOT a byte-identical source, so its frame (and where
  `name` sits) and the residue under it differ. 0x004a2b60 is CRT sprintf (hooks.csv C4 libid). The divergence is stack
  residue through a frame-layout difference, as L0 stated. Not settled: which earlier frame left the original's zeros
  (both sides' residue writers); that needs a stack watch at the address of `name`, not run.

## 10. Not done / next (after section 9)

- 0x0040d110's subtree is the producer of group A (and, through 0x0041f000, of group B +0x90, section 11). Its callees on the
  `MASHED_OT_RL_D110=1` path are named stops (0x0040cea0 / 0x0041a8d0 / 0x00420420, Match/PortTop_BulkStops.cpp); binding them
  is a raceload bind-state row (the stack's), not this one.

## 8. Not done / next

- The 172 other new VALUE blocks have no writer named. The ones nonzero on the original and 0 on the exe in
  0x0063c800..0x00644000 and the car records are the race frame's own state; they are the next watch targets.
- 0x00911f80 environment value: ref1/ref2 differ from every run since 2026-12-01; a refreshed reference or a mask row is
  L0's call.
