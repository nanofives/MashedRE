not met yet (prep only, RULE 12): stop still at 0x0055F800 on the exe; the crash cause is fixed in the source and the fixed body replays IDENTICAL-FOR-600 in the original

# RESULT FIX-0055F800-CRASH (run 58, G1, race-path row), PREP STAGE

Branch `orch/FIX-0055F800-CRASH` from orch/integration 9151b7651, worktree `.worktrees\FIX-0055F800-CRASH`. Worker
claude-opus-5-5 high on claude3. PREREG 871d5f12e (committed alone, before any knob-path arm). Sequencing (RULE 12):
RACE-LOAD-BIND-C4-WALLS has not merged (ledger stage `working`, no commits on its branch at 08:10), so nothing under
re/tools/bind/state/raceload/ is touched and no build, ddkobj check, selftest or knob-path arm has run. This file is
replaced by the full RESULT after the rebase.

## 1. The fault (0x0055f800, RenderWare-Physics-3.7, 1,486 B, caller 0x0055f450)

The raw g2s source `re/match/rwl05/0055f800.c` declared the five callbacks as data:
`MGLOBAL(undefined1, FUN_0056b310, 0x0056b310)` and the same for 0x00569140, 0x005697f0, 0x0056a450, 0x0056adb0. In C (the
DDK object) `*(code **)(param_1 + 0x404) = FUN_0056b310;` then stores the byte at 0x0056b310 widened to a pointer:
match.py shows `mov al, byte ptr [0]` / `mov dword ptr [esi + 0xf4], eax` where the original has
`mov dword ptr [esi + 0x404], 0x56b310`, `mov dword ptr [esi + 0xf4], 0x56a450` / `0x569140`,
`mov dword ptr [esi + 0xf8], 0x56adb0` / `0x5697f0`. The byte is 0x55 (the replay fault reads 0x55 at eip 0x55), so the
first call through +0x404 / +0xf4 / +0xf8 jumps to 0x55. The old source in this row's root reproduces it (arm old1):
access violation, eip 0x55, read 0x55, top of stack 0x00560aa3 (MASHED.exe+0x160aa3), clock call n 3676
(PROV-INSITU-REF1 rep_054328_008_1: n 3678).

Fix (5d944dea5): the five names declared as functions and stored as `(code *)FUN_...` (precedent
re/match/rwl01/004d7de0.c:54); `_DAT_005cc56c` typed float (it was int: `fild dword ptr [0]` for the original's
`fmul dword ptr [0x5cc56c]`); `FUN_00567c40` declared returning undefined4 (the char return added a `movsx eax, al` the
original does not have before the +0x58 store). match.py (ddk, /O2 /Ob1 /G5): 65.3% -> 66.8% (regs 80.7%, ops 93.5%).
A rewrite of the +0x420 cursor as `puVar7[2]` raised regs to 89.4% and ops to 95.0% but the score to 60.1%; not kept.

## 2. Replay (PROV-INSITU ref1 recipe, original MASHED.exe, one body live)

Script `run_arm.py` (copy of verify/provinsitu_ref1_20261121/run_arm.py with this row's root and data folder). Root
`D:\MashedWT\FIX-0055F800-CRASH_root` (`scripts/mashedwt_cleanup.py prep`, plus original\mashed_image.bin from
MASHED.exe.unpatched, sha256 81cc7775...). MASHED.exe b9977dab..., mashed_re_dev.asi 906f8601..., gamesave.bin bd187881...,
d3d9.dll 47901951..., each equal to the ref1 root. Bodies linked with re/tools/prov/provlink.py (fixed: 1552 B, the five
callback immediates at blob offsets 1491..1540 and 0x5cc56c at 108).

| run | body | result vs c0 / c1 (same boot class) | result vs ref1 / ref2 |
|---|---|---|---|
| c0 | none | (reference) | DIVERGED at tick 0, block 0x911c00; BOOT-CLASS mismatch (0x00773d60 76bfe8c0 vs 75d8e8c0): not body evidence. dn_warp 108 (ref1 108) |
| c1 | none | (reference) | same as c0 |
| fx1 | fixed | **IDENTICAL-FOR-N 600 of 600** (menu 300, race 300); against c0 alone with 0 allowed blocks also 600 of 600 | DIVERGED at tick 0, block 0x911c00 (boot class) |
| fx2 | fixed | **IDENTICAL-FOR-N 600 of 600** | same |
| old1 | raw source (9151b7651) | CRASH, eip 0x55 (section 1) | |

fx1 / fx2: prov install 1 site, 0 failed, body executed (prov rows 1 executed 1), dn_warp 108.

## 3. Admission class

equiv.py (merged tool 1ed7ceb1a) on the fixed source: NOT-PROVEN, first difference `call-regargs` at the 0x00564130 call
(ebx at the call: ours ebx_in, the original the 0x0055f670 result path) (`equiv_0055f800.txt`). Caller scan: re/match
0x0055f450 only (re/match/rwl05/0055f450.c), a tail call whose EAX 0x0055dca0 stores (`mov [esi+4],eax` at 0x0055dcc7,
mashedmod/src/mashed_re/Lane2/L2_0055dca0.cpp:38-40). Listed provisional (class P3, never C4): re/match/PROVISIONAL.tsv
one new row 0x0055f800 (no earlier row for the key). `git show HEAD:re/match/PROVISIONAL.tsv | cut -f1 | sort | uniq -d`
prints nothing.

## 4. What the bind will meet (read from plan.json and hooks.csv, before the rebase)

Callees of 0x0055f800 in call order and their owner: 0x0055f520 (C3, PHYS-CRT wall, RACE-LOAD-WALLS-PHYS-CRT),
0x00564130 (bound), 0x0055f670 (C3, PHYS-CRT wall), 0x00567c40 (C4), 0x00564100 (bound), 0x00568d20 (C3, PHYS-CRT wall),
0x00568860 (C4), 0x0055f480 (C4), 0x00568c80 (C4), 0x005676f0 / 0x00567350 (PHYS-CRT walls). The first callee is a
PHYS-CRT wall, so until RACE-LOAD-WALLS-PHYS-CRT binds 0x0055f520 the stop of record after this bind is expected at
0x0055F520 [UNCERTAIN until the arm]. Callback targets stored by the body: 0x0056b310, 0x00569140, 0x005697f0 (C1, no
source), 0x0056a450, 0x0056adb0 (PROV-INSITU-REF1 CRASH each, not owned here).

L-189 greps: VERDICTS.tsv 0x0055f800 CRASH (cited above); 0x0055f520 / 0x0055f670 / 0x00568d20 / 0x00567350 / 0x005676f0
IDENTICAL-FOR-600; 0x0056a450 / 0x0056adb0 CRASH. UNCERTAIN_REGISTER.md: PORT-OT-RACE checkpoint 2 (count-mode fault after
0x0055f800 returned 0, faulting instruction not captured); no other hit.

## 5. Checks run (prep)

| check | result |
|---|---|
| mashed_lock.py status before arms | free (D:/MashedWT/FIX-0055F800-CRASH_data/lockstatus.log) |
| test-slot --status | printed before the queue; C: 183 GB free, D: 591 GB free |
| match.py on the source | 66.8% |
| equiv.py | NOT-PROVEN (section 3) |
| replay arms c0, c1, fx1, fx2, old1 | section 2 |
| frida-<hash> folders | 0 before, 5 new after old1 (one per arm, times match), 5 deleted |
| builds, ddkobj check, binder selftest, knob boot, ROLOADRWC arms | **not run: RULE 12, waiting for RACE-LOAD-BIND-C4-WALLS** |

Raw files: `RAW_SHA256_crash_arms.txt` (D:/MashedWT/FIX-0055F800-CRASH_data).
