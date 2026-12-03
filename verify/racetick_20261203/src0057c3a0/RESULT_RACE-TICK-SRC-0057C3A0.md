MATCHED: 0x0057C3A0 (79 B) and its pair 0x0057C3F0 (43 B) are BYTE-IDENTICAL under the DDK with relocheck OK. Both are bound on the
RW core path (RwCore_Bodies.tsv: missing -> RwCore_0057c3a0 / RwCore_0057c3f0). No arm ran in this row (source + binding inputs
only), so it makes no load, tick or compare claim: the stack worker's next arm measures where the stop moves.

state: (2026-12-03) done: sources, pc_funcs rows, RW core regen, refs step, C1 rows, promotion TSV committed on orch/RACE-TICK-SRC-0057C3A0 (D:\MashedWT\RACE-TICK-SRC-0057C3A0,
locked). Builds and selftest: sections 5a-5b.

# RESULT RACE-TICK-SRC-0057C3A0 (run 63, worker, branched from orch/RACE-BIND-63 @ 2716c648d)

Worker claude-opus-5-5 medium on claude3 (CLAUDE_CONFIG_DIR C:\Users\maria\.claude-account3). Row kind: match-only + RW core
binding inputs for the stack (L-124: RW on the top-down path is the matched RW core; no librw binding added).

## 1. What 0x0057C3A0 is

- Ghidra has no function entry there (decomp_pc.py --create, transient create on Mashed_pool10: "0x0057c3a0 is not a function
  entry", size 79). Not in re/console/pc_funcs.csv before this row: match.py refused ("no Ghidra size for 0x0057c3a0").
  Extents from the transient create and the image bytes: 0x0057c3a0..0x0057c3ee (79 B, `ret` at 0x0057c3ee, 0x90 pad at 0x0057c3ef),
  0x0057c3f0..0x0057c41a (43 B, `ret` at 0x0057c41a, pad 0x0057c41b..0x0057c41f, next entry 0x0057c420).
- The only references to either address in MASHED.exe.unpatched are two data dwords: 0x0062404c = 0x0057c3a0 and
  0x00624050 = 0x0057c3f0 (byte search over the mapped image). They sit in a 7-dword record at 0x0062403c:
  `0x0062403c 0, 0x00624040 0x0062405c (-> ASCII "rwpOBJTYPEBODY" at 0x0062405c), 0x00624044 0xffffffff, 0x00624048 0,
  0x0062404c 0x0057c3a0, 0x00624050 0x0057c3f0, 0x00624054 0x0057c590, 0x00624058 0x0057c5a0`.
- 0x0057c300 (hooks.csv RWP37BodyCreate) stores that record's address into a new object: `mov dword ptr [esi], 0x62403c` at 0x0057c31a.
- Body of 0x0057c3a0 (disassembly 0x0057c3a0..0x0057c3ee): reads rec = *obj; if rec[+0xc] < rec[+0x8] (unsigned, `jae` at 0x0057c3bb)
  it calls 0x0055b030(obj[+0x24], obj[+0x4], (*(obj+0x10))[+0x8]) (call at 0x0057c3c4), stores the result at (*(obj+0x10))[+0x4],
  increments rec[+0xc], writes 0 to 0x007dc8dc (0x0057c3d8); returns obj when the call result is non-zero, else 0 (neg/sbb/and,
  0x0057c3e2..0x0057c3e7).
- Body of 0x0057c3f0: calls 0x0055b060((*(obj+0x10))[+0x4]) (0x0057c3fc), zeroes (*(obj+0x10))[+0x4], decrements rec[+0xc], returns obj.
- Library identity (libid route): hooks.csv has 1128 c4=libid rows and none of them is in third-party-library[RenderWare-Physics-3.7]
  (grep), so this band has no library object that libmatch.py has matched; the match route was used instead.

## 2. Caller on the race path

- Static: the one indirect call through record slot +0x10 found in the RW physics band 0x00550000..0x00590000 (capstone sweep of
  every pc_funcs entry there for `call dword ptr [reg + 0x10]`, excluding RwGlobals 0x007d3ff8: hits 0x00550fad `[ebx+0x10]`,
  0x0055a754 `[edx+0x10]`, 0x0055bdca `[edx+0x10]`; the 0x00550fad / 0x0055bdca receivers were not examined) that loads the
  slot from the object's first dword is 0x0055a754 in FUN_0055a1f0: `mov edx, dword ptr [esi]` (0x0055a751), `push esi`, `call dword ptr [edx + 0x10]` (0x0055a754), after the same
  count/limit compare on [ebp+0x4c] / [ebp+0x48] (0x0055a747..0x0055a74f).
- [UNCERTAIN] that 0x0055a754 is the call site the RO_RFWAD-x3 stop came from: the stop line (verify/racetick_20261203/stack63/
  arm_RO_RFWAD-x3.md, log line 682) carries no return address. Test: the stack's next arm with the code trap on logs the first
  call of RwCore_0057c3a0 with _ReturnAddress(). Registered in re/orchestrator/UNCERTAIN_REGISTER.md.

## 3. Sources and checks

| rva | source | match.py --bytes | relocheck |
|---|---|---|---|
| 0x0057c3a0 | re/match/racetick/0057c3a0.c | 100.0% (regs 100.0%, ops 100.0%), 33/33 ins, 79 B whole symbol, 0 differing unmasked bytes: BYTE-IDENTICAL | OK checked=2 unchecked=0 |
| 0x0057c3f0 | re/match/racetick/0057c3f0.c | 100.0%, 16/16 ins, 43 B, 0 differing unmasked bytes: BYTE-IDENTICAL | OK checked=1 unchecked=0 |

Toolchain ddk (XP DDK cl 13.00.9176 / c2 13.00.9178), flags /O2 /Ob1 /G5 (the neighbouring band's recorded flags, e.g.
re/match/rwl06/0057c440.c). Run from the D: worktree with MASHED_MATCH_MAIN=C:\Users\maria\Desktop\Proyectos\Mashed.
0x0057c3a0 path to 100%: decomp form 47.1% -> ternary return 57.6% -> four loads hoisted into locals 87.9% (7 bytes) -> param_1[1]
through a block local 100%. rw9044 toolchain gave the same 57.6% on the ternary form (not used).

## 4. Binding inputs (for the stack worker)

- re/console/pc_funcs.csv +2 rows (0x0057c3a0 79 B, 0x0057c3f0 43 B).
- verify/rwccorerun_20261111/gen_rwcore_tus.py: EXT FUN_0055b030 -> PortTop_Bound_0055b030, FUN_0055b060 -> PortTop_Bound_0055b060
  (both the exe's one body of the rva, Match/PortTop_0055b030.cpp / PortTop_0055b060.cpp, c4=match, verify/porttop_20261108/BINDINGS.tsv).
  Without them the generator printed `UNBOUND non-RW: FUN_0055b030, FUN_0055b060`.
- Regenerated with the tools (gen_rwcore_tus.py, then `porttop_bind.py write --profile renderframe`, which restores the
  RwCore_00492e90.cpp selectors that gen_rwcore_tus.py rewrites): RwCore_0057c3a0.cpp / RwCore_0057c3f0.cpp new; RwCore_DataSeed.inc
  RWC_FIX 0x0062404c / 0x00624050 now point at RwCore_0057c3a0 / RwCore_0057c3f0; RwCore_Missing.cpp -2 stops; RwCore_Bodies.tsv
  missing -> provisional (the generator's label for a source with no match_ledger row: 0x004ccef0, a byte match, carries the same
  label); PROVISIONAL_RWC.tsv +2; CODEPTR_RULE.tsv -2 and LIFT_REFUSED.tsv -2 (both rvas now have a body); dual_copy_allowlist +2
  ORIGTOP-ONLY DUP-IN-TARGET lines (written by the binder: Collision/RwpVtableKV2.cpp holds the hand-path copy).
  `porttop_bind.py sync --profile renderframe` reported rsp -0/+0, allowlist +2; `write --profile renderframe`: 1 file changed
  (RwCore_00492e90.cpp, back to the HEAD text).
- mashedmod/exe_sources.rsp: gen_rwcore_tus.py moves its generated block (UNCERTAIN_REGISTER line 134, same line set). The line
  sets of HEAD and the generator output differ only by the 2 new TUs (sorted diff), so the committed rsp keeps HEAD's order with the
  2 lines inserted where the generator put them (after RwCore_004c45f0.cpp): no link-order change for the stack.
- Promotion TSV re/promotions/RACE-TICK-SRC-0057C3A0.tsv (route match, 2 rows); hooks.csv C1 rows via re/tools/c1_add.py.

## 5. Next walls (callees with no exe body)

- 0x0055b080: 0x0055b030 calls it when 0x00559bc0 returns non-zero (re/match/rwl05/0055b030.c). Its exe symbol is the bulk named stop
  PortTop_BulkStop_0055b080 (verify/porttop_20261108/BINDINGS.tsv: missing). Source re/match/rwl05/0055b080.c is 14.5% (raw g2s, 1047 B,
  CXXFAIL, match_ledger REFUSED). This is the next stop on the create path once 0x00559bc0 returns non-zero.
- 0x0055b060 -> 0x00559be0 (bound, c4=match); 0x0055b030 -> 0x00559bc0 (bound, c4=match). Destroy path 0x0057c3f0 has no unbound callee.
- Record slots +0x18 / +0x1c: 0x0057c590 (exe alias PortTop_Bound_0057c420) and 0x0057c5a0 (lift) already have bodies.

- `porttop_bind.py refs --profile raceload` (the binder's own refs step): PortTop_BulkRefs.cpp drops the two keep-alive anchors
  `/include:_PortTop_Keep_0055b030` and `_0055b060`, since both bodies now have a bound caller (RwCore_0057c3a0 / RwCore_0057c3f0 via EXT).

## 5a. Checks run (all in D:\MashedWT\RACE-TICK-SRC-0057C3A0, MASHED_MATCH_MAIN = the main checkout, MASHED_NO_DEPLOY=1)

| check | result |
|---|---|
| match.py --bytes, relocheck.py | section 3: both BYTE-IDENTICAL, relocheck OK |
| c4_reclass.py batch --tsv re/promotions/RACE-TICK-SRC-0057C3A0.tsv (dry run) | 2 pass, 0 refused (byte-identical 79 B relocheck OK (2/0); 43 B relocheck OK (1/0)) |
| VS2022 build (mashedmod\build.bat) | Build OK, RwCore_0057c3a0.cpp / RwCore_0057c3f0.cpp compiled, 0 errors (incremental, not evidence) |
| object build (MASHED_DDKOBJ=1, MASHED_VC7DDK = main checkout's tools\vc7ddk; without it the Lua DDK step fails from D:) | link rc 0; ddkobj check IDENTICAL 2794/2973, DIFFERENT 127, not-in-map 52, refusals 20 (externalized-static-register-convention 14, static-global-unmapped 2, wrapper-redefines-globals 4); _RwCore_0057c3a0 (80 B) and _RwCore_0057c3f0 (48 B) IDENTICAL in BYTECHECK.tsv; neither rva in the DIFFERENT list (incremental, not evidence) |
| porttop_bind.py selftest --applied | before the refs step: FAIL 1 (raceload refs: 282 caller-less, PortTop_BulkRefs.cpp DIFFERENT); the same command on the base c4e3b9298 with this row's changes stashed: PASS (284 caller-less, BulkRefs IDENTICAL); after the refs step: PASS (282, BulkRefs IDENTICAL) |

No ddkobj check of the base 2716c648d was run, so the DIFFERENT 127 / refusals 20 are not compared against a stack baseline here;
the row adds two units, both IDENTICAL, and changes no other source.

## 5b. Rebuild after the refs step

VS2022 build: Build OK, 0 `error C` / `error LNK` lines. Object build: link rc 0, ddkobj IDENTICAL 2794/2973, DIFFERENT 127 (same
list), not-in-map 52 (incremental, not evidence). Build logs are under the worktree's log\w0057\ (git-ignored).

## 6. Not done / not run

- No game arm (rule 45: a scored arm or stop report needs a clean build of the merged stack; that is the STACK worker's).
- Next wall 0x0055b080 (section 5) not worked: 1047 B at 14.5%, outside this row.
- Frida temp folders: no harness run in this row, none created.
