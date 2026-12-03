not met, stop moved from 0x0045ba10 to the render frame: AV in 0x00476df0 (p = NULL) under 0x0041ebb0 <- 0x00410b30 <- 0x00492e90; the first bound race-frame call 0x004111c0 now returns; race ticks completed 0

# RESULT RACE-TICK-BIND-0045BA10-STATIC (run 62, stack worker, orch/RACE-BIND-62)

Worker claude-opus-5-5 high on claude3. Worktree `.worktrees\RACE-BIND-62` (from orch/integration 50a1fec43), arm root
`D:\MashedWT\RACE-BIND-62_root` (prep of original\ + mashed_image.bin sha256 81CC7775...), data `D:\MashedWT\RACE-BIND-62_data`
(builds\, exes\, arms\), clean-build trees `D:\MashedWT\RACE-BIND-62_clean\<sha>`.
UNCERTAIN_REGISTER / VERDICTS hits (L-189): 0x004a842d 1 register line (CRT, no action); 0x0045ba10, 0x00418990, 0x0041b450,
0x0041eaa0, 0x004721e0, 0x004075a0, 0x00404320, 0x0041ebb0, 0x00476df0: none.

## 1. Scored record (rule 29 / 45): RO_RFWA-d1, STOP REPORT

| item | value |
|---|---|
| exe | D:/MashedWT/RACE-BIND-62_data/exes/ddk_clean_f0e790892.exe, object build of f0e790892, **clean build** (git archive into D:\MashedWT\RACE-BIND-62_clean\f0e790892, bind62/clean_build.py), sha256 b86e4fcace54dc25da6776ffa969242bef1649892be2ec257f24fa050896b80b |
| section sizes | .text vsize 0x0034ef4f, .rdata 0x0008add0, .data 0x00d91868, .fptable 0x80, .rsrc 0x8510, .reloc 0x00029a60 |
| trap | MASHED_CODE_TRAP=1 armed, self-test PASS 0 of 7 failed; selftest checks 16647 fails 0; ROAUDINIT knobs (stack RFWA = ROLOADRWCA + RACEFRAME + RENDERFRAME) |
| race ticks completed | **0**: no tick record after the anchor. The first bound race-frame call 0x004111c0 (arg 50) returns; the frame then faults in the render frame |
| anchor-aligned compare | 0 of 0 (no exe record after the anchor), bind62/fd_ref1_RO_RFWA-d1_aligned.md |
| full-run compare | IDENTICAL-FOR-N 16 of 300, first NEW block 0x67e800 at record 16, bind62/fd_ref1_RO_RFWA-d1.md |
| _rand by the anchor | 202 (ref1 202): ddkcrt holdrand before 0xCEB0657A at the anchor pin, 202 LCG steps from the warp pin 0x12345678 (verify/raceload_20261202/ticksrc538d60/rand_steps.py) |
| honest stop | AV at exe+0x39F5E = _PortTop_Bound_00476df0+0xe (`mov eax,[ebx+4]`, ebx = p = 0), return address 0x0041ebb0+0xb, under 0x00410b30+0x89 <- RwCore_00492e90+0x276 (render frame). Log line 622 |
| own-image data pages executable | no (execute-exe-data trap kind armed, self-test exe-data ok) |
| record | bind62/arm_RO_RFWA-d1.md, raw sha256 bind62/RAW_SHA256_RO_RFWA-d1.txt |

Cause of the stop, from the sources: 0x0041ebb0 (re/match/s04/0041ebb0.c) calls 0x00476df0(DAT_0063e49c) and (DAT_0063e4a0). The
only writer in the sources is 0x0041eaa0 (re/match/s04/0041eaa0.c: DAT_0063e49c = &DAT_0063d8a0, DAT_0063e4a0 = &DAT_0063d860),
which the original calls from the boot 0x00402750. The matched boot on the exe (Match/PortTop_00402750.cpp:66) still binds it to
the stand-in PortTop_StandIn04E_0041eaa0 ("particle emitters"), so both stay 0. [UNCERTAIN] until the bind runs: test = bind
0x0041eaa0 at the boot call site (same form as 0x0041b450 below) and re-arm.

## 2. Stop chain on this branch (every arm trap-1, RFWA stack)

| arm | exe | build | stop | race ticks |
|---|---|---|---|---|
| RO_RFWA-a1 | ddk_7eccc9aed.exe 81705dc1 | incremental, not evidence | race-frame stop 0x00418990 (caller 0x004111c0) | 0 |
| RO_RFWA-b1 | ddk_clean_33d89abf0.exe 292f9b08 | clean build | AV in 0x004b4130 (NULL), under 0x004b5260 <- 0x0041adb0 <- 0x0041b4d0 (race frame): panel records 0x0063c8d0 slot[5] = 0 | 0 |
| RO_RFWA-c1 | ddk_clean_5320a9f66.exe 0a1cac49 | clean build | RwCore STOP 0x004721e0 (RwCoreMissing, stored by RwCore_004722e0) | 0 |
| RO_RFWA-d1 | ddk_clean_f0e790892.exe b86e4fca | clean build | AV in 0x00476df0 under 0x0041ebb0 (render frame), section 1 | 0 |

All four: full-run IDENTICAL-FOR-N 16 of 300, aligned 0 of 0, _rand by the anchor 202, own-image data pages executable no
(bind62/arm_*.md, fd_ref1_*.md, RAW_SHA256_*.txt). The clean object build of 50a1fec43 in this worktree (first build, empty
build dir) reproduced the head numbers and did not crash in the race load (a1 reached the race frame; L0 item 2).

## 3. What was bound

| rva | how | evidence | commit |
|---|---|---|---|
| 0x0045ba10 | alias to `PortTop_Esi_0045ba10` (Match/PortTop_0045bae0.cpp): naked thunk `push esi; call FUN_0045ba10; add esp,4; ret` over the byte-identical file-static of re/match/s10/0045bae0.c. Object build: ddkobj's DDKOBJ-REGCONV adapter `_FUN_0045ba10` (`push esi; mov esi,[esp+8]; call ___ddkreg_0045ba10; pop esi; ret`) and the wrapper surgery repoints the thunk's call to it; `___ddkreg_0045ba10` is the DDK body, byte-checked IDENTICAL at 0x0045ba10. Disassembly of the linked exe: DDK 0x0045be90 `mov esi,0x88fbe0 .. call thunk .. add esi,0xb4` loop. No binder code change, unit 0045bae0.c stays IDENTICAL (5 functions), refusals 19 | 100% / relocheck as recorded for 0045bae0.c | 7eccc9aed |
| 0x00418990 | raceframe `unclean_reuse` of raceload's C unit | re/match/s03/h1_00418990.c c4=match | 33d89abf0 |
| 0x0041b450 | boot 0x00402750 call site -> `PortTop_Local_0041b4d0_0041b450` (raceload C unit PortTop_0041b4d0.c); stand-in SI line dropped | h1_grp_0041ad60.c c4=match; 0x0041b450 / 0x0041ad60 went not-in-map -> IDENTICAL | 5320a9f66 |
| 0x0042a6b0 -> 0x004b3d80 | raceload `callee_override` to MatchS06_0042a6b0_Call004b3d80 (x,0,0) (L0 item, RACE-TICK-MAP-62 DIAG_clean_build_crash.md) | declared deviation already in MatchS06_0042a6b0.cpp | 5320a9f66 |
| 0x004721e0 (+0x004721b0, 0x00472150) | raceload root; gen_rwcore_tus.py maps it (`PortTop_Bound_004721e0`), RwCore_004722e0.cpp regenerated (RwCore_Missing.cpp renumbered, LIFT_REFUSED -1 line); renderframe selectors re-applied after the generator | racepath/004721e0.c BYTE-IDENTICAL, relocheck OK 10/0, c4=match; all three IDENTICAL in the object build | f0e790892 |
| 0x004075a0 | raceload root as a C unit (C2632 as C++), audio alias; promotion re/promotions/RACE-BIND-62-MATCH.tsv (reearn 1: old-route C4 re-earned as c4=match, dry run PASS) | s01/raw/004075a0.c 6 B BYTE-IDENTICAL, relocheck OK 1/0; IDENTICAL | f0e790892 |
| 0x005b7750, 0x005b7a90, 0x005c7330 | audio, from source (re/promotions/RACE-TICK-SRC-AUDIO-62.tsv, merged 73eaa5470) | byte matches (ddk / rw9044); all three IDENTICAL in the object build (the rw9044 units link) | f0e790892 |
| 0x00463640, 0x005af8f0 | audio, ADMITTED | ADMITTED.tsv (merged); DIFFERENT in the object build as expected (not byte matches) | f0e790892 |
| 0x0045efe0 | audio prov_bind | PROVISIONAL.tsv, in-situ ref1 600/600 (merged) | f0e790892 |
| 0x004b42c0 | raceload prov_bind, renderframe alias | PROVISIONAL.tsv (merged 342431055) | f0e790892 |
| 0x004228f0 | renderframe prov_bind | PROVISIONAL.tsv (merged 342431055) | f0e790892 |
| 0x00420d80 | audio alias to raceframe's `PortTop_Local_00421160_00420d80` (else UNTAGGABLE DUP-IN-TARGET) | s05/00421100.c | f0e790892 |

New closure callees: 0x0041efc0, 0x005b09c0, 0x005b0df0, 0x005b11f0 bind; new named stops 0x005afa00, 0x005afcf0, 0x005b0bb0 (audio).
Not bound: 0x004a842d (CRT __set_errno; callers are CRT bodies; the object build links _ddkcrt__set_errno inside the CRT closure;
no exe caller binds it), 0x00404320 (98.3%, no byte match, no replay evidence: needs a source/replay row).
Binder bug found, not fixed (tool row, rule 2): an audio-profile C unit gains one more `// C unit (BIND-CUNCLEAN-AS-C ...` header
pair on every write (`header()` keep style re-reads the file's comment lines, `wrapper_text` appends the pair again), so the
selftest fails on it. Worked around by binding 0x004075a0 in raceload (hdr template) and aliasing it in audio.

## 4. Checks (worktree build of f0e790892's tree = bind7; clean build = clean_f0e790892)

| check | result |
|---|---|
| binder selftest --applied | PASS (2 pending promotion files applied on the copy, overlay IDENTICAL), bind62/binder_selftest_applied_3.txt |
| plans | raceload bind 450 reuse 230 stop 52; raceframe 269/182/101; renderframe 110/140/20; audio 479/98/64; bulk 97/227/175 |
| object build | IDENTICAL 2609/2757, DIFFERENT 96, not-in-map 52, refusals 19 (unchanged vs head 2597/2744, 93, 19) |
| newly DIFFERENT vs head | 0x00463640 ADMITTED (ADMITTED.tsv), 0x005af8f0 ADMITTED, 0x005b09c0 replay-C4 body (source re/match/s26/005b09c0.c = verify/provinsitu_ref1_20261121/PROMOTIONS.tsv) |
| listed unit -> 100% neighbour fallback | none (refusals unchanged at 19; provisional VS2022 units 301 -> 304 = 0x0045efe0, 0x004b42c0, 0x004228f0) |
| rva-lint | OK, NEW 0 (741 allowlisted) |
| VS2022 exe | links (both builds every step); BINDINGS.tsv from the audio plan regenerated (bindings --profile audio, no --step); raceload bindings not run (rule 14) |
| PROVISIONAL.tsv duplicate keys | `git show HEAD:re/match/PROVISIONAL.tsv | cut -f1 | sort | uniq -d` empty |
| C4 counts | byte-matched bodies newly bound: 0x00418990, 0x0041b450, 0x0041ad60 (linked), 0x004721e0, 0x004721b0, 0x00472150, 0x004075a0, 0x005b7750, 0x005b7a90, 0x005c7330, 0x0041efc0, 0x005b0df0, 0x005b11f0 (match); replay-C4 0x005b09c0; admitted 2; provisional 3 |
| frida folders | 2 before, 17 new after; none from this row (no Frida harness run here), none deleted |

## 5. Merged on this branch

orch/RACE-TICK-SRC-AUDIO-62 @ b69cbb4af, e23a7be4f, 73eaa5470; orch/RACE-TICK-SRC-FRAME-62 @ 410ad5e9e, 342431055 (PROVISIONAL.tsv
conflicts resolved as a union, one row per RVA, 0x005c7330's row dropped per 73eaa5470).

## 6. Left

- 0x0041eaa0 boot stand-in (this stop) and the other boot stand-ins of Match/PortTop_00402750.cpp with C4 match sources
  (0x0041bec0, 0x0041cb10, 0x0041d6e0, 0x0041def0, 0x0041c100, 0x0041db90, 0x0041a1e0, 0x00418980): none has an exe body yet.
- L0 hand-off #2: orch/RACE-TICK-SRC-00401DA0 @ 53a633142 (0x00401da0, raceframe), not merged yet.
- 0x00404320 needs a source / replay row.
