# Replay plan: 0x0055bbf0, 0x00563090, 0x0055cbf0, 0x00567350 (PROV-INSITU ref1 form), prep only (RULE 12)

Scope added by L0 after the 2026-12-01 18:08 reboot. Bodies are those of orch/RACE-LOAD-STOP-0055BBF0 @ 845d447fe (queued
for the drain). Their replays count only once that branch merges. Nothing below has run: L0 HOLD (RULE 23), the console is
locked. This row's own knob boot kb1 (VS2022 exe, 18:1x) failed the same way: `InitD3D9: CreateDevice(...) -> fail hr=0x8876086C`
on every device type (D:/MashedWT/RACE-LOAD-STOP-00574920_data/kb1.log, root mashed_re.log).

## Bodies (linked 2026-12-01 from the tip sources, worktree restored to the branch head after)

The three source files plus re/console/pc_funcs.csv were checked out from 845d447fe into this worktree, linked with
re/tools/prov/provlink.py, and restored with `git checkout HEAD --` / removed (`git status` clean after).

| rva | source (845d447fe) | provlink | blob | write set (frame/abs_in/...) | out |
|---|---|---|---|---|---|
| 0x0055bbf0 | re/match/rwl05/0055bbf0.c | OK | 384 B | w=0/0/4 | D:/MashedWT/RACE-LOAD-STOP-00574920_data/bodies_0055bbf0.json |
| 0x00563090 | re/match/rwl06/00563090.c | OK | 176 B | w=0/0/2 | D:/MashedWT/RACE-LOAD-STOP-00574920_data/bodies_00563090.json |
| 0x0055cbf0 | re/match/rwl05/0055cbf0.c | OK | 336 B | w=0/0/1 | D:/MashedWT/RACE-LOAD-STOP-00574920_data/bodies_0055cbf0.json |
| 0x00567350 (added by L0, decided (Claude)) | re/match/rwl06/00567350.c @ orch/RACE-LOAD-SRC-00567350 73b308812 (match.py 83.2%, tc rw9044) | OK | 640 B | w=0/0/30 | D:/MashedWT/RACE-LOAD-STOP-00574920_data/bodies_00567350.json |
| all three (bbf0/3090/cbf0) | | OK x3 | | | D:/MashedWT/RACE-LOAD-STOP-00574920_data/bodies_bbf0_3090_cbf0.json |

(the % column provlink prints is its stale measure table, not the tip's match.py score)

## Arms (one body live per arm, two repeats each; the same root and control as 0x00574920)

Root D:\MashedWT\RACE-LOAD-STOP-00574920_root (binaries = ref1 root). Control: c2 (this row, no body, IDENTICAL-FOR-600 vs
FIX-0055F800-CRASH c0/c1). Lock status line is logged by run_arm.py before each launch. Run from the worktree:

```
D=D:/MashedWT/RACE-LOAD-STOP-00574920_data
test-slot bash -c "py -3.12 verify/raceload_20261201/run_arm.py b1 --prov $D/bodies_0055bbf0.json --prov-rvas 0x0055bbf0; py -3.12 verify/raceload_20261201/run_arm.py b2 --prov $D/bodies_0055bbf0.json --prov-rvas 0x0055bbf0; py -3.12 verify/raceload_20261201/run_arm.py s1 --prov $D/bodies_00563090.json --prov-rvas 0x00563090; py -3.12 verify/raceload_20261201/run_arm.py s2 --prov $D/bodies_00563090.json --prov-rvas 0x00563090; py -3.12 verify/raceload_20261201/run_arm.py k1 --prov $D/bodies_0055cbf0.json --prov-rvas 0x0055cbf0; py -3.12 verify/raceload_20261201/run_arm.py k2 --prov $D/bodies_0055cbf0.json --prov-rvas 0x0055cbf0; py -3.12 verify/raceload_20261201/run_arm.py p1 --prov $D/bodies_00567350.json --prov-rvas 0x00567350; py -3.12 verify/raceload_20261201/run_arm.py p2 --prov $D/bodies_00567350.json --prov-rvas 0x00567350"
```
(background, timeout 7200000; run_arm.py takes the game lock itself, test-slot outside)

Compare each against the c0/c1 pair and against c2 (0 allowed blocks):
```
py -3.12 re/frida/prov_compare.py $D/<arm> D:/MashedWT/FIX-0055F800-CRASH_data/c0 D:/MashedWT/FIX-0055F800-CRASH_data/c1 --json $D/<arm>.c0c1.json
py -3.12 re/frida/prov_compare.py $D/<arm> $D/c2 $D/c2 --json $D/<arm>.c2.json
```
Required per body: install 1 site / 0 failed, prov rows executed >= 1 (0x00563090 / 0x0055cbf0 are reached through the .rdata
tables 0x005e5330 / 0x005e4fd8 slot +0x18, not by a direct call: an executed count of 0 means the table path is not taken on the
ref1 race, so the arm says nothing about the body). A body that diverges goes in the RESULT's first line.

## Then the committed object build arm (after the console is back)

```
A4_PLAN=1 A4_EXE=mashedmod/build/ddkobj/mashed_re_ddk.exe A4_ROOT=D:/MashedWT/RACE-LOAD-STOP-00574920_root A4_OUT=D:/MashedWT/RACE-LOAD-STOP-00574920_data/arms py -3.12 verify/savelink_20261023/run_arms.py RO_ROLOADRWCA-b1
```
plan printed 2026-12-01: exe mashedmod/build/ddkobj/mashed_re_ddk.exe, limit 300, MASHED_ORIG_TOP=1, MASHED_OT_RACELOAD=1,
MASHED_OT_AUDIOINIT=1, MASHED_OT_AUDIOTHREAD_STANDIN=1, MASHED_ORIG_TOP_RWMOD=1, MASHED_OT_CODEPTR=1. Live form: the same env
without A4_PLAN, as `test-slot bash -c "py -3.12 <orch-wt>/re/orchestrator/mashed_lock.py run --label RACE-LOAD-STOP-00574920 -- ..."`.
Knob boot first: `PORTTOP_OUT=$D test-slot bash -c "py -3.12 <orch-wt>/re/orchestrator/mashed_lock.py run --label RACE-LOAD-STOP-00574920 -- py -3.12 verify/porttop_20261108/knob_boot.py kb2 D:/MashedWT/RACE-LOAD-STOP-00574920_root 300 MASHED_ORIG_TOP=1 MASHED_DETERMINISTIC=1 MASHED_DET_FRAMES=600"`.
