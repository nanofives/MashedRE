not met, stop at the race-load stop of 0x00538D60 inside race tick 1 (RO_RFWAD-x7, clean 3513e261e on orch/integration 63bba676c,
0x00407be0 re-bound); race ticks completed 0; anchor-aligned compare 0 of 0; full-run IDENTICAL-FOR-N 16 of 300; placeholders on path: 42;
demoted binds bound in this exe: 0x00407be0 only (0x00538d60 / 0x00539ec0 named stops); own-image data pages executable: no

state: (2026-12-03 22:30) stack tip 3513e261e + records. 0x00538d60 is with the match worker (RACE-TICK-SRC-00538D60-B); fold its sha,
re-bind, clean build, arm. Worktree locked.

# RESULT RACE-TICK-STACK-63 (run 63, stack worker, orch/RACE-BIND-63)

Worker claude-opus-5-5 high on claude3 (CLAUDE_CONFIG_DIR C:\Users\maria\.claude-account3). Row kind: top-down + race-path binding.

## 1. The 35 tick-1 functions with no exe body (TICK1-DISTANCE-62 @ d326eb381, endrun re-join on 0376fbbbd)

`py -3.12 verify/racetick_20261203/stack63/tick1_bodies.py verify/raceload_20261203/endrun/tick1_states_0376fbbbd.tsv
verify/racetick_20261203/stack63/tick1_bodies_1bd70d44b.tsv` on the tree 1bd70d44b (the binder plans, exe_sources.rsp and the
TUs it lists). Input rows: state not bound, no RW core TU, no linked ddkcrt member (35, the list in
verify/tick1_distance_20261203/TICK1_DISTANCE.md section 1).

TICK1-DISTANCE-62 counts an rva as having a body only when it is a key of a binder plan. That misses three kinds of exe body,
which cover 24 of the 35:

| kind | n | what it is |
|---|---|---|
| plan_local | 13 | a file-local callee (plan.json entry field 4) of a `bind` entry: the bound TU compiles it. 0x00418a30, 0x00418de0, 0x00418e30, 0x004190f0 (raceload 0x004194f0, re/match/s03/h1_00418a30.c), 0x0041adb0 (raceload 0x0041b4d0), 0x0041c380 (raceframe 0x0041cb80), 0x00421c50 (raceframe 0x00422120), 0x00454fa0 / 0x00454ff0 (raceload 0x00455030), 0x00454bd0 (bulk 0x00454c60), 0x0045b810 (bulk 0x0045b360), 0x004773f0 (raceframe 0x00477730 and 0x004777d0), 0x004a4fc1 (bulk 0x004a504f) |
| rsp_define | 6 | an exe_sources.rsp TU maps `FUN_<rva>` to an exe symbol defined in an rsp TU (the L-111 step 1 hand wrappers, which no binder plan lists): 0x00413fa0 Calc413fa0, 0x0042fe80 GetRaceEndFlag, 0x00454e40 Orig_00454e40, 0x00458360 Orig_00458360, 0x00474d30 Orig_00474d30, 0x004b64e0 MemsetInline |
| rsp_static | 5 | a static of a re/match source that an rsp TU includes: 0x00454170 / 0x004547c0 (Match/PortTop_004548a0.cpp), 0x00457ba0 / 0x00458020 (Match/PortTop_00458360.cpp), 0x00454c00 (Match/PortTop_00454e40.cpp) |
| under_standin | 8 | the only ref1 caller chain is printf 0x004a2cbd, whose exe body is the hand stand-in PortTop_Crt_004a2cbd (Match/PortTop_00493710.cpp:95: vsnprintf into a stack buffer + PortTop93_Log). The exe never calls them: 0x004a5984, 0x004a59bf, 0x004a5f4a, 0x004a5fbf, 0x004ac3ab, 0x004a6047, 0x004a2d18, 0x004a5f9c |
| linked_crt | 2 | 0x004a3440 = __chkstk, compiler-inserted, the exe links LIBCMT:chkstk.obj (VS2022) at 0001:003252c0; 0x004ae17b = __87except (libid differs at +0x6), the object build links _ddkcrt__87except at 0001:00078e22 (map of the clean object build of 3c41d1181, sha256 0cd3152c7d9ecb85...) |
| inside_crt_fn | 1 | 0x004a338d is not a call target: 0x004a3388 `call 0x004a70d5` returns to it inside acos 0x004a3384 (capstone on MASHED.exe.unpatched); the census return 0x00487c2f is the return of `call 0x4a3384` at 0x00487c2a |

So the stack has no tick-1 function left to bind from this list. None of the 35 is in the placeholder inventory
(verify/raceload_20261203/endrun/PLACEHOLDERS_RFWAD-x4.tsv, 0 hits).

### The four rvas with ledger rows (task item 4)

- 0x004773f0 (MATCH-TU-HELDPAIR-MERGE): exe body exists, file-local of raceframe 0x00477730 (re/match/s12/00477730.c) and of
  0x004777d0 (re/match/s12/00477490.c), two copies. The row covers 4 more rvas and a byte-match goal: left open.
- 0x004a3440 (RO-PIZFS-COUNTER-READERS-RUN): __chkstk, linked from VS2022 LIBCMT. The row is an evidence run about the 0x004b6cd0
  counters: left open.
- 0x004a5984 and 0x004a2d18 (MATCH-NOSRC-CRTRANGE): under the printf stand-in, the exe never calls them. The row covers 7 more
  rvas: left open.
No row is closed by this section.

### Two hand stand-ins on tick 1 that the placeholder inventory does not list (rule 46)

- printf 0x004a2cbd -> PortTop_Crt_004a2cbd (above). Ref1 calls it once in tick 1 (census first caller ~0x0040fc00). The original
  writes through the stdout FILE (_stbuf / _ftbuf / __lock_file2 under it); the exe writes mashed_re.log.
- acos 0x004a3384 -> MashedCrt_acos_004a3384 (Match/PortTop_CrtMath.cpp:21, hand x87 body for |x| < 1, std::acos otherwise).
  Ref1 tick 1: 24 calls of 0x004a3384 (caller 0x00487280), 24 of 0x004a713b, 24 of 0x004a7047, 24 of 0x004ae17b (__87except) and
  24 of 0x004a842d (_set_errno, caller 0x004ae17b) (verify/census_tick1_20261203/tick1_ordered.tsv). The exe body does not run
  that error path. [UNCERTAIN] what the original's error path changes (result and errno): registered as CRT-MATH-FINAL-FORM
  (re/orchestrator/UNCERTAIN_REGISTER.md:122) and the RACE-LOAD-004E99B0 acos line.
Both are `hand` bodies by the inventory's own classes; neither rva appears in PLACEHOLDERS_RFWAD-x4.tsv, so "placeholders on path"
is at least 2 higher on tick 1 than the census counts.

## 2. Placeholder census: the CRT hand stand-ins added (L0 2026-12-03)

- `verify/raceload_20261203/placeholders/build_table.py`: two ROWS entries, `PortTop_Crt_004a2cbd` (printf, hand,
  Match/PortTop_00493710.cpp:95) and `MashedCrt_acos_004a3384` (acos, hand, Match/PortTop_CrtMath.cpp:21, cites
  UNCERTAIN_REGISTER.md:122 for the __87except path). Check: the edited and the HEAD build_table.py on the run 62 x4 inputs
  (RO_RFWAD-x4.json, RO_ROLOAD-c2.json, ref1_r1..r4, the 0376fbbbd map) write the same 113 rows (those census runs had no
  counter on either symbol, so neither row can appear).
- `verify/racetick_20261203/stack63/targets_crt.py`: appends every map symbol `MashedCrt_<name>_<rva>` / `PortTop_Crt_<rva>`
  as kind `crt` to the census target list, so census_exe.py counts them. On the clean object map of 3c41d1181 (code identical to
  1bd70d44b, `git diff --stat 3c41d1181 1bd70d44b -- mashedmod re/match re/tools/bind/state` empty): targets.py 752 rows,
  targets_ext.py 1018, targets_crt.py 1032 (14 CRT routes: acos, aulldiv, ctime64, fclose, fopen, fputs, fread, free, malloc,
  sprintf, strchr, strncmp, printf 0x004a2cbd, 0x004a42c5). Files targets_3c41d1181.tsv, targets_ext_3c41d1181.tsv,
  targets_crt_3c41d1181.tsv. Only printf and acos are rows of the inventory (hand stand-ins); the other 12 are routes to the exe
  CRT, counted in the census json only.
- Count before: RFWAD 41, RFWA 42 (run 62 x4, endrun/ENDRUN.md "Second pass"). Count after: needs the census arms (after the
  reboot).

## 3. 0x005b1260 bound from its byte match (static checkpoint; builds after the reboot)

Merge of orch/RACE-TICK-SRC-005B1260 @ c397b3db4 (re/match/s27/005b1260.c byte-identical, promotion
re/promotions/RACE-TICK-SRC-005B1260.tsv; rule 20: it merges with this regeneration). Binder checkpoint, profile audio:
1. `plan --profile audio --listing stack63/plan_audio_005b1260.txt`: bind 482, reuse 102, stop 63. Against the HEAD plan.json 4
   rvas change: 0x005b1260 stop -> bind (c4=match from the pending promotion), new under it 0x005ab090 stop, 0x005b15e0 stop,
   0x005b8040 reuse (PortTop_Bound_005b8040, Match/PortTop_005b8040.cpp).
2. `samesrc --profile audio`: the same 4 pre-existing entries (0x00407600, 0x00411350, 0x0044b000, 0x0047d150), none new.
3. `write --profile audio`: 3 files changed: Match/PortTop_005b1260.cpp (new), Match/PortTop_005b7750.cpp
   (`#define FUN_005b1260 PortTop_Bound_005b1260`, was the named stop at :14), Match/PortTop_AudioStops.cpp
   (PortTop_AStop_005b1260 gone, PortTop_AStop_005ab090 and PortTop_AStop_005b15e0 added).
4. `externs --profile audio`: sources with unguarded extern data 0.
5. `sync --profile audio --step RACE-TICK-STACK-63`: rsp +1 (the new TU), allowlist +0.
7. `prune --profile audio`: allowlist -0.
8. `bindings --profile audio`: 0x005b1260 -> matched PortTop_Bound_005b1260 (--step RACE-TICK-STACK-63 --rva 005b1260);
   0x005ab090 / 0x005b15e0 named-stop rows with the profile's own tag (--rva, no --step, as selftest rebuilds them).
- `refs --profile raceload`: Match/PortTop_BulkRefs.cpp drops the keep include of 0x005b8040 (it has a bound caller now).
- `verify/portorigtop_20261109/codeptr_inventory.py --write`: no slot change (the files differed only in line ends; restored).
- `selftest --applied`: PASS (stack63/binder_selftest_applied_3.txt). The first two runs failed on the BINDINGS rows of the two new
  stops and on PortTop_BulkRefs.cpp (binder_selftest_applied_1.txt, _2.txt), fixed as above.
- match.py --bytes re/match/s27/005b1260.c: 100.0%, 663 B, 0 differing unmasked bytes, BYTE-IDENTICAL (rw9044 /O2 /Ob1 /G5);
  relocheck OK checked=19 unchecked=0; c4_reclass batch --tsv (dry run) 1 pass, 0 refused (stack63/match_005b1260.txt).
- Steps 6 and 9 (VS2022 build, object build + ddkobj check) wait for the reboot (rule 55).

New stops under 0x005b1260 (callee list of the source's RESULT, verify/match_20261203/src5b1260/RESULT_RACE-TICK-SRC-005B1260.md):
- 0x005ab090: hooks.csv C2, re/match/s25/005ab090.c 85.7% (match_ledger.tsv), no PROVISIONAL / ADMITTED row;
  verify/provinsitu_ref1_20261121/VERDICTS.tsv: in-situ ref1 replay IDENTICAL-FOR-600 (body run). UNCERTAIN_REGISTER: no hit.
  A PROVISIONAL bind (rule 33, class P4) only once an arm reaches the stop.
- 0x005b15e0: no hooks.csv row, no source; 0x005b1260 passes its address to 0x005ab090 (re/match/s27/005b1260.c:145), it is
  not called there. UNCERTAIN_REGISTER / VERDICTS: no hit.
- 0x005b1240 / 0x005b1250 (stored as addresses, :99 / :102) stay named stops as before.

## 4. Placeholder class vs2022-lib: the qhull rows of LIB-ROUTE-166 (parent ruling, run 63)

LIB-ROUTE-166 (orch/LIB-ROUTE-166 @ 2ee4612cd, queued) binds 49 rvas by `lib <rva> qhull-2002.1 <symbol>` rules in
re/tools/bind/state/_shared/rules.tsv, and they link the VS2022 /Ox /fp:precise qhull in both builds. That is not the original's code
(L-125), so the census lists them as class vs2022-lib. They are not C4 and not ADMITTED by that bind.
- targets_crt.py adds a vs2022-lib target per such rule (read from the tree's state/*/rules.tsv, or from a given rules file).
  Test on 2ee4612cd's shared rules.tsv against the 3c41d1181 map: 49 added, 49 of them in the map (the qhull objects are
  already linked there). On this tree (rules not merged yet): 0 added, so the committed targets_crt_3c41d1181.tsv is unchanged.
- build_table.py adds one ROWS entry per qhull `lib` rule (class vs2022-lib, evidence = the rules.tsv line). A row appears only when
  the census counts entries. Regression: same 113 rows as HEAD's build_table.py on the run 62 x4 inputs.
- Static check on 2ee4612cd's plans: the 49 qhull rvas are keys of the bulk plan only (bulk roots), and no non-qhull `bind` entry
  of any profile (raceload, raceframe, renderframe, audio, bulk, gates) lists one as a callee. Whether any exe caller reaches
  them on the race load or tick path is a census fact (after the merge and the reboot).

## 5. Post-reboot builds, census, baseline, 0x005ab090, head merge (13:00-14:00)

- Clean build ad4d8c56c: ddk f4c86ea0..., IDENTICAL 2777/2957, DIFFERENT 127, refusals 19, rva-lint NEW 0.
- Census y1 + PLACEHOLDERS_RFWA.tsv / PLACEHOLDERS_RFWAD.tsv (a8c9e6566): RFWAD 43, RFWA 44; vs run 62 x4 only printf 0x004a2cbd and
  acos 0x004a3384 added. RO_RFWAD-v2 (stop at the OT_TIMER call of 0x005b1260) and RO_RFWAD-w1 (a5789a87f, stop moved to the OT_TIMER
  call of 0x005ab090) are display-mismatch runs (DISPLAY_CHECK_rule56.md, rule 56 / 56a): re-run pending, not findings.
- 0x005ab090: 85.7% candidate (6c2a61596) replaced by the byte match of orch/RACE-TICK-SRC-005AB090 @ 799b1821e (a1a6f72af): bound
  c4=match, PROVISIONAL.tsv row dropped (prov_drop.py --only 0x005ab090 --no-rwc --apply), prov_bind line removed, match.py 106 B
  BYTE-IDENTICAL, relocheck OK 3/0, promotion dry run PASS; new named stops under it 0x005ab100, 0x005ab710.
- Merge of orch/integration 758210f95 (drain 1) as fad7bd2d9 (no conflict); selftest --applied PASS (binder_selftest_applied_7.txt).
- Clean build 074ae978a: ddk a375ee6c..., VS2022 2f5db403..., IDENTICAL 2789/2968 (head 758210f95: 2787/2966; +2 = 0x005b1260,
  0x005ab090, both IDENTICAL in BYTECHECK), DIFFERENT 127 (= head), refusals 20 (= head), rva-lint NEW 0. No unit newly refused
  (rule 40). PROVISIONAL.tsv duplicate rvas: none.

- 0x005ab710 (merge d947c9ced, bind 8f268e5f1) and 0x005ab100 (merge b8b1595b9: extent 310 B, 0x005ab130 / 0x005ab200 folded as
  file-locals; bind 63c84887e): both c4=match, match.py BYTE-IDENTICAL (617 B; 45 B + extent members), relocheck OK (27/2 with 2 import
  thunks unchecked; 2/0), promotion re/promotions/RACE-TICK-SRC-005AB710.tsv dry run 2 PASS. No new named stop: 0x005ab100's callees
  0x005ab560 (bulk bound), 0x00550bc0 / 0x005509b0 (RwCore TUs) have bodies. Bulk stops of both rvas became reuses, named in
  state/bulk/moved.tsv with totals; selftest --applied PASS (binder_selftest_applied_11.txt).
- Clean build 63c84887e: ddk a246a7dd..., VS2022 ad7f7c71..., IDENTICAL 2791/2970 (head 758210f95 2787/2966, +4: 0x005b1260,
  0x005ab090, 0x005ab710, 0x005ab100, all IDENTICAL in BYTECHECK), DIFFERENT 127, refusals 20 (= head), rva-lint NEW 0.

## 6. Scored arms under rule 56a (18:03-18:06)

| item | RO_RFWAD-v3 (baseline) | RO_RFWAD-x2 (stack, scored record) | RO_RFWAD-x1 (stack, repeat) |
|---|---|---|---|
| exe | ddk_clean_ad4d8c56c (f4c86ea0...), clean build | ddk_clean_344fb552d (bf095a68...), clean build of 344fb552d = code of 2d250de43 | same |
| race ticks completed | 0 | 0 | 0 |
| anchor | reached (tick 300) | reached (tick 300) | reached (tick 300) |
| race frame | entered (0x004111c0, arg 50) | entered | entered |
| stop | OT_TIMER STOP: original 0x005B1260 called, return exe 0x000840F9 | log 681 [RWC_CORE] AV at 005B0F70, log 725 code trap: execute original 0x005B0F70 via mov r,[reg+disp]; call eax, return exe+0x1C7D9F = AudioTableDispatchAt8+0x1f (0x005b10e0 hand exe body, Audio/AudioTableDispatch.cpp:70) | same lines, same return |
| full-run compare | IDENTICAL-FOR-N 16 of 300 (first NEW block 0x67e800 at record 16) | 16 of 300, same | not run |
| anchor-aligned compare | 0 of 0 | 0 of 0 | not run |
| _rand by the anchor | ddkcrt holdrand 0xCEB0657A before the anchor pin (= run 62's 202) | not read | not read |
| placeholders on path | 43 (PLACEHOLDERS_RFWAD.tsv, census y1) | 43 (stack63/PLACEHOLDERS_RFWAD_344fb552d.tsv, census z1; same row keys as y1; qhull vs2022-lib entered 0) | 43 |
| own-image data pages executable | no | no | no |
| display | DISPLAY5 only, 0x007d40b0 0x780, 0x00911f80 0x9 | same, 0x00911f80 0x9 | same, 0x00911f80 0x12 |

Records: stack63/arm_RO_RFWAD-{v3,x1,x2}.md, fd_ref1_RO_RFWAD-{v3,x2}{,_aligned}.md, RAW_SHA256_RO_RFWAD-{v3,x1,x2}.txt,
DISPLAY_CHECK_rule56.md.
Port 0x00911f80 = 0x9 under DISPLAY5-only in 2 of 3 runs (v3, x2), 0x12 in x1: [UNCERTAIN] cause in the port's display enumeration
(row RO-PORT-BOARDWORD-911F80); the original reads 0x12 (REF c4 18:04). 0x00616028 = 0x280 is a port value (original 0x400).
New wall 0x005B0F70: hooks.csv no row, re/match no source, UNCERTAIN_REGISTER / VERDICTS: no hit. Its exe caller is the hand body
AudioTableDispatchAt8 (0x005b10e0), which calls the slot at +8 of a table the bound audio code fills; the slot holds the original's
0x005B0F70 address. [UNCERTAIN] which bound function wrote that slot: test = MASHED_REPLAY_TRACE_WATCH on the slot address.
No class P4 line: the stop is a code trap on a function with no source (an Opus source worker is needed), not a held gate.

## 7. 0x005b0f70 and RO_RFWAD-x3 (18:40-18:55)

- Merge of orch/RACE-TICK-SRC-005B0F70 @ c01c424e4; 0x005b0f70 bound c4=match as an audio root (state/audio/roots.txt; no direct caller,
  reached only through table slots): match.py 17 B BYTE-IDENTICAL, relocheck OK 0/0, promotion dry run PASS.
- Its three slots, the +0x14 word of the static records 0x006348f0 / 0x006357e0 / 0x00636160 (0x00634904, 0x006357f4, 0x00636174),
  were in no code-pointer table (Ghidra holds no reference: the function was never disassembled). Added to re/tools/image/CODEPTR_EXTRA.tsv
  (the REACH-5 route), codeptr_image.py --write: PortTopCodePtrImage.inc 155 -> 159 slots, the 4th new slot 0x00618234 -> RwCore_004d6910
  (that body's BINDINGS.tsv row came with the merged head; the table was not regenerated there). selftest --applied PASS
  (binder_selftest_applied_13.txt). Write watch on the slot (expected pc 0x005ad28b) not run: the slot is in a heap table, not cheap.
- Clean build c3ca47deb: ddk 3670c78c..., VS2022 9bc2ce2c..., IDENTICAL 2792/2971 (+1 0x005b0f70, IDENTICAL), DIFFERENT 127,
  refusals 20, rva-lint NEW 0.
- RO_RFWAD-x3 (DISPLAY5 only before and after, 0x007d40b0 0x780, 0x00911f80 0x12): anchor tick 300, race frame entered, checkpoint k 3 at
  tick 301 (N 3348, phase 3), then log 682 [RWC_CORE] STOP: rva 0x0057C3A0 called, no body on the RW core path, exit 0x52570083.
  meta.json ticks.total 301, tick_phases [[1,0,299],[3,300,300]]. Full-run: IDENTICAL-FOR-N 16 of 301 (first NEW block 0x67e800 at
  record 16). Anchor-aligned: 1 record after the anchor compared, NEW-block verdict IDENTICAL-FOR-N 1 of 1, raw first divergent record 0
  (tick 1): 229 blocks, 66 raw words (non-PTR, unmasked) differ (fd_ref1_RO_RFWAD-x3_aligned.md). Placeholders on path 43 (census z2,
  PLACEHOLDERS_RFWAD_c3ca47deb.tsv, same 44 row keys; qhull entered 0).
- 0x0057C3A0: verify/rwccorerun_20261111/RwCore_Bodies.tsv missing (RwCoreMissing_0057c3a0); hooks.csv no row; no re/match source;
  UNCERTAIN_REGISTER / VERDICTS / PROVISIONAL: no hit. A no_source wall for an Opus source worker.

## 8. ORACLE demotions: 0x00538d60, 0x00539ec0, 0x00407be0 unbound (e9f0482e7), RO_RFWAD-x4

- 0x00538d60 was bound and executed: raceload plan.json on 2716c648d "bind re/match/rwl03/00538d60.c provisional" (caller
  0x00538c80), _PortTop_Bound_00538d60 in the clean c3ca47deb object map; ref1 calls it 36 times inside race tick 1
  (verify/raceload_20261202/RESULT_RACE-TICK-SIBLINGS-538C80.md:41-45); run 61's stack stopped on it before it was bound
  (verify/raceload_20261202/RESULT_RACE-TICK-SRC-00538D60.md:1). The census did not list it because it counts placeholder targets only.
- Route: stop_force + stop_reason lines (citing RESULT_ORACLE-ALLOWED-SET-62.md:222-224) in state/raceload/rules.tsv (0x00538d60,
  0x00539ec0) and state/bulk/rules.tsv (0x00407be0). A forced stop is the binder's first rule, so it also holds after ORACLE's
  hooks.csv C3 change lands (0x00407be0 keeps an ADMITTED.tsv row, which would otherwise bind it). No other matched or admitted source
  exists for the three. The write also drops 0x00547450's wrapper (its only caller was 0x00539ec0). moved.tsv names the bulk move;
  selftest --applied PASS (binder_selftest_applied_14.txt).
- Clean build e9f0482e7: ddk 3240fe90..., VS2022 1702404c..., IDENTICAL 2792/2969, DIFFERENT 125, refusals 20, rva-lint NEW 0.
- RO_RFWAD-x4 (DISPLAY5 only, 0x007d40b0 0x780, 0x00911f80 0x12): anchor tick 300, race frame entered, log 667 race-load stop
  0x00538D60 call 1 from 0x00538c80 (return 000773E1), log 668 OT_TIMER STOP; 0 race ticks completed; full-run 16 of 300, aligned 0 of 0.
  Placeholders 42 (census z3: 43 table rows, 0x0040d110 run; acos not reached; qhull 0).

## 9. Folds of 0x0057c3a0 / 0x0057c3f0 (a7f632144) and 0x0055b080 (cea17a6c3), RO_RFWAD-x5

- a7f632144 merged (ad84e897a): gen_rwcore_tus.py and every profile write regenerate to the merged files; the only difference is the
  order of mashedmod/exe_sources.rsp (same 874-line set), kept in HEAD order as the source worker did. selftest --applied PASS
  (binder_selftest_applied_15.txt). 0x0057c3a0 79 B / 0x0057c3f0 43 B BYTE-IDENTICAL, relocheck OK 2/0 and 1/0, promotion dry run 2 PASS.
- cea17a6c3 merged (b3c397cc6): moved.tsv conflict (both sides appended) union-resolved plus a totals line; every profile regenerated,
  0 files changed; selftest --applied PASS (binder_selftest_applied_16.txt); 0x0055b080 1047 B BYTE-IDENTICAL, relocheck OK 8/0.
  The 0x00546b10 BINDINGS row (missing PortTop_RFStop_00546b10 -> matched PortTop_Bound_00546b10) is kept: 0x00546b10 is bound in
  raceload (bind re/match/s24/00546b10.c, c4=match) and raceframe's 0x004829d0 wrapper already calls PortTop_Bound_00546b10
  (Match/PortTop_004829d0.cpp:9), so the old stop row did not describe the RFWAD path.
- Clean build b3c397cc6: ddk 06e4e50f..., VS2022 4fc35925..., IDENTICAL 2795/2972, DIFFERENT 125, refusals 20, rva-lint NEW 0;
  0x005b0f70, 0x0057c3a0, 0x0057c3f0, 0x0055b080, 0x00546b10 IDENTICAL in BYTECHECK; no PortTop_Bound_ symbol for 0x00407be0 /
  0x00538d60 / 0x00539ec0 in the map.
- RO_RFWAD-x5 (DISPLAY5 only, 0x007d40b0 0x780, 0x00911f80 0x12): anchor tick 300, race frame entered, log 667 race-load stop
  0x00538D60 call 1 from 0x00538c80 (return 00077461), log 668 OT_TIMER STOP; 0 race ticks; full-run 16 of 300, aligned 0 of 0.
  Placeholders 42 (census z4, same 43 table rows as x4, qhull 0).

## 10. Fold of 0x00462950 (08cea490f), RO_RFWAD-x6

- Merge 08cea490f (cut from a newer orch/integration: it brings the applied promotions of 0x005b1260 / 0x005ab090 / 0x005ab710).
  re/analysis/CHANGELOG.md conflict: both sides only added lines (C1 rows here, C4 promotions there), kept both. Every profile write:
  0 files changed. BINDINGS: only the 0x00462950 row regenerated (`bindings --profile raceload --rva 00462950` after removing the stale
  near-match row; matched, level 2 and caller 0x00426e10 as before), no profile-wide bindings run (the source worker reverted one that
  rewrote 147 rows). selftest --applied PASS (binder_selftest_applied_17.txt). match.py 1137 B BYTE-IDENTICAL, relocheck OK 91/2
  (__security_check_cookie / ___security_cookie unchecked), promotion dry run PASS.
- Clean build 80def5651: ddk f3a3b0a3..., VS2022 c60f1937..., IDENTICAL 2796/2973, DIFFERENT 125, refusals 20, rva-lint NEW 0;
  0x00462950 IDENTICAL.
- RO_RFWAD-x6 (DISPLAY5 only, 0x007d40b0 0x780, 0x00911f80 0x12): same stop as x5 (0x00538D60 from 0x00538c80, log 667-668), 0 ticks,
  full-run 16 of 300, aligned 0 of 0. 0x0060cce8 read from the dumps: 0 at ticks 1, 150, 299, 300. Placeholders 42 (census z5).

## 11. Merge of 63bba676c (drain 4), 0x00407be0 re-bound, RO_RFWAD-x7

- The train bounced 71750d79c on one NEW selftest failure after the 4 promotion TSVs applied ("bulk listing ... FAIL 1 unnamed",
  D:/MashedWT/mtrain_data/20261203_213451/merge_train.log:12 / :205). Here: merge 63bba676c (auto, no conflict); drop 0x00407be0's
  stop_force / stop_reason (state/bulk/rules.tsv); every profile write (bulk: PortTop_00407be0.cpp back, PortTop_BulkStops.cpp);
  moved.tsv: the 0x00407be0 move (stop -> bind, admitted) and a totals line with the post-promotion counts (match 227, replay 27,
  admitted 1); bindings --profile bulk --rva 00407be0; sync --profile bulk (exe_sources.rsp +1: the re-created TU); refs --profile
  raceload (PortTop_BulkRefs.cpp + the 0x00407be0 keep include). selftest --applied PASS (binder_selftest_applied_19.txt). The train's
  unnamed line was the totals row (its counts change once the promotions apply).
- Clean build 3513e261e: ddk c2a822fc..., VS2022 6d87c682..., IDENTICAL 2796/2974, DIFFERENT 126 (0x00407be0 back in the list: an
  admitted 67.6% body, not a byte match), refusals 20, rva-lint NEW 0.
- RO_RFWAD-x7 (DISPLAY5 only, 0x007d40b0 0x780, 0x00911f80 0x12): stop 0x00538D60 (log 667-668), 0 ticks, full-run 16 of 300, aligned
  0 of 0, placeholders 42 (census z6).

## Checks run

| check | result |
|---|---|
| tick1_bodies.py on 1bd70d44b | 35 rows: plan_local 13, rsp_define 6, rsp_static 5, under_standin 8, linked_crt 2, inside_crt_fn 1, none 0 |
| UNCERTAIN_REGISTER / VERDICTS grep (L-189) | 0x004ae17b: UNCERTAIN_REGISTER.md:122 (CRT-MATH-FINAL-FORM). 0x004a3440, 0x004a5984, 0x004a2d18, 0x004773f0, 0x004a338d, 0x004a2cbd: none |

## Not done yet (scope left)

- R48 merges (BIND-ALIAS-EXISTING-118, LIB-ROUTE-166), the 0x005b1260 bind, the binder checkpoint, both clean builds, ddkobj
  check, selftest --applied, the RFWAD scored arm, the anchor-aligned compare, the placeholder census.
