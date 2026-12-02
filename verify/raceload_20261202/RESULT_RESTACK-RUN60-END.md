not met, stop not moved (0x00538d60, as on RO_RFWA-s1): stop report, not a score under rule 28 (2 stop lines, one stop event; 0 trap lines). Restack tree ca483c4af = orch/RACE-FRAME-WALL-00426030 @ 199485e27 + orch/integration @ 87671af17, committed object build ddk_r1 (sha256 fdddaef5...), MASHED_CODE_TRAP=1 armed, CODEPTR fail-closed in, ROAUDINIT + QPCWRAP + AUDIOTICK knobs: race anchor reached at tick 300, dn_warp 3 (ref1 108), _rand calls by the anchor 202 (ref1 202; DDK holdrand before the anchor pin 0xCEB0657A = 202 LCG steps from 0x12345678), race ticks completed 0, full-run ref1 compare IDENTICAL-FOR-N 16 of 300 (first NEW block 0x67e800 at record 16, first divergent record 0, tick 1), anchor-aligned compare 0 of 0 (no exe record after the anchor), next stop 0x00538d60 (caller 0x00538c80).

# RESULT RESTACK-RUN60-END (run 60, G1, race-path restack + one scored arm)

Worker claude-opus-5-5 medium on claude3 (moved from claude2 for git merge, STEP 0). Branch `orch/RESTACK-RUN60-END` from
orch/RACE-FRAME-WALL-00426030 @ 199485e27 (holds NOROW-A 515e6615b, SRC-00487280 4bad11b2d, CODEPTR-FAIL-CLOSED 50db38b2a).
Worktree `.worktrees\RESTACK-RUN60-END` (C:), arm root `D:\MashedWT\RESTACK-RUN60-END_root` (original\ from the main checkout,
original\MASHED.exe sha256 b9977dab... = ref1's; original\mashed_image.bin sha256 81CC7775...9AFCD8 from MASHED.exe.unpatched),
raw data `D:\MashedWT\RESTACK-RUN60-END_data` (SHA-256 of the cited raw files: restack/RAW_SHA256.txt).

## 1. Merge (released by the lead after drain 2)

`git -c merge.autoStash=false merge --no-ff orch/integration` at **87671af17** (drain 2 head, GREEN, gates unchanged), merge
commit **ca483c4af**. Four conflicts:

| file | resolution |
|---|---|
| re/match/PROVISIONAL.tsv | union: 0x00487280 (this branch, SRC-00487280) + 0x00564310 (head, RACE-LOAD-RAND-COUNT-231), different RVAs. `git show HEAD:re/match/PROVISIONAL.tsv \| cut -f1 \| sort \| uniq -d` prints nothing (checked on ca483c4af and on the final commit) |
| Match/PortTop_RaceLoadStops.cpp, state/raceload/plan.json, state/raceload/newfiles.txt | generated: regenerated with `porttop_bind.py write --profile raceload` (never hand-merged), result bind 384 / reuse 187 / stop 80 |

hooks.csv and re/tools/dual_copy_allowlist.txt merged without conflict in git. hooks.csv equals `tracker_merge3.py hooks` on
(ours, base, theirs) apart from line endings (rc 0). `tracker_merge3.py allow` on the allowlist exits 3: the head's own copy
repeats the first token `ORIGTOP-ONLY` / `ORIGTOP-HELD` / `ORIGTOP-HELD-ASI` (the key rule takes the first token), so the tool
cannot key that file; the merge train calls it only on a git conflict, and there was none. [tool limit, not a merge defect]

**0x00538c80 (L0 decided (Claude), via the G1 lead).** C4-WALLS-A (70ffa05d0) had added to state/raceload/rules.tsv:
```
stop_force	00538c80
stop_reason	00538c80	C emit links _DAT_/_PTR_FUN_ unresolved (MGLOBAL is C++-only), build_vs_3.log; binder C-emit row
```
With them, `write` turned 0x00538c80 into a named stop (PortTop_00538c80.cpp removed, rsp -1). Both lines dropped. Evidence:
SRC-00487280 binds 0x00538c80 from re/match/rwl03/00538c80.c as a C++ wrapper through state/_shared/rules.tsv line 110
(`extra_pre 00538c80 #define RpAtomicGetWorldBoundingSphere RwCore_004e6100`), BYTE-IDENTICAL + relocheck OK
(RESULT_RACE-TICK-SRC-00487280.md, "match 1 (0x00538c80)"), built in 443c82efc, and RO_RFWA-s1 ran it to the stop 0x00538d60 inside
it; C4-WALLS-A's stop came from its C-emit attempt on a tree without that wrapper. rules.tsv on ca483c4af against the head
87671af17: the only differences are those two removed lines and this branch's own NOROW-A lines (stop_reason 004758f0, alias
0040bb30), byte-identical otherwise (`git diff 87671af17 ca483c4af -- re/tools/bind/state/raceload/rules.tsv`). After `write`: plan
line `00538c80 ['bind', 're/match/rwl03/00538c80.c', 'match', ['00538d60', '00539900', '00539ec0'], []]`; the VS2022 build links it
(`_PortTop_Bound_00538c80` in mashed_re.map from PortTop_00538c80.obj), and the object build has it IDENTICAL in BYTECHECK.tsv.

Other regeneration: `sync` for raceload / raceframe / renderframe / audio / bulk (raceload rsp +1 = PortTop_00538c80.cpp back,
everything else +0, allowlist +0); `codeptr_image.py --write` (133 CP_IMG_FIX, content equal to this branch) and
`codeptr_unlisted.py --write` (150 unlisted, content equal to this branch). `bindings --profile raceload` not run (RULE 14).

## 2. Checks

| check | result |
|---|---|
| mashed_lock.py status before every build / selftest / arm | free each time (one PRIORITY-LINGER of the drain-2 train before the merge, released) |
| test-slot --status / C: free before builds and the arm | printed; C: 144-151 GB free, commit 16.8-17.0 GB of 63.9 GB |
| binder `selftest --applied` (ca483c4af) | **PASS** (restack/binder_selftest_applied.txt): NOROW-A's re/promotions/RACE-TICK-SRC-NOROW-A.tsv applied on the copy (9 rows), overlay IDENTICAL; raceload 384/187/80, raceframe 269/169/114, renderframe 103/116/44, audio 468/93/69, bulk 97/227/175, gates 3/35/9; **no promotion line dropped** (0x004721e0 stays in the TSV) |
| VS2022 build (MASHED_NO_DEPLOY=1) | Build OK, vs_r1 sha256 8986c1be... |
| object build (MASHED_DDKOBJ=1) + ddkobj check | Build OK, ddk_r1 sha256 fdddaef5...: **IDENTICAL 2540/2667, DIFFERENT 89**, not-in-map 38, units linked 2530/2843, refusals 17 (externalized-static-register-convention 12, static-global-unmapped 1, wrapper-redefines-globals 4), dual body 33, fn-addr refs ok 66 bad 0 (restack/ddkobj_summary.txt) |
| newly DIFFERENT vs head 87671af17 | head = the merge train's object build of 87671af17 (log/orch/run60_drain2.log line 35: IDENTICAL 2530/2656, DIFFERENT 88). Newly DIFFERENT: **0x0045c030 only**, gone: none (restack/ddkobj_vs_head.txt). 0x0045c030 = replay-C4 body (hooks.csv C4, c4=frida-replay, replay IDENTICAL-FOR-2724, source re/match/s10/0045c030.c, SRC-00487280's RESULT line 24), the same classification as RESULT_RACE-FRAME-WALL-00426030.md section 9 |
| listed unit -> 100% neighbour that fell back to its VS2022 body | none |
| archive_lint.py --ref HEAD (ca483c4af) | **OK** 3/3: include-closure 0 unresolved, rva-lint 713 known / 0 NEW, inline-asm abs OK (restack/archive_lint.txt) |
| PROVISIONAL.tsv duplicate keys on HEAD | none |
| frida-<hash> in %LOCALAPPDATA%\Temp | 0 before the first run, 0 after the last; 0 created, 0 deleted |
| G-CTRL / B / 12x4, publish.sh dry build | not run (row kind; this row changes no build.bat / .rsp beyond restoring PortTop_00538c80.cpp's knob-path rsp line) |

## 3. Scored arm RO_RFWA-s2 (rule 28): a stop report

Command: `test-slot py -3.12 <orch>\re\orchestrator\mashed_lock.py run --label RESTACK-RUN60-END -- py -3.12
verify/savelink_20261023/run_arms.py RO_RFWA-s2` with A4_EXE = ddk_r1.exe (object build of the committed tree ca483c4af),
A4_ROOT = the root above. Stack RFWA = ROLOADRWCA (ROAUDINIT knobs incl. MASHED_OT_AUDIOINIT=1, MASHED_CODE_TRAP=1,
MASHED_OT_AUDIOTICK=1, MASHED_REPLAY_QPCWRAP=1) + MASHED_OT_RACEFRAME=1 + MASHED_OT_RENDERFRAME=1 (A4_PLAN print checked). meta.json
code_trap {mode 1, armed true, off false}; `[code-trap] armed: 0x0042B000..0x005CBFFF (417 pages)`; OT_CODEPTR: 133 image slots
bound, 150 unlisted pointers rewritten to named stops (fail-closed), self-test PASS 0 of 393.

| item | value (source: D:/MashedWT/RESTACK-RUN60-END_data/arms/RO_RFWA-s2.log + RO_RFWA-s2/meta.json, sha256 in restack/RAW_SHA256.txt) |
|---|---|
| stop lines | **2** (one stop event): log line 611 `rva 0x00538D60: race-load stop (PORT-OT-RACE), call 1, callers 0x00538c80, return 00077121, exits`, line 612 `[OT_TIMER] STOP: ... original 0x00538D60` |
| trap lines | **0** (no `[code-trap]` execute line; lines 11-20 and 291-294 are arming, self-test and thunk carving) |
| race anchor | **reached, tick 300** (warp + 0), race.n 3335 |
| load length dn_warp | **3** (ref1 108), measured on this committed object build (rule 25) |
| _rand calls by the anchor | **202** (ref1 202): `ddkcrt holdrand before 0xCEB0657A` at the anchor pin = 202 LCG steps from 0x12345678 (the value RESULT_RACE-LOAD-RAND-COUNT-231.md gives for ref1) |
| race ticks completed | **0**: `PORT-TOP-06: first call of the bound race frame 0x004111c0 (arg 50)`, then the stop 0x00538d60 exits (exit 5475680 = 0x00538d60) |
| full-run ref1 compare | 300 records, **IDENTICAL-FOR-N 16 of 300**, first NEW block 0x67e800 at record 16, first divergent record 0 (tick 1), 79 counted blocks / 68 raw words at record 0 (restack/fd_ref1_RO_RFWA-s2.md) |
| anchor-aligned compare | **0 of 0** (--align-anchor): no exe record after the anchor; declared load-length offset ref 108 vs run 3 (restack/fd_ref1_RO_RFWA-s2_aligned.md) |
| next stop | **0x00538d60** (source_not_c4: re/match source, no match_ledger percentage), caller 0x00538c80; return address 0x00077121 lies inside `_PortTop_Bound_00538c80` (exe 0x000770f0, 224 B, BYTECHECK.tsv IDENTICAL) |
| D3D 0x8876086C | no |

Compare command (masks and ignore ranges of RESULT_BIND-DDKCRT-ROUTE.md section 4): `py -3.12 re/frida/detorig_firstdiv.py
D:/MashedWT/RO-REF-NAME_data/ref1 D:/MashedWT/RESTACK-RUN60-END_data/arms/RO_RFWA-s2 --masks
re/frida/warp_normalize.tsv,re/frida/replay_masks.tsv --ignore 0x00614400-0x00614800,0x00771800-0x00771c00 [--align-anchor]`.

Against RO_RFWA-s1 (443c82efc, before this restack): the _rand count moved 231 -> **202** (RACE-LOAD-RAND-COUNT-231's fix now in
the tree); anchor tick, dn_warp, race ticks, both compares and the stop are unchanged.

[UNCERTAIN] Which caller of 0x00538c80 ran: the log names only the stop. The plans bind 0x00538c80 under 0x00487280 (raceload)
and list 0x00408610 / 0x0048fe70 / 0x0046d400 / 0x004b4a80 as raceframe callers; so the "honest" label of rows 1-2 (0x00451280,
0x00487280) in run61_staffing.tsv rests on the plans. Test: one line in re/orchestrator/UNCERTAIN_REGISTER.md.

## 4. Run-61 staffing table (L0 extra deliverable)

`verify/raceload_20261202/restack/run61_staffing.tsv`, generator `restack/run61_staffing.py` (state derived from this tree's
plan.json of every profile, state/*/rules.tsv, CODEPTR_IMAGE.tsv, hooks.csv + pending re/promotions/*.tsv, re/match sources,
match_ledger.tsv; definitions in the generator header). Rows: reached_walls_mp6.tsv's 41 walls in mp6 call order + the four named
stops SRC-00487280 introduced (rows 42-45: 0x00538d60, 0x00539900, 0x00539ec0 under 0x00538c80; 0x00547230 under 0x00487280).
Labels: "honest" on the rows the scored arm reached (0x00451280, 0x00487280, 0x00538d60 = its stop; the arm reaches row 42 inside row
2's call), "MAPPING" on the other 42.

State counts on this tree: c4_unbound_blocked_BIND-C-EMIT-MGLOBAL 23, bound 8, c4_unbound_compiles 5, source_not_c4 5, no_row 4.

## 5. Unfinished scope

- Next stop 0x00538d60 (2,961 B, source_not_c4) and its siblings 0x00539900 / 0x00539ec0 (12.4%) under 0x00538c80, 0x00547230 (28.4%)
  under 0x00487280: run 61 rows.
- 23 class-A walls blocked by the C emit of MGLOBAL / PTR_FUN_ sources (a binder C-emit row), 5 c4_unbound that compile.
- tracker_merge3.py cannot key re/tools/dual_copy_allowlist.txt (duplicate first tokens on the head itself): a tool row if a
  future allowlist conflict needs it.
- The register line on run 59's load numbers (RESULT_RACE-FRAME-WALL-00426030.md section 5) stays: this arm still has a stop line.

## 6. Files

Committed on orch/RESTACK-RUN60-END: merge ca483c4af; dd5d49492 (selftest, ddkobj summaries, archive_lint, staffing generator); the
final commit (this RESULT, compares, run61_staffing.tsv, RAW_SHA256.txt, UNCERTAIN_REGISTER +1). Raw: D:\MashedWT\RESTACK-RUN60-END_data
(exes/, arms/, build/).
