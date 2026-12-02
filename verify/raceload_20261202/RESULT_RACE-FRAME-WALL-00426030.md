not met, stop moved from 0x00426030 to 0x00451280 (TRAINING hook-record slot 0, called by the matched course load PortTop_Bound_00426e10+0x294, named by the L-149 .text trap now on in every ROLOAD* arm): committed object build, race anchor NOT reached, race ticks completed 0, load length and _rand count by the anchor not measurable (no anchor); full-run ref1 compare IDENTICAL-FOR-N 1 of 283 (first divergent record 0, tick 1, menu phase), anchor-aligned compare not possible (no anchor). Without the trap the same arm shape reached the anchor and stopped at 0x00487280 in the first race tick (RO_RFWA-b1), but that load ran the zero pad at 0x00451280 once (section 4), so run 59's load numbers are [UNCERTAIN]

# RESULT RACE-FRAME-WALL-00426030 (run 60, G1, race-path row) — DRAFT, sections 6-8 pending

Worker claude-opus-5-5 high on claude3 (moved from claude2 for Ghidra MCP, STEP 0). Branch `orch/RACE-FRAME-WALL-00426030` from
orch/integration ff689c541. Worktree `.worktrees\RACE-FRAME-WALL-00426030` (C:), root `D:\MashedWT\RACE-FRAME-WALL-00426030_root`
(original\ + original\mashed_image.bin sha256 81CC7775..., MASHED.exe b9977dab = ref1's), raw data
`D:\MashedWT\RACE-FRAME-WALL-00426030_data`. Ghidra pool slot Mashed_pool10 (read only).

Lead / L0 instructions during the row (in order): P4 release of 0x00487280 (DECISIONS.md line); job changed to mapping (no
source for class-A walls, 0x00487280 to row RACE-TICK-SRC-00487280); "bind slots" for TRAINING's 7 hook-record slots,
decided (Claude), L0; MASHED_CODE_TRAP=1 in every ROLOAD* / RFW* stack, decided (Claude), L0; re-measure with the trap;
REPLAY-QPCWRAP-ADOPT folded into this row (section 7).

## 1. Count-mode map on the port (rule 26, step 1)

Head object build (ff689c541, ddk_head sha256 5795cfb0..., IDENTICAL 2523/2650, DIFFERENT 89 = head), stacks in
verify/savelink_20261023/stacks/ (commit 3aab3dd29):

| arm | stack | result |
|---|---|---|
| RO_RFWCC-m1 | ROLOADRWCCA + RACEFRAME + RENDERFRAME, RL/RF/RR stops count | anchor tick 300, bound 0x004111c0 first call (arg 50), count stop 0x00487280 (caller 0x00480100) returns 0, then fail-fast 0xC0000409 after 7 s |
| RO_RFWRC-m2 | ROLOADRWCCA + RENDERFRAME (race tick = PORT-TOP-05 stand-in), RR count | 0x00426030 RR stop counted, then `[RWC_CORE] STOP: rva 0x004721E0`, exit 0x52570023 |

0x00480100 ignores 0x00487280's return value (decompilation of 0x00480100: the call at the loop tail is a statement), so a
count-mode `return 0` cannot stand in for it: the missing side effects end the run. No PDB / debugger on the machine, so the
fail-fast site was not resolved (RACE-TICK-SRC-00487280's).

## 2. Original-side census (ref1, rule 26)

Tools: verify/raceload_20261202/framewall/census_list.py (counter list), frame_census.py (ref1 recipe of slot_census.py, own
root / lock label), classify.py, wall_states.py; detorig.js gained `rva:enter#N` snaps (the N-th call; commit 3aab3dd29) so
the window closes at the second race tick. Window = race anchor -> first race tick -> first render frame, closed at
0x004111c0 enter#2 (n 3644, tick 301). Counters: 312 installed, 0 failed (76 walls not instrumented: 71 RW-core missing
mid-function addresses and 5 raceframe stops inside 0x004111c0's body, `not_instrumented.tsv`).

| arm | ticks | anchor | snaps |
|---|---|---|---|
| w1 | 600 | N 3633, dn_warp 108 (ref1 108) | 0x004111c0 enter/leave n 3633, 0x00426030 enter/leave n 3636 |
| w2 | 320 | N 3633 | + 0x004111c0 enter#2 n 3644 tick 301 |

Classes of 309 walls (classes_w2_w1.tsv): **A 57** (called in the window), L 23 (race load only), B 71 (later only), C 157 (0
calls in 600 ticks), M 1 (0x00430250: 39 calls before the warp, none after), plus 3 markers. None of the 11 RACE-TICK-SLOT-WALLS-60
targets is class A.

Class-A walls by state on the head (classA_walls.tsv, commit 5366cef9b): bound 10 / 1,731 B; c4_unbound 40 / 5,286 B (match%
78.6-100); source_not_c4 4 / 1,396 B (0x004228f0 79.2%, 0x004c52f0 12.6%, 0x004b42c0 89.0%, 0x00559ee0 43.9%); no_source 1
(0x00487280, 2,679 B); no_row 2 (0x00484360 309 B, 0x004721e0 256 B).

TRAINING hook-record slot targets (arm w3, trackslot_classes.tsv, commit 881ca96ed): 0x00451280 L (1 call, in the load),
0x004513b0 B (2,719, none in the window), 0x00451460 A (1), 0x004514f0 A (1), 0x00451520 C (0), 0x0045b350 not countable
(1-byte body, Frida refused the patch; C4 RET, bound).

## 3. 0x00426030

re/match/s05/00426030.c declared `void FUN_0041e8f0(void)` and called it with one argument (C2660 under C++, the
renderframe cpp-unclean stop). 0x0041e8f0 takes one int (re/match/s04/0041e8f0.c). Fix: `void FUN_0041e8f0(int p0)` and
`FUN_0041e8f0((int)&DAT_00646e58)`, commit **aab80fc99** (alone, for cherry-pick): match.py --bytes BYTE-IDENTICAL 47 B,
relocheck OK checked=6, re/promotions/RACE-FRAME-WALL-00426030-refresh.tsv (src sha256 92fcaf7fb80577d7 -> 095444e8e00bc4cc;
c4_reclass refresh dry run 1 would-refresh, 0 refused).

Renderframe binding of 0x00426030 (plan 100/116/45 -> 103/116/44, wrappers PortTop_00426030 / 0041e8f0 / 0041ea10, rsp +3,
allowlist +1 CROSS-TARGET 0x0041e8f0): built (ddkobj IDENTICAL 2526/2653, DIFFERENT 89 = head list, 0 newly DIFFERENT), selftest
--applied PASS, **not committed** (L0: commit once an arm reaches a named stop past it). With it, arms RO_RFWRC-m5 /
RO_RFWRCC-m3 AV at exe+0x82E3F: 0x00426030 calls `*(DAT_0063d7e4 + 0x24)` = TRAINING record slot 4, .data 0x005f341c =
0x0045b350, a slot with no CODEPTR_IMAGE row, so the exe called the raw original address (section 4).

## 4. Image code pointers of the per-track hook table 0x005f33f8 (fail-open)

trackslot_codeptr.py (commit 3aab3dd29; 13 records x 13 slots, read from MASHED.exe.unpatched): 95 non-zero slots, **69 with no
CODEPTR_IMAGE row**, TRAINING's 7 among them. A slot with no row keeps the original .text address on the exe; the exe's .data
holds the B17 zero pad over that range, so a call runs `00 00` (add [eax],al) until it reaches code.

Why the L-149 .text trap did not catch the 0x0045b350 call: MASHED_CODE_TRAP was in none of the ROLOAD* stacks (A4_PLAN of
RO_RFWRC-m5: MASHED_OT_CODEPTR=1 and MASHED_PORTSTATE_IMAGE=1 only). With it on (test arm RO_RFWRCT-t1, mode 1) the run exits
earlier, in the race load: `[code-trap] execute original 0x00451280 ... ret ddk_b1.exe+0x223F4` = PortTop_Bound_00426e10+0x294
(TRAINING slot 0, 0x005f340c). The trap is armed on 0x00425000..0x005CBFFF only: 0x00401000..0x00424FFF is exe image below the
pad (`[code-trap] partial` line), so a target below 0x00425000 is not caught.

Decided (Claude), L0 ("bind slots"): CODEPTR_EXTRA.tsv +7 (commit **881ca96ed**): 0x005f341c and 0x005f3428 -> 0x0045b350 bind to
the exe body RwInitNullStub (CP_IMG_FIX 130 -> 132); 0x005f340c, 0x005f3410, 0x005f3414, 0x005f3420, 0x005f3434 (targets with no
exe body, no hooks.csv row, no source) are trap rows: with MASHED_CODE_TRAP=1 a call exits with its VA. pc_funcs.csv +5 for those
targets (flow_extent.py extents, no overlap). The tool writes no stop thunk for image slots (codeptr_image.py, choice (b)); a
fail-closed form is row CODEPTR-FAIL-CLOSED. The other 62 slots of the table: row TRACK-HOOK-CODEPTR-ROWS.

Decided (Claude), L0: MASHED_CODE_TRAP=1 in verify/savelink_20261023/stacks/ROLOAD.txt (commit **1e86dbce9**), so every ROLOAD*,
RFW* and G5* stack carries it.

## 5. Re-measure, trap only (committed tree 881ca96ed)

Object build ddk_c1 sha256 2a528339... (IDENTICAL 2523/2650, DIFFERENT 89 = head list), VS2022 exe vs_c1 d4063ac3....

| arm | stack | anchor | race ticks | stop |
|---|---|---|---|---|
| RO_ROLOADRWCA-r1 | ROLOADRWCA (G1 committed stack, now with the trap) | **not reached** | 0 | `[code-trap] execute original 0x00451280` from PortTop_Bound_00426e10+0x294, exit 0x00451280 (4526720) |
| RO_RFWA-r2 | ROLOADRWCA + RACEFRAME + RENDERFRAME | not reached | 0 | same |

dn_warp: not measured (no anchor). _rand calls by the anchor: not measured (no anchor; the warp pin logged DDK holdrand 1, as
before). Full-run ref1 compare (detorig_firstdiv.py, masks warp_normalize + replay_masks, the run-59 ignore ranges;
framewall/fd_ref1_RO_ROLOADRWCA-r1.md): 283 records, **IDENTICAL-FOR-N 1 of 283, first NEW block 0x7f0c00 at record 1, first
divergent record 0 (tick 1)**, identical to run 59's b2. Anchor-aligned compare: not possible (no anchor).

Without the trap (branch exe ddk_b1, before the CODEPTR rows): RO_RFWA-b1 reached the anchor (tick 300) and exited at the named
stop 0x00487280 in the first race tick (bound 0x004111c0 first call, caller 0x00480100): race ticks completed 0. That run went
through the zero pad at 0x00451280 once in the load.

[UNCERTAIN] Run 59's load numbers (anchor tick 300, dn_warp 3, 231 _rand by the anchor, IDENTICAL-FOR-N 1 of 283 / 1 of 300)
were measured without the trap and include that pad run: one line in re/orchestrator/UNCERTAIN_REGISTER.md (test: re-measure
with the trap once 0x00451280 has a body or a returning named stop).
