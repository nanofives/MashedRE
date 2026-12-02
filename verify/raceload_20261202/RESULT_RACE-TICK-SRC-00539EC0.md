not met, stop unchanged at 0x00559ee0 (race-load stop inside race tick 1, caller 0x0047d080; same stop as the run-61 bind stack's RO_RFWA-t6): 0x00539ec0 now has a source whose in-situ ref1 replay is IDENTICAL-FOR-N 600 of 600 2 of 2 (36865 calls per run) and is bound PROVISIONAL in raceload, but the port arm stops before race tick 2, where 0x00539ec0 is first called, so no race tick is completed and the stop after 0x00539ec0 is not measured

# RESULT RACE-TICK-SRC-00539EC0 (run 61, G1, race-path top-down row)

Worker claude-opus-5-5 high on claude3 (moved from claude2 at the lead's request). Branch `orch/RACE-TICK-SRC-00539EC0`: two source
commits from 5d850fb38 via 606ca2c16, rebased onto orch/integration 489af4f9e (lead), bind commit edad51b3d, then the run-61 bind
stack orch/RACE-TICK-SRC-00538D60 @ 58e499319 merged in (rule 32, lead) at 9342a0239 + 371c74265 (tool-regenerated plan files).
Worktree `.worktrees\RACE-TICK-SRC-00539EC0` (C:), arm root `D:\MashedWT\RACE-TICK-SRC-00539EC0_root` (original\ from the main
checkout, MASHED.exe sha256 b9977dab... = ref1, original\mashed_image.bin sha256 81CC7775...9AFCD8), raw data
`D:\MashedWT\RACE-TICK-SRC-00539EC0_data` (hashes: ticksrc539ec0/RAW_SHA256.txt). Ghidra: pool slot Mashed_pool10, read only.

UNCERTAIN_REGISTER / VERDICTS hits (L-189): UNCERTAIN_REGISTER.md had no line for 0x00539ec0. verify/provinsitu_ref1_20261121/
VERDICTS.tsv:29: 0x00539ec0, re/match/rwl03/00539ec0.c 12.4%, CRASH confirmed 2 of 2 (read 0x35f6fc at eip body+0xc1, n=3645).
VERDICTS.tsv:5: 0x00547450 (callee), re/match/s24/00547450.c 66.8%, IDENTICAL-FOR-600.

## 1. The crash (rule 17: worked from the crash evidence)

The g2s source `re/match/rwl03/00539ec0.c` turns three frame arrays of the original into separate locals (Ghidra's split), so the
pointer walks over them read outside their storage once compiled:
- world-sector stack: root at esp+0x1fc (0x00539fe2), stack pointer at esp+0x300 (0x00539fec), popped at 0x00539fe9, test against
  esp+0x1fc at 0x0053a697 (g2s: `local_108`, `local_104[64]`, `local_4 = local_104; local_4 = local_4 + -1`);
- collision-tree stack: 33 (ref, mask) pairs at esp+0xd8..0x1df, pointer at esp+0x1e0 (0x0053a2be..0x0053a2d1, 0x0053a67a) (g2s:
  `local_22c`, `local_228[65]`, `local_124`);
- the 6-float boxes at esp+0x10 / esp+0x28 (indexed by byte offset at 0x00539fff, 0x0053a30c..0x0053a3a6) and the 0x28-byte
  record at esp+0x54 handed to the callback (stored at 0x0053a5f3..0x0053a63c, `lea edx,[esp+0x58]` at 0x0053a618).

## 2. Source (RULE 9: match and replay-C4 counted apart)

New hand source `re/match/racepath/00539ec0.c` (TOOLCHAIN ddk, FLAGS /O2 /Ob1 /G5 = the flags of the C4 caller 0x00538c80) from the
listing 0x00539ec0..0x0053a6b0. Literals read through their globals: 1.0 (0x005cc320), 0.57 (0x005e4578), 0.0 (0x005d757c); plugin
offset DAT_007dc5b4 (0x0053a058). Float sums keep the listing's association: (dx*dx + dy*dy) + dz*dz (0x0053a0a5..0x0053a124),
(nx*nx + ny*ny) + nz*nz (0x0053a542..0x0053a55c), (dx*nx + dy*ny) + dz*nz (0x0053a598..0x0053a5bc).

| source version | match.py (ddk, /O2 /Ob1 /G5) | frame | in-situ ref1 replay | cause |
|---|---|---|---|---|
| v1 (scalar locals, arrays as arrays) | 32.3% | sub esp 0x2ec | DIVERGED@302 2 of 2 (b1/c0, b2/c1), one word 0x00896548 | stale stack, below |
| v2 (v1 + one tree-stack entry) | 33.4% | 0x2f4 | DIVERGED@302 (b3/c0), same word, another value | box slot at esp+0x20, original esp+0x10 |
| **v4 (committed): one frame struct at the listing's slot offsets** | **56.5%** (575/589 ins, regs 69.9%) | **0x2f4, slots = listing** | **IDENTICAL-FOR-N 600 of 600, 2 of 2** | - |

v4 checks: `match.py --bytes`: 1983 B, 1801 differing unmasked bytes (not byte-identical); `relocheck.py`: BAD checked=8 (offsets
do not line up); `equiv.py` (d1a827e7d): NOT-PROVEN x87-region at 0x00539ec0 (`fdiv m4[ebx+0xc]` vs `fdiv m4[ebp+0xc]`: register
choice). Listed in PROVISIONAL.tsv (one row; `git show HEAD:re/match/PROVISIONAL.tsv | cut -f1 | sort | uniq -d` prints nothing).
Not C4 by any route. No re/promotions TSV.

How v1 diverged (evidence, not code reading): the one differing word 0x00896548 is written at 0x004c4cf3 (hardware write watch,
wc0 / wb1 hit 5 at tick 302, rep movsd at 0x004c4cf1 out of 0x004c4a50's esp+0x70 record). The value copied comes from stack
0x001afab8 = esp+0xac of 0x004c4a50 at that hit (deep stack dumps wc0s / wb1s / wb3s). On ref1 that slot and the slots
0x001afc3c..0x001afc50 hold (0.1346, 1.1376, 1.8995) and (-1.0654, -0.0624, 0.6995), a box of 1.2 on every axis = centre +- 0.6,
the radius 0.6 (0x3f19999a) stored at 0x00408715 for the 0x00408725 call site: the original 0x00539ec0 frame's `box` at esp+0x10. With v1 / v2 that
slot held other stale words. Callback call counts are equal with the v1 body (10 callbacks 0x00407a90 3503, 0x00468b80 114486,
0x0046d3a0 12812, 0x0047f6d0 2276, 0x00487180 96, 0x004b49b0 18034, 0x004b4bb0 3409, 0x0048fe30 0, 0x005620c0 0, and 0x00547450
523931, k0 vs kb1), so the hit set did not change; only the frame layout did. [UNCERTAIN] that 0x004c4a50 never writes its
esp+0xac (read from the listing; one line in UNCERTAIN_REGISTER.md).

## 3. In-situ ref1 replay (before the bind)

verify/raceload_20261202/ticksrc539ec0/run_arm.py = verify/provinsitu_ref1_20261121/run_arm.py (ref1 recipe unchanged, own data
folder and lock label); provlink_pair.py (provlink.link of the racepath file; status OK, 0 unresolved, calls 3). Root
D:\MashedWT\PROV-INSITU-REF1_root.

| run | body | vs | verdict | install | calls |
|---|---|---|---|---|---|
| c0, c1 | none | each other | IDENTICAL-FOR-N 600 of 600 | - | - |
| b1, b2 | v1 | c0, c1 | DIVERGED@302, block 0x896400 (b1 = b2 IDENTICAL-FOR-N 600) | 1 site, 0 failed | 36865 |
| b3 | v2 | c0 | DIVERGED@302, block 0x896400 | 1 / 0 | 36865 |
| **b4** | **v4** | **c0** | **IDENTICAL-FOR-N 600 of 600, 0 allowed blocks** | 1 / 0 (jmp_ok) | **36865**, 0 before the anchor |
| **b5** | **v4** | **c1** | **IDENTICAL-FOR-N 600 of 600, 0 allowed blocks** | 1 / 0 | **36865** |

Committed extracts: ticksrc539ec0/cmp_strict_b4_c0.json, cmp_strict_b5_c1.json, cmp_strict_c1_c0.json, prov_b4.json, prov_b5.json,
cmp_b1_c0_v1source.json. Class P4 (L-188): 0x00539ec0 released as PROVISIONAL for the race path (DECISIONS.md line).

## 4. Binding

- `_shared/rules.tsv`: `prov_bind 00539ec0`. raceload on 489af4f9e + this row: bind 426 / reuse 214 / stop 54 (new binds 0x00539ec0 provisional and its callee
  0x00547450 bound from re/match/s24/00547450.c, hooks.csv c4=frida-replay); named stop 0x00539ec0 removed. Rule 13: s24/00547450.c
  has one commit (1ea4e247a, 2026-11-07), unchanged since, so it is the source the 2026-11-21 ref1 replay verified
  (PROMOTIONS.tsv:2). 0x004c3b90 reuses RwCore_004c3b90.
- `sync`: rsp +2 (PortTop_00539ec0, PortTop_00547450), allowlist +2. `samesrc` 13 (none for these rvas), `externs` 0, `prune` 0.
- BINDINGS.tsv: rule 14 (BIND-BINDINGS-OTHER-DRIFT not merged), so `bindings --rva 00539ec0 --rva 00547450` only: +1 row (0x00547450).
- Stack merge (rule 32): PROVISIONAL.tsv append/append conflict kept both sides' rows; plan.json / newfiles.txt regenerated with
  the stack's regen_all.py (stable after pass 1: raceload 435/218/53, audio 469/95/64, raceframe 269/180/103, renderframe
  109/139/22, bulk 97/227/175, gates 3/37/7). The regenerated state differs from the stack by this row's bind only.
- Binding numbers: executing on a knob-on arm 0 (the arm stops in race tick 1); reachable from a bound caller 2 new (0x00539ec0
  via 0x00538c80 case 3/5, 0x00547450 via 0x00539ec0); bindable unbound 0.

## 5. Checks

| check | result |
|---|---|
| VS2022 build (489af4f9e + row, and the stacked 371c74265) | OK, OK |
| object build + ddkobj check on 371c74265 | link rc 0; IDENTICAL 2588/2733, DIFFERENT 93, not-in-map 52, units linked 2583/2901, refusals 19, fn-addr refs ok 66 bad 0. vs the drain-1 head (IDENTICAL 2572/2716, DIFFERENT 91, log/orch/run61_drain1.log): newly DIFFERENT 0x00412190 (the stack's replay-C4 body) and 0x00547450 (this row's replay-C4 body, 66.8% source), none gone; no listed unit -> 100% neighbour fallback. 0x00539ec0 is a one-function provisional unit kept on its VS2022 body. (On 489af4f9e + row alone: 2572/2717, DIFFERENT 92, new 0x00547450 only.) |
| binder selftest --applied | PASS on edad51b3d and on 371c74265 |
| PROVISIONAL.tsv duplicate keys | none |
| arm RO_RFWA-t1 (ROLOADRWCA + RACEFRAME + RENDERFRAME, MASHED_CODE_TRAP=1, ROAUDINIT knobs; object build ddk_1.exe of 371c74265, sha256 89f6cf7c) | STOP REPORT (ticksrc539ec0/arm_RO_RFWA-t1.md): code trap armed, self-test 16647 checks 0 fails, race anchor tick 300, dn_warp 3, first call of the bound race frame 0x004111c0, then `rva 0x00559EE0: race-load stop`, caller 0x0047d080, exit 5611232 = 0x00559ee0; race ticks completed 0. No COURSE.LUA error on this build |
| ref1 full-run compare of that arm | fd_ref1_RO_RFWA-t1.md: first divergent record 0, detorig_ticks IDENTICAL-FOR-N 16 of 300 (first NEW block 0x67e800), same as the stack's t6 |
| `publish.sh` merge bar (exe_sources.rsp changed) | archive_lint.py --ref 371c74265 OK (rva-lint NEW=0, asm-lint OK) and the publish.sh build step (build.bat of the clean archive, MASHED_MATCH_MAIN, MASHED_NO_DEPLOY=1) Build OK; no staging, no deploy |
| G-CTRL / B / 12x4 | not run (race-path row) |
| frida-<hash> folders | 2 before; 19 new at the end; 15 created inside this row's run windows, 13 deleted (one per run), 2 left (both inside the wb1s window, not attributable to one run), 4 others not this row's |

## 6. Not done / open

1. The stop after 0x00539ec0 on a port arm: blocked by 0x00559ee0 (race-load stop in race tick 1, the stack's open stop). Re-run
   RO_RFWA once that is bound.
2. [UNCERTAIN] The exe runs the VS2022 compile of the provisional unit, whose frame need not place `box` at esp+0x10, so the same
   stale-slot word (0x00896548 via 0x004c4a50) can differ on an exe arm from tick 302 on. Test: anchor-aligned ref1 compare of an
   arm that reaches race tick 2 (UNCERTAIN_REGISTER line).
3. 0x00539ec0 to a byte match: 56.5% now; the frame struct fixed the slot offsets, the residue is register choice (ebx vs ebp for
   param 2) and instruction order.
4. replay-C4 for 0x00539ec0 needs the write-set leg (provlink: 12 indirect stores).
