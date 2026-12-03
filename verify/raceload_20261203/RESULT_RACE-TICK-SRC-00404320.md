# RESULT RACE-TICK-SRC-00404320 (run 62, claude3 Opus 5.5 high, 2026-12-03)

Met: 0x00404320 (FUN_00404320, PerModeRenderMachine) is byte-identical under the recorded DDK compiler with relocheck OK.
No source change was needed. Shipped: `re/promotions/RACE-TICK-SRC-00404320.tsv` (route match, reearn 1), no `--apply`.
Not bound here: the stack worker on orch/RACE-BIND-62 binds it (L0's brief).

Branch orch/RACE-TICK-SRC-00404320, based on orch/integration fcd731f1a. Worktree D:\MashedWT\RACE-TICK-SRC-00404320.
match.py / relocheck run from D: with MASHED_MATCH_MAIN = C:\Users\maria\Desktop\Proyectos\Mashed (read-only use, tools\vc7ddk,
original\MASHED.exe.unpatched).

## 1. Why the row was listed as "98.3%, no byte match"

Source: `re/match/s01/00403fa0.c` (commit 98cd37687, MATCH-S01). It defines 0x00403fa0 (`static`, Entry* in EAX) and its
caller 0x00404320 (`// MATCH: 0x00404320 FUN_00404320`). Its header already says "BYTES-OK (98.3% exact: our epilogue pop edi/pop
esi/add esp/ret runs past Ghidra's size; class (c) boundary)". `re/analysis/match_ledger.tsv:46` records it as bytes_bad 0,
bytes_n 808, relocheck OK, best_pct 98.3, recorded100 n.

The 98.3% is the instruction score over Ghidra's body size, not a byte difference:

- `re/console/pc_funcs.csv`: `0x00404320,0x00404647,802,FUN_00404320`. The span 0x00404320..0x00404647 is 808 B
  (0x328); the body count is 802. `match.py` `score_function` compares the first `ghidra_size()` = 802 bytes, so the
  last 6 bytes fall outside the original side of the instruction compare.
- Those 6 bytes, read from `original\MASHED.exe.unpatched` with capstone (verify/raceload_20261203/src404320/tail404320.py, output tail404320.txt):
  `0x00404642 5f pop edi` (jump target of 0x00404376, 0x00404441, 0x004044ee, 0x00404540), `0x00404643 5e pop esi`,
  `0x00404644 83c410 add esp, 0x10`, `0x00404647 c3 ret`, then `90` pad 0x00404648..0x0040464f, next function 0x00404650
  (pc_funcs.csv). The function's `ret` sites are 0x004043f6 and 0x00404647.
- So the 4 instructions match.py prints as `!` lines (`pop edi`, `pop esi`, `add esp, 0x10`, `ret`, 236/232 insns) are the
  original's own epilogue at 0x00404642..0x00404647, inside the pc_funcs end address.
- [UNCERTAIN] which 6 addresses of the 808 B span Ghidra's body count leaves out (no Ghidra session was opened; the count
  802 vs span 808 is from pc_funcs.csv only). It does not change the verdict: the byte compare below is independent of
  Ghidra's size. Register line: re/orchestrator/UNCERTAIN_REGISTER.md.

## 2. Checks run

| check | result | log |
|---|---|---|
| `match.py re/match/s01/00403fa0.c --bytes` (ddk, `/O2 /GS /Ob1`) | 0x00403fa0 100.0% 150/150, 529 B BYTE-IDENTICAL; 0x00404320 98.3% 236/232 insns, **808 B whole symbol, 0 differing unmasked bytes -> BYTE-IDENTICAL** | verify/raceload_20261203/src404320/match_bytes.txt |
| `relocheck.py re/match/s01/00403fa0.c` | 0x00403fa0 OK checked=27 unchecked=0; **0x00404320 OK checked=58 unchecked=0** | verify/raceload_20261203/src404320/relocheck.txt |
| `c4_reclass.py batch --tsv re/promotions/RACE-TICK-SRC-00404320.tsv` (dry run) | `[1/1] 0x00404320 match PASS byte-identical 808 B, relocheck OK (58/0)`; 1 pass, 0 refused. Gate path: `gate_match` accepts bytes_bad 0 with n_mine > n_orig ("Ghidra body short"), c4_reclass.py:395-397 | verify/raceload_20261203/src404320/c4reclass_dry.txt |
| `porttop_bind.py selftest --applied` | FAIL 15, expected (rule 7 / rule 20): the TSV applies on the copy (1 row, overlay IDENTICAL), and two profiles go stale, both owned by the orch/RACE-BIND-62 stack. **raceload**: plan DIFFERENT, 0x00404320 stop -> bind `re/match/s01/00403fa0.c` match, its callees 0x00403c60 / 0x00403d30 / 0x00403db0 / 0x00403ed0 / 0x004041c0 new `stop (--roots-only): matched source`, 0x00427e00 / 0x004c19f0 / 0x004c1a00 reuse RwCore; files PortTop_00404320.cpp, PortTop_RaceLoadStops.cpp, PortTop_BulkRefs.cpp. **renderframe**: plan DIFFERENT, 0x00404320 stop -> bind, plus bind 0x00403c60 / 0x00403d30 / 0x00403db0 / 0x00403ed0 / 0x004041c0 / 0x00427ad0 (all `match`); 10 wrapper/stop files incl. RwCore_00492e90.cpp, PortTop_RenderFrameSel.cpp, PortTop_RenderFrameStops.cpp. audio, bulk, raceframe, gates, BINDINGS.tsv: IDENTICAL | verify/raceload_20261203/src404320/selftest_applied.txt |
| asm / STUB | the body is plain C (no `__asm`, no STUB), gate_match checks both | |

hooks.csv row 0x00404320 is already C4 (frida route, c4save 2026-10-12) with no `c4=` tag, so the TSV carries `reearn 1`: the
train's `--apply --strict` keeps C4 and appends the `c4=match` note. That note is what `porttop_bind.py` `msrc()` reads
(porttop_bind.py:511) to bind the row as `matched`; until then the pending TSV gives the same route (porttop_bind.py:292-300, 501).

## 3. What this row did not do

- No build, no ddkobj check, no arm: no source changed (match-only row, WORKER_RULES "Row kinds"). No newly DIFFERENT ddkobj unit.
- No binding (orch/RACE-BIND-62 owns it). Rule 20: this promotion TSV should ride under that binder row, not merge alone.
- No replay, no PROVISIONAL.tsv line: not needed, the byte match is the top route (rule 40).
- UNCERTAIN_REGISTER / VERDICTS grep for 0x00404320 (L-189): no hit before this row (same as the stack RESULT
  RESULT_RACE-TICK-BIND-0045BA10-STATIC.md @ cce4a49a3 line 9); this row adds one register line (section 1).
- For the binder (orch/RACE-BIND-62): regenerating raceload and renderframe with this TSV present binds 0x00404320 from
  `re/match/s01/00403fa0.c` (the file also holds the static 0x00403fa0, 100% / 529 B) and, in renderframe, its 6 matched
  callees. Those generated files are that row's to regenerate (rule 3), not this row's. The bind needs the usual build,
  ddkobj check and `selftest --applied` on that stack.
- Frida temp folders: no harness run, none created.
