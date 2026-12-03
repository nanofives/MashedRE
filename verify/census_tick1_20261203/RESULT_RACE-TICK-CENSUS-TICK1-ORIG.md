Census row met: the original on the ref1 recipe runs 206 functions from the race anchor to the end of race tick 1 (34,270 B). 181 of them run inside race tick 1 on the main thread (29,888 B): bound 130 (26,209 B), c4_unbound 44 (2,977 B), source_not_c4 2 (168 B), no_source 4 (498 B), no_row 1 (36 B). Ticks 1-300: 959 functions inside the ticks (336,699 B), 425 of them bound. Evidence row on the original, no score (rule 28: no port arm).

# RESULT RACE-TICK-CENSUS-TICK1-ORIG (run 62)

Worker claude-opus-5-5 medium (claude2, then moved to claude3 after a 2.7 h permission prompt). Branch
`orch/RACE-TICK-CENSUS-TICK1-ORIG` from orch/integration 50a1fec43. Worktree D:\MashedWT\RACE-TICK-CENSUS-TICK1-ORIG, arm root
D:\MashedWT\RACE-TICK-CENSUS-TICK1-ORIG_root (robocopy of original\ plus original\mashed_image.bin sha256 81cc7775..., rule 15;
MASHED.exe b9977dab..., gamesave.bin bd187881..., d3d9.dll 47901951..., the ref1 values). Raw data D:\MashedWT\RACE-TICK-CENSUS-TICK1-ORIG_data.

## 1. Tool and recipe (settles the study's [UNCERTAIN] T2-STUDY-TICK1-COUNT tool question)

coverage_census.py does not run on the ref1 recipe: it drives its own warp (track 0, mode 10, no virtual clock, no input script)
and records first hits only, no counts and no caller. So the census was added to the ref1 harness itself as a flag:
`re/frida/detorig.py --census-sites <file>` (agent `censusArm` in re/frida/js/detorig.js). Method:
- at the race anchor (main thread, inside the clock call that sees DAT_00771968 == 3, after the `race` message so the witness
  bytes are the unarmed ones) every site gets 0xCC; a native vectored handler, first in the chain (no Interceptor, no JS per
  call), counts the hit, restores the byte, single-steps one instruction (TF) and writes 0xCC back, so every call is counted.
- the race tick entry 0x004111c0 splits the counts: tick_n = its main-thread enters; an int3 at the return address of each
  enter closes that tick. Counting stops at the leave of enter #300.
- per site: calls before enter#1, in tick 1, in ticks 1-300, enter#1..leave#300 (in or between ticks), on other threads, first
  call order, first return address, first thread.
- sites (verify/census_tick1_20261203/sites.tsv, build_sites.py): hooks.csv RVAs union re/console/pc_funcs.csv entries, in an
  executable section and an instruction start: 6,590 sites; 35 excluded (excluded.tsv: 34 hooks.csv rows outside every pc_funcs
  body, and 0x0040e430). 3 sites are skipped at arm time because the agent itself hooks them with Interceptor and their live byte
  is not the disk byte: 0x00493390 (tick listener), 0x00497310 (input), 0x004a4bb7 (entry point). They are not counted.
- driver: verify/census_tick1_20261203/run_census.py = the ref1 argv of verify/ro_20261116/REFERENCE_RO-REF-NAME.json with
  label/out, --timeout 3600 (wall-clock limit only) and --census-sites. Run under test-slot outside and mashed_lock inside.

Recipe check (c4 against ref1, detorig_firstdiv.py with the REFERENCE masks/ignore, fd_ref1_c4.md; detorig_ticks.py with
0x00692400 also ignored, ticks_ref1_c4_ign692400.txt; checkpoint diffs ckpt_diff_ref1_ref2_c4.txt):
- load and anchor unchanged: anchor N 3632, dn_warp 108 (ref1 108), 600 ticks, rc 0.
- records 0..299 (to the anchor): no NEW block. Full .data at the tick-299 dump: 19 words differ from ref1 that do not differ
  between ref1 and ref2, all already present before arming (blocks 0x773c00, 0x7de000, 0x7e9400, 0x911c00, run-dependent pointers).
- race tick 1 (the tick-301 dump, the boundary after the frame holding enter#1/leave#1): car records 0x008815a0..+0x3410 identical
  to ref1; the only new word against tick 299 is one in the render-batch block 0x00692400 (0x00692504/0x00692514/0x00692524 hold
  pointer, pointer, 1 in ref1 and 0, 0, 0 under the census at that dump). The tick-1 list is therefore from a race tick whose car
  state matches ref1.
- after tick 1 the census perturbs the original: detorig_ticks IDENTICAL-FOR-N 301 of 600 with 0x00692400 ignored; NEW car blocks
  0x881c00/0x882c00/0x883800/0x884400 from record 301, 0x63d800 / 0x896400 / 0x896800 from 302, 0x882800 from 451. At the tick-600
  dump 44 more words differ, e.g. each car record +0x944..+0x994 holds 0x3ff9f098 (1.95265484), 0x0040956d, a pointer, a count in
  ref1 and 0 under the census. [UNCERTAIN] cause (reading: exception dispatch overwrites uninitialized stack that the game copies);
  so the ticks 1-300 set can differ from the unperturbed race in branches after tick 1. Register line
  RACE-TICK-CENSUS-TICK1-ORIG (census perturbs ticks 2..300), test there.

Runs: c1 (died: unclaimed single-step 0x80000004, fixed by claiming stray TF steps), c2 (tick 1 complete, then AV), c3 (AV at
EIP 0x0040e3cd in tick 2: the pc_funcs entry 0x0040e430 is the jump table of jmp [eax*4+0x40e430] at 0x0040e3a9, so its int3 sent
case 1 to 0x0040e3cc mid-instruction; the same entry crashed T2-RACEPATH-CENSUS, register line 61 SETTLED 2026-11-16), c4 (site
0x0040e430 dropped: 300 race ticks counted, 6,708,099 counted calls, 0 stray steps, 0 foreign int3, 0 nested tick enters, 0
pending overflow, 0 retbp calls on other threads, rc 0). All numbers below are c4.

## 2. Race tick entry

0x004111c0 is called once per race tick from 0x00492d30 (return address 0x00492d8a, tick1_ordered.tsv row 5), first call at
counted seq 5 after the anchor; 300 enters, 0 nested. Leave of enter#1 at seq 3306; leave of enter#300 at clock N 6998.

## 3. Tick 1 (tick1_ordered.tsv, 206 rows, first-call order)

Window = anchor to the leave of 0x004111c0 enter#1. Columns: first_order, rva, name, calls_pre_tick1 (main thread, anchor..enter#1),
calls_tick1 (main thread inside tick 1), first caller function (pc_funcs body of the first return address; `~` = nearest preceding
entry when the address is outside every body, `ext` = outside MASHED.exe), first return address, first_where, first tid, size,
state, confidence, match %, provisional, bound_in, stop_in, subsystem, source. State rules: wall_states.py (bound = bind/reuse in
any re/tools/bind/state plan; c4_unbound; source_not_c4; no_source; no_row), on this tree (= head 50a1fec43); size = pc_funcs
body_size. hooks.csv base-relative rows are looked up at rva + 0x00400000 (wall_states.py does not).

| set | bound | c4_unbound | source_not_c4 | no_source | no_row | all |
|---|---|---|---|---|---|---|
| tick-1 window (206) | 131 / 26,212 B | 68 / 7,356 B | 2 / 168 B | 4 / 498 B | 1 / 36 B | 206 / 34,270 B |
| called inside tick 1, main thread (181) | 130 / 26,209 B | 44 / 2,977 B | 2 / 168 B | 4 / 498 B | 1 / 36 B | 181 / 29,888 B |

The other 25 window rows: 3 run before enter#1 only (0x004a4220 __allmul, 0x004a4170 __alldiv, 0x005c9d00), 22 run on another
thread during tick 1 (audio / CRT).

Not bound and called inside tick 1 (order, rva, calls, first caller, size, state, match %):
CRT: 28 0x004a3440 CrtStackProbe 36 (0x005646c0) 61 c4_unbound; 32 0x004a8828 140 (0x005c229b) 113 c4_unbound; 52 0x004a70d5 24 67
c4_unbound; 53 0x004a338d 24 (0x00487280) 174 no_source; 54 0x004a70a5 24 23 c4_unbound; 55 0x004a713b 24 (ext) 42 c4_unbound;
56 0x004a7047 24 60 c4_unbound; 57 0x004ae17b 24 254 no_source; 58 0x004a820b 24 546 c4_unbound; 59 0x004a879e 24 89 c4_unbound;
60 0x004a877a 24 36 c4_unbound; 61 0x004a842d 24 40 c4_unbound; 62 0x004a2be9 __security_check_cookie 25 14 c4_unbound 50.0;
91 0x004a5984 CrtSehProlog 1 59 no_source; 92 0x004a5f4a 35; 94 0x004a5fbf 136; 95 0x004ac3ab 42; 97 0x004a4fc1 write_char 14 51
100.0; 98 0x004a6047 42; 99 0x004a2d18 11 no_source; 100 0x004a5f9c 35; 102 0x004a59bf CrtSehEpilog 17 (all c4_unbound unless named).
RW / render: 50 0x004dc410 48 (0x004c3df0) 139 source_not_c4 2.2; 108 0x00474d30 24 (0x004e66d0) 36 no_row; 110 0x004b5300 4
(0x004e66d0) 29 source_not_c4.
Game (all c4_unbound, match 100.0): 126 0x00412880 thunk_FUN_00412190; 140 0x004b64e0 54; 144 0x004773f0 64; 156 0x00413fa0;
157 0x0042fe80 GetRaceEndFlag; 163 0x004547c0; 165 0x00454170; 167 0x004e4440; 169 0x00454fa0; 170 0x00454ff0; 171 0x00458360;
172 0x00458020; 173 0x00457ba0 32; 174 0x0045b810; 175 0x0045b360; 176 0x00454e40; 177 0x00454bd0; 178 0x00454c00; 179 0x0045ba10
4 (caller 0x0045be90); 182 0x00418a30; 183 0x00418e30; 184 0x00418de0; 189 0x004190f0; 193 0x00421c50; 197 0x0041adb0; 203 0x0041c380.

## 4. Ticks 1-300 (ticks1_300_set.tsv, 1,523 rows = every function counted after the anchor, any thread)

| set | bound | c4_unbound | source_not_c4 | no_source | no_row | all |
|---|---|---|---|---|---|---|
| inside ticks 1-300, main thread | 425 / 81,716 B | 332 / 100,742 B | 80 / 77,005 B | 112 / 75,171 B | 10 / 2,065 B | 959 / 336,699 B |
| enter#1..leave#300, main thread, in or between ticks | 799 / 135,996 B | 435 / 117,784 B | 114 / 107,622 B | 118 / 77,853 B | 24 / 8,172 B | 1,490 / 447,427 B |
| anywhere after the anchor, any thread | 799 / 135,996 B | 466 / 122,678 B | 114 / 107,622 B | 120 / 77,874 B | 24 / 8,172 B | 1,523 / 452,342 B |

Columns: calls_in_ticks_1_300, calls_span_enter1_leave300, calls_between_ticks, calls_tick1, calls_pre_tick1, calls_other_threads,
first_order, first_where, then the same state columns as section 3. Caveat: section 1, ticks 2..300 are perturbed.

## 5. Cross-check: run 61 stops in the tick-1 list

| stop | tick-1 order | calls in tick 1 | first caller | state |
|---|---|---|---|---|
| 0x00538d60 | 40 | 36 | 0x00538c80 | bound |
| 0x0046b1c0 | 114 | 4 | ~0x0040fc00 (return address outside every pc_funcs body) | bound |
| 0x00412190 | 127 | 1 | 0x0040bd80 | bound |
| 0x00559ee0 | 130 | 12 | 0x0047d080 | bound |
| 0x00454a20 | 161 | 1 | 0x0045be90 | bound |
| 0x0045ba10 | 179 | 4 | 0x0045be90 | c4_unbound (today's stop) |
| 0x004b5750 | not in the tick-1 window and not executed after the anchor at all | | | |

The six present stops appear in the order run 61 met them. Not-bound functions whose first tick-1 call comes after 0x0045ba10
(order 179): 7, all c4_unbound at 100.0: 0x00418a30, 0x00418e30, 0x00418de0, 0x004190f0, 0x00421c50, 0x0041adb0, 0x0041c380
(427 B). Not-bound functions first called before it: 43 (orders 28..178, section 3); 51 not-bound in tick 1 in all. Which of those the object build already
covers on its own path (its CRT, stand-ins) is not measured here: [UNCERTAIN], port-side map.

## 6. Checks run

| check | result |
|---|---|
| build_sites.py (anchor exe in the arm root) | 6,590 sites, 35 excluded |
| c1 arm | died 0x80000004 after the anchor (stray single-step), fixed |
| c2 arm | tick 1 complete (census_t1), AV before tick 2 |
| c3 arm | AV at 0x0040e3cd in tick 2 (jump-table site 0x0040e430), site dropped |
| c4 arm | 300 race ticks, rc 0, stats in summary.txt |
| detorig_firstdiv ref1 vs c4 | IDENTICAL-FOR-N 300 of 600, first NEW block 0x692400 at record 300 (fd_ref1_c4.md) |
| detorig_ticks ref1 vs c4, 0x692400 ignored | 301 of 600, NEW car blocks from 301 (ticks_ref1_c4_ign692400.txt) |
| checkpoint word diff ref1/ref2/c4 | ckpt 204: 19 c4-only words, ckpt 205: 20, ckpt 206: 64 (ckpt_diff_ref1_ref2_c4.txt) |
| analyze.py on c4 final | tick1_ordered.tsv, ticks1_300_set.tsv, summary.txt |
| frida-<hash> folders in %LOCALAPPDATA%\Temp | 12 before, 0 new after: 0 deleted |

## 7. Raw files (SHA-256)

- D:/MashedWT/RACE-TICK-CENSUS-TICK1-ORIG_data/c4/census_final.bin 15753563749dc587bb13a2af148be497f8178590631b00810e050793939c1bbe (= census_end.bin)
- D:/MashedWT/RACE-TICK-CENSUS-TICK1-ORIG_data/c4/census_t1.bin 6e53c487af54ad7863b82636cd1729b1710dc7a715f4305573af1a75d45d87f6
- D:/MashedWT/RACE-TICK-CENSUS-TICK1-ORIG_data/c4/ticks.bin 335f10369b0b9efef20b7b2cf330e6b3edfc89992ce7bc75a4f032f276dc9dd9
- D:/MashedWT/RACE-TICK-CENSUS-TICK1-ORIG_data/c4/meta.json 6c2feb08f1a2a3cded6a5089413a0063a773a2f65c0f01c3cf2ca2bb48470fc2

## 8. Not done / open

- Ticks 2..300 perturbation cause (register line, test named there). The tick-1 list is not affected (section 1).
- The 3 agent-hooked functions (0x00493390, 0x00497310, 0x004a4bb7) and the 35 excluded sites carry no counts.
- The full 2,724-tick ref1 list (study item 5a's third window) was not run: this row's scope was tick 1 and ticks 1-300.
- Port-side cross-check of the CRT rows (section 5 [UNCERTAIN]).
