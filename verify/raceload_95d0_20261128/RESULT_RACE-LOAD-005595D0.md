not met, stop moved from 0x005595D0 to 0x0055F800 (caller 0x0055f450, held by L-186 / decision C) on the object build: race.n 0, reached false; CUT wall count 86 -> 82; 0x00420420 executions on a knob-on arm 0

# RESULT RACE-LOAD-005595D0 (run 57, G1, race-path row)

Branch `orch/RACE-LOAD-005595D0` from orch/integration 194bcc3fe, worktree `.worktrees\RACE-LOAD-005595D0`. PREREG 539f8c756
(committed alone, before any arm). Work commit a43d60990, this RESULT on top. Worker claude-opus-5-5 high on claude3.
No new knob, no default change: the bodies added run only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD (+ the ROLOADRWC
knobs MASHED_RWC_CORE / MASHED_RWC_FRAME). `git diff orch/integration HEAD -- re/tools/bind/porttop_bind.py` is empty
(RULE 1). G-CTRL / B / 12x4: not run (row kind).

## 0. Verdict

| item | result |
|---|---|
| G1 done-means (decision B) | **not met**: `race.n` 0, `race.reached` false on RO_ROLOADRWC-a3 (object build); exe load length under MASHED_ORIG_TOP not above 3 |
| stop, object build | **moved from 0x005595D0 (caller 0x00559b50) to 0x0055F800 (caller 0x0055f450)**: arm exit 5634048 = 0x0055F800, log line `rva 0x0055F800: race-load stop (PORT-OT-RACE), call 1, callers 0x0055f450, return 0004DD9A, exits`, after the `Searching piz for LAPDATA.LUA` line |
| the new stop is a held gate | 0x0055F800 is held (L-186: named or count-mode stop only, body not bound). The race load cannot pass it: on the count-mode arm (RO_ROLOADRWCC-c1, the stop returns 0) the next fault is `AV at exe+0x3DDAE write 0000004C`, eax 0, = `_PortTop_Bound_0055fe10+0xe` (0x0055fe10 is a bound C4 match body, 31 B). G1 on this path needs a decision on 0x0055F800 |
| CUT wall count (RACE-PIZ-DEVICE census method, same window) | **82** functions / 24,066 B (start 86 / 25,890 B): 0x005595d0, 0x005645b0 (source_not_c4 -> bound), 0x00563df0, 0x00564100 (c4_unbound -> bound) |
| 0x00420420 execution count, knob-on arm (read only) | **0** (Frida entry counter, object build, same knob set; 0x0040d270 1, 0x0040d110 0, 0x00559b50 1, 0x005595d0 1, 0x005645b0 1, 0x0055f450 1) |
| race frame body on a knob-on arm | **no** |
| knob boot (VS2022 exe, 600 frames) | `WinMain 0x00492370 returned 0 after 600 frames`, rc 0, first run (no short exit) |
| binder selftest | **PASS**, 0 FAIL, every profile (raceload bind 302 reuse 162 stop 30; audio, bulk, raceframe, renderframe, gates IDENTICAL; BINDINGS.tsv audio / bulk IDENTICAL) |
| ddkobj check vs the head | IDENTICAL 2473/2584, DIFFERENT 85; head (drain 5, D:\MashedWT\mtrain_data\20261127_203758\build.log, 194bcc3fe): IDENTICAL 2470/2581, DIFFERENT 85. DIFFERENT list **identical** to the head's (0 gone, 0 new); +3 IDENTICAL units |
| rva-lint | 672 findings, allowlisted 672, NEW 0; ORIGTOP-ONLY 657, D4 burn-down 4 (unchanged) |
| hash moved | none run (row kind) |

## 1. The stop and what it needed

0x005595d0 (RenderWare-Physics-3.7, 1,381 B, 0x005595d0..0x00559b43, Ghidra Mashed_pool0 read-only). Every store of the raw
g2s source was checked against the disassembly; the layout was right, the defects were the float and the C++ form:
- `puVar7[3] = param_4` converted the float to an integer (the original copies the raw dword: `mov ecx,[esp+0x20]` at
  0x005595d8, `mov [edi+0xc],ecx` at 0x005595f8);
- `param_4 * _DAT_005cc328` used an int-typed global and passed the product converted to an integer (the original:
  `fld dword [esp+0x2c]` 0x005597b1, `fmul dword [0x5cc328]` 0x005597b5, `fstp dword [esp]` 0x005597c8 as the 5th
  argument of 0x005645b0);
- pointer / int mixes made it fail as C++.
Rewritten (re/match/rwl05/005595d0.c): arena record with the cursor at +8, count record fields +0x08..+0x1c, the float
copied by bits, the global typed float, branch layout of the original (the n18 / nC blocks first: 0x00559994 jz
0x00559a1c, 0x00559a30 jz 0x00559ad6), the two reverse link loops through 0x2c / 0x9c element types. Toolchain rw9044
(it reproduces the original's `lea eax,[edi+0x93]` / `and al,0xf0` at 0x005595e9 / 0x005595ef): match.py 89.9% (ddk 89.2%),
residue = register allocation in the first nine carves and the fld operand order at 0x005597b1.

Its callees on the arm, in call order: 0x00563df0 (C4 match, bound as a root), 0x005645b0 (next stop by construction:
C3, raw 27.5%; rewritten, **BYTE-IDENTICAL** under rw9044, relocheck OK; values unchanged from the raw source, each store
checked against 0x005645b0..0x005646ba), 0x00564100 (C4 match, bound as a root). After 0x005595d0 returns, the chain goes
0x00559b50 -> 0x0055dca0 -> 0x0055f450 -> **0x0055F800** (held).

| arm | object build exe | result |
|---|---|---|
| RO_ROLOADRWC-a1, -a2 | a8577cac | exit 0xC0000005 after 1-2 s in the boot piz mount (not the race load): the private root had no `original\mashed_image.bin` (MASHED_PORTSTATE_IMAGE=1 loads it). Root-prep fault of this row, not a finding |
| RO_ROLOADRWC-v1 (VS2022 exe 3e6f95bd, control, same root) | | same fault, symbolized: `_RwCoreCrt_strcmp+0xa` <- `_PortTop_Bound_005504d0+0x26` <- `_PortTop_Bound_004b6640+0xd` <- `_PortTop_PizFs_Init_004b6540+0x28`, read of 0 |
| (fix) | | image staged with `re/tools/image/extract_image.py` from MASHED.exe.unpatched: sha256 81cc7775..., the same image RACE-LOAD-004E99B0's root carried |
| **RO_ROLOADRWC-a3** | a8577cac | exit 5634048 = **0x0055F800** after 6 s; race.n 0, reached false; ticks 300, warp at tick 300 (dn_warp -2402 at ckpt 0); replay self-test 22196 checks 0 fails; OT_TIMER self-test 2990 checks 0 failed |
| RO_ROLOADRWCC-c1 (count mode, reported apart) | a8577cac | 0x0055F800 returns 0 (MASHED_OT_RL_STOPS=count), then AV in `_PortTop_Bound_0055fe10+0xe` (write 0x4c, eax 0); race.n 0 |

catch_av.py (this folder, Frida exception handler) ran once before the image fix and caught nothing (the exe's own AV
handler logged the fault first, RwCore AV lines in the arm logs); it is kept as the tool, not as evidence.

## 2. Bodies, with class (RULE 9: match, replay and provisional apart)

match.py --bytes and relocheck.py on every source this row binds or edits (`scope_match.txt`):

| class | rva | source | match.py --bytes | relocheck |
|---|---|---|---|---|
| **match, new source** (pending promotion, re/promotions/RACE-LOAD-005595D0.tsv; `c4_reclass.py batch --tsv` dry run: 1 pass, 0 refused) | 0x005645b0 | re/match/rwl05/005645b0.c (rw9044) | BYTE-IDENTICAL, 267 B | OK |
| **match (existing C4)**, bound as roots | 0x00563df0, 0x00564100 | re/match/rwl05/00563df0.c (rw9044), 00564100.c (ddk) | BYTE-IDENTICAL | OK |
| **provisional** (NOT-PROVEN, PROVISIONAL.tsv, class P3, never C4) | 0x005595d0 | re/match/rwl05/005595d0.c (rw9044) | 89.9%, 1259 differing bytes | BAD (expected below 100%) |
| replay-C4 | none new | | | |

equiv.py (merged tool 1ed7ceb1a): 0x005595d0 NOT-PROVEN, first difference `call-args` at the 0x00563df0 call, arg 1 (the
load of param_2 +8, 0x005597a6 / 0x005597aa) through a memory term whose store sequence differs between the two bodies
(`equiv_005595d0.txt`). Caller scan (Ghidra + re/match, mashedmod/src): 0x00559b50 only (re/match/rwl05/00559b50.c,
Match/PortTop_00559b50.cpp), the result is discarded; it is not an admission because the verdict is NOT-PROVEN, so
listed provisional with that verdict line. PROVISIONAL.tsv: one new row 0x005595d0 (no earlier row for the key);
`git show HEAD:re/match/PROVISIONAL.tsv | cut -f1 | sort | uniq -d` prints nothing. prov_drop.py dry run: 0x005595d0 KEEP
(not byte-identical); the 99 DROP lines it prints are other rows' entries already on the head, untouched here.

## 3. Binding numbers

- Units reachable from a bound caller on the raceload plan: bind 302, reuse 162, stop 30 (head 194bcc3fe: bind 298,
  reuse 162, stop 31). Measured executing on the object-build arm (Frida count, section 0): 0x0040d270 1, 0x00559b50 1,
  0x005595d0 1, 0x005645b0 1, 0x0055f450 1.
- Pre-bound units (keep-alive only, Match/PortTop_BulkRefs.cpp): 125 caller-less bound bodies (write step).
- Bindable rows left unbound, with reason: 0x0055F800 (decision C / L-186, held: named stop, count mode only; its source
  re/match/rwl05/0055f800.c is C3, 1,486 B, and is owned by FIX-0055F800-CRASH, so this row did not edit it); 0x00487280
  (decision C); the other raceload stops not reached on any arm (plan.json).
- Listed unit -> 100% neighbour that fell back to its VS2022 body: **none** (005595d0.c defines one MATCH function).
- Dual bodies: ddkobj "dual body" 33 (unchanged). rva-lint findings 670 -> 672, all allowlisted, NEW 0.
- Rule lines (re/tools/bind/state/raceload/): `prov_bind 005595d0` (rules.tsv), roots +4 (005595d0, 005645b0, 00563df0,
  00564100). Generated with `write --roots-only` (2 passes: the first left 0x00563df0 / 0x00564100 as roots-only stops,
  then roots added), `externs` (0 sources), `sync` (rsp +4, allowlist +0), `samesrc` (12 pre-existing, none of this row's
  rvas), `prune` (dry run: allowlist - 0).
- **BINDINGS.tsv**: `bindings --profile raceload` (merged tool, after BIND-BINDINGS-BULK-DRIFT) would update 14 rows and
  add 304; the 14 include rows other profiles write (0x004a34b0, 0x0057c210 audio; 0x004b4550, 0x004c3d90, 0x004c52f0,
  0x00559c40, 0x00559ee0, 0x0055ab30, 0x0055ac00, 0x0055dff0 raceframe; 0x0041a8d0, 0x0055b940 bulk; 0x00495780; 0x00487280
  decision C). Reverted (BIND-BINDINGS-OTHER-DRIFT): BINDINGS.tsv is byte-identical to 194bcc3fe.

## 4. ddkobj check (object build of a43d60990's tree)

`[ddkobj summary] IDENTICAL 2473/2584  DIFFERENT 85  not-in-map 26  units linked 2459/2749  refusals 17
(externalized-static-register-convention=12, static-global-unmapped=1, wrapper-redefines-globals=4)  provisional kept VS2022
273 units + 7 fns  dual body 33  fn-addr refs ok 66 bad 0`. Against the head (drain 5): the DIFFERENT lists are equal
(diff of the two sorted lists empty), so there is no newly DIFFERENT unit to classify. New IDENTICAL units:
`_PortTop_Bound_00563df0`, `_PortTop_Bound_00564100`, `_PortTop_Bound_005645b0` (BYTECHECK.tsv, committed here). 0x005595d0:
skip:provisional, VS2022 body (provisional kept 272 -> 273 units). No refusal is this row's.

## 5. Checks run

| check | result |
|---|---|
| mashed_lock.py status before every build, check, selftest and arm | free each time |
| test-slot --status / C: free before builds | printed; commit 14.0 of 36.0 GB; C: 190 GB free |
| VS2022 build (`MASHED_NO_DEPLOY=1`) | Build OK (build_vs_1.log), first try |
| object build (`MASHED_DDKOBJ=1`) + ddkobj check | Build OK, section 4 |
| binder selftest | PASS, 0 FAIL (`binder_selftest.txt`) |
| knob boot kb1 (VS2022 exe, MASHED_ORIG_TOP=1 MASHED_DETERMINISTIC=1 MASHED_DET_FRAMES=600) | rc 0, 600 frames, first run |
| arm RO_ROLOADRWC-a3 (object build) | stop 0x0055F800, section 1 |
| count-mode arm RO_ROLOADRWCC-c1 (object build) | section 1 (reported apart) |
| Frida entry count (verify/bindgates_20261127/tools/count_body.py, object build, same knob set) | section 0 |
| CUT wall re-cut (verify/racepiz_20261127/cut_join.py on prov_anchor.json 4043240e...) | 82 (`cut_walls.tsv`, `cut_summary.txt`) |
| match.py --bytes + relocheck.py, 4 sources | section 2, `scope_match.txt` |
| equiv.py (merged tool) on 005595d0.c | NOT-PROVEN, `equiv_005595d0.txt` |
| c4_reclass.py batch --tsv re/promotions/RACE-LOAD-005595D0.tsv (dry run) | 1 pass (0x005645b0 match), 0 refused |
| prov_drop.py (dry run) | 0x005595d0 KEEP (`prov_drop.txt`) |
| PROVISIONAL.tsv duplicate keys on HEAD | none |
| rva-lint (scripts/lint_rva_bodies.py) | NEW 0 (`rvalint.txt`) |
| frida-<hash> folders in %LOCALAPPDATA%\Temp | 0 before the first harness run, 0 after the last: 0 deleted |
| G-CTRL / B / 12x4 | not run (row kind) |

## 6. Unfinished scope, next

- **0x0055F800** (caller 0x0055f450, RenderWare-Physics-3.7, 1,486 B, C3, re/match/rwl05/0055f800.c) is the next stop and
  is held (L-186). The race load cannot pass it in count mode (section 1). Moving G1 further on this path needs a decision
  to release 0x0055F800 for the race load the way L-186 released 0x005595D0. Its caller 0x0055f450 passes it a 0x424 B
  block from the call through RwGlobals +0x108 (re/match/rwl05/0055f450.c). Which pointer is NULL at the count-mode fault in
  0x0055fe10+0xe was not traced (no write watch on that run); the fault only shows that the load does not
  continue past the count-mode return.
- The raw g2s float defect class (float parameter stored or passed through an integer-typed slot) appeared again here: the
  remaining RenderWare-Physics raw sources on this path deserve the same check before they are bound.
- BINDINGS.tsv raceload rows: left until the cross-profile drift is fixed (section 3).
- No [UNCERTAIN] line added.

## 7. Raw files (`D:/MashedWT/RACE-LOAD-005595D0_data`)

| file | sha256 |
|---|---|
| build_vs_1.log | 9a3bca9796fd430b389b0cd6d5776f01265a687a9955d09c4fd421daaaf91f33 |
| build_ddk_1.log | 2c0576ef9ba4bfecfe4026dcd512e55f4724427feab2c73f3feaebd9695793c8 |
| kb1.log / kb1.console.txt | 82c9db7754e5b0346ba69013d432f5ae68db0f74efd53020db79defab3df079e / a73eb02212881e84265c649a20b8d1b0fc83c4d8558e1342845fecf09b920216 |
| RO_ROLOADRWC-a1.log / -a2.log (no image) | 18cdba2a8926e7129016cd9af7b81d4d56ea2612a2fe3ebe3a66776a7db46a4b / a789094c5000b3f327de46f58eff8aa768729603e8ee09bf42d7dd9e4c30d5cd |
| RO_ROLOADRWC-v1.log (VS2022 control, no image) | 0af52c9ba7bdbbc74a50bc72e3df450ca4fb6e360704db88af79a175b48dafb9 |
| RO_ROLOADRWC-a3.log / meta.json / ticks.bin | 4ec573e10f0dafae8f8a77d569d6921e041da8ece217535e64eaf4580e2ba196 / d240138879694f0a60f251e665ffe0d2a25251f7e3e23849641291123c6e550c / f4ee215c07b6b95790bae93ea0697274ceb0a58915a672ca4bd2cd5f02648e39 |
| RO_ROLOADRWCC-c1.log / meta.json | ba98554a0e9d5f551b0eef14ee339d792bafe7b69bb39e47145c263f1157b4f0 / a76ffc1bef34037babde274b0104ce51b5d3fe389fab3712aedcb3c966b854a0 |
| count_c1.txt | ddea8681b78aedad728e09ba21b1d164a67564fa6172370a3ae24eedc2d7a6b4 |
| catch_c1.txt | b56a5f22077a53e86b95a7ebc5ec2c989d1b964c1ddfccd7a55b83b0ebd3d832 |
| bindings_other_drift.txt (the 14 rows) | c1bdcdbbb6352b983d153ebf8bb18f049121ae684b21919a30a0a4bac6763897 |
| frida_before.txt / frida_after.txt | e3b0c442... (empty) / e3b0c442... (empty) |
| root original\mashed_image.bin | 81cc77758ffe93ac0b681eb1fed3d63912d25e7d059503af6d4f871dea9afcd8 |
| worktree mashedmod/build/ddkobj/mashed_re_ddk.exe | a8577cac61848f0c12fd3f4760dc6c6994375f67866bc09edad24b02885a7501 |
| worktree mashedmod/build/mashed_re.exe | 3e6f95bd00abc9f3ee1160e8e54e69c81c76a80d7e285d84160adb9c736b0143 |
| BYTECHECK.tsv (committed here) | d7958f70e05223dc85f8e1dffc269f74db9b116c5ce9bf1105a8f8082851ac98 |
| census prov_anchor.json (RACE-PIZ-DEVICE, read) | 4043240e0ec2b0b1... (D:/MashedWT/RACE-PIZ-DEVICE_data/census/c1/prov_anchor.json) |

Committed here: this RESULT, PREREG, equiv_005595d0.txt, scope_match.txt, cut_walls.tsv, cut_summary.txt,
binder_selftest.txt, prov_drop.txt, rvalint.txt, BYTECHECK.tsv, plan_w2.txt (binder listing), catch_av.py.
