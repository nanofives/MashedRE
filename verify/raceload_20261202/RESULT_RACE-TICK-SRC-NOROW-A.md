not met, stop moved from 0x00451280 to 0x00426030 (RVAs bound 1 of 5: 0x00451280 with its 5 class-L callees; arm RO_ROLOADRWCA-t1 not scored: CODEPTR-FAIL-CLOSED not merged, 1 stop line)

# RESULT RACE-TICK-SRC-NOROW-A (run 60, G1, race-path row)

Branch `orch/RACE-TICK-SRC-NOROW-A` from orch/integration ff689c541, worktree `.worktrees\RACE-TICK-SRC-NOROW-A`. Worker
claude-opus-5-5 high (moved claude2 -> claude3 at step 0 for Ghidra MCP). Evidence commits of RACE-FRAME-WALL-00426030 taken by
**cherry-pick**, not merge: 1e86dbce9 (MASHED_CODE_TRAP=1 in the ROLOAD stack) -> 5dd15eca0, 881ca96ed (TRAINING CODEPTR rows) ->
7b64a9674 (one conflict: verify/raceload_20261202/framewall/frame_census.py did not exist on the base; took 881ca96ed's version).
1e86dbce9 also added `stacks/RFWRCT.txt`, which includes `RFWRC` (only on the frame-wall branch): run_arms refused every arm, so the
file is removed again in d8471e489. **CODEPTR-FAIL-CLOSED is not merged** (L0: do not merge 1ac7bfba3; the frame-wall worker merges
this branch). `git diff ff689c541 HEAD -- re/tools/bind/porttop_bind.py` is empty (RULE 1). G-CTRL / B / 12x4: not run (row kind).

## 0. Verdict

| item | result |
|---|---|
| Decision B number | RVAs bound **1 of 5** (0x00451280); 0x004721e0 sourced (BYTE-IDENTICAL) but not bound; 0x00484360 / 0x004b42c0 / 0x004228f0 untouched (class B, lead: leave unless the arm reaches them) |
| stop | **0x00451280 -> 0x00426030** (`[RWC_CORE] STOP: rva 0x00426030 called, no body on the RW core path`, exit 0x52570007), after the race anchor; 0x00426030 is RACE-FRAME-WALL-00426030's RVA |
| arm RO_ROLOADRWCA-t1 | object build `mashed_re_ddk.exe` sha256 812ca16f (tree c54dbec3a; later commits change no exe input), stack ROLOADRWCA (MASHED_CODE_TRAP=1 + ROAUDINIT knobs MASHED_OT_AUDIOINIT / _AUDIOTHREAD_STANDIN / MASHED_ORIG_TOP_RWMOD / MASHED_OT_CODEPTR), root D:\MashedWT\RACE-TICK-SRC-NOROW-A_root2: warp tick 300, **race anchor tick 300, race.dn_warp 3** (ref1 108), ticks.total 300, race ticks 0, **0 `[code-trap] execute` lines**, 1 stop line. **Not scored**: fail-closed not merged and one stop line. Extract `verify/raceload_20261202/norowA/arm_RO_ROLOADRWCA-t1_extract.txt` @ ee5777297 |
| load length | not reported as a result (rule 25: measured on this branch's object build, not on the head's) |
| _rand calls by the anchor, ref1 compare | not measured in this row |

## 1. Sources (RE axis; ddk /O2 /GS /Ob1; match.py --bytes + relocheck.py)

| rva | size | source | match.py --bytes | relocheck | census n1 class | bound |
|---|---|---|---|---|---|---|
| 0x00451280 | 302 B | re/match/racepath/00451280.c (new) | BYTE-IDENTICAL | OK 15/0 | L (1 call) | yes, raceload root + CP_IMG_FIX 0x005f340c |
| 0x004511c0 | 93 B | re/match/racepath/004511c0.c (new) | BYTE-IDENTICAL | OK 9/0 | L (1) | yes |
| 0x0048bd90 | 57 B | re/match/racepath/0048bd90.c (new) | BYTE-IDENTICAL | OK 7/0 | L (1) | yes |
| 0x00475090 | 239 B | re/match/racepath/00475090.c (new) | BYTE-IDENTICAL | OK 9/2 (unchecked: /GS cookie symbols) | L (1) | yes |
| 0x0048bc20 | 355 B | re/match/racepath/0048bc20.c (new) | BYTE-IDENTICAL | OK 16/0 | L (1) | yes |
| 0x00489dc0 | 657 B | re/match/s14/00489dc0.c (rewritten, was 39.5%) | BYTE-IDENTICAL | OK 37/0 | L (1) | yes |
| 0x004758f0 | 177 B | re/match/racepath/004758f0.c (new) | BYTE-IDENTICAL | OK 5/0 | C (0 calls) | no: named stop (rule 26) |
| 0x004721e0 | 256 B | re/match/racepath/004721e0.c (new) | BYTE-IDENTICAL | OK 10/0 | L (104 to anchor) | **no** (section 4) |
| 0x00472150 | 95 B | re/match/racepath/00472150.c (new) | BYTE-IDENTICAL | OK 5/1 (unchecked __ftol) | not counted | no |

- Match counts apart (RULE 9): **9 match** (all route match), **0 replay-C4**. Every source the exe now includes (the 6 bound ones)
  ran `match.py --bytes` + `relocheck.py` as above. None is inline asm or naked.
- 0x00451280, 0x004511c0, 0x0048bd90, 0x00475090, 0x004758f0, 0x0048bc20 have no Ghidra function (`function_at` null on pool slot
  Mashed_pool11); read with `re/tools/decomp_pc.py --create` (transient function, read-only clone) and `re/tools/match/odis.py`.
  xtwin.py not used. pc_funcs.csv +5 rows (flow_extent.py: 0x004511c0 93, 0x0048bd90 57, 0x00475090 239, 0x004758f0 177, 0x0048bc20 355).
- Trackers: C1 rows by `re/tools/c1_add.py` for the 9 RVAs that had none (0x00451280 render, 0x004511c0 render, 0x0048bd90
  particle, 0x00475090 render, 0x004758f0 render, 0x0048bc20 particle, 0x004721e0 gameplay, 0x00472150 gameplay; subsystems from the
  neighbouring rows, WarzoneSlot0 0x004527f0 for the hook slot). Promotions `re/promotions/RACE-TICK-SRC-NOROW-A.tsv`, 9 rows route
  match, `c4_reclass.py batch` dry run **9 PASS**. No hooks.csv C4 edit on the branch.
- Match levers worth keeping: 0x00475090 memset intrinsic for the zeroing and do/while(tex) with the work under if(tex) (keeps the
  unrotated loop at 0x00475113..0x00475160); 0x0048bc20 0x00722138 as a file-static in the C view (DDKOBJ-STATIC-GLOBALS form,
  MGLOBAL in the C++ view; the original loads it before the [q+4] store, 0x0048bcd0); 0x00489dc0 the two outer float structs assigned
  after the 0x004c0b30 call; 0x004721e0 dz*dz + (dx*dx + dy*dy) and the 0.5f literal; 0x00472150 the m+4 pointer taken first.
- PROVISIONAL.tsv: the 0x00489dc0 row (39.5%, NOT-PROVEN, replay CRASH in verify/provinsitu_ref1_20261121/VERDICTS.tsv) is dropped by
  `prov_drop.py --only 0x00489dc0 --apply` (byte-identical + relocheck OK + included by Match/PortTop_00489dc0.cpp:16).
  `git show HEAD:re/match/PROVISIONAL.tsv | cut -f1 | sort | uniq -d` prints nothing.

## 2. Rule-26 census (ref1 recipe, arm n1)

`verify/raceload_20261202/norowA/census_n1_classes.tsv` @ 9508096a4 (census.py / census_classes.py; root
D:\MashedWT\RACE-TICK-SRC-NOROW-A_root2, mashed_image.bin 81cc7775 = ref1): dn_warp 108 (ref1 108), 13 counters, 0 install failures.
Class L: 0x00451280, 0x004511c0, 0x0048bd90, 0x00475090, 0x0048bc20, 0x00489dc0 (1 call each), 0x004721e0 (104 to the anchor, 248644
total). Class C: 0x004758f0 (0 calls; 0x00451280 calls it only when dword [0x00636ad4] != 0, 0x00451396). Class B: 0x00484360 (50879),
0x004b42c0 (10635), 0x004228f0 (10135). P4 lines appended to log\orch\DECISIONS.md (0x00451280; the five class-L callees).
Register / VERDICTS grep (rule 16): UNCERTAIN_REGISTER.md 0 hits for all 12 RVAs; verify/provinsitu_ref1_20261121/VERDICTS.tsv holds
0x004b42c0, 0x004228f0 (not worked here) and 0x00489dc0 (the CRASH of the old 39.5% body, now replaced).

## 3. Bind (raceload profile) and builds

| check | result |
|---|---|
| mashed_lock status before every build / check / selftest / arm | printed; builds and the ddkobj check waited on merge-train PRIORITY-HOLD / SOLO (454 s, 636 s) |
| test-slot --status / C: free | printed; C: 122 GB free |
| roots.txt | + 00451280; rules.tsv + `stop_reason 004758f0` (class C), + `alias 0040bb30 Search40bb30 Match/MatchS02_0040bb30.cpp` (samesrc listed a second copy) |
| porttop_bind write | raceload plan head 367 bind / 172 reuse / 42 stop -> **373 / 177 / 43** (bind +6: 0x00451280, 0x004511c0, 0x0048bd90, 0x00475090, 0x0048bc20, 0x00489dc0; stop +1: 0x004758f0); `externs` 0; `sync` rsp +6, allowlist +0 net (the 0x0040bb30 line `prune --apply` removed again); `refs` 137 caller-less bound bodies (0x00451280 among them: reached only through the code pointer); `samesrc` 13 -> 12 with the alias (the other 12 are existing pairs, not this row's) |
| BINDINGS.tsv (RULE 14) | `bindings --profile raceload --rva 00451280 004511c0 0048bd90 00475090 0048bc20 00489dc0 004758f0`: updated 0, added 7, no other row changed |
| code pointers | `codeptr_image.py --write`: CP_IMG_FIX 132 -> 133 (`0x005f340c -> PortTop_Bound_00451280`) |
| VS2022 build | Build OK (rva-lint 710 known, NEW 0; asm-lint OK) |
| object build + ddkobj check | link rc 0; **IDENTICAL 2529/2656, DIFFERENT 89** (head 2523/2650, 89): the 6 new units IDENTICAL in BYTECHECK.tsv, DIFFERENT count unchanged; not-in-map 38, refusals 17, provisional kept VS2022 293 units, dual body 33, fn-addr refs ok 66 bad 0 |
| listed unit -> 100% neighbour that fell back to VS2022 | none new |
| binder selftest --applied | **PASS** every profile (9 promotion rows applied on the copy, overlay IDENTICAL; raceload plan IDENTICAL bind 373 reuse 177 stop 43) |
| knob boot kb2 (VS2022 exe, ROAUDINIT knobs) | `WinMain 0x00492370 returned 0 after 600 frames`, 0 stop / trap lines (D:\MashedWT\RACE-TICK-SRC-NOROW-A_data\knob\kb2.log). kb1 ran but knob_boot.py failed to copy its log (output folder missing): not counted |
| self-test | code-trap self-test PASS 0/6, OT_CODEPTR self-test PASS 0/393 (arm log lines 8-19) |
| replay oracle on the object build | not run as a compare (arm ends at the anchor + stop; no race tick) |
| publish.sh dry build | not needed: no build.bat / .rsp-generator / default-build input change beyond the generated rsp lines of the bind |
| frida-<hash> folders | 1 before, 1 new (my census, 08:21:59), deleted 1 |

## 4. Left undone (unfinished scope)

1. **Bind 0x004721e0** (source + promotion committed). Its only caller is the RW-core TU `RwCore/RwCore_004722e0.cpp`, generated by
   `verify/rwccorerun_20261111/gen_rwcore_tus.py`, which maps it to `RwCoreMissing_004721e0`. Binding it needs a regeneration with
   0x004721b0 (re/match/s11, 100%) and 0x00472150 (new, 100%) added to XFOLLOW. Tried and reverted (not committed): on this tree the
   generator reorders ~800 lines of `mashedmod/exe_sources.rsp`, drops the `PortTop_RRSel_` overrides in RwCore_00492e90.cpp (written by
   `porttop_bind.py write --profile renderframe`) and renumbers RwCore_Missing.cpp exit codes, even with HEAD's tables, and it lists the
   new 100% sources as provisional (PCT has no entry). Proposed row: regenerate RW core deterministically (sorted closure order) with
   the two XFOLLOW entries, then `write --profile renderframe`, then match100 for re/match/racepath sources. 0x004721e0 is reached only
   after 0x00426030, so it does not block this arm.
2. 0x00484360 (309 B), 0x004b42c0 (356 B, 89.0%), 0x004228f0 (399 B, 79.2%): class B, not worked (lead).
3. Scored trap-1 arm after CODEPTR-FAIL-CLOSED merges (L0: the frame-wall worker merges this branch and re-runs).

## 5. Raw data (not committed)

D:\MashedWT\RACE-TICK-SRC-NOROW-A_data: arms\RO_ROLOADRWCA-t1.log sha256 d2c27d30b61d667ced8716d1c89b8b708af883c9c316b8c2586b22a022f3d363,
arms\RO_ROLOADRWCA-t1\meta.json sha256 9066de40cda7aa415aa20974b3775a2b1e515366c8c92bacf7cb32788df5697e, census\n1\ (prov.json, meta.json),
exe\mashed_re_ddk_812ca16f.exe. D:\MashedWT\RACE-TICK-SRC-NOROW-A_root holds one stray file from a mis-pointed prep (removal refused by
the permission classifier); the arms used _root2.
