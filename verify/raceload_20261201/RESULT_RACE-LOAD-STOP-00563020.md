(first line pending: decision-B line written at the end of the row)

# RESULT RACE-LOAD-STOP-00563020 (run 59, G1, race-path row)

Worker claude-opus-5-5 high on PFB. Branch `orch/RACE-LOAD-STOP-00563020` from orch/integration 60ec99fee (contains
RACE-LOAD-BINDPASS-59 bd53cf58b, merged by drain 3). Worktree `.worktrees\RACE-LOAD-STOP-00563020`.

## 1. STEP 1: static wall table (Ghidra pool slot Mashed_pool11, MASHED.exe, read only)

Method. Tables read from .rdata: 0x005e5330 (+0x08 = 3) and 0x005e4fd8 (+0x08 = 5) each hold 10 code pointers at +0x0c..+0x30
(+0x0c = 0x004d8560 in both, bound as UtilReturnOne4d8560). Trap rows: `re/tools/image/CODEPTR_IMAGE.tsv` bind = trap (972 rows).
Caller scan: every instruction of the 527 bind/reuse RVAs of `re/tools/bind/state/raceload/plan.json` (head e5330eb40), its
references and scalar operands in .rdata/.data; a trap slot counts when a bound function references the slot itself or the
nearest code-referenced address at or below it within 0x40 (the table base). Indirect `[reg+off]` slot reads are not visible
statically (0x0055bbf0 reads 0x005e5344 through the object's table pointer). 60 slots, 7 tables. Size = flow-walk extent from
the target (Ghidra has no function at most targets). hooks.csv column = confidence + status. Raw:
`D:\MashedWT\RACE-LOAD-STOP-00563020_data\wall_table.tsv`, `trap_bound_readers.tsv`, `target_extent.tsv`.
0x00563090 and 0x0055cbf0 are bound on the merged head through BINDPASS-59 (`CP_IMG_FIX` 0x005e5348 / 0x005e4ff0); 0x0052daf0
is reused (plan `reuse`).

| slot | target | size B | hooks.csv | source | PROVISIONAL % | raceload plan (head e5330eb40) | table-base readers (bound) |
|---|---|---|---|---|---|---|---|
| 0x005d8a74 | 0x004bfeb0 | 34 | C4 mapped | none | - | not in plan | 004c0510 (base 005d8a70) |
| 0x005d8a7c | 0x004bfee0 | 40 | C4 mapped | none | - | not in plan | 004c0510 (base 005d8a70) |
| 0x005d8a84 | 0x004bff10 | 40 | C4 mapped | none | - | not in plan | 004c0510 (base 005d8a70) |
| 0x005d8a8c | 0x004bff40 | 42 | C4 mapped | none | - | not in plan | 004c0510 (base 005d8a70) |
| 0x005d8a94 | 0x004bff70 | 43 | C4 mapped | none | - | not in plan | 004c0510 (base 005d8a70) |
| 0x005d8a9c | 0x004bffa0 | 43 | C4 mapped | none | - | not in plan | 004c0510 (base 005d8a70) |
| 0x005d8aa4 | 0x004bffd0 | 42 | C4 mapped | none | - | not in plan | 004c0510 (base 005d8a70) |
| 0x005d8aac | 0x004c0000 | 67 | C4 mapped | none | - | not in plan | 004c0510 (base 005d8a70) |
| 0x005e4f58 | 0x0055c560 | 25 | none | none | - | not in plan | 0055c540 (base 005e4f50) |
| 0x005e4f5c | 0x0055c580 | 70 | none | none | - | not in plan | 0055c540 (base 005e4f50) |
| 0x005e4f60 | 0x0055c5d0 | 156 | none | none | - | not in plan | 0055c540 (base 005e4f50) |
| 0x005e4f64 | 0x0055c670 | 15 | none | none | - | not in plan | 0055c540 (base 005e4f50) |
| 0x005e4f68 | 0x0055c680 | 60 | none | none | - | not in plan | 0055c540 (base 005e4f50) |
| 0x005e4f70 | 0x0055c6c0 | 26 | none | none | - | not in plan | 0055c540 (base 005e4f50) |
| 0x005e4f74 | 0x0057b9a0 | 7 | none | none | - | not in plan | 0055c540 (base 005e4f50) |
| 0x005e4f78 | 0x0055c6e0 | 294 | none | none | - | not in plan | 0055c540 (base 005e4f50) |
| 0x005e4fe8 | 0x0055c840 | 71 | none | none | - | not in plan | 0055c810 (base 005e4fe0) |
| 0x005e4fec | 0x0055c890 | 850 | none | none | - | not in plan | 0055c810 (base 005e4fe0) |
| 0x005e4ff0 | 0x0055cbf0 | 335 | C1 mapped | re/match/rwl05/0055cbf0.c | 55.3 provisional | not in plan | 0055c810 (base 005e4fe0) |
| 0x005e4ff4 | 0x0055cd40 | 130 | C4 impl | re/match/rwl05/0055cd40.c | - | not in plan | 0055c810 (base 005e4fe0) |
| 0x005e4ff8 | 0x0055cdd0 | 977 | none | none | - | not in plan | 0055c810 (base 005e4fe0) |
| 0x005e4ffc | 0x0055d1b0 | 191 | none | none | - | not in plan | 0055c810 (base 005e4fe0) |
| 0x005e5000 | 0x0055d2e0 | 65 | none | none | - | not in plan | 0055c810 (base 005e4fe0) |
| 0x005e5004 | 0x0055d270 | 106 | none | none | - | not in plan | 0055c810 (base 005e4fe0) |
| 0x005e5008 | 0x0055d330 | 2354 | none | none | - | not in plan | 0055c810 (base 005e4fe0) |
| 0x005e51d0 | 0x0055e470 | 47 | none | none | - | not in plan | 0055e440 (base 005e51c8) |
| 0x005e51d4 | 0x0055e4a0 | 107 | none | none | - | not in plan | 0055e440 (base 005e51c8) |
| 0x005e51d8 | 0x0055e510 | 406 | none | none | - | not in plan | 0055e440 (base 005e51c8) |
| 0x005e51dc | 0x0055e6b0 | 305 | none | none | - | not in plan | 0055e440 (base 005e51c8) |
| 0x005e51e0 | 0x0055e7f0 | 915 | none | none | - | not in plan | 0055e440 (base 005e51c8) |
| 0x005e51e8 | 0x0055ebc0 | 86 | none | none | - | not in plan | 0055e440 (base 005e51c8) |
| 0x005e51ec | 0x0055eb90 | 33 | none | none | - | not in plan | 0055e440 (base 005e51c8) |
| 0x005e51f0 | 0x0055ec20 | 2095 | none | none | - | not in plan | 0055e440 (base 005e51c8) |
| 0x005e52ac | 0x00562640 | 17 | none | none | - | not in plan | 00562600 (base 005e52a8) |
| 0x005e52b0 | 0x00562660 | 270 | C2 mapped | re/match/rwl05/00562660.c | - | not in plan | 00562600 (base 005e52a8) |
| 0x005e52b4 | 0x00562770 | 299 | none | none | - | not in plan | 00562600 (base 005e52a8) |
| 0x005e52b8 | 0x005628a0 | 353 | none | none | - | not in plan | 00562600 (base 005e52a8) |
| 0x005e52bc | 0x00562a10 | 5 | none | none | - | not in plan | 00562600 (base 005e52a8) |
| 0x005e52c8 | 0x00562a60 | 81 | none | none | - | not in plan | 00562600 (base 005e52a8) |
| 0x005e52cc | 0x00562a20 | 56 | none | none | - | not in plan | 00562600 (base 005e52a8) |
| 0x005e5340 | 0x00563000 | 28 | none | none | - | not in plan | 00562fd0 (base 005e5338) |
| 0x005e5344 | 0x00563020 | 107 | none | none | - | not in plan | 00562fd0 (base 005e5338) |
| 0x005e5348 | 0x00563090 | 169 | C1 mapped | re/match/rwl06/00563090.c | 53.3 provisional | not in plan | 00562fd0 (base 005e5338) |
| 0x005e534c | 0x00563140 | 62 | none | none | - | not in plan | 00562fd0 (base 005e5338) |
| 0x005e5350 | 0x00563180 | 226 | none | none | - | not in plan | 00562fd0 (base 005e5338) |
| 0x005e5354 | 0x00563270 | 33 | none | none | - | not in plan | 00562fd0 (base 005e5338) |
| 0x005e5358 | 0x005632a0 | 38 | none | none | - | not in plan | 00562fd0 (base 005e5338) |
| 0x005e535c | 0x0057b9a0 | 7 | none | none | - | not in plan | 00562fd0 (base 005e5338) |
| 0x005e5360 | 0x005632d0 | 1338 | none | none | - | not in plan | 00562fd0 (base 005e5338) |
| 0x005e5e5c | 0x0057c1d0 | 50 | none | none | - | not in plan | 0057c1b0 (base 005e5e50) |
| 0x005e5e74 | 0x0057b9a0 | 7 | none | none | - | not in plan | 0057c1b0 (base 005e5e50) |
| 0x005f349c | 0x00448940 | 880 | C4 impl | re/match/s08/00448940.c | - | not in plan | 0041e870 (base 005f3488) |
| 0x005f34a0 | 0x00448ef0 | 97 | C4 unmapped | re/match/s08/00448ef0.c | - | not in plan | 0041e870 (base 005f3488) |
| 0x005f34a4 | 0x00449030 | 150 | none | none | - | not in plan | 0041e870 (base 005f3488) |
| 0x005f34a8 | 0x00449010 | 21 | none | none | - | not in plan | 0041e870 (base 005f3488) |
| 0x005f34ac | 0x004492b0 | 379 | C4 mapped | re/match/s08/004492b0.c | - | not in plan | 0041e870 (base 005f3488) |
| 0x005f34b0 | 0x004490d0 | 262 | none | none | - | not in plan | 0041e870 (base 005f3488) |
| 0x00623e08 | 0x00551d30 | 11 | none | none | - provisional | not in plan | 0042a740,00479330,005518f0 (base 00623df0) |
| 0x00623e14 | 0x0052dda0 | 17 | none | none | - provisional | not in plan | 0042a740,00479330,005518f0 (base 00623df0) |
| 0x00623e18 | 0x0052daf0 | 492 | C2 mapped | re/match/rwl03/0052daf0.c | 42.5 provisional | reuse | 0042a740,00479330,005518f0 (base 00623df0) |

## 2. Census classes (lead's work order, 2026-12-01 22:5x)

Inputs: the T2 race-tick census (`verify/census_20261116/census_T2-RACETICK-CENSUS.tsv`, 1731 race-tick functions, counter lists
`D:\MashedWT\T2-RACEPATH-CENSUS_data\count_list8.txt` / `count_list_r.txt`) answers 13 of the 58 distinct targets (the others have
no pc_funcs row, so no counter). For those 45, one count-mode census arm on the original: `s1` (`stop563020/slot_census.py`, the
racepiz cut_census recipe, ref1 argv, root `D:\MashedWT\RACE-LOAD-STOP-00563020_root` with MASHED.exe b9977dab = ref1,
mashed_image.bin 81cc7775), 45 counters, install 45 sites / 0 failed, race anchor N 3633, dn_warp 108 (ref1 108), 600 ticks, rc 0.
Patch-window check before the arm: no reference into the first 5 bytes of any target (Ghidra). Classes: A = calls between the warp
and the race anchor (race load), B = calls only after the anchor, C = 0 calls on the arm. 0 targets unknown.

| class | distinct targets | bytes |
|---|---|---|
| A | 7 (unbound: 0x00563020 107, 0x0055c580 70, 0x0055c890 850, 0x00551d30 11; bound: 0x0055cbf0, 0x00563090, 0x0052daf0) | 2034 |
| B | 12 | 2128 |
| C | 39 | 11356 |

0x00551d30 (slot 0x00623e08) already runs on the arm as the lifted RW-core body `RWC_FIX(0x00623e08, RwCoreLift_00551d30, 0x00551d30)`
(RwCore_DataSeed.inc:214, PROVISIONAL L-137 scaffolding), so it needs no new source unless the arm stops there.

| slot | target | size B | T2 census first phase / calls | arm s1 before warp / to anchor / total | class |
|---|---|---|---|---|---|
| 0x005d8a74 | 0x004bfeb0 | 34 | - / - | - / - / - | C |
| 0x005d8a7c | 0x004bfee0 | 40 | - / - | - / - / - | C |
| 0x005d8a84 | 0x004bff10 | 40 | - / - | - / - / - | C |
| 0x005d8a8c | 0x004bff40 | 42 | - / - | - / - / - | C |
| 0x005d8a94 | 0x004bff70 | 43 | - / - | - / - / - | C |
| 0x005d8a9c | 0x004bffa0 | 43 | - / - | - / - / - | C |
| 0x005d8aa4 | 0x004bffd0 | 42 | - / - | - / - / - | C |
| 0x005d8aac | 0x004c0000 | 67 | - / - | 0 / 0 / 0 | C |
| 0x005e4f58 | 0x0055c560 | 25 | - / - | 0 / 0 / 0 | C |
| 0x005e4f5c | 0x0055c580 | 70 | - / - | 0 / 24 / 24 | A |
| 0x005e4f60 | 0x0055c5d0 | 156 | - / - | 0 / 0 / 978 | B |
| 0x005e4f64 | 0x0055c670 | 15 | - / - | 0 / 0 / 0 | C |
| 0x005e4f68 | 0x0055c680 | 60 | - / - | 0 / 0 / 175 | B |
| 0x005e4f70 | 0x0055c6c0 | 26 | - / - | 0 / 0 / 731 | B |
| 0x005e4f74 | 0x0057b9a0 | 7 | - / - | 0 / 0 / 0 | C |
| 0x005e4f78 | 0x0055c6e0 | 294 | - / - | 0 / 0 / 0 | C |
| 0x005e4fe8 | 0x0055c840 | 71 | - / - | 0 / 0 / 7500 | B |
| 0x005e4fec | 0x0055c890 | 850 | - / - | 0 / 13 / 14 | A |
| 0x005e4ff0 | 0x0055cbf0 | 335 | - / - | 0 / 57 / 11149 | A |
| 0x005e4ff4 | 0x0055cd40 | 130 | race-tick / 468 | - / - / - | B |
| 0x005e4ff8 | 0x0055cdd0 | 977 | - / - | 0 / 0 / 1087 | B |
| 0x005e4ffc | 0x0055d1b0 | 191 | - / - | 0 / 0 / 2472 | B |
| 0x005e5000 | 0x0055d2e0 | 65 | - / - | 0 / 0 / 23609 | B |
| 0x005e5004 | 0x0055d270 | 106 | - / - | 0 / 0 / 0 | C |
| 0x005e5008 | 0x0055d330 | 2354 | - / - | 0 / 0 / 0 | C |
| 0x005e51d0 | 0x0055e470 | 47 | - / - | 0 / 0 / 0 | C |
| 0x005e51d4 | 0x0055e4a0 | 107 | - / - | 0 / 0 / 0 | C |
| 0x005e51d8 | 0x0055e510 | 406 | - / - | 0 / 0 / 0 | C |
| 0x005e51dc | 0x0055e6b0 | 305 | - / - | 0 / 0 / 0 | C |
| 0x005e51e0 | 0x0055e7f0 | 915 | - / - | 0 / 0 / 0 | C |
| 0x005e51e8 | 0x0055ebc0 | 86 | - / - | 0 / 0 / 0 | C |
| 0x005e51ec | 0x0055eb90 | 33 | - / - | 0 / 0 / 0 | C |
| 0x005e51f0 | 0x0055ec20 | 2095 | - / - | 0 / 0 / 0 | C |
| 0x005e52ac | 0x00562640 | 17 | - / - | 0 / 0 / 0 | C |
| 0x005e52b0 | 0x00562660 | 270 | - / - | - / - / - | C |
| 0x005e52b4 | 0x00562770 | 299 | - / - | 0 / 0 / 0 | C |
| 0x005e52b8 | 0x005628a0 | 353 | - / - | 0 / 0 / 13403 | B |
| 0x005e52bc | 0x00562a10 | 5 | - / - | 0 / 0 / 0 | C |
| 0x005e52c8 | 0x00562a60 | 81 | - / - | 0 / 0 / 0 | C |
| 0x005e52cc | 0x00562a20 | 56 | - / - | 0 / 0 / 0 | C |
| 0x005e5340 | 0x00563000 | 28 | - / - | 0 / 0 / 4500 | B |
| 0x005e5344 | 0x00563020 | 107 | - / - | 0 / 2 / 2 | A |
| 0x005e5348 | 0x00563090 | 169 | - / - | 0 / 27 / 99 | A |
| 0x005e534c | 0x00563140 | 62 | - / - | 0 / 0 / 0 | C |
| 0x005e5350 | 0x00563180 | 226 | - / - | 0 / 0 / 0 | C |
| 0x005e5354 | 0x00563270 | 33 | - / - | 0 / 0 / 5 | B |
| 0x005e5358 | 0x005632a0 | 38 | - / - | 0 / 0 / 30 | B |
| 0x005e535c | 0x0057b9a0 | 7 | - / - | 0 / 0 / 0 | C |
| 0x005e5360 | 0x005632d0 | 1338 | - / - | 0 / 0 / 0 | C |
| 0x005e5e5c | 0x0057c1d0 | 50 | - / - | 0 / 0 / 0 | C |
| 0x005e5e74 | 0x0057b9a0 | 7 | - / - | 0 / 0 / 0 | C |
| 0x005f349c | 0x00448940 | 880 | - / - | - / - / - | C |
| 0x005f34a0 | 0x00448ef0 | 97 | - / - | - / - / - | C |
| 0x005f34a4 | 0x00449030 | 150 | - / - | 0 / 0 / 0 | C |
| 0x005f34a8 | 0x00449010 | 21 | - / - | 0 / 0 / 0 | C |
| 0x005f34ac | 0x004492b0 | 379 | - / - | - / - / - | C |
| 0x005f34b0 | 0x004490d0 | 262 | - / - | 0 / 0 / 0 | C |
| 0x00623e08 | 0x00551d30 | 11 | - / - | 0 / 1 / 1 | A |
| 0x00623e14 | 0x0052dda0 | 17 | - / - | 0 / 0 / 0 | C |
| 0x00623e18 | 0x0052daf0 | 492 | race-load / 5 | - / - / - | A |

## 3. Class-A sources, match, replay, bind (STEP 2)

| rva | slot | source | match.py --bytes (own TOOLCHAIN rw9044, FLAGS /O2 /Ob1 /G5) | relocheck | equiv.py (d1a827e7d) | PROV-INSITU ref1 | bound as |
|---|---|---|---|---|---|---|---|
| 0x00563020 | 0x005e5344 | re/match/rwl06/00563020.c | 94.1%, 105 / 107 B, 27 differing | BAD by offset shift only (checked 5; the 2 flagged constants sit after the 2-byte length change; values equal the original's set) | NOT-PROVEN x87-region (fst vs fld st(0)) | a1, a2 IDENTICAL-FOR-N 600 of 600 vs c1 and vs c2 (0 allowed blocks); executed 2 to the anchor / 2 total; install 1 / 0 failed | PROVISIONAL (P4) |
| 0x0055c890 | 0x005e4fec | re/match/rwl05/0055c890.c | 91.3%, 840 / 850 B, 477 differing | BAD by offset shift only (checked 35, every flagged constant is in the original's set) | NOT-PROVEN x87-region (commutative operand order) | b1, b2 IDENTICAL-FOR-N 600 of 600 vs c1 and vs c2 (0 allowed blocks); executed 13 to the anchor / 14 total; install 1 / 0 failed | PROVISIONAL (P4) |
| 0x0055c580 | 0x005e4f5c | re/match/rwl05/0055c580.c | **100%, 70 B BYTE-IDENTICAL** | OK (checked 2) | not needed | not run (byte match) | match: re/promotions/RACE-LOAD-STOP-00563020.tsv (c4_reclass batch dry run PASS) |
| 0x0055cd40 | 0x005e4ff4 | re/match/rwl05/0055cd40.c (existing) | **100%** BYTE-IDENTICAL | OK (checked 9) | not needed | not run (C4 match; class B, not called in the load) | match (C4 on the head) |

- 0x00563020: cylinder-like body (+0x40, +0x4c): a[0] = a[1] = h*h*0x3daaaaab + m*m*0.25, a[2] = m*m*0.5, a[3..5] = 0, a[6] = 1.0,
  b[0..2] = 0, returns h*m*m*0x40490fdb, h = (r + m*0x3f2bbadc)*2. Residue: the original stores a[0] with `fld st(0); fstp` where cl
  emits `fst` (0x00563064..0x00563068), same stored value; chained, named float / double / long double temp, CSE, comma, restrict and
  pointer forms all stay at 94.1%.
- 0x0055c890: box body (+0x40 / +0x44 / +0x48 / +0x4c), volume in st0 to the ret. Written from the listing: the decompiler (transient
  function in the read-only MCP session, rolled back) prints void and prints 0x005ccac0 * m * m left-deep, where the listing multiplies
  0x005ccac0 by m*m (0x0055c996..0x0055c9a4). Residue: commutative operand order and scheduling only.
- Controls: c1, c2 (no body, same boot window 22:43-22:47); c2 vs c1 IDENTICAL-FOR-N 600 of 600, 0 allowed blocks. Replay root
  `D:\MashedWT\RACE-LOAD-STOP-00563020_root` (MASHED.exe b9977dab = ref1, mashed_re_dev.asi 906f8601, mashed_image.bin 81cc7775);
  launcher `verify/raceload_20261201/run_arm_563020.py` (copy of the 00574920 one, own root / data / lock label).
- Bind: `prov_bind` lines + roots for 0x00563020 / 0x0055c890, roots for 0x0055c580 / 0x0055cd40 (raceload profile, this row's RVAs).
  `porttop_bind write --profile raceload` bind 361 -> 365, reuse 171, stop 45; `externs` 0; `sync` rsp +4, allowlist +0; `refs` 140
  caller-less bound bodies (the four slot bodies among them); `prune` dry 0. **RULE 14:** `bindings` ran only as
  `bindings --profile raceload --rva 00563020 0055c580 0055c890 0055cd40`: updated 0, added 4, no other row changed. Then
  `re/tools/image/codeptr_image.py --write`: 126 -> 130 CP_IMG_FIX (0x005e5344, 0x005e4fec, 0x005e4f5c, 0x005e4ff4).
- Trackers: three C1 rows by `re/tools/c1_add.py` (0x00563020, 0x0055c580, 0x0055c890); pc_funcs.csv +3 rows (extents from the
  listing); PROVISIONAL.tsv +2 rows (new RVAs, no existing line), `cut -f1 | sort | uniq -d` prints nothing.

## 4. STEP 3: RO_ROLOADRWCA on the committed object build (b1)

Tree d475023e7 (bind commit) + RESULT text only. Object build `mashed_re_ddk.exe` sha 6a837fcd (copy in the data folder). Stack
`verify/savelink_20261023/stacks/ROLOADRWCA.txt` (ROAUDINIT knobs: MASHED_OT_AUDIOINIT, _AUDIOTHREAD_STANDIN, MASHED_ORIG_TOP_RWMOD,
MASHED_OT_CODEPTR, plus MASHED_ORIG_TOP, MASHED_OT_RACELOAD, MASHED_RWC_CORE, the replay trace), absolute A4_EXE, root
`D:\MashedWT\RACE-LOAD-STOP-00563020_root`, test-slot outside, mashed_lock inside.

| item | result |
|---|---|
| exit | 5654208 = **0x005646C0**: `[ORIG_TOP] rva 0x005646C0: race-load stop (PORT-OT-RACE), call 1, callers 0x00564c80, return 0005CAF5, exits` (generated `PortTop_RLStop_005646c0`, Match/PortTop_RaceLoadStops.cpp:169) |
| 0x00563020 | passed: no AV at 0x00563020 (the BINDPASS-59 arm's `[RWC_CORE] AV at 00563020`), the slot now holds `PortTop_Bound_00563020` |
| meta.json | warp n 2402 tick 300; `race.n` 0, `race.reached` false; ticks 300 (phase 1 only); selftest 16647 checks, 0 fails |
| load length (`race.dn_warp`) | **not measured**: the race anchor is not reached (ref1 108). The "3" in earlier RESULTs is the run-52 stand-in checkpoint (verify/ro_20261116/RESULT_PORT-OT-RACE.md:162), not this arm |
| immediate-stop conditions | none: race.n 0, no race anchor, no D3D 0x8876086C (kb1 Present 0x00000000) |
