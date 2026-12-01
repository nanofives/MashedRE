# HANDOFF RACE-LOAD-STOP-00574920 (paused for the LIVING-PC reboot, 2026-12-01 ~17:35)

Worker: claude-opus-5-5 high, claude3. Worktree `C:\Users\maria\Desktop\Proyectos\Mashed\.worktrees\RACE-LOAD-STOP-00574920`,
branch `orch/RACE-LOAD-STOP-00574920` (from orch/integration 3451ff0e8). Root `D:\MashedWT\RACE-LOAD-STOP-00574920_root`
(original\ copied from FIX-0055F800-CRASH_root, MASHED.exe b9977dab, mashed_re_dev.asi 906f8601, mashed_image.bin 81cc7775,
MASHED.exe.unpatched bdcae093 = anchor). Raw data `D:\MashedWT\RACE-LOAD-STOP-00574920_data`.

## Done (committed with this file)
1. 0x00574920: source unchanged. match.py --bytes: 129 B symbol BYTE-IDENTICAL (71.1% is the pc_funcs extent cut before the
   SEH filter/handler); relocheck OK (unchecked __except_handler3, __except_list). Not C4 (G26: inline asm in a C frame).
2. PROV-INSITU link was UNRESOLVED on `__except_handler3` / `__except_list` (why PROV-INSITU-REF1 said NOT-WIRED). Fixed with
   two hand rows in re/tools/match/equiv_symmap.tsv (0x004ac660 libid C4 row, pushed at 0x0057492a; __except_list = 0).
3. Replay (ref1 recipe, verify/raceload_20261201/run_arm.py): c2 (no body) IDENTICAL-FOR-600 vs FIX-0055F800-CRASH c0/c1;
   rx1, rx2 (body live) IDENTICAL-FOR-600 vs c0/c1 (12 allowed blocks) and vs c2 (0 allowed blocks); install 1 site,
   executed 1 (calls_to_anchor 1). Compare JSONs in the data folder (c2.c0c1.json, rx1/rx2.c0c1.json, rx1/rx2.c2.json).
4. Image call scan: one reference, call at 0x00574a2f (callscan_00574920.txt).
5. strncmp 0x004a3a90 (mine: BIND-DDKCRT-ROUTE open): crt route body MashedCrt_strncmp_004a3a90 in
   Match/PortTop_CrtString.cpp. Evidence strncmp_identity.txt: DDK `dec ecx; dec ecx` = image `sub ecx, 2`, flags dead
   (ret, then `add esp, 0xc` at all 20 callers); 4000 unicorn runs image == DDK exact, == ucrtbase exact, sign == C standard;
   every caller tests EAX against zero only.
6. Bind: rules.tsv `prov_bind 00574920`, roots.txt 00574920; porttop_bind write (bind 356 reuse 171 stop 48; was 355/170/50),
   externs 0, sync rsp +1, refs 0 files, prune dry - 0. `bindings` NOT run (RULE 14). PROVISIONAL.tsv row 0x00574920 replaced
   (replay column filled). prov_drop.py lists it DROP (checks naked only, not G26); applying the drop un-binds it (plan 355,
   PortTop_00574920.cpp removed), so it is kept: a tool finding for the RESULT.
7. Builds: VS2022 OK (build_vs_1.log), object build OK (build_ddk_1.log): IDENTICAL 2521/2648, DIFFERENT 89, list equal to the
   head (train 20261201_162118 build.log), units linked 2511/2812 (head 2511/2811), provisional kept VS2022 284 (head 283):
   the new unit is 0x00574920. Binder selftest PASS every profile (binder_selftest.txt). No promotion TSV pending.

## Next (after the reboot)
1. mashed_lock status, test-slot --status, then knob boot on the VS2022 exe (as kb2 in FIX-0055F800-CRASH-2).
2. New stack verify/savelink_20261023/stacks/ROLOADRWCA.txt = @ROLOADRWC + the 4 ROAUDINIT knobs (RULE 21); arm
   RO_ROLOADRWCA-b1 on the object build: A4_EXE=mashedmod/build/ddkobj/mashed_re_ddk.exe, A4_ROOT/A4_OUT on D:, under
   test-slot + mashed_lock (run_arms.py does not take the lock itself). Read the stop line / race.n / load length.
3. Count-mode mapping arm (ROLOADRWCCA, mapping_patch.py build, never committed) for the next stops past 0x00574920.
4. Frida folders: 156 before (frida_before.txt); 6 new at 17:07-17:11 (D:\...\_data\frida_new1.txt). The 17:07 one predates
   my first arm (17:08:08): attribute before deleting; delete only mine.
5. RESULT (first line decision B), DECISIONS.md "auto, class P4" line for 0x00574920 (and 0x004a3a90 note), UNCERTAIN register
   line if any reading claim, ledger `set review`, REPORT.
