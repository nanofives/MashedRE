Not met (partial): per-instruction diffs for the bodies under 90% not delivered (needs match.py on a C: worktree), ddkobj column from ca483c4af not the head. Verdict: 48 c4=frida-replay bodies are bound on raceload / raceframe and none of them is a byte match (best 98.9%, 26 under 90%, 40 DIFFERENT in ddkobj, 47 executed on ref1); proposed first three to raise: 0x00564310 (20.6%, 48,983 ref1 calls), 0x00420870 (72.1%, 10,876), 0x00425ca0 (86.5%, 21,752).

# RESULT AUDIT-REPLAY-C4-ON-RACE-PATH (run 61, evidence row, text-only)

Branch `orch/AUDIT-REPLAY-C4-ON-RACE-PATH` from 5d850fb38, worktree `D:\MashedWT\AUDIT-REPLAY-C4-ON-RACE-PATH`, worker claude-sonnet-5-5 medium on claude2.
No build, no match.py, no relocheck, no game arm, no harness run. Every number below is read from a file committed at **5d850fb38**
(path given per number; rule 30). Machine-readable twin: `verify/raceload_20261202/audit_replay/audit_replay.tsv` (80 bound rows + 26 reuse rows).

## 1. Universe and counts

Universe: every RVA that `re/tools/bind/state/{raceload,raceframe}/plan.json` binds (`bind`) with class `replay`, `provisional` or `admitted`,
plus `reuse` rows whose RVA carries `c4=frida-replay` in hooks.csv or a `provisional` row in re/match/PROVISIONAL.tsv (all @ 5d850fb38).

| set | count |
|---|---|
| bound by `bind` (this table's ordered rows) | 80 |
| of those: c4=frida-replay in hooks.csv | 48 (38 replay only, 7 also in PROVISIONAL.tsv, 3 also in ADMITTED.tsv) |
| of those: PROVISIONAL only (no c4 label) | 30 |
| of those: ADMITTED only (EQUIV, not C4) | 2 (0x00487180, 0x00484de0) |
| c4=frida-replay bound bodies at 100% | 0 (range 8.0 to 98.9) |
| c4=frida-replay under 90% | 26 |
| c4=frida-replay with ddkobj DIFFERENT | 40 of 48 (the other 8 are in PROVISIONAL.tsv, so ddkobj skips them as `skip:provisional`, or not in the DIFFERENT list) |
| PROVISIONAL only under 90% | 23 of 30 |
| executed on ref1 (race-load or race-tick calls > 0) | 77 of 80 (0x004b6640 N; 0x0048a4e0 and 0x00484de0 not measured) |
| bound by `reuse` (existing exe body, listed apart) | 26 |
| excluded: PROVISIONAL.tsv row but plan binds from a class `match` source | 33 (the g2sh / rwtb / rwta lifted RW dual bodies, no c4=frida-replay, no ledger row under that source) |

Rules of the table: match percent = `best_pct` of re/match/PROVISIONAL.tsv when the RVA has a row and the same source, else `best_pct` of
re/analysis/match_ledger.tsv, else `link_pct` of verify/provinsitu_ref1_20261121/PROMOTIONS.tsv. These are match.py instruction percents, not byte matches.

## 2. Proposed order (raise to a byte match)

Rule (my own heuristic, [UNCERTAIN] as a ranking, see section 6): tier 1 = c4=frida-replay, under 90%, executed on ref1 (a C4 label on a body that is not a match, the
0x00564310 failure shape); tier 2 = PROVISIONAL under 90% and executed on ref1; tier 3 = executed on ref1, 90% and over; tier 4 = not executed on ref1 or not measured.
Inside a tier: descending exposure = ref1 calls x (100 - percent) / 100. Orders 1-26 are tier 1, 27-49 tier 2, 50-77 tier 3 (near misses, the cheapest, batchable at any point), 78-80 tier 4.

ref1 calls = census race-load + race-tick calls (verify/census_20261116/census_T2-RACETICK-CENSUS.tsv, original on the ref1 argv, 600 ticks), or, for the two .rdata slot
targets, arm `s1` of verify/raceload_20261201/stop563020/wall_table_classes.tsv (`arm_total`).

| order | rva | route | match % | ddkobj (restack ca483c4af) | ref1 calls | profile |
|---|---|---|---|---|---|---|
| 1 | 0x00564310 | c4=frida-replay + PROV (insitu IDENTICAL-FOR-600) | 20.6 | skip:provisional | Y 48983 | RL:bind |
| 2 | 0x00420870 | c4=frida-replay | 72.1 | DIFFERENT | Y 10876 | RF:bind |
| 3 | 0x00425ca0 | c4=frida-replay | 86.5 | DIFFERENT | Y 21752 | RF:bind |
| 4 | 0x00490500 | c4=frida-replay | 56.0 | DIFFERENT | Y 5438 | RF:bind |
| 5 | 0x00485ef0 | c4=frida-replay | 19.8 | DIFFERENT | Y 2719 | RF:bind |
| 6 | 0x0040c690 | c4=frida-replay | 80.5 | DIFFERENT | Y 9344 | RF:bind |
| 7 | 0x0048b7c0 | c4=frida-replay | 46.4 | DIFFERENT | Y 2719 | RF:bind |
| 8 | 0x00486830 | c4=frida-replay | 46.7 | DIFFERENT | Y 2719 | RF:bind |
| 9 | 0x00484f70 | c4=frida-replay | 68.1 | DIFFERENT | Y 2719 | RF:bind |
| 10 | 0x004212b0 | c4=frida-replay | 69.5 | DIFFERENT | Y 2719 | RF:bind |
| 11 | 0x00481a30 | c4=frida-replay + PROV (insitu: CRASH (PROV-INSITU; firs) | 69.7 | skip:provisional | Y 2719 | RF:bind |
| 12 | 0x0053e5d0 | c4=frida-replay | 59.4 | DIFFERENT | Y 1628 | RL:bind |
| 13 | 0x004252c0 | c4=frida-replay | 87.7 | DIFFERENT | Y 2719 | RF:bind |
| 14 | 0x0055b650 | c4=frida-replay | 31.6 | DIFFERENT | Y 458 | RF:bind |
| 15 | 0x004b53b0 | c4=frida-replay | 45.4 | DIFFERENT | Y 18 | RL:bind |
| 16 | 0x0046b540 | c4=frida-replay | 59.2 | DIFFERENT | Y 20 | RF:bind |
| 17 | 0x005672c0 | c4=frida-replay | 18.8 | DIFFERENT | Y 2 | RL:bind |
| 18 | 0x005749b0 | c4=frida-replay | 8.0 | DIFFERENT | Y 1 | RL:bind |
| 19 | 0x0040e590 | c4=frida-replay | 84.6 | DIFFERENT | Y 4 | RF:bind |
| 20 | 0x0045de80 | c4=frida-replay + PROV (insitu: DIVERGED@300 (verify/pro) | 43.0 | skip:provisional | Y 1 | RL:bind |
| 21 | 0x0041a400 | c4=frida-replay + PROV (insitu: not run) | 76.4 | skip:provisional | Y 2 | RL:bind |
| 22 | 0x00559560 | c4=frida-replay | 68.3 | DIFFERENT | Y 1 | RL:bind |
| 23 | 0x00424b80 | c4=frida-replay | 88.7 | DIFFERENT | Y 2 | RF:bind |
| 24 | 0x00558cb0 | c4=frida-replay + PROV (insitu: not run) | 78.4 | skip:provisional | Y 1 | RL:bind |
| 25 | 0x00478660 | c4=frida-replay + PROV (insitu: not run) | 79.1 | skip:provisional | Y 1 | RL:bind |
| 26 | 0x0040cea0 | c4=frida-replay | 82.8 | DIFFERENT | Y 1 | RL:bind |
| 27 | 0x00565260 | PROV (insitu IDENTICAL-FOR-N) | 29.5 | skip:provisional | Y 12099 | RF:reuse,RL:bind |
| 28 | 0x0055cbf0 | PROV (insitu: not run) | 55.3 | skip:provisional | Y 11149 | RL:bind |
| 29 | 0x004b6cd0 | PROV (insitu: not run) | 88.7 | skip:provisional | Y 22480 | RL:bind |
| 30 | 0x00487280 | PROV (insitu IDENTICAL-FOR-N) | 58.7 | skip:provisional | Y 276 | RF:reuse,RL:bind |
| 31 | 0x00487180 | ADMITTED | 11.7 | not in DIFFERENT list | Y 96 | RL:bind |
| 32 | 0x00563090 | PROV (insitu: not run) | 53.3 | skip:provisional | Y 99 | RL:bind |
| 33 | 0x004e9e40 | PROV (insitu: not run) | 34.1 | skip:provisional | Y 47 | RL:bind |
| 34 | 0x004b4550 | PROV (insitu: not run) | 63.3 | skip:provisional | Y 74 | RF:reuse,RL:bind |
| 35 | 0x004b4eb0 | PROV (insitu: not run) | 22.0 | skip:provisional | Y 30 | RL:bind |
| 36 | 0x004ea220 | PROV (insitu: not run) | 60.5 | skip:provisional | Y 44 | RL:bind |
| 37 | 0x004cf2b0 | PROV (insitu: not run) | 47.8 | skip:provisional | Y 28 | RL:bind |
| 38 | 0x0055bbf0 | PROV (insitu: CRASH on the old h1 sour) | 68.3 | skip:provisional | Y 40 | RL:bind |
| 39 | 0x004b6c00 | PROV (insitu: not run) | 83.1 | skip:provisional | Y 50 | RL:bind |
| 40 | 0x00551460 | PROV (insitu: not run) | 37.9 | skip:provisional | Y 5 | RL:bind |
| 41 | 0x0055f520 | PROV (insitu IDENTICAL-FOR-600) | 44.7 | skip:provisional | Y 2 | RL:bind |
| 42 | 0x004e99b0 | PROV (insitu: not run) | 69.5 | skip:provisional | Y 3 | RL:bind |
| 43 | 0x00558df0 | PROV (insitu: not run) | 49.8 | skip:provisional | Y 1 | RL:bind |
| 44 | 0x0055f670 | PROV (insitu IDENTICAL-FOR-600) | 56.0 | skip:provisional | Y 1 | RL:bind |
| 45 | 0x0055f800 | PROV (insitu: CRASH (2 of 2, PROV-INSI) | 66.8 | skip:provisional | Y 1 | RL:bind |
| 46 | 0x00574920 | PROV (insitu: NOT-WIRED (verify/provin) | 71.1 | skip:provisional | Y 1 | RL:bind |
| 47 | 0x00567350 | PROV (insitu: - (this source not repla) | 83.2 | skip:provisional | Y 1 | RL:bind |
| 48 | 0x00462950 | PROV (insitu: not run) | 88.8 | skip:provisional | Y 1 | RL:bind |
| 49 | 0x005595d0 | PROV (insitu: not run) | 89.9 | skip:provisional | Y 1 | RL:bind |
| 50 | 0x004c1b40 | c4=frida-replay | 92.7 | DIFFERENT | Y 206624 | RF:bind |
| 51 | 0x00474de0 | c4=frida-replay | 94.7 | DIFFERENT | Y 65058 | RF:bind |
| 52 | 0x00408590 | c4=frida-replay | 94.9 | DIFFERENT | Y 10663 | RF:bind |
| 53 | 0x00408610 | c4=frida-replay | 95.8 | DIFFERENT | Y 10876 | RF:bind |
| 54 | 0x0048ab70 | c4=frida-replay | 91.2 | DIFFERENT | Y 2719 | RF:bind |
| 55 | 0x00422ba0 | c4=frida-replay | 92.2 | DIFFERENT | Y 2719 | RF:bind |
| 56 | 0x0048d540 | c4=frida-replay | 90.6 | DIFFERENT | Y 2221 | RF:bind |
| 57 | 0x0048d360 | c4=frida-replay | 90.6 | DIFFERENT | Y 1500 | RF:bind |
| 58 | 0x00410d10 | c4=frida-replay | 94.9 | DIFFERENT | Y 2179 | RF:bind |
| 59 | 0x004818d0 | c4=frida-replay | 98.9 | DIFFERENT | Y 8402 | RF:bind |
| 60 | 0x0041d930 | c4=frida-replay | 97.0 | DIFFERENT | Y 2719 | RF:bind |
| 61 | 0x00411ae0 | c4=frida-replay | 97.2 | DIFFERENT | Y 2179 | RF:bind |
| 62 | 0x00429310 | ADMITTED + c4=frida-replay | 98.3 | DIFFERENT | Y 2719 | RF:bind |
| 63 | 0x005646c0 | PROV (insitu IDENTICAL-FOR-N) | 99.7 | skip:provisional | Y 12127 | RL:bind |
| 64 | 0x0047cea0 | ADMITTED + c4=frida-replay | 94.0 | DIFFERENT | Y 106 | RF:bind |
| 65 | 0x0045c030 | c4=frida-replay | 98.6 | DIFFERENT | Y 228 | RL:bind |
| 66 | 0x004864f0 | c4=frida-replay | 90.1 | DIFFERENT | Y 28 | RF:bind |
| 67 | 0x004704c0 | c4=frida-replay | 91.0 | not in DIFFERENT list | Y 16 | RF:bind |
| 68 | 0x0055c890 | PROV (insitu IDENTICAL-FOR-N) | 91.3 | skip:provisional | Y 14 | RL:bind |
| 69 | 0x00487020 | c4=frida-replay | 96.3 | DIFFERENT | Y 25 | RF:bind |
| 70 | 0x00421d20 | c4=frida-replay | 94.5 | DIFFERENT | Y 16 | RF:bind |
| 71 | 0x004e51e0 | PROV (insitu: not run) | 90.7 | skip:provisional | Y 3 | RL:bind |
| 72 | 0x0047a320 | c4=frida-replay | 95.2 | DIFFERENT | Y 4 | RL:bind |
| 73 | 0x00563020 | PROV (insitu IDENTICAL-FOR-N) | 94.1 | skip:provisional | Y 2 | RL:bind |
| 74 | 0x0047a020 | c4=frida-replay + PROV (insitu: not run) | 92.2 | skip:provisional | Y 1 | RL:bind |
| 75 | 0x005676f0 | PROV (insitu IDENTICAL-FOR-600) | 95.8 | skip:provisional | Y 1 | RL:bind |
| 76 | 0x00574a20 | PROV (insitu: NOT-WIRED (verify/provin) | 96.2 | skip:provisional | Y 1 | RL:bind |
| 77 | 0x00479330 | PROV (insitu: not run) | 97.2 | skip:provisional | Y 1 | RL:bind |
| 78 | 0x004b6640 | PROV (insitu: not run) | 60.5 | skip:provisional | N 0 | RL:bind |
| 79 | 0x0048a4e0 | ADMITTED + c4=frida-replay | 98.8 | DIFFERENT | not measured | RF:bind |
| 80 | 0x00484de0 | ADMITTED | 99.2 | DIFFERENT | not measured | RF:bind |

`profile`: RL = raceload, RF = raceframe; `bind`/`reuse` is the plan kind. ddkobj column: DIFFERENT = in the 89-unit DIFFERENT list of
verify/raceload_20261202/restack/ddkobj_summary.txt; skip:provisional = PROVISIONAL.tsv unit, ddkobj links the VS2022 body ("provisional kept VS2022 296 units", same file);
"not in DIFFERENT list" = the per-RVA BYTECHECK.tsv of that tree is not committed, so IDENTICAL cannot be told from not-in-map.

## 3. Under 90%: what differs, and does ref1 exercise it

The committed files give a differing-byte count per body (match_ledger.tsv `bytes_bad` / `bytes_n`, relocheck) and, for PROVISIONAL rows only, the first equiv difference and a diagnosis.
They do **not** give a per-instruction diff list for the 50 bound bodies under 90%: that needs a match.py run, which this row may not do. Column `differing_instructions` of the TSV carries
what exists, per RVA, and says "not recorded" nowhere because every one of the 50 has at least the byte count. Instruction-level facts that are committed:

- **0x00564310** (20.6% now, 15.4% at replay time): the replayed source declared `_DAT_005e5418` / `_DAT_005cc318` as int where the original reads floats. equiv first difference
  `fld m4[const:3ecccccc]` (ours) against `fld m4[ecx+0x10]` (original), and before the fix `fild m4[const:3f19999a]` (PROVISIONAL.tsv @ 5d850fb38, columns equiv_first_difference, diagnosis). The
  replay (IDENTICAL-FOR-600, calls_run 54,367 in verify/provinsitu_ref1_20261121/PROMOTIONS.tsv) ran the OLD source; the fixed source has "replay_after_fix: not run" and an ordered
  race-load call log IDENTICAL 564 of 564 (same row). hooks.csv still carries `c4=frida-replay`. ref1 census: race-load 202, race-tick 48,781.
- **0x00487280** (58.7%, PROVISIONAL, prov-insitu IDENTICAL-FOR-N 600 of 600, 2 of 2): new source from the listing 0x00487280..0x00487cf6. ref1 race-tick 276 calls (census_T2-RACETICK-CENSUS.tsv). ddkobj: skip:provisional.
- **0x00565260** (29.5%, PROVISIONAL, prov-insitu IDENTICAL-FOR-N 600 of 600, 2 of 2): RenderWare-Physics grid remove rewritten from the disassembly. ref1: race-load 24, race-tick 12,075. ddkobj: skip:provisional.
- **0x0055bbf0** (68.3% now, ledger still 15.9% on the old source): replay CRASH on the old h1 source (verify/provinsitu_ref1_20261121/VERDICTS.tsv), new source "not run". ref1: race-load 39, race-tick 1.
- **0x00563090** (53.3%) and **0x0055cbf0** (55.3%): equiv_dyn differs in EAX (0x00563090) and in fp state (0x0055cbf0) (verify/race-load-x87-slots_20261201/equiv_dyn_3090.tsv, equiv_dyn_cbf0.tsv); replay IDENTICAL-FOR-600 recorded in re/orchestrator/DECISIONS.md lines 262-263. ref1 (slot census arm s1): 99 and 11,149 calls, class A.
  The EAX that both leave is not read by their callers: [UNCERTAIN], already in re/orchestrator/UNCERTAIN_REGISTER.md line 130.
- **0x0045c030** (98.6%, 6 of 211 bytes): the only ddkobj-new DIFFERENT unit of the restack (verify/raceload_20261202/restack/ddkobj_vs_head.txt); equiv NOT-PROVEN `x87-region ... integer code moved across x87 instruction 27 (call 0x4c39b0): ['lea']` (verify/equivcheck_20261112/measure_final.tsv), later `EQUIV ORDER` (verify/match_20261113/xcheck_measure_head.tsv). ref1 race-tick 228.

Every one of the 47 replay-C4 bodies is executed on ref1 (race-tick counts mostly 2,719 = one call per tick of the 2,725-tick window, or a multiple), so "ref1 exercises them" is yes for all but the rows named in section 1.

## 4. Flags found while reading

1. **Replay percent differs from now (source changed after the replay):** 0x00564310 (15.4 then, 20.6 now), 0x00481a30 (63.3 then, 69.7 now), 0x00478660 (22.6 then, 79.1 now). The replay verdict (PROV_VERDICTS.tsv / PROMOTIONS.tsv) belongs to the older source. Rule 13 asks for the exact replayed source: these three need their replay re-run or their C4 label read as stale.
2. **Source path differs from the replayed one:** 0x004864f0 replayed from re/match/s14/00486370.c, bound from s14/004864f0.c; the header of 00486370.c says it holds "the real caller 0x004864f0 too" copied unchanged from 004864f0.c (verified by reading the header only, [UNCERTAIN] that the bytes are equal). 0x00487180 (ADMITTED, EQUIV) replayed from re/match/tlr/00487180.c, bound from racepath/00487180.c (ADMITTED.tsv names racepath).
3. **No replay table row at all** for three c4=frida-replay bound bodies: 0x0046b540, 0x0045de80, 0x0041a400 (not in PROMOTIONS.tsv nor PROV_VERDICTS.tsv; their hooks.csv notes cite other RESULT files). Replay source check = not done.
4. **PROVISIONAL.tsv vs match_ledger.tsv disagree** for 15 bound RVAs (examples: 0x00567350 83.2 vs 8.2, 0x005676f0 95.8 vs 4.0, 0x00574920 71.1 vs 12.5, 0x0055bbf0 68.3 vs 15.9): the ledger predates the rewritten sources. The table uses PROVISIONAL.tsv in those cases (the ledger value is in the TSV column pct_notes).
5. 7 RVAs are both `c4=frida-replay` in hooks.csv and in PROVISIONAL.tsv (0x00564310, 0x00481a30, 0x0045de80, 0x0041a400, 0x00558cb0, 0x00478660, 0x0047a020). A body cannot be both certified and provisional; the C4 label should be reviewed per RVA.
6. Not measured on ref1: 0x0048a4e0, 0x00484de0 (no census row, not a slot target), reuse rows 0x004e5020, 0x004c0c20, 0x00532a60.
7. Reuse rows (26, existing exe body, bound by `reuse`): listed apart because the linked body is a TU the plan names, not necessarily the replayed source; 11 of them have a replay-verified source that differs from the TU. Not ordered.

| rva | route | match % | ddkobj | ref1 calls |
|---|---|---|---|---|
| 0x004783f0 | c4=frida-replay | 90.8 | DIFFERENT | Y 1 |
| 0x0053d820 | c4=frida-replay + PROVISIONAL (prov-insitu: not run) | 66.7 | skip:provisional | Y 3 |
| 0x004c39b0 | c4=frida-replay + PROVISIONAL (prov-insitu: not run) | 69.9 | skip:provisional | Y 408231 |
| 0x004db3e0 | PROVISIONAL (prov-insitu: not run) | 95.2 | skip:provisional | N 0 |
| 0x004dc8a0 | c4=frida-replay + PROVISIONAL (prov-insitu: not run) | 58.3 | skip:provisional | Y 2829 |
| 0x004e0920 | PROVISIONAL (prov-insitu: not run) | 20.8 | skip:provisional | N 0 |
| 0x004cc5e0 | PROVISIONAL (prov-insitu: not run) | 59.8 | skip:provisional | Y 7761 |
| 0x004e5300 | PROVISIONAL (prov-insitu: not run) | 27.9 | skip:provisional | Y 3 |
| 0x004f3e90 | PROVISIONAL (prov-insitu: not run) | 26.5 | skip:provisional | Y 389 |
| 0x004e5020 | PROVISIONAL (prov-insitu: not run) | 70.5 | skip:provisional | not measured |
| 0x004e6ab0 | PROVISIONAL (prov-insitu: not run) | 46.1 | skip:provisional | Y 6 |
| 0x004c3d90 | PROVISIONAL (prov-insitu: not run) | 100.0 | skip:provisional | Y 187307 |
| 0x004c4dc0 | PROVISIONAL (prov-insitu: not run) | 91.2 | skip:provisional | Y 71648 |
| 0x004770a0 | c4=frida-replay | 90.0 | DIFFERENT | Y 128637 |
| 0x004cc230 | PROVISIONAL (prov-insitu: not run) | 48.0 | skip:provisional | Y 49 |
| 0x005a7b60 | c4=frida-replay | 53.5 | DIFFERENT | Y 1 |
| 0x004785e0 | c4=frida-replay | 97.8 | DIFFERENT | Y 30 |
| 0x0053fbb0 | PROVISIONAL (prov-insitu: not run) | 68.5 | skip:provisional | Y 196 |
| 0x004c4d20 | c4=frida-replay + PROVISIONAL (prov-insitu: not run) | 90.9 | skip:provisional | Y 243330 |
| 0x004c0c20 | PROVISIONAL (prov-insitu: not run) | 98.9 | skip:provisional | not measured |
| 0x0052daf0 | PROVISIONAL (prov-insitu: not run) | 42.5 | skip:provisional | Y 5 |
| 0x004c5010 | PROVISIONAL (prov-insitu: not run) | 84.7 | skip:provisional | Y 109827 |
| 0x00448220 | PROVISIONAL (prov-insitu: DIVERGED@1116) | 97.0 | skip:provisional | Y 2722 |
| 0x00532a60 | PROVISIONAL (prov-insitu: not run) | 64.8 | skip:provisional | not measured |
| 0x004e6100 | PROVISIONAL (prov-insitu: not run) | 31.7 | skip:provisional | Y 707030 |
| 0x005a6d60 | c4=frida-replay + PROVISIONAL (prov-insitu IDENTICAL-FOR-2724) | 50.0 | skip:provisional | Y 137444 |

## 5. Checks run

| check | result |
|---|---|
| `git branch --show-current` before every write | `orch/AUDIT-REPLAY-C4-ON-RACE-PATH` each time (one early read-only `cd` into the main checkout to read run61_lead_tasks.md, no write) |
| reads of committed files via `git show 5d850fb38:<path>` | hooks.csv (6,544 rows, 147 with c4=frida-replay), PROVISIONAL.tsv (1,024 rows), ADMITTED.tsv, plan.json of raceload (651: bind 384 / reuse 187 / stop 80) and raceframe (552: bind 269 / reuse 169 / stop 114), match_ledger.tsv (4,133 rows), PROMOTIONS.tsv (54), VERDICTS.tsv, PROV_VERDICTS.tsv, census_T2-RACETICK-CENSUS.tsv, wall_table_classes.tsv, restack/ddkobj_summary.txt, ddkobj_vs_head.txt |
| builds, match.py, relocheck, ddkobj check, selftest, game arms | not run (row kind text-only); mashed_lock / test-slot not needed |
| frida-<hash> folders in %LOCALAPPDATA%\Temp | no harness run, none created, none deleted |
| worktree | `git worktree add` was still checking out when the row started (index.lock held by pid 20064); waited for it, then wrote only the files named in section 7 |
| scripts | `verify/raceload_20261202/audit_replay/scripts/*.py` (run as `py -3.12`, read-only against git objects; they expect the plan JSON dumps that explore.py writes into the current directory) |

Unfinished scope: instruction-level diffs for the 50 bodies under 90% (needs match.py, run on a C: worktree); per-RVA ddkobj verdict for the non-provisional, non-DIFFERENT rows (needs the BYTECHECK.tsv of a fresh ddkobj check of the head); ref1 counts for the five not-measured rows (a count-mode census arm). Proposed as one follow-up row each, not opened here.

## 6. [UNCERTAIN] claims (tests in re/orchestrator/UNCERTAIN_REGISTER.md)

- the exposure ranking (calls x (100 - percent)) is a heuristic of this row, not a measured risk;
- the ddkobj column is the committed summary of the run 60 final tree ca483c4af, not a check of head 5d850fb38 (the head's DIFFERENT set may differ);
- ref1 call counts come from the census on the ref1 argv; for the two slot targets from a count-mode arm: both original-side, neither is a port-side execution count;
- the match_ledger.tsv date versus each source: where a source is newer than the ledger the table says so in `pct_notes`.

## 7. Files

- verify/raceload_20261202/audit_replay/RESULT_AUDIT-REPLAY-C4-ON-RACE-PATH.md (this file)
- verify/raceload_20261202/audit_replay/audit_replay.tsv
- verify/raceload_20261202/audit_replay/scripts/{explore.py,ex3.py,build.py,emit.py,result_template.md}
- re/orchestrator/UNCERTAIN_REGISTER.md (+4 lines)
