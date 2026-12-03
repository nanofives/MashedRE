# ORACLE-REPEATABILITY-62 (run 62, claude3, Opus 5.5 medium, 2026-12-03): does the ref1-recipe oracle repeat on this machine?

Committed on orch/RACE-TICK-SRC-0053DEA0 (it also closes that row's [UNCERTAIN]). Every number below is in a file in this folder.

## Runs

All on the ref1 recipe (verify/match_20261203/src53dea0/run_orig.py = the ref1 argv, root D:\MashedWT\REPLAY-SIMRETURN-COMPARE-62_oroot,
a robocopy of PROV-INSITU-REF1_root), LIVING-PC, 2026-12-03:
- no-body controls: s0 (REPLAY-SIMRETURN-COMPARE-62, early morning), c0, c1 (08:17-08:18), d1..d6 (08:39-08:44, back to back); x1 =
  counter only (`--prov-count 0x0053dea0`, no body) at 08:20.
- body runs (0x0053dea0): a1, a2 (08:15-08:16), x2 (body + watch, 08:34), a3, a4 (08:35-08:36).
- watch run w1 (no body, `--watch 0x007dd000,0x0068bcec --watch-from install`, 08:47).
- references: ref1, ref2 (D:/MashedWT/RO-REF-NAME_data, 2026-11-16).
Raw sha256: RAW_SHA256.txt (a*, c*, x*), RAW_SHA256_repeat.txt (d1..d6, w1).

## 1. IDENTICAL-FOR-600 counts (repeatability.py -> repeat_controls_pairs.tsv, repeat_controls_summary.txt)

Rule: all 600 records, a block counts when its hash differs, except blocks wholly covered by the mask files (warp_normalize.tsv +
replay_masks.tsv) and the 10 blocks ref1 and ref2 themselves disagree on (one fixed allowed set for every pair, the prov_compare
rule with ref1 / ref2 as the reference pair); raw words likewise, heap-pointer pairs left out.

| pairs | IDENTICAL-FOR-600 |
|---|---|
| ref1 vs ref2 | 1 of 1 |
| control vs control (10 no-body runs, 45 pairs) | **28 of 45** |
| control vs ref1 | **0 of 10** |
| control vs ref2 | **0 of 10** |

Under the stricter oracle rule without any allowed set (detorig_firstdiv NEW blocks, repeat_pairs.py; trial on ref1 / c0 / c1),
no pair repeats: c0 vs c1 is IDENTICAL-FOR-N 1 of 600 (block 0x00614400 at record 1), because blocks such as 0x00614400 /
0x00771800 move between any two unmodified runs. The oracle only repeats modulo an allowed set.

## 2. Every non-identical pair (blocks, words, first tick)

| block | in which pairs | words (dumps, repeat_controls_words.tsv) | first record |
|---|---|---|---|
| 0x00773c00 | every control vs ref1 / ref2 (20) | 0x00773c4c..0x00773c80: the exe path string (ref1's root folder name against this root's); 0x00773d60: kernel32 pointer (0x75d8e8c0 in ref1, 0x74b3e8c0 here) | 0 (tick 1) |
| 0x00911c00 | every control vs ref1 / ref2 (20) | 0x00911f80 = 0x302 here, 0x2b4 in ref1 / ref2 (the machine value since 2026-12-01) | 0 |
| 0x00912800 | controls vs ref1 / ref2 except x1 (18); x1 vs every other control (9) | 0x00912b34 / b44 / b54 / bb4 / bc4 / bd4: 4 in ref1, ref2 and x1, 0 in the 9 plain controls | 0 |
| 0x0068bc00 | d2 vs every other control (9), d2 vs ref1 / ref2 (2) | 0x0068bcec = 4 and 0x0068bcfc = a heap pointer in d2; 0 in every other control | 0 |

Single-record blips outside the allowed-set view (block_records.py, raw block hashes, block_records_7dcc_controls.txt): blocks
0x007dcc00 / 0x007dd000 differ at records 303 and 311 between controls (s0 against the rest; d2 against the rest at 303; 21 of 66
pairs, refs included). In those records 0x007dd000.. holds name strings (`1_4_RD_27`-like text) in one run and pointers / sizes in
the other: the same buffer caught at a different fill moment.

## 3. Writers (watch run w1, w1/watch.jsonl; x2 for 0x0068bcec)

- 0x007dd000: 0 stores seen from the 54 watched threads over the whole run, while its value alternates 8 times between records 302
  and 311 in w1 itself. It is not written by a CPU store on a watched thread: a file-read buffer (kernel I/O) or a thread created
  after the last arm. [UNCERTAIN] which: needs the I/O call that targets 0x007dd000 (ReadFile / overlapped read hook).
- 0x0068bcec: one store per run, of 0, at tick 0 by pc 0x0045a736 (0x0045a6b0's range, the powerup init) on the main thread (w1 and
  x2). The value 4 did not occur in either watched run, so its writer is not observed. [UNCERTAIN]: the store of 4 comes from code the
  watch does not cover in those runs (a thread created between the install and the warp is armed only at the warp).
- 0x00912b34.., 0x00911f80: not watched in this row.

## 4. Correlation (state_snap.jsonl: processes, test-slot, lock every ~15 s from 08:40)

- Other game processes: none. Every snapshot from 08:40 to 08:48 shows only this row's MASHED.exe (no SimCity, no other MASHED, no
  mashed_re); the game lock held by this row; test-slot one busy slot (this row's run), commit 20.2-21.3 GB of 63.9, 28-31 GB RAM
  free, CPU 10-30 % with short 90-100 % spikes.
- d2 (the one deviant control) ran back to back between d1 and d3, under the same conditions as d3..d6 (clean). Its window has a
  single snapshot (08:40:06, MASHED.exe only, lock held), taken before the test-slot field worked.
- First boot after idle vs back to back: deviants a1 (first after a 2-minute gap), a2, d2 (back to back), a3 (after the 13-minute
  watch run); clean c0, c1, d1, d3..d6, a4 (both kinds). No pattern.
- Timing: every run anchors at N 3630..3634 with dn_warp 108; deviant and clean runs overlap. Per-tick wall time is not logged; each
  d-run took about 58 s from launch to exit.
- Result: no correlation with load, other processes or run order in these runs. The 0x0068bc00 / 0x00912800 states behave as
  per-boot coin flips: 0x00912800 = "4" in ref1, ref2, x1 and 0 in 9 controls; 0x0068bc00 = "4" in d2, a1, a2, a3.

## 5. This run's replay-based PROVISIONAL binds (re/match/PROVISIONAL.tsv on orch/RACE-BIND-62 d3bdcbd39, evidence dated 2026-12-03)

| rva | % | replay runs | evidence |
|---|---|---|---|
| 0x004b42c0 | 89.0 | 2 of 2 IDENTICAL-FOR-N 600 (h2, h3 vs fresh c0 / c1, 0 allowed blocks), 10,635 calls | verify/raceload_20261203/RESULT_RACE-TICK-SRC-FRAME-62.md |
| 0x004228f0 | 90.0 | 2 of 2 (j2 vs c0, j3 vs c1, 0 allowed blocks), 10,135 calls | same |
| 0x0045efe0 | 89.8 | 1 of 1 IDENTICAL-FOR-600 (2,724 calls) + IDENTICAL-FOR-2724 on the 2026-11-11 long race | verify/raceload_20261203/RESULT_RACE-TICK-SRC-AUDIO-62.md |
| 0x005c7330 | 100 (now byte-identical, row dropped) | listed on the replay first (b69cbb4af), then matched (73eaa5470) | same |
| 0x004cca80 | 43.6 | 1 of 1 (ip1 vs s0 / s1), 55,906 calls after the warp | verify/rwcorehand_20261203/RESULT_RWCORE-HAND-3-AFTER-ANCHOR.md |
| 0x0053dba0 | 84.0 | 2 of 2 (dba0_a1, a2 vs fresh controls), 16 calls | verify/match_20261203/RESULT_RACE-TICK-SRC-53DBA0-430250.md |
| 0x0053dea0 | 88.8 | 2 of 5 strict (a4, x2); 5 of 5 once 0x0068bc00 and the 0x007dcc00 / 0x007dd000 blips are known run variance (section 6) | verify/match_20261203/src53dea0/RESULT_RACE-TICK-SRC-0053DEA0.md |
| 0x005cb2a0 | bytes identical (hand asm) | not a replay listing | verify/rwcorehand_20261203/RESULT_RWCORE-HAND-3-AFTER-ANCHOR.md |

Run 61's rows dated 2026-12-02 (0x00487280, 0x00538d60, 0x0046b1c0, 0x00559ee0, 0x00539ec0, 0x00455f50) are in the same file. Every
row above was judged against one or two controls; with 17 of 45 control pairs differing in a whole-run block, a 1-of-1 or 2-of-2
verdict carries the run-variance risk measured here.

## 6. The 0x0053dea0 [UNCERTAIN], closed

(a) 0x0068bcec / 0x0068bcfc at tick 1 differ between no-body controls (d2 against the other 9). (b) Blocks 0x007dcc00 / 0x007dd000
differ in single records (303, 311) between no-body controls (s0, d2). Both happen without the body, so the a1..a3 differences are
run variance and the body is clean on this evidence: 5 of 5 body runs agree with the controls outside those two run-variance cases.

## Not done

- The writer of the value 4 at 0x0068bcec / 0x00912b34.., and of the 0x007dd000 buffer (section 3).
- frida-<hash> folders: 7 new after d1..d6 and w1; deleting them was refused by the session's permission classifier, so they remain
  in %LOCALAPPDATA%\Temp (named in frida_left.txt).
