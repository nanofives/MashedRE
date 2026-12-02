not met; 0x00559ee0 bound PROVISIONAL (ref1 600/600, 96 calls), next stop not measured on this tree; race ticks completed 0 (s61 stop report on 79c9f235e: verify/raceload_20261202/ticksrc538d60/arm_RO_RFWA-s61.md, stop 0x00559ee0, anchor-aligned 0 of 0, full-run IDENTICAL-FOR-N 16 of 300, _rand by the anchor 202, dn_warp 3). Earlier: stop moved 0x00538d60 -> 0x0046b1c0 -> 0x00412190 -> 0x00559ee0 (arms t1, t2, t6). No scored arm: every arm of this row has stop or crash lines (rule 29).

This tree (f05c00f99 = 79c9f235e + 0x00559ee0 + the s61 record + RACE-TICK-SRC-00539EC0): object build IDENTICAL 2588/2733, DIFFERENT
93, units linked 2583/2902, refusals 19 (= the head); vs the head 79c9f235e (IDENTICAL 2588/2732, DIFFERENT 92): newly DIFFERENT
0x00547450 only (539EC0's replay-C4 body), none gone. **B17 pad start 0x0042C2C0, above 0x0042b8b0**: on this layout the B16
StandaloneThunks write lands on the UCRT decimal point (the ec596257e crash, section 6) until LUA-ERR-STDERR-IOB's guard is in, so
a race-load failure on f05c00f99 alone is that bug, not a finding.

Merged into this stack (run-61 bind stack, rule 32): 0x00538d60 PROVISIONAL (this row), 0x00484360 (RACE-TICK-SRC-00484360, match),
SMALL3 (RACE-TICK-SRC-SMALL3-61: 0x005a8680 / 0x00451460 / 0x004514f0, match), 0x004c52f0 (RACE-TICK-SRC-004C52F0, match),
0x0046b1c0 PROVISIONAL (moved to this row by L0), 0x00412190 replay-C4 (RACE-TICK-REBIND-61 list), then orch/integration 489af4f9e
(BIND-C-EMIT-MGLOBAL, MATCH-RAISE-00487280); merged by drain 2 as 58e499319 (head 79c9f235e). Drain 3 part: 0x00559ee0
PROVISIONAL (this row, b8d951ce7), the s61 record (97c06121b), RACE-TICK-SRC-00539EC0 @ 5384cc0af (0x00539ec0 PROVISIONAL,
0x00547450 replay-C4).

0x00559ee0 (section 7): source re/match/rwl05/00559ee0.c unchanged since 3089d433a, 43.9%, relocheck BAD checked=1; equiv.py
NOT-PROVEN call-args at 0x00559f39: "arg 5" of `call [eax+0x14]` is a caller frame slot past the one pushed argument (push edx
0x00559f3b, add esp,4 0x00559f45; the original keeps the zero-extended word at [esp+0x10], 0x00559ef5). In-situ ref1 replay g2, g3
vs c0, c1: IDENTICAL-FOR-N 600 of 600, 2 of 2, 0 allowed blocks, install 1 site jmp_ok, 96 calls per run after the anchor
(cmp_strict_g2_c0.json, cmp_strict_g3_c1.json, prov_g2.json); also VERDICTS.tsv:179 (IDENTICAL-FOR-600, same source).
PROVISIONAL.tsv row (class P4) + `prov_bind 00559ee0`; raceload 434/218/53, raceframe 269/181/102.

Cause of the ec596257e race-load crash (section 6, found by LUA-ERR-STDERR-IOB @ 862529304): B16 StandaloneThunks_Install wrote E9
at 0x0042b8b0, which was the UCRT decimal point once the sections crossed it (B17 pad start 0x0042C240), so strtod("0.7") failed;
d25d39ccc does not cross it. B17 pad start per object build (`_g_b17_low_arena_pad` in the map): ddk_1 0x0042B1C0, ddk_2
0x0042B240, ddk_3 / ddk_4 0x0042C240 (crash), ddk_6 0x0042B280 (0x630 bytes below 0x0042b8b0). Any layout whose pad starts above
0x0042b8b0 hits that crash again.

# RESULT RACE-TICK-SRC-00538D60 (run 61, G1, race-path top-down row; run-61 bind stack, rule 32)

Worker claude-opus-5-5 high on claude3 (moved from claude2, STEP 0). Branch `orch/RACE-TICK-SRC-00538D60` from orch/integration
5d850fb38, worktree `.worktrees\RACE-TICK-SRC-00538D60` (C:), arm root `D:\MashedWT\RACE-TICK-SRC-00538D60_root` (original\ from the
main checkout, MASHED.exe sha256 b9977dab..., original\mashed_image.bin sha256 81CC7775...9AFCD8), raw data
`D:\MashedWT\RACE-TICK-SRC-00538D60_data` (hashes: ticksrc538d60/RAW_SHA256.txt). L0 made this branch the run-61 bind stack
(rule 32) and merged into it, in order: orch/RACE-TICK-SRC-00484360 @ df93498b2, orch/RACE-TICK-SRC-SMALL3-61 @ bea41fc87,
orch/RACE-TICK-SRC-004C52F0 @ 5139312db. L0 moved 0x0046b1c0 (from PROMOTE-RACETICK-4-SOURCED) and the RACE-TICK-REBIND-61 list
(0x00412190) to this row.

UNCERTAIN_REGISTER / VERDICTS hits (L-189): UNCERTAIN_REGISTER.md: no line names 0x00538d60 or 0x0046b1c0 except the run-60
"code-reading expectation" line of RACE-TICK-SRC-00487280 (the 0x00538d60 stop, now measured); line 145 (SMALL3, 0x005a8680 link
signature) is settled in section 4. verify/provinsitu_ref1_20261121/VERDICTS.tsv and PROMOTIONS.tsv: no row for 0x00538d60 or
0x0046b1c0. 0x00412190: verify/replayfb8_20261121/RESULT_PROV-INSITU-REF1-NOSRC.md line 13 (promoted, replay IDENTICAL-FOR-600).

## 1. 0x00538d60: new source (re/match/rwl03/00538d60.c)

The head source was raw g2s output (12.8%). Two defects, both read from the listing 0x00538d60..0x005398f0
(verify/u9755_20261018/disasm_538d60.txt):
- frame layout: the walk stacks are contiguous 12-byte records (outer: initial record esp+0x298 = {*(param_1+0x1c), 0, 1.0f},
  0x00538f90..0x00538fa2, 64 more to esp+0x5a4; inner: initial record esp+0xd8 = {&ref at esp+0xd0, rec.tmin, rec.tmax},
  0x005392ca..0x005392e5, 32 more to esp+0x264), and the callback's third argument is the 0x28-byte record at esp+0x58
  (normal +0, vertex-0 copy +0xc, triangle index +0x18 at 0x00539795, vertex pointers +0x1c/+0x20/+0x24 at
  0x0053979d..0x005397a5; it is the `Rec28` 0x00487180 reads). The g2s body declared each piece as a separate local.
- association of the three-term float sums: the listing computes (Q*B + P*A) + R*C (0x005395f0..0x00539604), (T*Q + S*P) + U*R
  (0x00539660..0x00539678), (Y*dy + X*dx) + Z*dz (0x005396ea..0x0053970d), (Y*E + X*D) + Z*F (0x00539737..0x00539751) and
  (n1*n1 + n0*n0) + n2*n2 (0x0053981f..0x00539839); the decompiler printed other trees.
Each compare was checked against its fnstsw test (and 0x4100 / test 5 / test 0x41 / test 0x44 / and 0x100) for the branch sense.
Literals: 0x005d757c 0.0, 0x005cc320 1.0, 0x005ce54c 1e-6, 0x005e4574 1e-8, 0x005cea1c -1e-5.

| check | result |
|---|---|
| match.py --bytes (DDK, /O2 /Ob1 /G5) | 21.1% (was 12.8%), 2179 of 2406 B differ; residue frame size 0x574 vs 0x598 and slot/register allocation |
| relocheck | BAD checked=24 (offsets do not line up) |
| equiv.py (tool d1a827e7d) | NOT-PROVEN x87-region at +0x0 (fstp m4[esp+0x48] vs fstp m4[esp+0x264]: frame slots) |
| in-situ ref1 replay (verify/raceload_20261202/ticksrc538d60/run_arm.py = the provinsitu ref1 recipe, provlink_one.py) | b2, b3 vs fresh controls c0, c1: **IDENTICAL-FOR-N 600 of 600, 2 of 2, 0 allowed blocks**; c1 vs c0 IDENTICAL-FOR-N 600 of 600; install 1 site jmp_ok; **14878 calls per run, all after the race anchor** (prov_b2.json, prov_b3.json, cmp_strict_b2_c0.json, cmp_strict_b3_c1.json) |
| listed as | PROVISIONAL.tsv (one row, class P4), `prov_bind 00538d60` in state/_shared/rules.tsv. Not C4 (no promotion TSV: not 100%) |

## 2. 0x0046b1c0 (moved to this row by L0)

Source unchanged (re/match/s11/0046b1c0.c, 97.7%, 137 differing bytes from +0x4d, relocheck BAD checked=19). equiv.py NOT-PROVEN
x87-motion at 0x0046b1d2 (ours stores m4[eax+0xa0] before the original's fld of the same address). In-situ ref1 replay e2, e3 vs
c0, c1: **IDENTICAL-FOR-N 600 of 600, 2 of 2**, 0 allowed blocks, install 1 site jmp_ok, **20 calls per run** after the anchor
(cmp_strict_e2_c0.json, cmp_strict_e3_c1.json, prov_e2.json). Listed in PROVISIONAL.tsv (class P4) with `prov_bind 0046b1c0`.
Binding note: on the first write raceframe took the hand-path exe body `VehicleSlotAabbExpand` (Vehicle/VehicleContactHull.cpp,
`rh`) for its callers 0x0040e590 / 0x004111c0, because PortTop_0046b1c0.cpp was not in exe_sources.rsp yet; after `sync
--profile raceload` the rewrite binds both callers to PortTop_Bound_0046b1c0 (the replay-verified source).

## 3. 0x00412190 (RACE-TICK-REBIND-61 list, replay-C4)

hooks.csv C4 c4=frida-replay; its verified source re/match/nsa/00412190.c existed only on unmerged orch/MATCH-NOSRC-A. Brought
only that file from a3ca5e0aa: sha256 b3c5c9f252bf9705... = verify/replayfb8_20261121/SOURCES_SHA256.txt (rule 13). The exe link
then failed (LNK2019 on 5 plain `extern` data); `porttop_bind.py externs --apply` guarded them (MATCH_PORT-only defines). The DDK
compile of the file is unchanged by the guard: match.py --show --bytes listing identical before and after
(ticksrc538d60/nsa_00412190_externguard.txt), 86.1%, so the object build links the replay-verified compile. Its own callees
0x00412130, 0x004b42c0, 0x004b4430, 0x004b4bb0 are named stops; 0x004b4c80 / 0x004b4cd0 / 0x0047d080 / 0x0047d100 / 0x004c1340
bind by match.

## 4. Stack merges and regeneration

| step | result |
|---|---|
| merge 00484360 (df93498b2) | clean; renderframe 103/116/44 -> 109/118/43; samesrc 0x0047c270 / 0x0047c2d0: kept as separate bound copies, because the existing exe bodies (Match/MatchS13_0047c270.cpp / _0047c2d0.cpp) forward their callees 0x004780c0 / 0x00478030 to the original image addresses, which the code trap refuses on the top-down path; the bound copies call PortTop_Bound_004780c0 / _00478030 |
| merge SMALL3 (bea41fc87) | CHANGELOG.md conflict, both entry sets kept (newest first); generated files rewritten with the tool, content equal to the textual merge; raceload 388/188/79 |
| 0x0048a430 (SMALL3's new bind callee) | match.py --bytes BYTE-IDENTICAL 34 B, relocheck OK checked=2 |
| 0x005a8680 link signature (UNCERTAIN_REGISTER line 145) | VS2022 link OK and object-build link rc 0 with s25/005a8060.c's `void FUN_005a8680(void)` next to racepath/005a8680.c's definition (extern "C", address use only) |
| merge 004C52F0 (5139312db) | clean; raceload 390/188/77, raceframe 269/171/112, renderframe 109/119/42 |
| after 0x0046b1c0 + 0x00412190 | raceload 393/193/79, raceframe 269/172/111, renderframe 109/119/42, audio 469/93/68 |
| binder selftest --applied | PASS after every step (binder_selftest_applied_1.txt, _2.txt; later runs in the data folder) |
| PROVISIONAL.tsv duplicate keys | none |

Newly bound vs the head 5d850fb38 (rule 9, ticksrc538d60/newbinds_match_relocheck.tsv): match 11 (0x00451460, 0x004514f0,
0x00478030, 0x004780c0, 0x0047c270, 0x0047c2d0, 0x00484360, 0x0048a430, 0x004c52f0, 0x00543e00, 0x005a8680: all BYTE-IDENTICAL,
relocheck OK), provisional 2 (0x00538d60, 0x0046b1c0), replay-C4 1 (0x00412190, added after the table).

## 5. Builds and arms

| build | tree | ddkobj | arm (trap-1, RFWA = ROLOADRWCA + RACEFRAME + RENDERFRAME, ROAUDINIT knobs) | result |
|---|---|---|---|---|
| ddk_1 | 606ca2c16 | IDENTICAL 2540/2667, DIFFERENT 89 (= head numbers) | RO_RFWA-t1 | stop report: stop moved 0x00538d60 -> 0x0046b1c0 (callers 0x0040e590 0x004111c0), anchor tick 300, dn_warp 3, race ticks 0, ref1 full-run IDENTICAL-FOR-N 16 of 300 (arm_RO_RFWA-t1.md) |
| ddk_2 | dabc9810a | IDENTICAL 2553/2680, DIFFERENT 89 (same list as the head: no newly DIFFERENT unit) | RO_RFWA-t2 | stop report: stop moved 0x0046b1c0 -> 0x00412190 (caller 0x0040bd80), race ticks 0, ref1 IDENTICAL-FOR-N 16 of 300 (arm_RO_RFWA-t2.md) |
| ddk_3 | ec596257e | IDENTICAL 2555/2683, DIFFERENT 90: newly DIFFERENT 0x00412190 = the replay-C4 body (86.1%) | RO_RFWA-t3, t3b | crash in the race load, section 6 |

VS2022 builds: OK on 606ca2c16 and dabc9810a; the object build links the VS2022 exe too.

| ddk_6 | d25d39ccc (rebased on 489af4f9e) | IDENTICAL 2588/2732, DIFFERENT 92; vs the drain-1 head (IDENTICAL 2572/2716, DIFFERENT 91, log/orch/run61_drain1.log): newly DIFFERENT 0x00412190 only (replay-C4 body), none gone; no listed unit -> 100% neighbour fallback | RO_RFWA-t6 | stop report: load passes, anchor tick 300, dn_warp 3, stop moved 0x00412190 -> 0x00559ee0 (race-load stop, caller 0x0047d080), race ticks 0, ref1 full-run IDENTICAL-FOR-N 16 of 300 (arm_RO_RFWA-t6.md, fd_ref1_RO_RFWA-t6.md) |

Rebase on 489af4f9e (d25d39ccc): conflicts only in generated bind files (regenerated with the tool, regen_all.py, stable after pass
2: raceload 433/218/54, raceframe 269/180/103, renderframe 109/139/22, audio 469/95/64) and CHANGELOG.md (union). externs check 0
unguarded sources in every profile. selftest --applied PASS. PROVISIONAL.tsv duplicate keys none.

## 6. The race-load crash on ec596257e (history)

RO_RFWA-t3, t3b on ddk_3 and d4 / d5 on the diagnostic builds (3 of 3 plus 2): at "Searching piz for COURSE.LUA" (log line 510)
Lua 4.0's built-in errormessage (deps/lua-4.0/src/lstate.c:36) calls fprintf(stderr, "error: %s\n", s) and UCRT _lock_file AVs on
the exe's legacy __iob (exe+0x41B430, write to 0x14). Frida cannot run the exe (it terminates at WinMain entry, B17 region map,
lua_err_probe.py). A droppable diagnostic (orch/RACE-TICK-SRC-00538D60-diag @ 0cffd5736, not on this stack) made the AV handler log
the strings on the stack: s = 0x10024AB0 with bytes "p\xA9\x07", vfprintf's copy 0x0156727B "" (RO_RFWA-d5.log lines 510-518).
Cause: see the top of this file (LUA-ERR-STDERR-IOB @ 862529304). The fprintf(stderr) -> UCRT AV on any Lua error is a separate
defect of the exe's stdio routing, not owned by this row.
