**Not met as a wall count (Decision B): 4 of the 8 owned walls are byte-identical now (0x0055ded0 98.4 -> 100%, 0x004bb7a0 99.6 -> 100%, 0x00559c40 66.1 -> 100%, 0x00568d20 51.4 -> 100%), 4 are not (0x00574a20 96.2 -> 96.2%, 0x0055bbf0 66.7 -> 66.7%, 0x00567350 8.2 -> 8.2%, 0x005676f0 4.0 -> 4.0%). The race-load cut stays at 82 walls: this row binds nothing. A binder row binds the four new C4 bodies.**

# RESULT RACE-LOAD-WALLS-PHYS-CRT-2 (run 58, G1c follow-up, 2026-12-01)

This is a match-only row. Branch `orch/RACE-LOAD-WALLS-PHYS-CRT-2`, **stacked** on `orch/RACE-LOAD-WALLS-PHYS-CRT` @ fe1cf7d5b.
That branch was not in `orch/integration` at the end of this row (`git merge-base --is-ancestor fe1cf7d5b orch/integration`
was false, integration at 9151b7651), so the branch also carries PHYS-CRT's commit (RULE 12). Rebase it onto
`orch/integration` with `git -c merge.autoStash=false` once fe1cf7d5b merges.

Not done in this row: build, ddkobj check, selftest, game run, Frida harness, bind state edit, `porttop_bind.py` run,
librw binding, `equiv.py` edit, tracker edit, `original\` write. Promotions go through
`re/promotions/RACE-LOAD-WALLS-PHYS-CRT-2.tsv` (dry run only). Gates were not run: this is a match row, and no exe TU
includes any of the changed sources (`prov_drop.py`: `KEEP not-included` for all 7 provisional rows).

## 1. The key finding: RW-Physics and Lua bodies take `// TOOLCHAIN rw9044`

Under L-131 / L-133 (1) (`re/CONFIDENCE.md`, match route), every object whose Rich header carries prodid 0x30 build 9044
takes rw9044, Lua 4.0 included. The RW-Physics neighbours of these walls already carry it: 0x005595d0 and 0x0055deb0
(the function just before 0x0055ded0). The predecessor and earlier rounds matched these walls under ddk only.
- 0x004bb7a0 (Lua `read_string`) was 99.6% under ddk. Under rw9044 the **unchanged** source is BYTE-IDENTICAL. The only
  ddk residual was the `l+10` store at 0x004bb802, scheduled after `push ebx` (0x004bb801).
- 0x00559c40 reached 100% only under rw9044. The best ddk form scores 76.3%.
- 0x0055ded0 and 0x00568d20 are byte-identical under both compilers. The sources record rw9044 (the object's compiler).

## 2. Per wall

| RVA | calls | before | now | route / table | lever |
|---|---|---|---|---|---|
| 0x0055ded0 | 60 | 98.4% ddk, ADMITTED EQUIV [SIB] | **100% BYTE-IDENTICAL**, relocheck OK 2/0 | C4 by match (promotion TSV). The ADMITTED.tsv line is kept, see 3 | loop over a 12-byte struct array with an `unsigned short` index: the field-0 store then gets the original's tree `[eax+edx-0xc]` (0x0055df3d). New spelling, not among the 20 tried before |
| 0x004bb7a0 | 35 | 99.6% ddk, PROVISIONAL | **100% BYTE-IDENTICAL** (rw9044), relocheck OK 11/0 | C4 by match | `// TOOLCHAIN rw9044`, source text unchanged. Under ddk, 13 spellings (macro operand order, `int l`, decl order, `static` + address taken, the stock vendored `llex.c` whole TU) stay at 99.6%. The whole stock TU passes `read_string` in EAX (static register convention) and scores 85.0% |
| 0x00574a20 | 1 | 96.2% ddk, PROVISIONAL | 96.2%, source unchanged | PROVISIONAL, row unchanged | 18 levers, none moves it: fail-block shapes (`return DAT = 0`, void return, `r = 0` join, tail-merged returns, `?:`), `/G3..G6 /GB /O1 /Os /GS` under ddk and rw9044. The original materialises 0 in EAX and stores it (0x00574a9b `xor eax, eax`, 0x00574a9d `mov [0x007dc8d4], eax`). Ours stores the immediate |
| 0x0055bbf0 | 39 | 66.7% ddk, PROVISIONAL | 66.7%, source unchanged | PROVISIONAL, row unchanged | 32-way operand-order sweep over the quaternion multiply (real product, dot argument order, cross, both IncrementScaled). Every combination compiles to the same code under both ddk and rw9044 (62.7%): this compiler orders fmul operands without regard to source order. The local `t` is always loaded first, while the original loads `f->q` first (0x0055bc1e). An `__inline` function was not expanded (41.3%). Two point-transform forms reach 65.1% |
| 0x00559c40 | 36 | 66.1% ddk, PROVISIONAL | **100% BYTE-IDENTICAL** (rw9044), relocheck OK 4/0 | C4 by match | three levers: (1) bit operations as `BIT_SET` / `BIT_CLR` expressions, so the mask is a CSE temp and lands in the dead argument slot (`mov [esp+0x34], eax` at 0x00559cc2), which takes the frame from 0x24 to 0x20; (2) the free-slot search with a separate `n` (0x00559c53..0x00559c6e); (3) the bit scan as `bit = 1; idx = i << 5; w = used[i]; while (w & bit)` (0x00559c79..0x00559c94). Under rw9044 this went 85.6 -> 91.4 -> 100 |
| 0x00567350 | 1 | 8.2% ddk, PROVISIONAL (replay IDENTICAL-FOR-600, this source) | 8.2%, source unchanged | PROVISIONAL, row unchanged | structured draft (Arena / 3-dword Buf records / CARVE macro, sizes decoded from 0x00567353..0x00567419) scores 11.9% ddk / 6.4% rw9044. Not committed: it is not a real gain, and the replay verified the current source. Draft in the raw data folder |
| 0x005676f0 | 1 | 4.0% ddk, PROVISIONAL (replay IDENTICAL-FOR-600, this source) | 4.0% (also 4.0% under rw9044), not worked | PROVISIONAL, row unchanged | out of this session's budget (1247 B) |
| 0x00568d20 | 1 | 51.4% ddk, PROVISIONAL (replay IDENTICAL-FOR-600, old source) | **100% BYTE-IDENTICAL** (rw9044 and ddk), relocheck OK 2/0 | C4 by match | typed arena (cursor at +8) and 16-byte header {buckets, nbuckets, count, entries}. The esi/edi swap left once the cursor is aligned and stored before `h` is read from it (0x00568d2c..0x00568d47) |

**Count over the 8 owned walls:**
- C4 by match: 4 (0x0055ded0, 0x004bb7a0, 0x00559c40, 0x00568d20). These are byte-matched `c4=match` rows, applied by the train.
- libid: 0. Replay-C4: 0. New ADMITTED: 0.
- PROVISIONAL unchanged: 4 (0x00574a20, 0x0055bbf0, 0x00567350, 0x005676f0).

**Not owned, left untouched:**
- 0x004acd00, 0x004a5c8a, 0x004ad03d, 0x004ad16e, 0x004b0a43 and 0x004a3a90 are CRT walls. RACE-LOAD-CRT-LIBID-BIND takes the CRT route after CRT-MATH-FINAL-FORM merges.
- 0x0055f800, 0x0055f520 and 0x0055f670 belong to FIX-0055F800-CRASH.
- 0x0055b940 and 0x004bcfc0 are already C4 in PHYS-CRT. Read-only here: 0x0055b940 is also byte-identical under rw9044. 0x004bcfc0 was not re-run.

**In-situ replay** of the new 0x0055bbf0 / 0x00559c40 sources was skipped because the console was locked: `Get-Process LogonUI`
printed PID 2224. 0x00559c40 no longer needs it, since it is C4 by match now.

**equiv.py** was not run this row. No new admission was attempted: the four walls that moved are byte-identical, and the four that did not
kept their sources, so their recorded verdicts (equiv.py 1ed7ceb1a, `verify/raceload_walls_20261201/equiv_final.txt`) stand.
No run reached the 60-minute limit.

## 3. Tables, promotions, register

- `re/promotions/RACE-LOAD-WALLS-PHYS-CRT-2.tsv`: 0x0055ded0, 0x004bb7a0, 0x00559c40, 0x00568d20, route `match`, no
  `reearn` (none was C4: hooks.csv C3, C2, C3, C3). `c4_reclass.py batch --tsv` dry run: **4 pass, 0 refused**
  (`c4_reclass_dryrun_2.txt`).
- `re/match/PROVISIONAL.tsv`: not changed. `prov_drop.py --only <8 RVAs>`: DROP 0, KEEP 7 `not-included`. The tool lists
  0x004bb7a0, 0x00559c40 and 0x00568d20 as BYTE-IDENTICAL + relocheck OK, but no exe TU includes them, so the drop rule
  does not fire. Their provisional rows go stale and can be dropped once the train applies the promotion.
  `cut -f1 | sort | uniq -d` on the committed file is empty (checked before the final commit).
- `re/match/ADMITTED.tsv`: the 0x0055ded0 line is kept. The lead allowed removal in this commit, since `--bytes` is 100% and relocheck OK.
  I kept it so the admission survives if the train refuses the promotion. Remove it after the train applies
  `RACE-LOAD-WALLS-PHYS-CRT-2.tsv`.
- `re/orchestrator/UNCERTAIN_REGISTER.md`: the RACE-LOAD-WALLS-PHYS-CRT P3 line now covers 0x0055bbf0 only. The 0x00559c40
  half is settled by the byte match. Grep of the register and `verify/provinsitu_ref1_20261121/VERDICTS.tsv` per RVA (L-189):
  lines 118 to 120 (the predecessor's) and the VERDICTS rows for 0x0055ded0, 0x00559c40, 0x0055bbf0, 0x00567350, 0x005676f0,
  0x00568d20 and 0x00574a20. Nothing there conflicts with a byte match.
- New open ledger row **RACE-LOAD-WALLS-PHYS-CRT-3** for the unfinished scope in section 4.

## 4. Unfinished scope (row RACE-LOAD-WALLS-PHYS-CRT-3)

- 0x00574a20 (96.2%): the zero stored through EAX at 0x00574a9b.
- 0x0055bbf0 (66.7%): fmul operand order (x87, never admitted), plus its in-situ replay once the console is unlocked.
- 0x00567350 (8.2%): arena carve. The structured draft is a starting point.
- 0x005676f0 (4.0%): not worked.
- Try `// TOOLCHAIN rw9044` first on every RW-Physics body: this row's three new RW-Physics matches all hold under it.

## 5. Checks run

| check | result |
|---|---|
| match.py --bytes, all 8 owned walls (final) | `match_final_2.txt`: 0x0055ded0, 0x004bb7a0, 0x00559c40, 0x00568d20 BYTE-IDENTICAL. The other four are as in section 2 |
| relocheck.py, all 8 | OK on 7. BAD on 0x00574a20, unchanged from the predecessor (instruction shift of a non-100% body) |
| match.py on scratch variants | about 120 compiles (0x0055ded0 17, 0x004bb7a0 14, 0x00574a20 18 plus a 16-run flag sweep, 0x0055bbf0 32 x 2 compilers plus 5, 0x00559c40 13, 0x00568d20 12, 0x00567350 4). Sources in `D:\MashedWT\RACE-LOAD-WALLS-PHYS-CRT-2_data\variants\` |
| c4_reclass.py batch --tsv (dry run) | 4 pass, 0 refused |
| prov_drop.py --only (dry run) | DROP 0, KEEP 7 not-included |
| VS2022 C++ compile (`/TP /DMATCH_PORT=1 /arch:IA32`) of the 4 changed sources | CXX-OK 4/4 |
| console lock check | locked (LogonUI PID 2224): replay skipped |
| equiv.py / equiv_dyn.py | not run (see section 2) |
| ddkobj check, build, selftest, game arm, Frida harness | not run (match-only row, no exe TU includes a changed source). Frida temp folders: no harness run, 0 created, 0 deleted |
| cut_join.py census | not run: the cut classes move only when the train applies the promotions (hooks.csv). Expected after apply: 0x0055ded0, 0x00559c40, 0x00568d20 move from source_not_c4 to c4_unbound, and 0x004bb7a0 joins them. The wall count stays 82 until a binder row binds them |

Raw data (not committed), `D:\MashedWT\RACE-LOAD-WALLS-PHYS-CRT-2_data\`:
- `prov_drop_full.tsv`, sha256 f83e48f1ba2e37ff50aaff702b55e620d012b6bbec844869f094f143909a9b18
- `c4_reclass_dryrun.txt`, copied to `c4_reclass_dryrun_2.txt`
- `cxx\*.log`: 0055ded0 dbbdde2a9065f5c938267ac76810afd27dbb27acf3b62cd9c161177c1cde5201, 004bb7a0
  c5d31171d38192f880f398fb16101c14d031411188837ff84aadc01439fdc4a9, 00559c40
  e132500107a52b567be3a11933e36841e7acfa3226063e72ce86981f5ca68aa3, 00568d20
  71843dfade4450d5b5e1b0f5df207ac1220a508e2e0d5241b44ce2d95e56f2f7
- `variants\`: the generators and the variant sources
