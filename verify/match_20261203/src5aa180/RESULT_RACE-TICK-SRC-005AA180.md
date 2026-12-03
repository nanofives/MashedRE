# RESULT RACE-TICK-SRC-005AA180 (run 62, claude3, Opus 5.5 medium, 2026-12-03)

**0x005aa180 BYTE-IDENTICAL on the first pass: 100% under both ddk and rw9044 /O2 /Ob1 /G5, relocheck OK. hooks.csv C1 row added; promotion
TSV (match route) dry run 1 PASS. ref1 call count: 96 calls, all after the race anchor (0 at boot, 0 before the warp, 0 warp -> anchor).**

Branch orch/RACE-TICK-SRC-005AA180 from 3d7f08ea6, worktree D:\MashedWT\RACE-TICK-SRC-005AA180, match.py / relocheck with
MASHED_MATCH_MAIN = the main checkout (read-only). Data D:/MashedWT/RACE-TICK-SRC-005AA180_data.

## 1. Extent and source

- re/console/pc_funcs.csv: 0x005aa180..0x005aa1d1, 82 B. No hooks.csv row and no re/match source before this row.
- Decompilation: re/tools/decomp_pc.py 0x005aa180 --port --callees (main checkout's script, pool slot Mashed_pool10; the worktree has no
  pool): prototype (param_1, int param_2, undefined4 *param_3); callees FUN_005ad320, FUN_005addd0, FUN_005ade90 (hooks.csv name
  AudioListDrain).
- Source re/match/s26/005aa180.c, written by hand from the decompilation (callee arity from the call sites: FUN_005ad320 3 args,
  FUN_005addd0 2 args with an int result, FUN_005ade90 1 arg). match.py --bytes: ddk 100.0% 33/33 ins, 82 B, 0 differing unmasked bytes;
  rw9044 the same. relocheck.py: OK, checked 3, unchecked 0. The file carries no TOOLCHAIN line, so it builds under ddk (the default).

## 2. Tracker

- hooks.csv: new row 005aa180, FUN_005aa180, audio (the subsystem of its callees and of the 0x005a9ff0 / 0x005aa060 neighbours), C1,
  mapped, re/match/s26/005aa180.c. CHANGELOG line (none)->C1. Same shape as RACE-TICK-SRC-NOROW-A (137bfb7e1).
- re/promotions/RACE-TICK-SRC-005AA180.tsv: 0x005aa180 match. c4_reclass.py batch --tsv (dry run): 1 PASS, byte-identical 82 B,
  relocheck OK (c4_dryrun.txt). Not applied.

## 3. ref1 call count

- One counter-only run on the ref1 recipe (run_orig.py, copy of verify/match_20261203/src5a75b0/run_orig.py; `--prov-count 0x005aa180`,
  no body), 10:46, run n1: install 1 site, 0 failures; race anchor N=3632, dn_warp 108, ticks 600 (as every ref1-recipe run today).
- prov.json: calls_boot 0, calls_before_warp 0, calls_to_anchor 0, calls_total 96. All 96 calls fall after the race anchor, inside the
  600 race ticks. Evidence n1/meta.json, n1/prov.json, RAW_SHA256.txt.

## 4. Not done

- No in-situ replay (not needed for the match route; a replay would be PROVISIONAL-only evidence).
- frida-<hash>: 1 new folder (mtime 10:46:00, during n1, the only game run holding the lock); deleted.
