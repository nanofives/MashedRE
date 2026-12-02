not met, stop moved from 0x005676f0 to 0x00563020 (caller: the bound 0x0055bbf0 body, through .rdata slot 0x005e5344 = table 0x005e5330 +0x14): committed object build load length 3 (ref1 108), race.n 0; 0x00567350 1/6 diverged at tick 304, not its write (harness/timing [UNCERTAIN]); no ref1 compare (load did not finish)

# RESULT RACE-LOAD-BINDPASS-59 (run 59, G1d + G1e) and RWCORE-REGEN-0057C590-ALIAS

Worker claude-opus-5-5 medium on PFB. Branch `orch/RACE-LOAD-BINDPASS-59` from orch/integration 808ea4c42, worktree
`.worktrees\RACE-LOAD-BINDPASS-59`. Row kind: binding row + race-path arm. G-CTRL / B / 12x4: not run (row kind; the train runs
them). No new knob, no default change. `re/tools/bind/porttop_bind.py` unchanged (RULE 1).

## 0. Verdict

| item | result |
|---|---|
| G1e (decision B) | **not met**. RO_ROLOADRWCA-b1 on the committed object build (exe sha 616dcd21, ROAUDINIT knobs): exit 0xC0000005, meta warp n 2402 tick 300, `race.n` 0, `race.reached` false, load length 3 (ref1 108) |
| stop of record | 0x005676f0 -> **0x00563020**: `[RWC_CORE] AV at 00563020 (exe+0x553020)`, return address exe+0x283EAC = `_PortTop_Bound_0055bbf0 +0x2c` (map of the object build), its caller exe+0x4C4FA = `_PortTop_Bound_0055b940 +0x1a`. 0x00563020 is the value of .rdata slot 0x005e5344 (table 0x005e5330 +0x14, `re/tools/image/CODEPTR_IMAGE.tsv` row `trap`). No hooks.csv row, no pc_funcs.csv row, no re/match source, no UNCERTAIN_REGISTER or VERDICTS hit. New open row **RACE-LOAD-STOP-00563020** |
| bodies passed on the arm | 0x005676f0 and 0x00567350 (callers 0x0055f800) log no stop line, and the arm reaches 0x0055b940 -> 0x0055bbf0 after them; 0x0055bbf0 executes (it is the frame that calls the slot) |
| replay verdicts of the bound bodies (00574920 worker, PROV-INSITU ref1, controls c5/c6) | 0x0055bbf0 IDENTICAL-FOR-600; 0x00563090 IDENTICAL-FOR-600; 0x0055cbf0 IDENTICAL-FOR-600; **0x00567350 1/6 diverged at tick 304, not its write (harness/timing [UNCERTAIN])**, D:/MashedWT/RACE-LOAD-STOP-00574920_data/P4_P6_L0.md; 0x00574920 IDENTICAL-FOR-600 2/2 (verify/raceload_20261201/RESULT_RACE-LOAD-STOP-00574920.md) |
| first ref1 replay-oracle compare | not run: the load did not complete |
| immediate-stop conditions | none: load length 3, race.n 0, no D3D 0x8876086C (kb1 Present 0x00000000) |

## 1. Bind (G1d, data only)

Merged `orch/RACE-LOAD-STOP-00574920` at 2919f6fca (add2baf81, PROVISIONAL.tsv conflict resolved by key: the head's lines for
0x0055bbf0 / 0x00567350 / 0x005676f0, the branch's line for 0x00574920), then its final tip 5338fd00e (clean). So 0x00574920
(prov_bind) and strncmp 0x004a3a90 (crt route) are in this tree. RULE 12: the selftest, ddkobj check and arm below ran after both
merges, on a tree whose base is the merged head 808ea4c42; the 00574920 branch itself is not on the head yet, so these numbers count
once that branch and this one merge together (the train merges this branch, which carries it).

raceload profile (`re/tools/bind/state/raceload/`, this row owns these RVAs): 5 `prov_bind` lines + 5 roots with their reason
lines.

| RVA | source | % (PROVISIONAL.tsv) | equiv | how it binds |
|---|---|---|---|---|
| 0x005676f0 | re/match/rwl06/005676f0.c | 95.8 | NOT-PROVEN | callee of 0x0055f800 |
| 0x00567350 | re/match/rwl06/00567350.c | 83.2 | EQUIV (default mode; no caller scan recorded, so listed, not admitted) | callee of 0x0055f800 |
| 0x0055bbf0 | re/match/rwl05/0055bbf0.c | 68.3 | NOT-PROVEN x87 | callee of 0x0055b940 (float return) |
| 0x00563090 | re/match/rwl06/00563090.c | 53.3 | NOT-PROVEN x87 | .rdata slot 0x005e5348 (table 0x005e5330 +0x18): `CP_IMG_FIX(0x005e5348, PortTop_Bound_00563090, 0x00563090)` |
| 0x0055cbf0 | re/match/rwl05/0055cbf0.c | 55.3 | NOT-PROVEN x87 | .rdata slot 0x005e4ff0 (table 0x005e4fd8 +0x18): `CP_IMG_FIX(0x005e4ff0, PortTop_Bound_0055cbf0, 0x0055cbf0)` |

Steps: `porttop_bind write --profile raceload` (bind 356 -> 361, reuse 171, stop 48 -> 45), `externs` 0, `sync` (rsp +5,
allowlist +1), `refs` (136 caller-less bound bodies, among them 0x00563090 and 0x0055cbf0, kept by PortTop_BulkRefs.cpp), `prune`
dry 0. **RULE 14:** `bindings` was run only as `bindings --profile raceload --rva 005676f0 00567350 0055bbf0 00563090 0055cbf0`
(the per-rva mode): BINDINGS.tsv updated 1 (0x0055bbf0 missing -> near-match) and added 4, no other row changed, so nothing had
to be reverted. `re/tools/image/codeptr_image.py --write` then wrote the two slots (123 -> 126 CP_IMG_FIX; the third new slot
0x00623e18 -> RwCore_0052daf0 is head drift: that binding was already in BINDINGS.tsv, the .inc had not been regenerated).

No promotion TSV in this row (none of the five is 100%); `re/promotions/*.tsv` is empty on the tree.

## 2. RWCORE-REGEN-0057C590-ALIAS

`py -3.12 verify/rwccorerun_20261111/gen_rwcore_tus.py` (closure 1696, match100 557, provisional 293, hand 16, lift 681, exe 16,
missing 96, stop 37; 849 TUs, 133 missing stubs), then `porttop_bind write --profile renderframe` (bind 100 reuse 116 stop 45,
"selectors 15 of 31 callees of 0x00492e90"). Net generated change against the head (9 files):
- RwCore_DataSeed.inc: `RWC_FIX(0x00624054, PortTop_Bound_0057c420, 0x0057c590)` (was RwCoreMissing_0057c590); Decl +1/-1.
- RwCore_Bodies.tsv: 0x0057c590 missing -> exe; rows 0x004c48ef / 0x004c48fb dropped (labels inside 0x004c4680).
- RwCore_004c4680.cpp: the two `#define LAB_004c48ef/fb RwCoreMissing_...` lines dropped (re/match/s19/004c4680.c names neither
  label: grep count 0). RwCore_Missing.cpp: exit codes renumbered. LIFT_REFUSED.tsv -3, PROVISIONAL_RWC.tsv +4 rows (0x004d8480,
  0x00554390, 0x005c4ad0, 0x005c4c60, rows of kind provisional the head file lacked).
- **RwCore_00492e90.cpp: no net change**: the generator drops the 15 PORT-TOP-RENDERFRAME-492E90 selectors and the renderframe
  write puts them back (the file is byte-identical to the head after both steps).
- exe_sources.rsp: same line set as the head (sorted diff empty); the RWC-CORE-RUN block moves from line 963 to the end of the
  file, where the generator writes it. This changes link order on the default exe [UNCERTAIN: whether link order moves a default
  gate hash; test: the train's G-CTRL / B on this branch].

## 3. Checks

| check | result |
|---|---|
| mashed_lock status before each build / selftest / arm | HELD by other labels (RACE-LOAD-STOP-00574920, merge-train), never PRIORITY-HOLD or SOLO |
| test-slot --status / C: free | 10 slots, 5 free; C: 151-165 GB free |
| `porttop_bind.py selftest --applied` | **PASS**, every profile (0 pending promotion files; raceload roots 237 plan IDENTICAL bind 361 reuse 171 stop 45; audio, bulk, raceframe, renderframe, gates IDENTICAL) `bindpass59/binder_selftest_applied.txt` |
| VS2022 build | Build OK (exe 48ca524e) |
| knob boot kb1 (VS2022 exe, ROAUDINIT knobs, image) | `WinMain 0x00492370 returned 0 after 600 frames`, Present 0x00000000 |
| object build (MASHED_DDKOBJ=1, MASHED_NO_DEPLOY=1) | Build OK, link rc 0 (exe 616dcd21) |
| ddkobj check vs head 808ea4c42 (train drain 1 pass 2, D:\MashedWT\mtrain_data\20261201_210857, log/orch/run59_drain1.log:92) | IDENTICAL 2521/2648, DIFFERENT 89, not-in-map 38; DIFFERENT list **identical** to the head (sorted diff empty): 0 newly DIFFERENT units |
| units / DDK objects | units 2817 (2812 on the 00574920 tip + the 5 new wrappers), DDK objects 2511 unchanged: the 5 new units are PROVISIONAL and keep their VS2022 body (ddkobj `skip:provisional`) |
| pairs "listed unit -> 100% neighbour that fell back to its VS2022 body" | none (IDENTICAL and DDK-object counts unchanged) |
| match.py --bytes (own TOOLCHAIN / FLAGS) | 0x005676f0 1289 B, 143 differing; 0x00567350 635 B, 616; 0x0055bbf0 373 B, 159; 0x00563090 165 B, 73; 0x0055cbf0 332 B, 314; 0x00574920 129 B BYTE-IDENTICAL |
| relocheck.py | OK on all six (0x00574920 unchecked `__except_handler3`, `__except_list`) |
| match vs replay-C4 count (RULE 9) | bodies newly bound by this row: 0 C4 by match, 0 replay-C4, 5 PROVISIONAL (never C4 by that status); 0x00574920 (merged from its branch): byte-identical but not C4 (inline asm in a C frame, G26) |
| PROVISIONAL.tsv duplicate keys (`cut -f1 \| sort \| uniq -d`) | prints nothing (branch file) |
| G1e arm RO_ROLOADRWCA-b1 (test-slot outside, mashed_lock inside, absolute A4_EXE) | section 0 |
| frida-<hash> folders in %LOCALAPPDATA%\Temp | 3 before, 12 after. 9 new, none from this row (knob_boot.py and run_arms.py RO_ start no Frida; the 00574920 worker's PROV-INSITU arms ran at the same time). Deleted 0 |

## 4. Binding numbers

- Units executing or reachable from a bound caller on the race-load path: raceload plan bind 361 / reuse 171 (+5 against the
  00574920 tip: the five rows above).
- Pre-bound (keep-alive only, Match/PortTop_BulkRefs.cpp): 136 caller-less bound bodies, including the two slot bodies 0x00563090
  and 0x0055cbf0 (their caller is the .rdata slot, not a bound call).
- Bindable rows left unbound: 45 named stops, each with its reason in Match/PortTop_RaceLoadStops.cpp (generated). New on the arm:
  0x00563020, not a raceload stop: a table slot with no source (row RACE-LOAD-STOP-00563020).
- Execution count of the gate body on a knob-on arm (decision C): no race frame body ran (race.n 0).

## 5. Unfinished scope

- RACE-LOAD-STOP-00563020 (added, open): c1_add, source, match, PROV-INSITU replay, bind into slot 0x005e5344. Seven more
  untrapped slots in table 0x005e5330 (0x00563000, 0x00563140, 0x00563180, 0x00563270, 0x005632a0, 0x005632d0, 0x0057b9a0) and
  the rest of 0x005e4fd8 have no exe body either.
- The first ref1 replay-oracle compare (IDENTICAL-FOR-N, first divergent block): waits for a load that completes.
- BIND-DDKCRT-ROUTE: not reached; the arm did not stop on a CRT wall.

## 6. Files

Committed: `re/tools/bind/state/raceload/{rules.tsv,roots.txt,plan.json,newfiles.txt}`, generated wrappers
`mashedmod/src/mashed_re/Match/PortTop_{005676f0,00567350,0055bbf0,00563090,0055cbf0}.cpp` and the rewritten callers / stops /
BulkRefs, `mashedmod/exe_sources.rsp`, `re/tools/dual_copy_allowlist.txt`, RW core generated files (section 2),
`Compat/PortTopCodePtrImage.inc`, `re/tools/image/CODEPTR_IMAGE.tsv`, `verify/porttop_20261108/BINDINGS.tsv` (5 rows),
this RESULT, `bindpass59/binder_selftest_applied.txt`. DECISIONS.md (log/orch, live file): 7 "auto, class P4" lines.

Raw data `D:\MashedWT\RACE-LOAD-BINDPASS-59_data` (root `D:\MashedWT\RACE-LOAD-BINDPASS-59_root`, mashed_image.bin 81cc7775,
MASHED.exe.unpatched bdcae093 = anchor). SHA-256:

```
616dcd218ce0267e...  mashed_re_ddk.exe (object build)
48ca524e70082fd2...  mashed_re_vs.exe (VS2022)
52ab18ab053a82a4...  build_ddk.log
41f8c72301118934...  ..\RACE-LOAD-BINDPASS-59_build_vs.log
14677aa2206e26c5...  kb1.log
275975fe21e1f17f...  kb1.out
3a72bc482657b54e...  arm_b1.out
88cf5aad92d18c54...  arms\RO_ROLOADRWCA-b1.log
623e44d293a7ecf5...  arms\RO_ROLOADRWCA-b1\meta.json
abd657db125609b5...  arms\RO_ROLOADRWCA-b1\ticks.bin
e9832aeb1e39557c...  match_relocheck.txt
293bbb935833e9a0...  head_different_808ea4c42.txt = branch_different.txt
```
Full hashes: `D:\MashedWT\RACE-LOAD-BINDPASS-59_data\RAW_SHA256.txt`.
