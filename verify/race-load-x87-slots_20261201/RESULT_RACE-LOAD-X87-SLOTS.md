**Not met as a byte match (Decision B): 0x00563090 none -> 53.3% and 0x0055cbf0 none -> 55.3% (new sources, C1 rows, PROVISIONAL class P3 with verdict lines); 0x0057c590 alias entry added to the RW core generator but not regenerated (it lands with the binder pass). No arm ran, so no stop moved.**

# RACE-LOAD-X87-SLOTS (run 59, WALLS lead, match-only)

Same worker and branch as RACE-LOAD-STOP-0055BBF0: `orch/RACE-LOAD-STOP-0055BBF0` on orch/integration 3451ff0e8. Its RESULT is
`verify/race-load-stop-0055bbf0_20261201/RESULT_RACE-LOAD-STOP-0055BBF0.md`. Row kind: match-only. No build, no gates,
no game arm, no Frida harness. Stop map: verify/fix0055f800_20261201/RESULT_FIX-0055F800-CRASH-2.md section 2.1 items 5-7.

## 1. Per RVA, new state

| RVA | size | before | after | equiv.py (d1a827e7d) | PROVISIONAL.tsv |
|---|---|---|---|---|---|
| 0x00563090 | 169 B | no hooks.csv row, no source, not in pc_funcs.csv | C1 (c1_add), `re/match/rwl06/00563090.c`, **53.3%** rw9044 /O2 /Ob1 /G5 (ddk 40.3%, g2s raw 27.8%) | NOT-PROVEN x87-region, orig 0x00563098 | new row, P3 |
| 0x0055cbf0 | 335 B | same | C1, `re/match/rwl05/0055cbf0.c`, **55.3%** rw9044 /O2 /Ob1 /G6 (/G5 44.7%, ddk /G6 49.1%, g2s raw 10.7%) | NOT-PROVEN x87-region, orig 0x0055cbf0 | new row, P3 |
| 0x0057c590 | 5 B | RW core `missing` stop RwCoreMissing_0057c590 (exit 0x52570088) | `EXE_BODY` entry '0057c590' -> PortTop_Bound_0057c420 in `verify/rwccorerun_20261111/gen_rwcore_tus.py`; generated outputs unchanged | n/a | n/a |

### 0x00563090
- Reached through the .rdata table 0x005e5330 at +0x18 (DATA ref 0x005e5348), called by `call [edx+0x10]` at 0x0055bdca in
  0x0055bd80. Ghidra holds no function object there, so the decompile used decomp_pc.py `--create`. Extent: 0x00563090..0x00563138
  (ret), 169 B, added to re/console/pc_funcs.csv so match.py can size it (precedent: REACH-6, ed418a07f).
- Mechanically, the function reads +0x40 and +0x4c of argument 1. If argument 2 is not 0, it reads the dwords at +0x20/+0x24/+0x28
  (through fabs) and +0x30/+0x34/+0x38 of argument 2, then writes argument 4 +0x00..+0x08 and +0x10..+0x18. If argument 2 is 0,
  the writes use +0x40 and +0x4c only, and the +0x10.. fields are negated copies (fchs). Argument 3 is never read. Field names in
  the source are mechanical.
- Match residue:
  - Register naming: the original holds argument 2 in ecx and argument 1 in eax, loaded inside each branch.
  - The argument-2 = 0 branch copies +0x4c with fld/fstp where cl uses integer moves.
  - Tried: 12 source forms (float locals per branch, inverted condition, if/else forms, float-pointer shape, a void-pointer cast),
    /Op, /G6, LANG c++ (30.1%).
- equiv_dyn, 32 random states (`equiv_dyn_3090.tsv`): events, memory writes, fpsw and all 8 x87 registers are equal in 32/32. Only
  EAX differs: on the argument-2 branch the original leaves argument 4 in EAX.
- Caller side of EAX: 0x0055bd80 returns EAX after the call (0x0055bdcd..0x0055bdd4). The matched sources of 0x0055bd80 and of its
  callers 0x00568990, 0x00573670, 0x0057c420 and 0x00480100 declare 0x0055bd80 void. [UNCERTAIN: reading only. Test: caller scan of
  every call site of 0x0055bd80 for an EAX read. UNCERTAIN_REGISTER line added.]

### 0x0055cbf0
- Reached through the .rdata table 0x005e4fd8 at +0x18 (DATA ref 0x005e4ff0), by the same call site 0x0055bdca. Extent
  0x0055cbf0..0x0055cd3e (ret), 335 B, added to pc_funcs.csv.
- Mechanically, the function copies argument 1 +0x4c (three times) and +0x40/+0x44/+0x48 to stack locals. If argument 2 is not 0,
  it writes argument 4 +0x00..+0x08 as sums of fabs(argument 2 [0,4,8] / [1,5,9] / [2,6,10]) times those locals, adds the +0x4c
  copies, writes +0x10..+0x18 as argument 2 [0xc..0xe] minus the sums, and rewrites +0x00..+0x08 as argument 2 [0xc..0xe] plus the
  sums. If argument 2 is 0, it writes +0x00..+0x08 as local sums and +0x10..+0x18 as their negations. Argument 3 is never read.
- Match residue:
  - The six argument-1 floats go to locals with fld/fstp in the original, integer moves here.
  - The original holds argument 2 in ecx, this build in eax.
  - Tried: 4 source forms, /Op, /G6, /O1, LANG c++ (11.5%).
- Flags: /G6 is the best score only, while the rwl05 neighbours carry /G5. [UNCERTAIN: no other evidence. UNCERTAIN_REGISTER line
  added.]
- equiv_dyn, 32 states (`equiv_dyn_cbf0.tsv`): DIFFERS 32/32, first difference on the x87 register tuple. With the tuple left out
  (diagnostic wrapper `D:\MashedWT\RACE-LOAD-STOP-0055BBF0_data\dyn_nofp.py`, output in
  `verify/race-load-stop-0055bbf0_20261201/dyn_nofp.txt`):
  - events, memory writes and fpsw are equal in 32/32;
  - unicorn FP5 / FP6 differ in 31 / 23 runs, and FP0 is equal;
  - EAX differs on the same caller path as 0x00563090.

### 0x0057c590 (alias, data only)
- Bytes at 0x0057c590: `e9 8b fe ff ff` = jmp 0x0057c420, then 11 x 0x90. The .data slot 0x00624054 (table 0x00624040) holds
  0x0057c590 (read from MASHED.exe.unpatched).
- 0x0057c420 is C4 (c4=match) with exe body PortTop_Bound_0057c420 (Match/PortTop_0057c420.cpp, listed in
  mashedmod/exe_sources.rsp). The thunk jumps with the same stack, so the slot can name that body directly.
- Change: one data entry in the generator's EXE_BODY table, next to the run-57 entry for 0x005518f0. The generator then emits
  `RWC_FIX(0x00624054, PortTop_Bound_0057c420, 0x0057c590)` and a Bodies row of kind `exe` in place of the missing stop.
- **Not regenerated.** Running `gen_rwcore_tus.py` on head 3451ff0e8 with this entry changes 869 files. Besides the 4 expected
  lines (RwCore_DataSeed.inc, RwCore_DataSeedDecl.inc, RwCore_Bodies.tsv, RwCore_Missing.cpp), it also:
  - rewrites RwCore_00492e90.cpp, dropping the PORT-TOP-RENDERFRAME-492E90 selectors that porttop_bind adds after the generator
    (`#define FUN_00404320 PortTop_RRSel_00404320` becomes `RwCoreMissing_00404320`, and so on);
  - rewrites RwCore_004c4680.cpp;
  - drops the 0x004c48ef / 0x004c48fb missing rows;
  - renumbers the exit codes in RwCore_Missing.cpp;
  - rewrites the exe_sources.rsp block.
  The 97-missing closure count is the same with and without this branch's sources (`--check` on both trees). So the regeneration
  needs the binder pass: gen_rwcore_tus.py, then the porttop_bind profiles that post-process its TUs, with a build. A match-only
  row does not run that. All 869 regenerated files were restored with `git checkout`. RULE 3 forbids hand-editing generated files,
  so none were edited.

## 2. Checks run

| check | result |
|---|---|
| decomp_pc.py 0x00563090 0x0055cbf0 --port --callees (main checkout's tool and pool, read-only) | no function object; `--create` decompiled both (`D:\MashedWT\RACE-LOAD-STOP-0055BBF0_data\decomp.json`) |
| g2s.py ddk / rw9044 | 20.3 / 27.8% and 10.7 / 10.7% |
| match.py --bytes (own TOOLCHAIN / FLAGS) | 0x00563090 53.3%, 165 B, 73 differing bytes. 0x0055cbf0 55.3%, 332 B, 314 differing bytes (`verify/race-load-stop-0055bbf0_20261201/match.txt`) |
| equiv.py (d1a827e7d) | both NOT-PROVEN x87-region (`verify/race-load-stop-0055bbf0_20261201/equiv.txt`) |
| equiv_dyn.py --runs 32 | as above (`equiv_dyn_3090.tsv`, `equiv_dyn_cbf0.tsv`) |
| relocheck.py | not run: no 100% source |
| c1_add.py (re-classify) | 2 rows (none)->C1, 2 CHANGELOG lines |
| PROVISIONAL duplicates (`cut -f1 \| sort \| uniq -d` on the branch file) | prints nothing |
| prov_drop.py (dry run) | 0x0055bbf0, 0x0055cbf0, 0x00563090: KEEP, not-included. Its DROP lines are rows of other owners, not changed here |
| gen_rwcore_tus.py --check, head and branch | closure 1696, missing 97 on both |
| ddkobj / builds / binder selftest / gates / arms | not run (match-only; no exe source and no bind state changed) |
| frida-<hash> folders in %LOCALAPPDATA%\Temp | 19 before and 19 after; no harness run, none created, none deleted |

## 3. Files

- `hooks.csv`, `re/analysis/CHANGELOG.md`: 2 C1 rows via c1_add.py.
- `re/console/pc_funcs.csv`: 2 extent rows (0x0055cbf0 335, 0x00563090 169).
- `re/match/rwl06/00563090.c`, `re/match/rwl05/0055cbf0.c`: new sources.
- `re/match/PROVISIONAL.tsv`: 2 new rows (one per RVA).
- `re/orchestrator/UNCERTAIN_REGISTER.md`: 3 lines for this row (P3 bodies, EAX after the slot call, 0x0055cbf0 flags).
- `verify/rwccorerun_20261111/gen_rwcore_tus.py`: EXE_BODY entry for 0x0057c590.
- `verify/race-load-x87-slots_20261201/`: this RESULT, `equiv_dyn_3090.tsv`, `equiv_dyn_cbf0.tsv`, `STATE_handoff.md` (reboot note).
- Raw scratch (not committed): `D:\MashedWT\RACE-LOAD-STOP-0055BBF0_data\` (variants `v\`, runners `vx.py`, `s3090*.py`, `scbf0.py`).

## 4. Unfinished scope

- **Regenerate the RW core TUs with the 0x0057c590 entry.** Run `gen_rwcore_tus.py`, then the binder profiles that post-process
  RwCore_00492e90.cpp, then build. This belongs to the binder pass (G1d, LOAD lead). Until it runs, the race load still reaches
  RwCoreMissing_0057c590.
- Binding the two slot bodies into the .rdata tables 0x005e5330 +0x18 and 0x005e4fd8 +0x18 on the race-load path (P4). That is the
  LOAD row's or the binder pass's, per run59_lead_tasks.md "RVA ownership" (this row binds nothing in raceload).
- Byte match of both: blocked by fld/fstp float copies and pointer-register naming. No lever found in about 20 compiles. No row filed.
- In-situ replay of both sources: covered by the UNCERTAIN_REGISTER line.
