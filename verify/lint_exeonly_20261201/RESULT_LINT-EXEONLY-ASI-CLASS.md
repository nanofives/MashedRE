# RESULT LINT-EXEONLY-ASI-CLASS (run 58, lint tool + top-down binding row)

**Met: rva-lint has the class ORIGTOP-HELD-ASI (lint selftest 53/53 PASS), D4 burn-down 4 -> 2 after the rebase (section 7), NEW 0, and the 3 walls
0x0041a400, 0x0047bc90, 0x0047bcc0 are bound again. Race-load walls 33 -> 30, c4_unbound 16 -> 13, bound 270 -> 273.**

Branch `orch/LINT-EXEONLY-ASI-CLASS` from orch/integration 37f88e7f3, worktree `.worktrees\LINT-EXEONLY-ASI-CLASS`
(object build). Worker claude-opus-5-5 medium, claude2. Order as briefed: lint class first (commit a95e6626b), rebind last.
`git diff orch/integration HEAD -- re/tools/bind/porttop_bind.py` is empty (RULE 1). No promotion TSV is shipped, none is
pending on the head (`re/promotions/*.tsv` empty), so RULE 19 needs no post-apply copy: the selftest ran on the branch tree.

## 1. The lint class (scripts/lint_rva_bodies.py)

The shape RACE-LOAD-BIND-C4-WALLS revision 2 could not tag: a CROSS-TARGET finding with two or more EXE-ONLY bodies, every
one in a TU carrying `// RVA-LINT: ORIGTOP-ONLY`, plus one or more ASI-ONLY bodies. ORIGTOP-ONLY needs exactly one marked
body, ORIGTOP-HELD and ORIGTOP-HELD-HAND are DUP-IN-TARGET only.

- New tag `ORIGTOP-HELD-ASI <CHECK>:<rva>:<files>   # citation`, `is_held_asi()`: CROSS-TARGET, >= 2 marked bodies, >= 1
  unmarked body, and every unmarked body asi-only (an unmarked exe-only hand copy is refused, it stays a real dual copy).
- Counted apart from D4 and the other three classes, printed on the summary line, deleted at the ORIG_TOP flip.
- An untagged line of the shape stays in D4 until tagged, so adding the class moves no count by itself
  (`lint_head_newtool.txt`: head tree with the new tool, D4 4, ORIGTOP-HELD-ASI 0, NEW 0).
- `--seed`, the NEW-error hint and `--verbose` know the tag. `evaluate()` takes the asi-only set (main passes
  `asi_tus - exe_tus`). The only other caller of the lint is `porttop_bind.py sync` through `--seed`: it still auto-adds
  only ORIGTOP-ONLY lines and prints the others as UNTAGGABLE (unchanged tool, RULE 1).
- Selftest (`lint_selftest.txt`): 53 PASS, 0 failing. 12 new cases: the class lands (2 marked + 1 asi, 3 marked + 2 asi),
  untagged stays D4, unlisted is NEW, ORIGTOP-ONLY / ORIGTOP-HELD tags on the shape fail, the tag fails on 1 marked + asi
  (ORIGTOP-ONLY shape), on 2 marked with no asi body, on 2 marked + exe hand copy + asi, on DUP-IN-TARGET, on a plain
  cross dual copy, counts stay apart beside hand / held / D4 lines, plus a tag-parse check for all four tags (ORIGTOP-HELD
  is a prefix of the two longer ones). The pre-existing case "held pair + hand copy cross-target never hand class" still
  fails under ORIGTOP-HELD-HAND, as before.
- `scripts/test_rva_body_scan.py`: OK 13/13 (`test_rva_body_scan.txt`).

## 2. Which RVAs were still unbound (checked first)

`verify/raceload_rebind_20261201/cut_walls.tsv` (head): all three `c4_unbound`. `log\orch\DECISIONS.md` has no P4 bind of
any of them (its only hit, line 98, is the WS-OWNSLOT-CALLERSCAN register row). None dropped.

## 3. The rebind (data only)

- `raceload/roots.txt`: +3 roots under one comment line. `raceload/rules.tsv`: `prov_bind 0041a400`,
  `not_local 0047bc90 0047be80`, `not_local 0047bcc0 0047be80` (the same rules revision 1 had: 0x0047be80 is
  `#ifndef MATCH_PORT` in re/match/s13/0047bf70.c).
- `porttop_bind.py write --profile raceload`: bind 351 -> 354 (reuse 170, stop 49), 5 files changed (3 new wrappers
  PortTop_0041a400.cpp / PortTop_0047bc90.cpp / PortTop_0047bcc0.cpp, RaceLoadStops, BulkRefs). `sync`: rsp +3,
  allowlist +0 automatic, 21 UNTAGGABLE (`bind_sync_raceload.txt`).
- Allowlist (`allow_tag.txt`, scratch helper, data only): 6 lines replaced in place (old ORIGTOP-ONLY CROSS-TARGET keys of
  0x0041a4a0 0x0041a500 0x0041a550 0x0047bc90 0x0047bcc0 0x0047bf70 gained the new exe TU, so they are retagged
  ORIGTOP-HELD-ASI, old citation kept after ` | `), 13 ORIGTOP-HELD DUP-IN-TARGET lines added (0x0041a400 ... 0x0041ad00
  between PortTop_0041a400.cpp and PortTop_0041a8d0.c, 0x0047bc90 / 0x0047bcc0 / 0x0047bf70 among the three 0047 units).
  Every body of those is a marked ORIG_TOP unit (the file-local copies are `PortTop_Local_<wrapper>_<rva>` statics).
- rva-lint after (`lint_after.txt`): 707 findings, NEW 0, **D4 burn-down 4 (unchanged)**, ORIGTOP-ONLY 672 (678 - 6
  retagged), ORIGTOP-HELD 24 (11 + 13), HELD-HAND 1, **ORIGTOP-HELD-ASI 6**.
- BINDINGS.tsv: `bindings --profile raceload --step LINT-EXEONLY-ASI-CLASS --rva 0041a400 0047bc90 0047bcc0`: updated 0,
  added 3, no other row touched (scoped, RULE 14 needs no revert).
- Other profiles: the selftest shows audio, bulk, raceframe, renderframe, gates plans and wrappers IDENTICAL, so nothing
  else needed regenerating. c_hold.txt and moved.tsv untouched.

**Bodies (RULE 9, match and replay counted apart, `match_bytes.txt`, `relocheck.txt`):**

| rva | class | evidence |
|---|---|---|
| 0x0047bc90 | match | re/match/s13/0047bf70.c `--bytes` 36 B BYTE-IDENTICAL, relocheck OK checked=0. HEAD blob sha256 fa8fa4f12bfa18fd = hooks.csv C4 note |
| 0x0047bcc0 | match | same source, 434 B BYTE-IDENTICAL (insn 98.7%, Ghidra body short 155/153), relocheck OK checked=4 |
| 0x0041a400 | replay-C4, provisional body | hooks.csv C4 `c4=frida-replay` (verify/wsownslot_20261121/RESULT_WS-OWNSLOT-CALLERSCAN.md). Planner route `provisional` (prov_bind). match.py 76.4% (53/55 ins), relocheck BAD (5 checked). Not byte-matched |

Match 2, replay-C4 1. **0x0041a400 citations (brief):** PROVISIONAL.tsv line `0x0041a400 FUN_0041a400
re/match/s03/h1_0041a4a0.c /O2 /GS /Ob1 76.4 NOT-PROVEN call-args: region ours +0x0 / orig 0x0041a400 call 0x4b6520 arg 0 ...
equiv.py tool commit 1ed7ceb1a ... verify/bindcunclean_20261121/RESULT_BIND-CUNCLEAN-AS-C.md` (row kept as is, file not
edited). VERDICTS line `verify/provinsitu_ref1_20261121/VERDICTS.tsv:267 0x0041a400 FUN_0041a400 C2 ... 76.4 76.4
re/match/s03/h1_0041a4a0.c True 2 2 3 b2_035802_044_3 not-covered IDENTICAL-FOR-600`. RULE 13: 0x0041a400 is not in
`verify/provinsitu_ref1_20261121/PROMOTIONS.tsv` (no row). Its source column in VERDICTS.tsv is re/match/s03/h1_0041a4a0.c,
whose HEAD blob 222ac5f22eab... was last changed by 4bfd73efd (2026-11-21 02:47), before the WS-OWNSLOT RESULT commit
292330768 (2026-11-21 20:28) that promoted it, so the bound source is the one that RESULT ran on. Object build: provisional,
the unit keeps its VS2022 body.
UNCERTAIN_REGISTER hits for the 3 RVAs: one, line 98 (WS-OWNSLOT-CALLERSCAN scan reach, names 0x0041a400). No change here.

## 4. Wall table (cut_join.py on prov_anchor.json 4043240e0ec2b0b1 = D:/MashedWT/RACE-PIZ-DEVICE_data/census/c1/prov_anchor.json)

| class | head (REBIND cut_walls.tsv) | after (`cut_walls.tsv`, `cut_summary.txt`) |
|---|---|---|
| bound | 270 / 44,827 B | **273 / 45,450 B** |
| c4_unbound | 16 / 3,889 B | **13 / 3,266 B** |
| source_not_c4 | 11 | 11 |
| no_source | 6 | 6 |
| CUT walls not bound | 33 / 12,345 B | **30 / 11,722 B** |

0x0041a400 `raceload:bind:provisional`, 0x0047bc90 and 0x0047bcc0 `raceload:bind:match`.

## 5. Checks run

| check | result |
|---|---|
| mashed_lock.py status before each build, check, selftest, boot | free every time |
| test-slot --status / C: free | printed before the builds; C: 122 GB free, D: 585 GB |
| rva-lint selftest | 53 PASS, 0 failing |
| test_rva_body_scan.py | OK 13/13 |
| rva-lint (build step and standalone) | NEW 0, D4 4, ORIGTOP-HELD-ASI 6 |
| VS2022 build (`MASHED_NO_DEPLOY=1`) | Build OK, `verify/lint_exeonly_20261201/build_vs.log` (git-ignored; exe sha256 966fabce395b0eb5 copied to D:/MashedWT/LINT-EXEONLY-ASI-CLASS_data/vs/mashed_re.exe) |
| object build (`MASHED_DDKOBJ=1`) | Build OK, `build_obj.log` (git-ignored, exe at D:/MashedWT/LINT-EXEONLY-ASI-CLASS_data/mashed_re_obj.exe) |
| ddkobj check (`ddkobj_check.txt`, `ddkobj_different.tsv`, BYTECHECK.tsv copy in the D: data folder) | IDENTICAL 2521/2648, DIFFERENT 89, not-in-map 38, refusals 17, dual body 33, fn-addr refs ok 66 bad 0. Head 2518/2633 DIFFERENT 89. The +15 rows are exactly the new units: 3 IDENTICAL (0x0047bc90 in PortTop_0047bc90 / PortTop_0047bcc0, 0x0047bcc0 in PortTop_0047bcc0) and 12 not-in-map (9 file-local copies in PortTop_0041a400, 3 in the 0047 units). **Newly DIFFERENT: 0** (no DIFFERENT row names a new unit; the head's stored list in verify/raceload_rebind_20261201/final_build_summary.txt is cut after 22 entries, those 22 are identical). Listed unit -> 100% neighbour pair that fell back to VS2022: none in the build log |
| binder selftest | PASS 0 failures, every profile, on the final tree (`binder_selftest.txt`; `binder_selftest_1.txt` before the BINDINGS rows, also PASS) |
| match.py --bytes / relocheck on the bound sources | section 3 |
| PROVISIONAL.tsv duplicate keys (`git show HEAD:re/match/PROVISIONAL.tsv \| cut -f1 \| sort \| uniq -d`) | prints nothing; file not edited |
| knob boot, VS2022 exe (MASHED_ORIG_TOP=1 MASHED_DETERMINISTIC=1 MASHED_DET_FRAMES=600, test-slot outside, mashed_lock inside, root D:/MashedWT/LINT-EXEONLY-ASI-CLASS_root with original\ and original\mashed_image.bin sha256 81CC7775...) | **PASS**: `WinMain 0x00492370 returned 0 after 600 frames`, rc 0 after 10.2 s; portstate-image self-test PASS (0 of 8), OT_CODEPTR self-test PASS (0 of 383). Log D:/MashedWT/LINT-EXEONLY-ASI-CLASS_data/kb1_vs.log (`knob_boot_vs.txt`) |
| knob boot, object exe (same knobs) | **PASS**: rc 0 after 9.4 s, 600 frames, portstate-image PASS. Log kb2_obj.log (`knob_boot_obj.txt`) |
| G-CTRL / B / 12x4 | not run (row kind) |
| frida-<hash> folders in %LOCALAPPDATA%\Temp | 220 before, 216 after, 0 new (4 removed by another session); this row ran no harness, 0 deleted |

## 7. Rebase on 20d1f9a18 (L0 decision, after CRT-LIBID merged; worker moved to claude3 for git)

**Met: D4 burn-down 4 -> 2. rva-lint NEW 0, ORIGTOP-HELD-ASI 8. Lint selftest 53 PASS. Binder selftest PASS 0 on every
profile. No linked code moved, so no rebuild.**

- `git -c merge.autoStash=false merge 20d1f9a18` (orch/integration = race = main, drain 7): clean merge, no conflicts.
  The head's changes to the bind state (RACE-LOAD-CRT-LIBID-BIND) are raceload rules.tsv (+10 lines), plan.json and
  `PortTop_RaceLoadStops.cpp`. In the stop file only the 9 CRT stop comment lines changed (`git diff 8edf0381d HEAD --
  mashedmod`: 1 file, 9 lines, all `// stop rva ...` comments).
- Regenerated with the tool on the merged tree (RULE 3): `write --profile raceload` bind 354 / reuse 170 / stop 49,
  **0 files changed** (`bind_write_raceload_rebase.txt`). `sync`: rsp +0 / -0, allowlist +0 / -0
  (`bind_sync_raceload_rebase.txt`). My allowlist keys did not change, so no retag was needed. `bindings --profile
  raceload --rva 0041a400 0047bc90 0047bcc0 --dry`: updated 0, added 0, no foreign row touched (RULE 14 needs no revert).
- D4 retag (step 4): the two D4 lines `CROSS-TARGET:004773f0` (Match/MatchS12_004773f0.cpp asi-only vs
  PortTop_00477730.cpp, PortTop_004777d0.cpp) and `CROSS-TARGET:004d5480` (RwCore_004d5480 / 004d5bc0 / 004d7480 exe-only vs
  Util/PromoLoop_sessionB.cpp) now carry the `ORIGTOP-HELD-ASI ` prefix. The old citation is kept and a LINT-EXEONLY-ASI-CLASS
  note is appended after ` | `. The lint accepts both as the class, so every exe-only body is in a marked TU.
- **D4 baseline files: none pins D4 = 4.** The merge train (`re/orchestrator/merge_train.ps1:803-805`) fails only on a
  nonzero lint exit, which means NEW or a class error. `merge_train.json`, the tests and the tools carry no D4 count. The
  `burn-down` mentions in ROADMAP.md, re/NEXT_SESSION.md and re/CONFIDENCE.md are prose history, not pinned counts. Nothing updated.
- No promotion TSV is pending on the head (`re/promotions/*.tsv`: 0), so RULE 19 needs no post-apply copy.
- No build and no ddkobj: no linked code moved. The only mashedmod change since 8edf0381d is the 9 comment lines in the
  generated stop file, and the regenerated tree is byte-identical to the merged head. Section 5's builds, ddkobj check
  (2521/2648, DIFFERENT 89) and knob boots stand for this code.

| check (rebase) | result |
|---|---|
| mashed_lock.py status before the selftest | free |
| rva-lint (`lint_after_rebase.txt`) | 707 findings, NEW 0, **D4 burn-down 2**, ORIGTOP-ONLY 672, ORIGTOP-HELD 24, HELD-HAND 1, **ORIGTOP-HELD-ASI 8** |
| lint selftest (`lint_selftest_rebase.txt`) | 53 PASS, 0 failing |
| test_rva_body_scan.py (`test_rva_body_scan_rebase.txt`) | OK 13/13 |
| binder selftest (`binder_selftest_rebase.txt`) | PASS, 0 failures, every profile |
| PROVISIONAL.tsv duplicate keys | prints nothing |

## 6. Open, for L0

1. (Done in section 7, L0 decision: both retagged, D4 2.) Two of the 4 D4 lines now have the ORIGTOP-HELD-ASI shape (`--seed` tags them): CROSS-TARGET 0x004773f0
   (Match/MatchS12_004773f0.cpp asi vs PortTop_00477730.cpp, PortTop_004777d0.cpp) and 0x004d5480 (RwCore_004d5480 /
   004d5bc0 / 004d7480 exe vs Util/PromoLoop_sessionB.cpp asi). Left untagged so D4 stays 4 as briefed. Retagging them
   would take D4 to 2: an L0 call, one allowlist line each.
2. Raceload bind state is shared with FIX-0055F800-CRASH-2 and RACE-LOAD-CRT-LIBID-BIND: whoever merges second
   regenerates (RULE 3). The generated files this row touched: raceload plan.json, newfiles.txt, the 3 wrappers,
   PortTop_RaceLoadStops.cpp, PortTop_BulkRefs.cpp, exe_sources.rsp, plus 19 allowlist lines and 3 BINDINGS rows.
