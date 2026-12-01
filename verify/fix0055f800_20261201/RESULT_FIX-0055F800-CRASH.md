not met, stop moved from 0x0055F800 to 0x00574A20 (caller 0x00567c40, PHYS-CRT wall owned by RACE-LOAD-WALLS-PHYS-CRT) on the object build: race.n 0, reached false; 2 of 2 arms

# RESULT FIX-0055F800-CRASH (run 58, G1, race-path row)

Branch `orch/FIX-0055F800-CRASH`, started from orch/integration 9151b7651 and rebased (claude3) on a41e9603c after
RACE-LOAD-BIND-C4-WALLS merged (3891bdd5f). Worktree `.worktrees\FIX-0055F800-CRASH`. PREREG c608066fb (committed alone,
before any knob-path arm). Worker claude-opus-5-5 high on claude3. No new knob, no default change: the three bodies run
only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD. `git diff orch/integration HEAD -- re/tools/bind/porttop_bind.py` is
empty (RULE 1). G-CTRL / B / 12x4: not run (row kind).

## 0. Verdict

| item | result |
|---|---|
| G1 done-means (decision B) | **not met**: on RO_ROLOADRWC-a1 and -a2 (object build a79e02a1) `race.n` 0, `race.reached` false, warp at tick 300 (n 2402), ticks 300; the load does not end, so the exe load length is not above 3 |
| stop, object build | **moved from 0x0055F800 (caller 0x0055f450) to 0x00574A20 (caller 0x00567c40)**: exit 5720608 = 0x00574A20, log `rva 0x00574A20: race-load stop (PORT-OT-RACE), call 1, callers 0x00567c40, return 00074CB5, exits`, 2 of 2 (a1 7 s, a2 6 s) |
| owner of the new stop | 0x00574a20 is on the brief's PHYS-CRT wall list (RACE-LOAD-WALLS-PHYS-CRT). Not touched here |
| stops past it (count mode, reported apart, RO_ROLOADRWCC-c1) | 0x00574A20 (caller 0x00567c40) -> 0x00568D20 -> 0x005676F0 -> 0x00567350 (callers 0x0055f800, each returns 0) -> **0x0055B940** (callers 0x0047f940 0x0047fad0 0x0047fc40 0x0047fe00 0x0047ff70, exits). All five are PHYS-CRT walls of the brief. 0x0055f800 runs to its end in count mode, so the PORT-OT-RACE checkpoint-2 fault (`_PortTop_Bound_0055fe10+0xe` after the count-mode stop returned 0) does not occur here |
| crash cause of 0x0055f800 | found and fixed: the raw source stored the first code byte of each callback (0x55), section 1 |
| replay of the fixed body (original MASHED.exe, one body live) | **IDENTICAL-FOR-600** against the same-boot-class no-body pair c0 / c1, 2 of 2 (fx1, fx2); the old source in the same root faults at eip 0x55 (old1) |
| race frame body on a knob-on arm | **no** |
| knob boot (VS2022 exe d2cf931d, 600 frames) | `WinMain 0x00492370 returned 0 after 600 frames`, first run (no short exit) |
| binder selftest | **PASS**, 0 FAIL, every profile (raceload roots 215: bind 329 reuse 170 stop 54) |
| ddkobj check vs the head | IDENTICAL 2493/2608, DIFFERENT 89. Head 3891bdd5f (train D:\MashedWT\mtrain_data\20261201_123433, a41e9603c adds only a log line): IDENTICAL 2493/2608, DIFFERENT 89. DIFFERENT lists **identical** (0 gone, 0 new). Units linked 2483/2773 -> 2483/2776, provisional kept VS2022 273 -> 276 units: the three new units are this row's provisional bodies |
| rva-lint | 681 findings, allowlisted 681, NEW 0 |

## 1. 0x0055f800: the fault and the fix

RenderWare-Physics-3.7, 1,486 B, caller 0x0055f450 (tail call, 0x0055f475..0x0055f47d). The raw g2s source
`re/match/rwl05/0055f800.c` declared the five callbacks as data, `MGLOBAL(undefined1, FUN_0056b310, 0x0056b310)` and the
same for 0x00569140, 0x005697f0, 0x0056a450, 0x0056adb0. In C (the DDK object) `*(code **)(param_1 + 0x404) = FUN_0056b310;`
stores the byte at that address: match.py lists `mov al, byte ptr [0]` / `mov dword ptr [esi + 0xf4], eax` where the
original has `mov dword ptr [esi + 0x404], 0x56b310`, `mov dword ptr [esi + 0xf4], 0x56a450` / `0x569140` and
`mov dword ptr [esi + 0xf8], 0x56adb0` / `0x5697f0`. The byte is 0x55, and the PROV-INSITU-REF1 fault is a read of 0x55 at
eip 0x55 (2 of 2, verify/provinsitu_ref1_20261121/VERDICTS.tsv). The old source in this row's root (arm old1): access
violation, eip 0x55, top of stack 0x00560aa3 (MASHED.exe+0x160aa3), clock call n 3676 (ref1 sweep n 3678).

Fix (67aca02ab): the five names declared as functions and stored as `(code *)FUN_...` (as re/match/rwl01/004d7de0.c:54);
`_DAT_005cc56c` typed float (it was int: `fild dword ptr [0]` for the original's `fmul dword ptr [0x5cc56c]`); FUN_00567c40
declared returning undefined4 (a char return added `movsx eax, al` before the +0x58 store). match.py (ddk, /O2 /Ob1 /G5)
65.3% -> 66.8%. A form with the +0x420 cursor as `puVar7[2]` scored regs 89.4% / ops 95.0% but 60.1% overall; not kept.

## 2. Replay of the fixed body (PROV-INSITU ref1 recipe, original MASHED.exe)

`run_arm.py` here = verify/provinsitu_ref1_20261121/run_arm.py with this row's root and data folder. Root
`D:\MashedWT\FIX-0055F800-CRASH_root` (`scripts/mashedwt_cleanup.py prep`, original\mashed_image.bin from MASHED.exe.unpatched,
sha256 81cc7775...). MASHED.exe b9977dab..., mashed_re_dev.asi 906f8601..., gamesave.bin bd187881..., d3d9.dll 47901951...,
each equal to the ref1 root. Bodies linked with re/tools/prov/provlink.py (fixed blob 1552 B: the five callback immediates
at offsets 1491..1540, 0x5cc56c at 108).

| run | body | vs c0 / c1 (same boot class) | vs ref1 / ref2 |
|---|---|---|---|
| c0, c1 | none | (pair) | DIVERGED at tick 0, block 0x911c00, BOOT-CLASS mismatch (0x00773d60 76bfe8c0 vs 75d8e8c0): not body evidence; dn_warp 108 (ref1 108) |
| fx1 | fixed | **IDENTICAL-FOR-N 600 of 600** (menu 300, race 300); vs c0 alone with 0 allowed blocks also 600 of 600 | same boot-class divergence as c0 |
| fx2 | fixed | **IDENTICAL-FOR-N 600 of 600** | same |
| old1 | raw source (9151b7651) | CRASH, eip 0x55 (section 1) | |

fx1 / fx2: 1 site installed, 0 failed, body executed (prov rows 1 executed 1), dn_warp 108.

## 3. Bodies, with class (RULE 9: match, replay and provisional apart)

match.py --bytes and relocheck.py on every source this row binds (`scope_match.txt`):

| class | rva | source | match.py --bytes | relocheck | equiv.py (merged 1ed7ceb1a) |
|---|---|---|---|---|---|
| **provisional** (PROVISIONAL.tsv, class P3, never C4) | 0x0055f800 | re/match/rwl05/0055f800.c (fixed) | 66.8%, 1284 of 1549 B differ | BAD (expected below 100%) | NOT-PROVEN, call-regargs at the 0x00564130 call (`equiv_0055f800.txt`) |
| **provisional** | 0x0055f520 | re/match/rwl05/0055f520.c (raw, unchanged) | 44.7%, 225 of 292 B differ | BAD | NOT-PROVEN, branch-condition at 0x0055f5d5 (`equiv_0055f520_0055f670.txt`) |
| **provisional** | 0x0055f670 | re/match/rwl05/0055f670.c (raw, unchanged) | 56.0%, 258 of 366 B differ | BAD | NOT-PROVEN, call-memory at the 0x00568cf0 call |
| match, replay-C4 | none new | | | | |

0x0055f520 / 0x0055f670: ownership moved to this row by L0 (run 58). Replay evidence: PROV-INSITU-REF1 IDENTICAL-FOR-600
each (VERDICTS.tsv), source unchanged since. Their listings differ from the original in layout and in rounding forms that
give the same value: the original rounds `n*0x40` and `n*0x10` up to 16 (`add ecx,0xf` / `and ecx,0xfffffff0`), the source
does not, and both are multiples of 16 already. Caller scan: 0x0055f800 is called only by 0x0055f450 (re/match), a tail
call whose EAX 0x0055dca0 stores (`mov [esi+4],eax` at 0x0055dcc7); NOT-PROVEN is not an admission, so all three are listed
provisional. PROVISIONAL.tsv: three new rows (no earlier row for the keys); `git show HEAD:re/match/PROVISIONAL.tsv | cut -f1
| sort | uniq -d` prints nothing. prov_drop.py dry run: the three KEEP (not byte-identical) (`prov_drop.txt`).

## 4. Binding (re/tools/bind/state/raceload/, per-RVA lines only)

- rules.tsv: `prov_bind` 0055f800, 0055f520, 0055f670; an `extra_pre` block for 0055f800 (C unit, the float global
  `_DAT_005cc56c` defined at its address, same data form as 0x0047a1b0's block; build_vs_2.log LNK2019 without it).
- roots.txt: +3 (0055f800, 0055f520, 0055f670). cpp_unclean.txt: +3 (`unclean` from build_vs_1.log: C2664 in each; the
  three bind as C units, Match/PortTop_<rva>.c).
- Generated: `write` (bind 329 reuse 170 stop 54; head a41e9603c plan bind 326 reuse 170 stop 47, 0x0055f800 among the stops), `externs` (0),
  `sync` (rsp +3, allowlist +2), `samesrc` (12, pre-existing, none of this row's rvas), `prune` (dry: allowlist - 0),
  `refs` (128 caller-less bound bodies; anchors of 0x005672c0, 0x00567630, 0x00567c40, 0x005687a0, 0x005687d0,
  0x00568860, 0x00568c40, 0x00568c80, 0x00568cf0, 0x0055f480 dropped, they now have a bound caller). Full and `--roots-only`
  plans are identical.
- New named stops (callees of 0x0055f800 with no exe body): 0x00567350, 0x005676f0, 0x00568d20 (PHYS-CRT walls),
  0x0056b310, 0x00569140, 0x005697f0 (C1, no source), 0x0056a450, 0x0056adb0 (PROV-INSITU-REF1 CRASH each). The last five
  are callbacks the body stores, so their addresses are now the named stops' addresses (stored, not called on the load).
- **BINDINGS.tsv**: `bindings` not run (RULE 14): BINDINGS.tsv byte-identical to a41e9603c.
- Listed unit -> 100% neighbour that fell back to its VS2022 body: **none** (each source defines one MATCH function).
- log\orch\DECISIONS.md: two "auto, class P4" lines (0x0055f520, 0x0055f670). 0x0055f800 is released by L-187 (a).

## 5. Checks run

| check | result |
|---|---|
| mashed_lock.py status before every build, selftest and arm | free each time |
| test-slot --status / C: before builds | printed; C: 131 GB free |
| VS2022 build (`MASHED_NO_DEPLOY=1`) | build_vs_1 FAILED (C2664, C++ unclean), build_vs_2 FAILED (LNK2019 `__DAT_005cc56c`), **build_vs_3 OK** |
| object build (`MASHED_DDKOBJ=1`) + ddkobj check | Build OK, section 0 |
| binder selftest | PASS (`binder_selftest.txt`) |
| knob boot kb1 (VS2022 exe) | rc 0, 600 frames, first run |
| RO_ROLOADRWC-a1, -a2 (object build) | stop 0x00574A20, 2 of 2 |
| RO_ROLOADRWCC-c1 (count mode, reported apart) | section 0 |
| PROV-INSITU arms c0, c1, fx1, fx2, old1 | section 2 |
| match.py --bytes + relocheck.py, 3 sources | section 3 |
| equiv.py, 3 sources | NOT-PROVEN each |
| prov_drop.py (dry run) | 3 KEEP |
| PROVISIONAL.tsv duplicate keys on HEAD | none |
| rva-lint (scripts/lint_rva_bodies.py) | NEW 0 (`rvalint.txt`) |
| frida-<hash> folders in %LOCALAPPDATA%\Temp | first phase: 0 before, 5 new (one per PROV arm, times match), 5 deleted. Second phase (no harness run): 43 before (other sessions), 0 new |
| G-CTRL / B / 12x4, CUT wall re-cut | not run (row kind; no census in this row) |

## 6. Unfinished scope, next

- The stop of record 0x00574A20 and every stop after it in count mode (0x00568D20, 0x005676F0, 0x00567350, 0x0055B940) are
  PHYS-CRT walls owned by RACE-LOAD-WALLS-PHYS-CRT. This row did not touch them. G1 on this path next needs that row's
  bodies for 0x00574a20 first (called by 0x00567c40, which 0x0055f800 calls at its start).
- 0x0056a450 / 0x0056adb0 (callbacks 0x0055f800 stores, PROV-INSITU-REF1 CRASH): the same defect class (function or float
  typed as data in a raw g2s source) deserves a check before they are bound. Not done here.
- RACE-LOAD-WALLS-REBIND rewrites raceload bind state on the same head: this branch's raceload edits are per-RVA lines
  (rules.tsv, roots.txt, cpp_unclean.txt) and generated files, so a rebase regenerates the generated files.
- No [UNCERTAIN] line added.

## 7. Raw files (`D:/MashedWT/FIX-0055F800-CRASH_data`)

PROV arms: `RAW_SHA256_crash_arms.txt` (committed). Knob path:

| file | sha256 |
|---|---|
| build_vs_1.log / build_vs_2.log / build_vs_3.log | 70080f4f... / 2fc249cb... / f68773b264164b408a9e0ed36ce229fe93ecfd665fc2e00c04db48aa1f54f3f3 |
| build_ddk_1.log | 75a3a981025725994e2a3100d0e70c5e7b19560d7989b7e9092bac22c92f43c0 |
| kb1.log | fc9f4b206a99b2807d06ed46bb281b9b97d369d573414d3e40d74020c6308134 |
| arms/RO_ROLOADRWC-a1.log / meta.json / ticks.bin | dcab57c6c8c0944770b62d26834e4143385a074e80a0d63146677f4343307e9c / 38342c8c8b5db4f03bc57296356f8940d7e044c25249acaefa4db09eb6ab752a / aa03604b417cbc9a172b63e9aab5342d4e0f7b1b4363305520ec0d964168488b |
| arms/RO_ROLOADRWC-a2.log | ac8385d3754bffb687f2947a2dc0dc4e660cd46e5ff83daa9d7a43a97c079526 |
| arms/RO_ROLOADRWCC-c1.log | 24cde2ffba67015d059773d78ff50a57617d06375d81b7a331bc647b247df33e |
| worktree mashedmod/build/ddkobj/mashed_re_ddk.exe | a79e02a1cfd82468046f61ce2233ab18ec6e64244ed2a7074724d65825d9155b |
| worktree mashedmod/build/mashed_re.exe | d2cf931dff650ffb0e54a2485abdfd82854c928e2984b9e3ba256f0f383b312a |

Committed here: this RESULT, PREREG, run_arm.py, equiv_0055f800.txt, equiv_0055f520_0055f670.txt, scope_match.txt,
prov_drop.txt, binder_selftest.txt, rvalint.txt, plan_listing.txt, RAW_SHA256_crash_arms.txt, frida_before*.txt.
