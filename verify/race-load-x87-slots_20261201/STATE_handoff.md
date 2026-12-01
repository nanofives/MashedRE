# Handoff (reboot safe point, 2026-12-01 ~17:40): RACE-LOAD-STOP-0055BBF0 + RACE-LOAD-X87-SLOTS

Worker session cmx54gm501l4vo31ckhykn5jv (claude3), lead "Run59 WALLS lead" cmx54g7xx1kypo31crj8kcjtd.
One branch for both rows: `orch/RACE-LOAD-STOP-0055BBF0`, worktree
`C:\Users\maria\Desktop\Proyectos\Mashed\.worktrees\RACE-LOAD-STOP-0055BBF0`, based on orch/integration 3451ff0e8.
Scratch and helpers: `D:\MashedWT\RACE-LOAD-STOP-0055BBF0_data\` (gen.py, vx.py, prov_set.py, pcfuncs_add.py,
install_src.py, dyn_nofp.py, append_lines.py, variant specs, `v\` variants).

## Done (in the WIP commit)
- 0x0055bbf0: source tail form, 66.7 -> 68.3% (ddk), equiv NOT-PROVEN, PROVISIONAL row replaced. RESULT written:
  `verify/race-load-stop-0055bbf0_20261201/RESULT_RACE-LOAD-STOP-0055BBF0.md`.
- 0x00563090: new source `re/match/rwl06/00563090.c` (rw9044 /O2 /Ob1 /G5, 53.3%), pc_funcs.csv extent 169, C1 row (c1_add),
  PROVISIONAL row (NOT-PROVEN x87-region), equiv_dyn: memory / events / fpsw / x87 equal 32/32, EAX differs.
- 0x0055cbf0: new source `re/match/rwl05/0055cbf0.c` (rw9044 /O2 /Ob1 /G6, 55.3%; /G5 44.7%), pc_funcs.csv extent 335,
  C1 row, PROVISIONAL row, equiv_dyn: memory / events / fpsw equal 32/32 with the x87 tuple left out, FP5/FP6 and EAX differ.
- 0x0057c590: data entry in `verify/rwccorerun_20261111/gen_rwcore_tus.py` EXE_BODY: '0057c590' -> PortTop_Bound_0057c420
  (Match/PortTop_0057c420.cpp). Thunk bytes checked: e9 8b fe ff ff = jmp 0x0057c420; slot 0x00624054 holds 0x0057c590.
  The generated outputs are NOT regenerated: a regeneration on head 3451ff0e8 also rewrites RwCore_00492e90.cpp
  (drops the PORT-TOP-RENDERFRAME-492E90 selectors), RwCore_004c4680.cpp, renumbers RwCore_Missing.cpp exit codes,
  drops the 0x004c48ef / 0x004c48fb missing rows and rewrites the exe_sources.rsp block. So it needs the binder pass
  (gen_rwcore_tus.py then porttop_bind selectors, with a build). All 869 regenerated files were restored with git checkout.
- UNCERTAIN_REGISTER.md: 4 lines appended.

## Next (after the reboot)
1. Write `verify/race-load-x87-slots_20261201/RESULT_RACE-LOAD-X87-SLOTS.md` (currently a stub; c1_add needed the file to
   exist). Content: sections as in the 0x0055bbf0 RESULT, per RVA new state as listed above, checks run, the 0x0057c590
   regeneration finding, frida folders 19 before / after (no harness run).
2. Re-run `py -3.12 re/tools/match/prov_drop.py` (dry run) and grep 0x0055bbf0 / 0x00563090 / 0x0055cbf0 (it was running in
   the background when the reboot notice came; read-only).
3. Final commit on orch/RACE-LOAD-STOP-0055BBF0 (targeted git add), roadmap.ps1 set both rows review with -Evidence,
   one line to the lead: "<id> GREEN|RED branch <b> sha <s> RESULT <path>: <one line>" for each row.

## Command in flight at the safe point
`py -3.12 re/tools/match/prov_drop.py` (read-only dry run, background task bacpiykmm). No build, no arm, no game process.
