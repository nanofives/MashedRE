not met, stop moved from 0x00574A20 to 0x00574920 (caller 0x00574a20, PHYS-CRT wall) on the object build: race.n 0, reached false; the count-mode map below lists every stop to the end of the race load (7 stops, 1 knob dependency)

# RESULT FIX-0055F800-CRASH-2 (run 58, G1, race-path row)

Branch `orch/FIX-0055F800-CRASH-2` from orch/integration 37f88e7f3 (after RACE-LOAD-WALLS-REBIND, drain 6). Worktree
`.worktrees\FIX-0055F800-CRASH-2`. Work commit 66520aeed (bind of 0x00574a20), this RESULT on top. Worker claude-opus-5-5
high on claude3. No new knob, no default change. `git diff orch/integration HEAD -- re/tools/bind/porttop_bind.py` is
empty (RULE 1). G-CTRL / B / 12x4: not run (row kind). No re/promotions TSV in this row and none pending on the head
(re/promotions/*.tsv empty, 62 applied), so the plain selftest counts (RULE 19).

Process note: at the start of this row a `cd` into the removed worktree failed and `git checkout -b orch/FIX-0055F800-CRASH-2
37f88e7f3` ran in the main checkout. It was switched back to race/first-frame-parity at once (its three dirty tracked logs
carried through unchanged), and the branch was then checked out in its own worktree. No commit was made in the main checkout.

## 0. Verdict

| item | result |
|---|---|
| G1 done-means (decision B) | **not met**: RO_ROLOADRWC-b1 (object build 77a95c9b) `race.n` 0, `race.reached` false, exit 5720352 = 0x00574920 |
| (1) 0x00574a20 | **passed, bound provisional (class P4)**: replay IDENTICAL-FOR-600 2 of 2 (section 1) |
| stop of record | **0x00574920** (caller 0x00574a20): `rva 0x00574920: race-load stop (PORT-OT-RACE), call 1, callers 0x00574a20, return 00293E5F, exits`. On the brief's PHYS-CRT wall list: reported, not touched |
| (2) count-mode map | **complete to the end of the race load** on a mapping build (section 2): 0x0040d270 returns, race anchor at tick 300 (count mode, mapping build: race.n 2405, dn_warp 3; not a G1 figure) |
| race frame body on a knob-on arm | **no**: after the anchor the race tick is the counting stand-in (`rva 0x004111c0: stand-in (PORT-TOP-05) race tick ... counted, not run`, MASHED_OT_RACEFRAME=0) |
| knob boot kb2 (VS2022 exe) | `WinMain 0x00492370 returned 0 after 600 frames`, first run |
| binder selftest | **PASS**, every profile (raceload roots 228: bind 352 reuse 170 stop 50) (`binder_selftest_2.txt`) |
| ddkobj check vs the head | IDENTICAL 2518/2633, DIFFERENT 89; head 37f88e7f3 (train D:\MashedWT\mtrain_data\20261201_143406): IDENTICAL 2518/2633, DIFFERENT 89, lists **identical** (0 new). Units linked 2508/2807 -> 2508/2808, provisional kept VS2022 282 -> 283 units: the new unit is 0x00574a20 |
| rva-lint | NEW 0 (694 known) |

## 1. 0x00574a20 (RenderWare-Physics-3.7, 148 B, 0x00574a20..0x00574ab3)

Source re/match/rwl06/00574a20.c as RACE-LOAD-WALLS-PHYS-CRT rewrote it (96.2%, 22 of 153 B differ, relocheck BAD on the two
DAT_007dc8d4 stores; PROVISIONAL row already on the head, NOT-PROVEN: equiv.py has no cpuid). This row's evidence:
- **Replay** (PROV-INSITU ref1 recipe, original MASHED.exe, root D:\MashedWT\FIX-0055F800-CRASH_root, provlink blob 160 B,
  callees bound to the original): rx1, rx2 **IDENTICAL-FOR-N 600 of 600** against the no-body pair c0 / c1; control c2
  (no body, this row) IDENTICAL-FOR-600 against c0 / c1 (same boot class). Body installed 1 site, executed (prov rows 1
  executed 1). In PROV-INSITU-REF1 the old source was NOT-WIRED (`_cpuid_Version_info`, `_strncmp` unresolved).
- **Callers**: the anchored image holds one reference to 0x00574a20, `call` at 0x00567c40 (`callscan.py`, E8/E9 rel32 and
  absolute dwords over every section). 0x00567c40 is C4 byte-matched (re/match/rwl06/00567c40.c) and discards the result
  (`FUN_00574a20();` then `FUN_00574ac0()`). This is the test the UNCERTAIN_REGISTER line "RACE-LOAD-WALLS-PHYS-CRT
  (0x00574a20 return)" names; the line is left for its owner to close.
- Bound: `prov_bind 00574a20` + root (re/tools/bind/state/raceload/), PROVISIONAL.tsv row's replay column filled (one row,
  replaced, no duplicate key). DECISIONS.md: "auto, class P4" line for 0x00574a20.
- New named stops behind it: 0x00574920 (C3, PHYS-CRT wall) and 0x004a3a90 (strncmp, C2, CRT; RACE-LOAD-CRT-LIBID-BIND's
  area). On the arm the first is reached first.

## 2. Count-mode map of the race load (run 59 is staffed from this)

Arms: RO_ROLOADRWCC (object build, MASHED_OT_RL_STOPS=count) on **mapping builds** of 66520aeed that are never committed:
`mapping_patch.py` (this folder) (a) gives the float stop a count-mode form that loads 0.0 (`fldz`) and returns, (b) lets
RW core missing bodies return 0 in count mode, (c) makes an execute fault inside the original .text (a table slot with no
exe body) log the entry once with its caller and return 0, (d) runs the original's own 5-byte thunk 0x0057c590 ->
0x0057c420. The sources were restored with `git checkout` after the arms (`git status` clean apart from new files).
Final arm RO_ROLOADRWCCA-m6 = ROLOADRWCC + the ROAUDINIT knobs (stack `ROLOADRWCCA.txt`, section 2.2), exe 5 (map in
RAW_SHA256_crash2.txt).

### 2.1 Stops, in call order (race load = 0x0040d270, from the LAPDATA.LUA search to its return)

| # | RVA | caller | class (hooks.csv) | size (B) | match % (ddk) | return | how it stops today | owner / note |
|---|---|---|---|---|---|---|---|---|
| 1 | **0x00574920** | 0x00574a20 | RW-Physics-3.7, C3 | 94 | 71.1 (re/match/rwl06/00574920.c; ledger 12.5 before the PHYS-CRT rewrite) | int | named stop, exits (stop of record) | PHYS-CRT wall list |
| 2 | **0x005676f0** | 0x0055f800 | RW-Physics-3.7, C3 | 1289 | 4.0 (rwl06/005676f0.c) | int | named stop | PHYS-CRT wall list; run 59 source work (L-168), not raised here |
| 3 | **0x00567350** | 0x0055f800 | RW-Physics-3.7, C3 | 640 | 8.2 (rwl06/00567350.c) | int | named stop | PHYS-CRT wall list; run 59 source work, not raised here |
| 4 | **0x0055bbf0** | 0x0055b940 | RW-Physics-3.7, C3 | 379 | 66.7 (rwl05/0055bbf0.c; ledger 15.9) | **float (x87 st0)** | named stop that **exits even in count mode** (generated `RlStopLog(..., 1)`, "declared float by 0x0055b940"); counted only with the mapping build's fldz form | PHYS-CRT wall list |
| 5 | **0x00563090** | exe body 0x0055bd80 (+0x4D) | **no hooks.csv row, no source** | 169 | none | x87 body (`fld` / `fabs` / `fmul`, writes through [esp+0x10]) | **not a stop**: reached through the .rdata table 0x005e5330 (type 3; slots 0x4d8560, 0x563000, 0x563020, **0x563090**, 0x563140, 0x563180, 0x563270, 0x5632a0) at +0x18; the exe has no body for the slot, so the call lands in the original .text and the code trap ends the run (AV at 00563090, exec) | unowned; needs a source and a binding of the table slot |
| 6 | **0x0055cbf0** | exe body 0x0055bd80 (+0x4D) | **no hooks.csv row, no source** | 335 | none | x87 body | same as #5: .rdata table 0x005e4fd8 (type 5; 0x4d8560, 0x55c840, 0x55c890, **0x55cbf0**, 0x55cd40, ...) slot +0x18 | unowned; same shape as #5 |
| 7 | **0x0057c590** | .data slot 0x00624054 (table 0x00624040) | not a function row: 5-byte thunk `e9 8b fe ff ff` = `jmp 0x0057c420` | 5 | n/a (target 0x0057c420 C4, 100%, bound) | target's | RW core missing body (RwCore_Bodies.tsv kind missing, `RwCoreMissing_0057c590`, exit 0x52570088), called many times | unowned; one-line alias candidate to the bound 0x0057c420 (RW core table, not the raceload profile) |

Not stops, but needed to finish the load:
- **Audio init dependency (knob, not a body).** Without the matched audio init the load faults in 0x005a7ee0 +0x7B (bound,
  C4, audio): `*(DAT_007dca7c + 4) = ...` with the list head 0x007dca7c = 0 (AV write 0x00000004; caller 0x005a7b60 +0xAD
  <- 0x00462950 <- 0x00426e10, arms m4 / m5). The head is set by 0x005a7810 (`DAT_007dca7c = &DAT_007dca7c`,
  re/match/s30/005a7810.c:54), which the original reaches only through the RW-audio table 0x00632ba8 (slot 0x00632bf8, one
  dword reference in the image). The ROLOADRWC arms run the hand audio init (`0x004669b0 sound init: piece 3
  HandTop_InitAudio`), which does not walk that table. With the ROAUDINIT knobs (MASHED_OT_AUDIOINIT, _AUDIOTHREAD_STANDIN,
  MASHED_ORIG_TOP_RWMOD, MASHED_OT_CODEPTR) the fault is gone (m6). So a G1 arm past these stops needs the audio-init knob
  set in its stack.
- **Stand-ins inside 0x0040d270** (m6 log): `stand-in calls 0x00426e10 0, 0x004264d0 0, 0x004074a0 1`, `0x0040d110 1,
  0x00411d90 1, 0x0040d040 0`. These are hand stand-ins, not stops.
- End of the load on m6: `rva 0x00426e10: matched course load returned`, `rva 0x0040d270: matched body returned:
  DAT_0063ba8c = 1`, `race anchor at tick 300 (warp + 0)`; meta race.n 2405, dn_warp 3, tick 300.

### 2.2 After the load (first frame after the anchor, not race load)

The RW core render frame (0x00492e90, MASHED_OT_RENDERFRAME off) reaches RW core missing bodies, in order: 0x00426030,
0x00426670, 0x00410b30, 0x0040df60, 0x00404320, 0x004671c0, 0x0040de30 (each render, C4, byte-matched source:
re/match/s05/00426030.c 47 B, s06/00426670.c 59 B, s02/00410b30.c 468 B, s02/0040df60.c 84 B, s01/00403fa0.c (0x00404320,
808 B), s11/004671c0.c 6 B, s02/0040de30.c 229 B), then an AV in `_RwCore_004c1a00+0x8` (read 0x18, eax 0; frontend, C4,
11 B) called from exe+0x2DE85. These are RW core table entries of kind missing although their sources are C4: listed for
the RW core / render-frame owners, outside the race load.

## 3. Checks run

| check | result |
|---|---|
| mashed_lock.py status before every build, selftest and arm | free, or HELD by another row's ordinary run (RACE-LOAD-CRT-LIBID-BIND) for one mapping build; never PRIORITY-HOLD or SOLO |
| C: free before builds | 123 GB |
| VS2022 build | OK first try (build2_vs_1.log) |
| object build + ddkobj check | OK, section 0 |
| binder selftest | PASS |
| knob boot kb2 | rc 0, 600 frames |
| RO_ROLOADRWC-b1 (object build, committed tree) | stop 0x00574920 |
| RO_ROLOADRWCC-d1 (count, committed tree) | 0x00574920, 0x005676F0, 0x00567350 return 0, then 0x0055BBF0 exits (float) |
| mapping arms m1..m6 (mapping builds 1..5, never committed) | section 2 (m1: past 0x0055BBF0 to 0x0057C590; m2 env-buffer defect in the patch, rebuilt; m3: past 0x0057C590 to the .text trap at 0x00563090; m4 / m5: .text entries counted, fault in 0x005a7ee0; m6 with the ROAUDINIT knobs: load complete) |
| PROV-INSITU arms c2, rx1, rx2 | section 1 |
| match.py --bytes / relocheck / prov_drop on 0x00574a20 | 96.2%, 22 B differ; BAD (expected); KEEP |
| PROVISIONAL.tsv duplicate keys on HEAD | none |
| rva-lint | NEW 0 |
| frida-<hash> folders | 217 before (other sessions), 3 new after rx2 (c2, rx1, rx2; times 15:02 / 15:03 / 15:04), 3 deleted |
| BINDINGS.tsv | `bindings` not run (RULE 14): unchanged |
| G-CTRL / B / 12x4 | not run (row kind) |

## 4. Unfinished scope

- Stops #1-#4 are PHYS-CRT walls (not touched). #5 / #6 have no row and no source. #7 is an RW core table alias. None
  is bound here, per L0's order (map first, no work on 0x005676f0 / 0x00567350).
- The audio-init knob dependency (section 2.1) has no row of its own here.
- The UNCERTAIN_REGISTER line for 0x00574a20's return is answered by section 1 but left for its owner to close.

## 5. Raw files

`RAW_SHA256_crash2.txt` (D:/MashedWT/FIX-0055F800-CRASH_data: PROV arms, builds, kb2, every arm log, the four kept mapping
exes and the map of exe 5). Committed here: this RESULT, mapping_patch.py, callscan.py, disasm_at.py, fsize.py, mapsym.py,
plan_listing_2.txt, binder_selftest_2.txt, frida_before3.txt, verify/savelink_20261023/stacks/ROLOADRWCCA.txt.

## 6. Merge of orch/integration cef3acd91 (LINT-EXEONLY-ASI-CLASS and RACE-LOAD-CRT-LIBID-BIND merged, drain 8)

`git -c merge.autoStash=false merge cef3acd91` into orch/FIX-0055F800-CRASH-2 (merge commit 9afc6ba25). Conflicts only in
generated files (re/tools/bind/state/raceload/plan.json, Match/PortTop_RaceLoadStops.cpp); per-RVA state (rules.tsv,
roots.txt, PROVISIONAL.tsv) merged cleanly. Regenerated with the tool (RULE 3): `write` (bind 355 reuse 170 stop 50),
`externs` (0), `sync` (rsp +0, allowlist +0), `refs` (134 caller-less, 0 files changed), `prune` (dry: - 0). `bindings`
not run (RULE 14):
BINDINGS.tsv equals cef3acd91. Against this branch before the merge the regenerated stop file differs in comments only (the
head's libid / caller text); against cef3acd91 it differs by this row's bind of 0x00574a20 (stop 0x00574a20 -> stops
0x00574920 and 0x004a3a90). The stop map (section 2) is unchanged.

| check | result |
|---|---|
| binder selftest, every profile | **PASS** (raceload roots 231: bind 355 reuse 170 stop 50) (`binder_selftest_3.txt`); no promotion TSV pending on the head or the branch |
| rva-lint | 707 findings, allowlisted 707, **NEW 0**, D4 burn-down **2** (`rvalint_3.txt`) |
| rebuild | yes: code moved beyond comments (the merge brings LINT's three exe-only wrappers 0x0041a400 / 0x0047bc90 / 0x0047bcc0 and CRT-LIBID's bindings, which no build had combined with this row's 0x00574a20 bind) |
| VS2022 build | Build OK (build3_vs.log) |
| object build + ddkobj | Build OK: IDENTICAL 2521/2648, DIFFERENT 89; head cef3acd91 (train D:/MashedWT/mtrain_data/20261201_155257) IDENTICAL 2521/2648, DIFFERENT 89, **lists identical**; units linked 2511/2810 -> 2511/2811, provisional kept VS2022 282 -> 283 units: the new unit is 0x00574a20 (provisional) |
| PROVISIONAL.tsv one row per RVA | `git show HEAD:re/match/PROVISIONAL.tsv \| cut -f1 \| sort \| uniq -d` prints nothing |
