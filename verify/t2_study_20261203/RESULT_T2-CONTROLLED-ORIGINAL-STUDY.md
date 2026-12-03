Study row met (read-only, no build, no game run). Recommendation: keep route 1 as the only scored route, replace one-stop-per-arm discovery by an original-side per-tick census, staff the walls in bulk from that list, do not build route 2 now. Race functions the original runs in race ticks with no exe body on the head: 807 of 1,644 (re/coverage/reach.tsv), of which 281 need source work. Route 2 removes 0 of them from the scored goal and its boundary is large: 316 race-run functions sit below the B17 pad start 0x0042F300, where the exe's own image lies.

# RESULT T2-CONTROLLED-ORIGINAL-STUDY (run 62, REPLAY section, text row)

Worker claude-opus-5-5 high on claude2 (account2). Branch `orch/T2-CONTROLLED-ORIGINAL-STUDY` from orch/integration 50a1fec43
(code = 5696ba4e7, log/orch/run62_worker_preamble.md). Worktree D:\MashedWT\T2-CONTROLLED-ORIGINAL-STUDY. Row kind: text row (no
build, no gates, no harness). Every count below comes from a file committed in this folder; scripts are in this folder too.

Route 1 = the current route: source or bind every function the race tick reaches. Route 2 = a CONTROLLED execution of the
original's code for unbound race-path functions during development (original .text at its address, explicit per-function
allowlist, every call counted, results labelled non-evidence, the object build still the scored build).

## 1. How many functions the race tick still needs

### 1a. Full census (the original's own list)

`re/coverage/reach.tsv` (INT3 one-shot census of the original, refreshed e0ae04bea 2026-11-11, 6,378 sites; method
re/coverage/README.md "Method": scenario warp track 0, mode 10, 1 player + 3 AI; race_run = phase 3 held 45 s). State of each
function on the head by the rules of verify/raceload_20261202/framewall/wall_states.py (bound = an exe body in any binder
plan, bind or reuse). Script race_run_states.py, output race_states_head.tsv, totals race_states_head_summary.txt.

| set | functions | bound | no exe body | of which c4_unbound | no_source | source_not_c4 |
|---|---|---|---|---|---|---|
| race_run (race ticks) | 1,644 (516,844 B) | 837 (145,537 B) | **807 (371,307 B)** | 526 (143,777 B) | 127 (82,719 B) | 154 (144,811 B) |
| race_load only | 770 (153,884 B) | 467 | 303 | 149 | 113 | 41 |

The 807 by library class (hooks.csv subsystem label): game 410 (c4_unbound 294, no_source 16, source_not_c4 100); RenderWare 71
(42 / 8 / 21); RW-Physics 103 (68 / 2 / 33); MSVC CRT 62 (47 / 15 / 0); other libraries 161 (qhull 139, DirectShow base classes 22;
75 c4_unbound, 86 no_source).

Limits of this count: reach.tsv lists hooks.csv rows only, so a function with no row (the `no_row` state of the wall tables) is
not in it; it covers 45 s, the ref1 reference covers 2,724 ticks (ROADMAP.md T2 exit); the race_load / race_run split is a
100 ms boundary (README "Result"), which is why 0x0045ba10 (today's stop, inside the first race tick) is filed race_load only.

### 1b. The run 60 wall census, restated on the head

verify/raceload_20261202/framewall/classes_w2_w1.tsv (309 walls the port's count map listed, classed on ref1; RESULT
RACE-FRAME-WALL-00426030.md section 2) re-run through wall_states.py on the head (census309_states_head.tsv,
census309_by_class_state.txt):

| class | walls | bound | no exe body |
|---|---|---|---|
| A (anchor -> first race tick -> first render frame) | 57 | 52 | 5: 0x00404320 c4_unbound 802 B, 0x004721e0 c4_unbound 256 B, 0x004a842d c4_unbound 40 B, 0x004228f0 source_not_c4 399 B (79.2%), 0x004b42c0 source_not_c4 356 B (89.0%) |
| B (later in 600 ticks) | 71 | 2 | 69 (c4_unbound 26, no_row 16, no_source 1, source_not_c4 26 = 24,957 B) |

This list undercounts what the port meets: of the six stops run 61 walked (RUN61_REPORT.md:5: 0x00538d60, 0x0046b1c0, 0x00412190,
0x00559ee0, 0x00454a20, 0x0045ba10), three are not in classes_w2_w1.tsv (0x00538d60, 0x00454a20, 0x0045ba10); all six are in
reach.tsv. So reach.tsv, not the wall census, is the list to size against.

**RACE-TICK-MAP-62:** not committed when this RESULT was written. When L0 forwards its class-A list, section 1b gets one more
column; section 1a does not depend on it.

### 1c. Rate measured over runs 59-61

Same script on the start heads of runs 59, 60, 61 (race_run_states_at.py, race_states_<rev>_summary.txt; heads from
RUN59_REPORT.md:5, RUN60_REPORT.md:5, RUN61_REPORT.md:8):

| head | race_run bound | no exe body | needing source (no_source + source_not_c4) |
|---|---|---|---|
| 3451ff0e8 (run 59 start) | 762 | 882 | 289 |
| ff689c541 (run 60 start) | 768 | 876 | 287 |
| 5d850fb38 (run 61 start) | 782 | 862 | 285 |
| 50a1fec43 (run 62 start) | 837 | 807 | 281 |

Bound per run: +6, +14, +55 (mean 25). Source-needing functions that got a body: 2, 2, 4 (mean 2.7 per run).

## 2. What route 2 would have to hold

1. **Address space.** The original has no base relocations (L-149, DECISIONS.md:210), so its code runs only at its own VA. The exe
   is based at 0x10000 and owns the arena through the 10 MB pad `g_b17_low_arena_pad` (exe_main.cpp:276-297); the exe's own
   sections come first and end at the pad start, **0x0042F300 on the head object build** (git show 5057bc54f:
   verify/raceload_20261202/ticksrc538d60/arm_RO_RFWA-s63.md, "B17 pad start"), moving up with every bound body
   (KICKOFF_run62.md:23). Original .text 0x00401000..0x0042F2FF is therefore our own code and data, and the code trap leaves it
   untrapped (CodeTrap.cpp:49-58 and :573, the `partial` line). Measured (section 3): 316 race_run functions sit below 0x0042F300
   (195 bound, 121 without a body). Route 2 needs either the pad placed before the exe's own sections (one link-order change,
   [UNCERTAIN], register line T2-STUDY-PADFIRST) or a call-site rewriter for every allowlisted branch into that range plus a body
   for each of the 121.
2. **Bytes.** The .text must come from `original\MASHED.exe.unpatched` (SHA-256 anchor, CLAUDE.md), never from the patched
   MASHED.exe (10 .text patches and two code caves). Dev-only: the LAN stage ships no original binary (CLAUDE.md "LAN release").
3. **Allowlist.** Per function: copy its extent (re/console/pc_funcs.csv) into the pad, pages made executable, every other byte of
   those pages 0xCC so a non-listed entry still traps. The page mechanism exists for B16 thunks (CodeTrap.h:26-30,
   CodeTrap_AllowPage). The extent has to include the in-.text data the function reads (switch tables), or a switch reads 0xCC.
   The trap stays armed on everything not listed.
4. **Entries into original code.** Today a call from a bound body to an unbound callee is a binder stop, a C function
   `int <stop>(void)` that logs and exits (porttop_bind.py:1007-1040). Route 2 needs a stop form that jumps to the original VA
   with registers and stack untouched (the callee's convention is unknown to the binder), so it is a binder tool row (rules 1-2,
   run62_lead_rules.md:25-27). Image code pointers already resolve to an exe body, a trap row or the raw VA (CODEPTR-FAIL-CLOSED,
   RESULT first line: 157 unlisted pointers in 26 tables, 965 bind=trap rows); a raw VA in the allowlist would then run.
5. **Exits from original code.** Every function the allowlisted code calls by rel32 must be allowlisted, or hold a B16 entry
   thunk to its exe body (StandaloneRvaThunks.h:30-35), or trap. B16 refuses thunks inside the exe's own sections
   (StandaloneRvaThunks.h:48-52), which is again the below-pad range.
6. **Imports.** PortStateImage zeroes the IAT 0x005cc000..0x005cc2e8 (PortStateImage.cpp:8, :123). Allowlisted code that calls
   an import would hit `execute-null`; each slot needs the port's route for it (the replay clock wrappers, not the OS function).
7. **CRT.** The original's CRT start-up never runs in the exe, so original CRT bodies that read CRT-init state must never be
   allowlisted: heap (`_malloc` / `_free` / new / delete are bound to the exe heap, RESULT_BIND-CRT-HEAP.md, but `__nh_malloc`
   0x004a45cf and `__heap_alloc` 0x004a4554 run in race ticks with no body), per-thread data (`__getptd` 0x004a8828,
   RESULT_BIND-DDKCRT-ROUTE.md:39-40 and its shim), stdio (`__iob`, LUA-ERR-STDERR-IOB, UNCERTAIN_REGISTER.md:159-160), `_clock`
   0x005c29cb, `__setjmp3` 0x005c1f1c, the SEH epilog 0x004a59bf. The 62 CRT functions the race runs with no body (list:
   race_states_head.tsv, class crt) have to be bound on the exe CRT or the DDK CRT route under both routes; which of them are
   state-free is read from names, [UNCERTAIN] (register line T2-STUDY-CRT-STATE).
8. **RW state.** The matched RW core keeps RwGlobals at 0x007d3ff8, so original RW bodies would read the same state. A librw-built
   object reaching original code breaks it: the failure class is on record (UNCERTAIN_REGISTER.md:76, RACE-RWLAYER-00543D40,
   RwCore_00543d40 reading a librw atomic). Whether any librw object reaches an allowlisted function on the RO_RFWA stack is
   [UNCERTAIN] (register line T2-STUDY-RW-OWNERSHIP).
9. **Counting and labels.** "Every call counted" needs an entry stub per allowlisted function (displaced prologue + counter),
   generated offline from the anchored bytes, plus a meta flag and a stack lint that refuses to score an arm with the knob, the
   way MAPPING ARMs are refused (rule 29 / 44, run62_lead_rules.md).
10. **Scored build unchanged.** Route-2 arms never count for a race tick, a compare, a PROVISIONAL bind (rule 33 needs an in-situ
    ref1 replay) or C4 (L-128). Under decision B a route-2 arm cannot meet the run goal.

## 3. What breaks, measured on the allowlist candidates

boundary_scan.py: capstone 5 linear sweep of each of the 807 functions' extents in MASHED.exe.unpatched (anchor checked), pad
start 0x0042F300 (boundary_scan.tsv per function, boundary_scan_summary.txt totals). Static estimate: a linear sweep can mis-decode
in-.text data ([UNCERTAIN], register line T2-STUDY-BOUNDARY-SCAN).

| finding | count | breaks because |
|---|---|---|
| candidates whose own VA is below the pad | 116 game functions (121 of the 807 counting 7 with no extent) | they cannot be placed at their address |
| rel32 calls / jumps from candidates into 0x00401000..0x0042F2FF | 605 sites in 101 functions, 199 distinct targets | they land in the exe's own image, untrapped |
| rel32 calls from candidates to bound functions | 1,980 sites; 335 distinct targets | each target needs a B16 entry thunk; 76 of the 335 are below the pad, where B16 refuses |
| IAT calls | 115 sites in 33 functions | IAT zeroed (item 6) |
| immediate code pointers (push / mov imm32 of a function entry) | 40 sites in 28 functions | the pointer is an original VA; a pointer compared against an exe address fails |
| other indirect calls / jumps | 477 sites in 130 functions | target resolved at run time from mixed exe and original pointers |
| CRT functions with no body | 62 (item 7) | CRT-init state the exe never creates |

Layout changes have moved the default gates before: run 61 drain 3 pass 2 bounced on G-CTRL / B when the stack pushed the default
exe past 0x0042b8b0 (RUN61_REPORT.md:29). A pad-first layout is therefore a gate-checked tool row on its own.

## 4. Estimates in runs

**Route 1, first completed race tick (scored).** The remaining count is not in the tree: the wall census has 5 class-A functions
without a body (section 1b), and run 61 met three off-list stops for three on-list ones (section 1b). If that ratio holds, about 10
bodies; at run 61's 6 stops per run that is about 2 runs ([UNCERTAIN] as an estimate: it rests on one run's ratio; register line
T2-STUDY-TICK1-COUNT, test = the census of item 5a below).

**Route 1, full 2,724-tick compare (the T2 exit).** 807 functions. At the measured binding rate of 25 (mean) to 55 (run 61) per run:
15 to 32 runs. The constraint is the 281 that need source or a PROVISIONAL body on in-situ replay (rule 33): at the measured 2.7 per
run that is about 100 runs. Only a dedicated bulk lane (first-pass sources plus in-situ replays, PROV-INSITU shape,
verify/provinsitu_20261111/RESULT_PROV-INSITU.md) changes that number; its rate is not measured.

**Route 2, first completed race tick on a non-scored arm.** About 8 tool rows (pad-first layout, loader, entry counters, binder
stop form, entry-thunk coverage, IAT routes, CRT exclusion, scoring lint). Precedent: the image and trap (PORTSTATE-IMAGE, run 43)
landed as 4 rows in one run (IMG-1..IMG-4, ledger `runs` [43, 44]), IMG-5 in run 46; CODEPTR-FAIL-CLOSED and B16-GUARD-SECTION-CLASS
took one run each (RUN60_REPORT.md, RUN61_REPORT.md). So 2 runs to land and 1 to 3 runs to settle: **3 to 5 runs**, plus one run if
the pad cannot move and call sites must be rewritten. Trust tail on the same precedent: the image/trap pieces had holes found in runs
58 (partial arm, CodeTrap.cpp:52-57), 60 (trap absent from the race stacks, run 59 numbers retracted, RUN60_REPORT.md first line)
and 61 (own .data executable, B16-GUARD-SECTION-CLASS). Route 2 does not shorten route 1: all 807 bodies are still needed for the
scored goal.

## 5. Recommendation for Mariano (plain language)

Keep building the real thing (route 1); do not build the "run the original's code" scaffold now.

- The scaffold cannot give a result that counts: the race tick must run on our own code to count, so every one of the 807
  functions still has to be written or bound either way.
- It is not cheap: our own program sits in the first 190 KB of the original's code range, so 316 of the race functions cannot be
  placed at their address without moving our program, and the joins between our code and the original's add about 2,700 places
  to wire (calls into our bodies, imports, CRT, code pointers). The last scaffold of this kind (the data image and code trap) took
  one run to land and its holes cost runs 58 to 61.
- What has been slow is not the work itself but finding it one stop per run. Fix that instead:
  a. **One census row on the original (1 run):** list every function the first race tick, the first 300 ticks and all 2,724 ticks
     call, in call order, from coverage_census.py windowed at 0x004111c0 enter#N ([UNCERTAIN] that the tool runs under the ref1
     recipe unchanged, register line T2-STUDY-TICK1-COUNT).
  b. **Staff from the list in bulk:** binder lanes for the 526 already-certified functions, a source plus in-situ replay lane for
     the 281 that need source, in parallel, instead of one stop per arm.
  c. **Move our program out of the way anyway** (pad first, if the link experiment works): the below-pad hole is open for route 1
     too (UNCERTAIN_REGISTER.md:142 direct calls below 0x00425000, :159 fixed-RVA writes below the pad).
- Revisit route 2 only if, after b, divergences in the combined program cannot be located with the per-body in-situ replays.

## 6. Checks run

| check | result |
|---|---|
| race_run_states.py on the head (race_states_head_summary.txt) | 1,644 race_run, 837 bound, 807 not |
| race_run_states_at.py on 3451ff0e8 / ff689c541 / 5d850fb38 | 762 / 768 / 782 bound (section 1c) |
| wall_states.py on classes_w2_w1.tsv, head (census309_*) | A 57: 52 bound; B 71: 2 bound |
| boundary_scan.py, anchor SHA-256 of MASHED.exe.unpatched asserted | section 3 |
| grep UNCERTAIN_REGISTER.md (B17 pad, rel32, own-image, layout, 0x0045ba10) | hits lines 76, 127, 142, 159 (cited above); no line for 0x0045ba10 |
| VERDICTS tables (re/orchestrator/gate_verdicts_manual.tsv) | the question names no RVA; not applicable |
| build, ddkobj, selftest, game arm, Frida harness | none run (text row); frida-* folders: none created |

## 7. Unfinished scope

- Section 1b's class-A column from RACE-TICK-MAP-62 (not committed at writing).
- The five [UNCERTAIN] lines added to re/orchestrator/UNCERTAIN_REGISTER.md (T2-STUDY-*), each with its test.

## 8. Files (this folder)

race_run_states.py, race_run_states_at.py, race_states_head.tsv, race_states_head_summary.txt,
race_states_{3451ff0e8,ff689c541,5d850fb38}_summary.txt, census309_states_head.tsv, census309_states_head_summary.txt,
census309_by_class_state.txt, boundary_scan.py, boundary_scan.tsv, boundary_scan_summary.txt. No raw data outside the repo.
