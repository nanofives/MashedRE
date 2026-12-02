not met, stop moved from 0x00563020 to 0x005c229b (libcmt _rand, the BIND-DDKCRT-ROUTE CRT wall): committed object build race.n 0, load length not measured (race anchor not reached; ref1 108); on the count-mode arm _rand is the only race-load stop left (the load completes there with race.n 2405, dn_warp 3) and the first render frame stops at RW-core missing 0x00426030; 0 diverging bodies; no ref1 compare (the load did not finish)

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

## 5. Chasing the stops (STEP 3, same session)

| arm (object build) | tree | exe sha | result |
|---|---|---|---|
| RO_ROLOADRWCA-b1 | d475023e7 (4 slot bodies bound) | 6a837fcd | stop **0x005646c0** (named raceload stop, caller 0x00564c80), race.n 0 |
| replay 0x005646c0 | | | re/match/rwps/005646c0.c 99.7% (ddk), PROVISIONAL row (RACE-LOAD-WALLS-PHYS-SRC-2/3) with replay "not run": g1, g2 IDENTICAL-FOR-N 600 of 600 vs fresh c3 and vs c4 (0 allowed blocks; c4 vs c3 IDENTICAL), executed 60 to the anchor / 12127, install 1 / 0 failed. Bound PROVISIONAL (P4); its PROVISIONAL line's replay column filled in place (one row per RVA). EQUIV-ADMIT-005646C0 (open text row, admission only) is untouched |
| RO_ROLOADRWCA-b2 | 8b06c5d2a (+0x005646c0) | (rebuilt) | stop **0x005c229b** (libcmt rand.obj `_rand`, the raceload stop_reason of BIND-DDKCRT-ROUTE: needs `__getptd`, no DDK-CRT route), race.n 0. **Not this row's** (lead's brief) |
| RO_ROLOADRWCCA-k1 (count mode, mapping only: every named stop logs its first call and returns 0) | 8b06c5d2a | | race-load stops: 0x005c229b (_rand), then **0x00565260** (caller 0x0055ab30); then `0x00426e10: matched course load returned`, `0x0040d270: matched body returned: DAT_0063ba8c = 1`, race anchor at tick 300; meta race.n 2405, dn_warp 3; then `[RWC_CORE] STOP: rva 0x00426030` (first render frame, MASHED_OT_RENDERFRAME off), exit 0x52570007 |
| replay 0x00565260 | | | re/match/rwps/00565260.c 29.5% (ddk), PROVISIONAL row with replay "not run", no owner (RACE-LOAD-WALLS-PHYS-CRT-3 lists other RVAs): h1, h2 IDENTICAL-FOR-N 600 of 600 vs fresh c5 and vs c6 (0 allowed blocks; c6 vs c5 IDENTICAL), executed 24 to the anchor / 12099, install 1 / 0 failed. Under 50%, so L-168 applies unless there is replay evidence: this replay is that evidence. Bound PROVISIONAL (P4), replay column filled in place. raceframe reuses the body (stop 117 -> 116) |
| RO_ROLOADRWCA-b3 | 86dfdf4c9 (final) | 8022d24d | stop **0x005c229b** (_rand), race.n 0, race.reached false, warp n 2402 tick 300 |
| RO_ROLOADRWCCA-k2 (count mode) | 86dfdf4c9 | 8022d24d | race-load stops: **0x005c229b only**; load completes, race anchor tick 300, race.n 2405, dn_warp 3; then the 0x00426030 render-frame stop |

The count-mode race.n 2405 / dn_warp 3 is a mapping number (stops return 0), the same as run 58's m6
(verify/fix0055f800_20261201/RESULT_FIX-0055F800-CRASH-2.md 2.2), not the decision-B measurement: the committed default arm stops at
_rand. The first replay-oracle compare on ref1 was not run: no arm on the committed default knobs reaches the anchor, and the
count arm exits at the first render frame (ticks 300, phase 1 only), so it has no race ticks to compare.

## 6. Wall table (table-slot targets counted as walls)

58 distinct slot targets (section 1). Served on the race-load path after this row: all 7 class A (0x00563020, 0x0055c890, 0x0055c580
bound here; 0x0055cbf0, 0x00563090 by BINDPASS-59; 0x0052daf0 reuse; 0x00551d30 the lifted RW-core body through RWC_FIX, which the
count arm passes with no stop) plus 0x0055cd40 (class B, bound here). **Walls left: 50** = 11 class B (row RACE-TICK-SLOT-WALLS-60,
1998 B) + 39 class C (0 calls on ref1, 11356 B, named stops, no source work). Race-load walls among the table slots: **0**.
Race-load stop beyond the slots: 0x005c229b (CRT, BIND-DDKCRT-ROUTE).

## 7. Checks

| check | result |
|---|---|
| mashed_lock.py status before every build, selftest and arm | free, except the census arm s1 (queued inside mashed_lock behind the drain-3 PRIORITY-HOLD, started after it) |
| test-slot --status / C: free before builds | printed; C: 157-163 GB free; D: 599 GB |
| binder selftest --applied | **PASS** every profile on the final tree (stop563020/binder_selftest_applied.txt: raceload bind 367 reuse 171 stop 43; raceframe 269 / 167 / 116; bulk 97 / 227 / 175, 86 moved lines all named; audio, renderframe, gates IDENTICAL; 1 pending promotion applied on the copy). The run after the 0x005646c0 bind first gave FAIL 4 (bulk plan moved 0x005646c0 stop -> reuse, unnamed); fixed by `write --profile bulk` and two moved.tsv lines (diff: `+005646c0 ... stop -> reuse` and the superseding totals line), then PASS |
| VS2022 build (final tree) | Build OK (exe 513c6760) |
| knob boot kb2 (VS2022, ROAUDINIT knobs, root with mashed_image.bin) | WinMain 0x00492370 returned 0 after 600 frames, Present 0x00000000 (kb1 on the bind tree: same) |
| object build + ddkobj check (final tree) | Build OK (exe 8022d24d); IDENTICAL 2523/2650 (head 2521/2648: +2 = 0x0055c580, 0x0055cd40 substituted as DDK objects), DIFFERENT 89, list identical to the merged head's (BINDPASS-59 branch_different.txt, sorted diff empty): 0 newly DIFFERENT; not-in-map 38; refusals 17 (as head); dual body 33 (as head) |
| listed unit -> 100% neighbour that fell back to VS2022 | none |
| match.py --bytes on every source this row's binds include | 0x00563020 94.1%; 0x0055c890 91.3%; 0x0055c580 BYTE-IDENTICAL; 0x0055cd40 BYTE-IDENTICAL; 0x005646c0 99.7% (16 bytes); 0x00565260 29.5% |
| relocheck.py | 0x0055c580 OK, 0x0055cd40 OK; 0x00563020 / 0x0055c890 BAD by offset shift [UNCERTAIN, register line] |
| match vs replay-C4 (RULE 9) | newly bound: 2 by byte match (0x0055c580 via re/promotions/RACE-LOAD-STOP-00563020.tsv, c4_reclass batch dry run PASS; 0x0055cd40 C4 on the head), 0 replay-C4, 4 PROVISIONAL (0x00563020, 0x0055c890, 0x005646c0, 0x00565260; never C4 by that status) |
| PROVISIONAL.tsv one row per RVA | `git show HEAD:re/match/PROVISIONAL.tsv`, `cut -f1`, `sort`, `uniq -d` prints nothing |
| equiv.py (merged, d1a827e7d) | 0x00563020 NOT-PROVEN x87-region; 0x0055c890 NOT-PROVEN x87-region (both PROVISIONAL, P4 on replay) |
| immediate stop-and-report | not triggered on the decision-B arms (b1, b2, b3: race.n 0, no anchor); no D3D 0x8876086C |
| frida-<hash> folders in %LOCALAPPDATA%\Temp | 0 before the first harness run, 0 after the last; deleted 0 |
| Ghidra | read-only pool slot Mashed_pool11 (MCP). A failed first open left Mashed_pool10's lock held by the MCP server process (`release 10` could not remove the busy lock~ file) |
| G-CTRL / B / 12x4 | not run (row kind; the train runs them) |

## 8. Unfinished scope

- **0x005c229b (_rand)**: the stop of record, BIND-DDKCRT-ROUTE's (open). With it routed, the count arm says the load completes.
- **First render frame**: RW-core missing 0x00426030 (then run 58's list 2.2: 0x00426670, 0x00410b30, ...), after the anchor;
  renderframe / RW-core work, not raceload.
- Class B race-tick slot targets: new row **RACE-TICK-SLOT-WALLS-60** (11 targets, 1998 B).
- Class C (39 targets): named stops, no source work (lead's order).
- 0x00563020 at 94.1% (store-form residue) and 0x0055c890 at 91.3%: no match raising past the levers listed in their headers.
- First ref1 replay-oracle compare: waits for a default-knob arm that reaches the anchor.

## 9. Files

Committed: re/match/rwl06/00563020.c, re/match/rwl05/0055c580.c, re/match/rwl05/0055c890.c; hooks.csv / CHANGELOG.md (3 C1 rows by
c1_add.py); re/console/pc_funcs.csv (+3); re/match/PROVISIONAL.tsv (+2 rows, 2 replay columns filled); re/promotions/RACE-LOAD-STOP-00563020.tsv;
re/tools/bind/state/raceload/{rules.tsv,roots.txt,plan.json,newfiles.txt}, state/raceframe/plan.json, state/bulk/{plan.json,moved.tsv};
generated Match/PortTop_* wrappers / stops / BulkRefs, exe_sources.rsp, dual_copy_allowlist.txt (+2), Compat/PortTopCodePtrImage.inc,
re/tools/image/CODEPTR_IMAGE.tsv, verify/porttop_20261108/BINDINGS.tsv (4 added, 2 updated, all this row's RVAs); this RESULT,
run_arm_563020.py, stop563020/{wall_table_step1.tsv, wall_table_classes.tsv, slot_census.py, classify_census.py, binder_selftest_applied.txt,
RAW_SHA256.txt}; re/orchestrator/UNCERTAIN_REGISTER.md (+1). Live files: log/orch/DECISIONS.md (4 "auto, class P4" lines), ledger row
RACE-TICK-SLOT-WALLS-60. Raw data: `D:\MashedWT\RACE-LOAD-STOP-00563020_data` (SHA-256 of 42 files in stop563020/RAW_SHA256.txt), root
`D:\MashedWT\RACE-LOAD-STOP-00563020_root`.
