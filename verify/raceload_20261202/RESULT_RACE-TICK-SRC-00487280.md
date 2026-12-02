not met, stop unchanged at 0x00451280 (race load, TRAINING hook slot 0, owned by RACE-TICK-SRC-NOROW-A): with 0x00487280 now bound as a PROVISIONAL body (in-situ ref1 replay IDENTICAL-FOR-N 600 of 600, 2 of 2, 0 allowed blocks), both port arms on the committed object build (trap-1 RO_RFWCC-t1, mapping RO_RFWCCCMAP-m1) end in the load at 0x00451280 before 0x00487280 is reachable, so the stop after 0x00487280 is not measured

# RESULT RACE-TICK-SRC-00487280 (run 60, G1, race-path row, partial)

Worker claude-opus-5-5 high on claude3 (moved from claude2 for Ghidra MCP, STEP 0). Branch `orch/RACE-TICK-SRC-00487280` from
orch/integration ff689c541, merged with orch/RACE-FRAME-WALL-00426030 @ f85993372 (merge commit dccf0ca15, lead's instruction;
rule 12: the arms below count only after that branch merges and this one rebases). Worktree `.worktrees\RACE-TICK-SRC-00487280`,
root `D:\MashedWT\RACE-TICK-SRC-00487280_root` (original\ + original\mashed_image.bin sha256 81CC7775..., MASHED.exe b9977dab),
raw data `D:\MashedWT\RACE-TICK-SRC-00487280_data` (hashes: verify/raceload_20261202/ticksrc487280/RAW_SHA256.txt).
Lead instructions during the row: MASHED_CODE_TRAP=1 on every ROLOAD/RFW arm (in the ROLOAD stack since 1e86dbce9); stack on
f85993372; a re-run through 0x00487280 is MAPPING only; finish and stop (run 60 end).

UNCERTAIN_REGISTER / VERDICTS hits (L-189): UNCERTAIN_REGISTER.md:130 names 0x00480100 (RACE-LOAD-X87-SLOTS, EAX after
0x0055bd80 not read). verify/provinsitu_ref1_20261121/VERDICTS.tsv:178: 0x00487180 with the g2s source re/match/tlr/00487180.c
(11.7%) DIVERGED@0 / DIVERGED@300 (blocks 0x6c3400..0x6c3c00), 96 calls. No VERDICTS row for 0x00487280 or 0x00480100.

## 1. Sources (RULE 9: match and replay-C4 counted apart)

| rva | source | match.py --bytes | relocheck | equiv.py (tool d1a827e7d) | equiv_dyn 32 runs | listed as |
|---|---|---|---|---|---|---|
| 0x00487280 | re/match/racepath/00487280.c (new, 041acfe55) | 58.7%, 2298 of 2658 B differ | BAD (offsets do not line up) | NOT-PROVEN x87-region at 0x004872c6 (fld m4[0x70305c] vs fld m4[const 2.0]) | random 18 same / 14 differ (only stack-local addresses passed to callees: frame layout); seeded 32 same | PROVISIONAL.tsv (one row) |
| 0x00487180 | re/match/racepath/00487180.c (new, 041acfe55; replaces tlr 11.7%) | 96.2%, 12 of 247 B differ | OK checked=5 | EQUIV [ORDER,LAYOUT,FRAME,VALUE-FLOW] mode frame, rules x87-barrier,x87-motion | SAME 32/32, seeded SAME 32/32 | ADMITTED.tsv |
| 0x00538c80 | re/match/rwl03/00538c80.c (head, C4 match) | 100.0% BYTE-IDENTICAL 224 B | OK checked=4 unchecked=1 (_RpAtomicGetWorldBoundingSphere) | - | - | C4 match, newly bound |
| 0x0045c030 | re/match/s10/0045c030.c (head, c4=frida-replay) | 98.6%, 6 of 211 B | OK checked=4 | - | - | replay-C4 body (source unchanged since 64cc344b2 2026-11-02; replay verify/provwsprom_20261112, IDENTICAL-FOR-2724) |

Counts of the bodies this row adds to the exe: match 1 (0x00538c80), replay-C4 1 (0x0045c030), admitted 1 (0x00487180),
provisional 1 (0x00487280). No C4 promotion is made (no re/promotions TSV).

0x00487280 source notes (NO-GUESSING, from the listing 0x00487280..0x00487cf6): literals read from the image 2.0 (0x005cf47c,
read through the global: the literal 2.0f compiles to fadd st0,st0 under the DDK compiler), 0.02 (0x005ce18c), 0.01 (0x005cc328),
0.0 (0x005d757c), -1000.0 (0x005cda84), 1000.0 (0x005cc9fc), 1.4 (0x005cc9ac), 0.1 (0x005cc56c). Line record 0x1c B with the
dword at +0x18 set to 1 (0x00487373); callback 0x00487180 pushed at 0x00487570; the 0x28-byte record at param 5 copied into the
0x50-byte record at +0x24 (rep movsd, ecx 0xa). tan(acos(x)): call 0x004a3384 then fptan; fstp st(0) (the DDK compiles tan()
to fptan inline). Residue: stack-frame slot assignment (every local at another offset; /FAs frame map in the data folder,
declaration order does not move it) and the shrink-wrapped early return (closed by writing the two tests as two `if`s,
probe m_nested.c, not adopted because the replay verified the committed source, rule 13).

## 2. In-situ ref1 replay (the evidence leg, before the bind)

verify/raceload_20261202/ticksrc487280/run_arm.py = verify/provinsitu_ref1_20261121/run_arm.py (ref1 recipe unchanged, own data
folder and lock label). Bodies: provlink_pair.py (provlink.link of the two racepath files; provlink.py --rvas would take
0x00487180's source from measure_v4.tsv = the tlr near miss), both status OK, 0 unresolved. Root D:\MashedWT\PROV-INSITU-REF1_root.

| run | bodies | vs | verdict | install | calls |
|---|---|---|---|---|---|
| c0, c1 | none | each other | IDENTICAL-FOR-N 600 of 600, 0 allowed blocks | - | - |
| b2 | 0x00487280 + 0x00487180 | c0 / c1 (each as both refs) | IDENTICAL-FOR-N 600 of 600, 0 allowed blocks | 2 sites, 0 failed (jmp_ok) | 0x00487280 276, 0x00487180 96; 0 before the anchor |
| b3 | same | c0 / c1 | IDENTICAL-FOR-N 600 of 600, 0 allowed blocks | 2 sites, 0 failed | 276 / 96 |

Against the stored ref1/ref2 pair today's control c0 itself is DIVERGED at tick 0 (block 0x00911c00, page 0x00911000), so the
verdicts use the fresh controls (the PROVISIONAL.tsv form of RACE-LOAD-STOP-00563020). Committed extracts:
ticksrc487280/cmp_strict_b2_c0.json, cmp_strict_b3_c1.json, prov_b2.json.

## 3. Binding (raceload; raceframe regenerated)

- `re/tools/bind/state/_shared/rules.tsv`: `prov_bind 00487280`; `extra_pre 00538c80 #define RpAtomicGetWorldBoundingSphere
  RwCore_004e6100` (re/match/rwl03/00538c80.c line 31 calls 0x004e6100 by its RW name, so the planner saw no callee and the
  VS2022 link failed LNK2019).
- raceload plan: bind 367 / reuse 172 / stop 42 -> 371 / 178 / 45. New bound: 0x00487280 (provisional), 0x00487180 (admitted),
  0x00538c80 (match), 0x0045c030 (replay); new reuse 0x004260b0, 0x0045c110, 0x004726f0, 0x004a3384, 0x004c3df0, 0x004c5010;
  new named stops 0x00538d60, 0x00539900, 0x00539ec0 (0x00538c80's dispatch callees) and 0x00547230 (0x00487280's
  cached-triangle test), all C2 with no source. Removed stop 0x00487280.
- raceframe (regenerated with the tool, rule 3; state files untouched except plan.json): bind 269 / reuse 167 / stop 116 ->
  269 / 169 / 114: 0x00487280 (caller 0x00481a30) and 0x00538c80 (callers 0x00408610, 0x0046d400, 0x0048fe70, 0x004b4a80) now
  reuse the raceload bodies (the old "owned by RACE rows (run 53, race_owned.txt)" stop gave way, rule 8).
- `sync`: rsp +4 (PortTop_0045c030 / 00487180 / 00487280 / 00538c80), allowlist +1 (DUP-IN-TARGET 00538c80
  Collision/CollisionWorld.cpp). 0x00487280's call site in 0x00480100: 0x004802f0; in 0x00481a30: 0x00481ce2.
- Binding numbers: executing on a knob-on arm 0 (no arm reaches the race anchor, section 4); reachable from a bound caller 4
  new (0x00487280, 0x00487180, 0x00538c80, 0x0045c030); pre-bound keep-alive PortTop_BulkRefs.cpp 138 (refs output); bindable
  unbound 0 (the 4 new stops have no source).

## 4. Checks

| check | result |
|---|---|
| binder selftest --applied | PASS (first run after the merge FAIL 7: raceframe plan stale, fixed by regenerating raceframe) |
| VS2022 build | OK (after the extra_pre rule), vs_head.exe in the data folder |
| object build (MASHED_DDKOBJ=1) + ddkobj check | link rc 0; IDENTICAL 2524/2652, DIFFERENT 90, not-in-map 38, units linked 2515/2827, refusals 17, fn-addr refs ok 66 bad 0 (head 2523/2650, 89). New IDENTICAL 0x00538c80; new DIFFERENT 0x0045c030 = replay-C4 body (6 B at +0x95, the replay-verified source). 0x00487280 and 0x00487180 are one-function units kept on VS2022 bodies (not byte-matched); no "listed unit -> 100% neighbour" pair |
| PROVISIONAL.tsv duplicate keys (`git show HEAD:... | cut -f1 | sort | uniq -d`) | empty |
| arm RO_RFWCC-t1 (ROLOADRWCCA + RACEFRAME + RENDERFRAME, count stops, CODE_TRAP=1, ROAUDINIT knobs, object build ddk_rts.exe 30ef8b01) | self-tests PASS (portstate-image 8, code-trap 6, replay init 76, RWC-DEVICE); exit 4526720 = 0x00451280: `[code-trap] execute original 0x00451280 ... ret 000323F4 (ddk_rts.exe+0x223F4)`, race anchor not reached |
| arm RO_RFWCCCMAP-m1 (RFWCCC + CODE_TRAP=2, MAPPING ARM) | same exit 0x00451280 (`[RWC_CORE] AV at 00451280`, then the code-trap exit, no call site decoded); anchor not reached. MAPPING: no number from it is evidence |
| replay oracle on the object build | not measurable: no arm reaches the race anchor |
| G-CTRL / B / 12x4 | not run (race-path row) |
| `bash scripts/lan_release/publish.sh` dry build (the row changes exe_sources.rsp) | NOT RUN (run 60 stop) |
| frida-<hash> folders | 4 new from this row's 4 detorig runs, deleted; 1 other new folder (08:21:59, during RACE-TICK-SRC-NOROW-A's lock hold) left |

## 5. Not done (new open work)

1. The stop after 0x00487280 on a port arm: blocked by 0x00451280 in the load (RACE-TICK-SRC-NOROW-A). Re-run RO_RFWCC-t1 once
   that lands. Code-reading expectation, [UNCERTAIN] (UNCERTAIN_REGISTER line): 0x00538d60.
2. 0x00487280 to a byte match: frame slots + the two-`if` prologue; 58.7% now.
3. frida-replay C4 for 0x00487280 / 0x00487180: needs the write-set leg (`--prov-wlog`), provlink lists indirect stores (24 / 7).
4. The publish.sh dry build (merge bar for an .rsp change).
5. The m1 fail-fast 0xC0000409 after the 0x00487280 count stop (RACE-FRAME-WALL section 1) is not resolved; with the body bound
   the first 0x00487280 call per entity still returns 0 whenever 0x00538c80 finds nothing (0x00538d60 count stop).
