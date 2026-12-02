Unlisted pointers 157 across 26 tables, all named-stop; code trap default ON on the knob path (unset = 1, explicit 0 = loud line + not evidence); read by a bound raceload/raceframe function: exact 0 of 157 unlisted and 0 of 965 bind=trap, exact-or-indexed upper bound 18 of 157 and 78 of 965 (re/tools/image/CODEPTR_REACH.tsv).

# RESULT CODEPTR-FAIL-CLOSED (run 60, top-down row)

Branch orch/CODEPTR-FAIL-CLOSED from orch/integration ff689c541. Row kind: top-down (knob path only).

## 1. Scan (read-only first, then committed)

Tool: `re/tools/image/codeptr_unlisted.py` (new). Input: the bytes `extract_image.py` stages (.rdata, .data, _rwdseg of
`MASHED.exe.unpatched`, anchor SHA-256 BDCAE093...3C0E), the listed slots (`CODEPTR_IMAGE.tsv` 1291 rows,
`CODEPTR_SLOTS.tsv`, `CODEPTR_EXTRA.tsv`) and `re/console/pc_funcs.csv`. Output `re/tools/image/CODEPTR_UNLISTED.tsv`
(slot, target, section, table) and `mashedmod/src/mashed_re/Compat/PortTopCodePtrUnlisted.inc`.

| count | meaning |
|---|---|
| 2124 | 4-aligned image dwords whose value lies in original .text + _rwcseg (0x00401000..0x005CB451) |
| 1291 | listed (a CODEPTR_IMAGE / CODEPTR_SLOTS row names the slot) |
| 157 | unlisted code pointers: 63 target a pc_funcs.csv entry, 94 sit in a pointer-table run (gap <= 0x10) next to a listed or entry pointer |
| 676 | noise: no pointer-table neighbour (strings, constants). No stop, no rewrite |

The first pass used the entry rule alone (63). It missed the TRAINING hook table 0x005f33f8: 0x005f340c -> 0x00451280,
0x005f3410 -> 0x004513b0 and the other targets are not pc_funcs entries (Ghidra holds no function there), so the neighbour
rule was added. Both counts are in the table above.

Per table (cluster gap <= 0x40, 139 distinct targets), from the tool's stdout, full rows in CODEPTR_UNLISTED.tsv:

| table | slots | table | slots | table | slots |
|---|---|---|---|---|---|
| T00 .rdata 0x005d11f8..0x005d1298 | 12 | T09 .data 0x005f9a0c | 1 | T18 0x00634874 | 1 |
| T01 .rdata 0x005d5208..0x005d52bc | 20 | T10 0x005f9b94 | 1 | T19 0x0063577c | 1 |
| T02 .rdata 0x005d5af0 | 1 | T11 0x0061665c | 1 | T20 0x0063583c..0x0063586c | 3 |
| T03 .rdata 0x005d7520..0x005d75a0 | 12 | T12 0x00616d28..0x00616d64 | 3 | T21 0x00635a2c..0x00635a30 | 2 |
| T04 .rdata 0x005e4c5c | 1 | T13 0x006187b0..0x006188c0 | 29 | T22 0x00635fdc | 1 |
| T05 .rdata 0x005e7204..0x005e7228 | 4 | T14 0x00623e20 | 1 | T23 0x0063606c | 1 |
| T06 .data 0x005f340c..0x005f3470 | 13 | T15 0x0062404c..0x00624054 | 3 | T24 0x006360fc | 1 |
| T07 .data 0x005f34f8..0x005f369c | 35 | T16 0x00634278 | 1 | T25 0x006364a8..0x00636508 | 3 |
| T08 .data 0x005f3724..0x005f374c | 5 | T17 0x0063472c | 1 | | |

Table 0x005f33f8 is T06 + T07 + T08 here (53 slots). It also holds the slots of the frame-wall worker's 7 TRAINING rows
(0x005f340c, 0x005f3410, 0x005f3414, 0x005f341c, 0x005f3420, 0x005f3428, 0x005f3434): on this branch they have no row, so the
default covers them. When the frame-wall rows merge they become explicit rows and win (see 2).

Not covered, same hole: 965 LISTED rows have `bind=trap` in CODEPTR_IMAGE.tsv. They keep the original value on purpose
(`codeptr_image.py` header, choice (b)) and stop only when MASHED_CODE_TRAP traps the call. That is the second fail-open
class: new open row CODEPTR-TRAP-ROWS-STOP (not claimed, see 6).

## 2. Fail-closed default

`Compat/PortTopCodePtr.cpp` (knob path: only `PortTopCodePtr_Apply`, called under MASHED_ORIG_TOP, and only with the image
loaded). After the listed rows are written, every slot of `PortTopCodePtrUnlisted.inc` that still holds its target is rewritten
to `UnlStop<target>`, a stop thunk that logs `STOP: an UNLISTED code pointer to original 0x........ was called (no
CODEPTR_IMAGE.tsv row). Return address ...` and ends the process with exit code = the target RVA. So an unlisted pointer can only stop with its RVA.

- The 7 TRAINING rows: a slot is rewritten only when it still equals the original target. A row that rebinds the slot first
  (CP_IMG_FIX or the frame-wall branch's rows) makes the dword differ, so the default skips it. The explicit row wins even
  with a stale unlisted list. After merging that branch, rerun `py -3.12 re/tools/image/codeptr_unlisted.py --write` so the
  list drops them. Nothing in this branch edits those 7 targets.
- Opt-out: `MASHED_OT_CODEPTR_STOP=0` (default on, image only).
- Default path: `PortTopCodePtr_Apply` is not called without MASHED_ORIG_TOP, so the default build's behaviour and gate inputs
  are untouched. I did not run G-CTRL / B (top-down row). The default exe's bytes change only by the added code and tables.

## 3. Self-test

Planted case inside `PortTopCodePtr_Apply`'s self-test (always runs, counts into `failed`): a stack slot holding the first
unlisted target with no row is passed through the default, the resulting thunk is called with capture on, and the case passes
only when the captured stop names that RVA. Boot log, both exes: `planted-pointer self-test PASS`. The case has no
negative arm in this commit; a thunk that returned a wrong RVA fails it.

## 4. The L-149 trap range question, in writing

The trap (`Compat/CodeTrap.cpp`) covers 0x00401000..0x005cbfff on paper, but the exe image occupies the low part: the boot log
of this build says `partial: 0x00401000..0x00424FFF (36 pages) is exe image below the B17 pad 0x00424EA0, not trapped` and
`armed: 0x00425000..0x005CBFFF (423 pages) PAGE_NOACCESS` (cpfc_boot1.log, line `[code-trap] partial` / `armed`). The pad start is
build dependent (the frame-wall worker saw 0x00424100). What executes when a matched body jumps to an original address there:

- 0x00401000..0x00424FFF: our own mashed_re.exe .text at that VA, which is unrelated code (a different function or the middle of
  one). Nothing traps, nothing is logged: wrong code runs silently. This is the silent branch.
- the part of the page 0x00424000..0x00424FFF that lies in the pad (from 0x00424EA0 here): zero bytes, `00 00` = `add [eax], al`,
  which runs until it faults far from the cause. The run 60 AV at exe+0x82E3F (slot 0x005f341c -> 0x0045b350) is the lead's
  report of this fail-open class; 0x0045b350 is above 0x00425000 so the trap covers it, and it did not fire because
  MASHED_CODE_TRAP was not in the stacks that crashed (lead's statement, not re-measured here).

How the default makes it unreachable for data pointers: no unlisted slot keeps an original address after Apply, so a call
through a table slot, a vtable or a hook slot cannot land anywhere in 0x00401000..0x005cbfff. It lands in a stop thunk that
exits with the RVA. It does not cover a direct `call rel32` / `jmp` inside a matched or hand body that encodes an original
address, nor a pointer built at run time. [UNCERTAIN] Claim: no matched body encodes a direct call to an original address
below 0x00425000. Test: `ddkobj.py check` reports `fn-addr refs ok 66 bad 0` for function-address references; a scan of the object
build's relocation-free `call rel32` targets below 0x00425000 against the exe's own symbols is the missing check (UNCERTAIN_REGISTER
entry CODEPTR-FAIL-CLOSED-DIRECT-CALLS, test written there).

[UNCERTAIN] The 94 neighbour slots and the 63 entry slots are classed as pointers by position (a pointer-table run), not by a
Ghidra pointer type: none of them has a row in `dataref_raw.tsv`. A slot that is really data would read as the thunk address.
Test (one line): boot with `MASHED_OT_CODEPTR_STOP=0` and `=1` on the same arm and compare the first divergence of the
seeded image reads; the two boots here show identical exit and identical stop (below), which covers only the boot window.

## 5. Checks run, each with its result

| check | result |
|---|---|
| VS2022 build (`MASHED_NO_DEPLOY=1`, test-slot, mashed_lock free) | Build OK, exe sha256 FB28D98886C81A1B1F16C28F5EB6B69378288B2164D3AC56543FC34170FD8FA2 (logs in %TEMP%: cpfc_build_vs2.log, cpfc_build_obj2.log) |
| object build (`MASHED_DDKOBJ=1`) | Build OK (cpfc_build_obj2.log) |
| `ddkobj.py check` | IDENTICAL 2523/2650, DIFFERENT 89, not-in-map 38: equal to the head numbers (2523/2650, 89). The frame-wall branch's 2526/2653 is theirs |
| `porttop_bind.py selftest --applied` | `[selftest] PASS` (second run after the neighbour rule) |
| knob boot ORIG_TOP + PORTSTATE_IMAGE + OT_AUDIOINIT + CODE_TRAP=1, default stop on | 157 rewritten to a named stop, 0 not holding the target, 0 outside the pad, planted self-test PASS, exit 0x005AEF30 (OT_TIMER stop, as before) |
| same arm, MASHED_OT_CODEPTR_STOP=0 | 0 rewritten, same exit 0x005AEF30, same OT_TIMER STOP line |
| PROVISIONAL.tsv duplicate RVAs (`git show HEAD:re/match/PROVISIONAL.tsv | cut -f1 | sort | uniq -d`) | prints nothing |
| `publish.sh` dry build | not run: no build.bat, .rsp or default build input changed (two source files under Compat/ and a generated .inc) |
| G-CTRL / B / 12x4 | not run (top-down row, WORKER_RULES "Row kinds") |
| frida harness | not used, so no frida-<hash> folders created or deleted (0) |

The boots stopped at `[OT_TIMER] STOP ... original 0x005AEF30` before the race load, so they exercise the Apply and
self-test, not a call through one of the 157 stops. No unlisted pointer is called on the reached path; the first call through one
ends the process with its RVA by construction (planted case).

Raw boot logs: D:/MashedWT/CODEPTR-FAIL-CLOSED_data/cpfc_boot1.log (stop on, 157 slots) sha256 1df0c69e3d3ff25e68ed15603591200db2c6cca400ed794ed9b034d5a3fe22b5,
cpfc_boot0.log (MASHED_OT_CODEPTR_STOP=0) sha256 6330e557f6e7ffa5db9d2eaeb32b8cd4a35032b9fab1702f06bf32e1b054f371; root D:/MashedWT/CODEPTR-FAIL-CLOSED_root.

## 6. Unfinished scope and process notes

- Open row CODEPTR-FAIL-CLOSED-TRAP-ROWS: the 965 listed `bind=trap` rows are still original values (stop only under MASHED_CODE_TRAP).
- Not run: merge check against the frame-wall branch (orch/RACE-FRAME-WALL-00426030 @ f85993372 seen at head of its worktree). The list must be regenerated after that merge (section 2).
- Process: I created the worktree and claimed the row a moment before L0's read-only amendment arrived, then built after the slot message. No other write was made before the slot message.
- Files: re/tools/image/codeptr_unlisted.py, re/tools/image/CODEPTR_UNLISTED.tsv, mashedmod/src/mashed_re/Compat/PortTopCodePtrUnlisted.inc, mashedmod/src/mashed_re/Compat/PortTopCodePtr.cpp, this file.

## 7. Extension (L0 reopen, 2026-12-02): trap default and reachability

### 7.1 Trap default on the knob path

- `Compat/CodeTrap.cpp` `CodeTrap_Mode`: an unset MASHED_CODE_TRAP now gives mode 1. Only an explicit `MASHED_CODE_TRAP=0`
  gives mode 0. Then `CodeTrap_Arm` logs `[code-trap] CODE TRAP OFF: bind=trap pointers jump to raw addresses
  (MASHED_CODE_TRAP=0 given; this run is not evidence)`. `CodeTrap_OffExplicit()` is new.
- Knob off: `CodeTrap_Arm` has one caller, `exe_main.cpp` WinMain inside `if (origTop)` (MASHED_ORIG_TOP, line 11235 on this
  branch). `CodeTrap_Mode` is called only from CodeTrap.cpp and, new, from `PortTop_ReplayTrace.cpp` `WriteMeta` (replay trace,
  ORIG_TOP only). With MASHED_ORIG_TOP off nothing arms and nothing logs, so the default path behaves as before. The train's
  default gates confirm it. They were not run in the worker (top-down row). Other PortTop knobs that map the image
  (MASHED_PORTSTATE_IMAGE) are read only on that same branch, so "ORIG_TOP on" covers them.
- Meta: the exe replay `meta.json` (`Match/PortTop_ReplayTrace.cpp` WriteMeta) carries
  `"code_trap": {"mode": M, "armed": B, "off": B[, "note": "CODE TRAP OFF: ..."]}`.
- Scorers: `re/frida/detorig_firstdiv.py` `load_run` prints `NOT EVIDENCE` and refuses a run whose meta has `code_trap.off`
  (`--trap-off-ok` for a diagnostic read). Every tool that imports `load_run` gets the same refusal: detorig_ticks,
  oraclegate/rawdiff, ro_20261115 ctl_census and dumpdiff. `verify/savelink_20261023/run_arms.py` `run()` marks an
  ORIG_TOP arm with MASHED_CODE_TRAP=0, or any arm whose log has the loud line. It prints `NOT EVIDENCE`, writes
  `<name>.NOT_EVIDENCE` and adds `NOT-EVIDENCE(code-trap-off)` to its RUNLOG line. The run_arms path was checked by
  py_compile only: no arm ran through run_arms in this row. The frame-wall branch's stack lint is separate and untouched.

| boot (object build, ORIG_TOP + PORTSTATE_IMAGE + OT_AUDIOINIT, replay trace) | log | meta.json |
|---|---|---|
| cpfc_trapunset (MASHED_CODE_TRAP unset) | `[code-trap] armed: 0x00428000..0x005CBFFF (420 pages) PAGE_NOACCESS ... mode 1`, partial `0x00401000..0x00427FFF (39 pages)`, B17 pad 0x00427EA0 | `"code_trap": {"mode": 1, "armed": true, "off": false}` |
| cpfc_trap0 (MASHED_CODE_TRAP=0) | `[code-trap] CODE TRAP OFF: bind=trap pointers jump to raw addresses ...` | `"code_trap": {"mode": 0, "armed": false, "off": true, "note": "CODE TRAP OFF: ..."}` |

`detorig_firstdiv.py cpfc_trapunset_trace cpfc_trap0_trace` printed `NOT EVIDENCE: ... CODE TRAP OFF` and `refused as evidence`.
Both boots exit 0x005AEF30 at the existing OT_TIMER stop, and both rewrote 157 unlisted slots. This build's pad starts at
0x00427EA0 (section 4 quoted 0x00424EA0 from the earlier build). The untrapped head is build dependent and grows with the exe.
Raw: D:/MashedWT/CODEPTR-FAIL-CLOSED_data/cpfc_trapunset.log sha256 7f68f6dea9a9f0b26848b87c8fc61b2e4269724749d635203cc7612b42b56b92,
cpfc_trap0.log fcbd2e96983c1503bb005cf19c63fd8340882ee93cff8f46b387debc55846d6a, cpfc_trapunset_trace/meta.json
9cc17b794a6d3f544d76347d5a70d988ebce35dc5f4dfd3a2b735ae627462546, cpfc_trap0_trace/meta.json
d8622b5a29928d4e4e6e6871e1c5373aac8e467e5e1b1697b44e17df952081cd.

Consequence for every knob-path run from this merge on: a run that used to pass a bind=trap pointer silently now stops at
its first such call with `[code-trap] ... kind execute` and exit = the VA. Stacks that relied on the trap being off must
say MASHED_CODE_TRAP=0, and are then not evidence.

### 7.2 Reachability (from the committed file re/tools/image/CODEPTR_REACH.tsv, tool re/tools/image/codeptr_reach.py)

Bound functions: plan.json action bind or reuse in re/tools/bind/state/raceload and raceframe: 929 RVAs, all in pc_funcs.csv
and disassembled with capstone 5.0.7 over entry..body_end of MASHED.exe.unpatched. There is no racetick profile in
re/tools/bind/state, and the race ticks bind under raceframe.

| class | slots | exact address encoded by a bound function | exact or indexed (an address of the slot's pointer-table run at or below the slot) |
|---|---|---|---|
| unlisted (CODEPTR_UNLISTED.tsv) | 157 | 0 | 18 |
| bind=trap (CODEPTR_IMAGE.tsv) | 965 | 0 | 78 |

Unlisted indexed hits: 0x005d1218..0x005d1298 (10 slots, raceload, 0x004a4368 and 0x004a49cf), 0x005d7584..0x005d75a0
(6 slots, raceframe + raceload, 39 functions), 0x005f9a0c and 0x005f9b94 (raceframe, 0x0045bba0 and 0x0045bf30).
[UNCERTAIN] The indexed column is an upper bound. The 0x005d7584 group's 39 referencing functions encode addresses at or below
those slots in the same run, which matches a constant pool read (fld) as well as a table read. Test: disassemble one
referencing instruction per group and check whether it is an indexed read `[reg*4+base]` with base in the run. The exact
column is the lower bound. Indirect reads (a pointer to the table passed in a register or stored in a struct) are counted by
neither column.

### 7.3 Checks for the extension

| check | result |
|---|---|
| VS2022 build | Build OK (cpfc_build_vs3.log) |
| object build | Build OK (cpfc_build_obj3.log) |
| ddkobj check | IDENTICAL 2523/2650, DIFFERENT 89 (head numbers) |
| porttop_bind.py selftest --applied | PASS |
| knob boot, trap unset | trap armed mode 1, meta mode 1 / armed true |
| knob boot, MASHED_CODE_TRAP=0 | loud line in log, meta off true + note |
| detorig_firstdiv on the trap-off run | refused, NOT EVIDENCE banner |
| PROVISIONAL.tsv duplicates | none (shown at commit) |
| publish.sh dry build | not run: no build.bat / .rsp change |
