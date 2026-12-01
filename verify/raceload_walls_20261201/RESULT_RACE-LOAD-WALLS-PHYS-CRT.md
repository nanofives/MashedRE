**Not met as a wall count (Decision B): the race-load cut stays at 82 walls (none of the 17 is bound by this row, a binder row binds them). Classes moved on the same census: c4_unbound 50 -> 52, source_not_c4 21 -> 21, no_source 10 -> 8.**

# RESULT RACE-LOAD-WALLS-PHYS-CRT (run 58, G1c, 2026-12-01)

Match-only row. Branch `orch/RACE-LOAD-WALLS-PHYS-CRT` from `orch/integration` @ 9151b7651. No build, no game run, no Frida
harness, no `original\` write, no `re/tools/bind/state` edit, no `porttop_bind.py` run, no tracker edit (promotions go through
`re/promotions/RACE-LOAD-WALLS-PHYS-CRT.tsv`, dry run only). Gates: not run (top-down / match row, no exe TU includes any source
changed here: `grep '#include.*re/match/...'` over `mashedmod/` finds none of them).

Scope: 19 walls given; **0x0055f520 and 0x0055f670 moved to FIX-0055F800-CRASH by L0** (mid-run, not touched: only read-only
match.py / equiv.py runs before the message). Done count is over the remaining **17**.

## 1. Per wall

Replay evidence first (L-184), grep of `re/orchestrator/UNCERTAIN_REGISTER.md` and the VERDICTS tables per RVA (L-189):
UNCERTAIN_REGISTER had no hit for any of the 19. VERDICTS hits: `verify/provinsitu_ref1_20261121/VERDICTS.tsv` (the 11
RW-Physics rows), `verify/c4rlibid_20261107/dryrun_verdicts.tsv` (the 7 CRT / Lua libid refusals),
`re/analysis/c2gen/_evidence/batchB/verdict.tsv` (C2 plate PASS rows, no bearing). The write-set leg of every replay
IDENTICAL row is `escapes` (`verify/provinsitu_ref1_20261121/WS_CUT.tsv`), so no wall has a replay-C4 route.

| RVA | calls | before | replay (VERDICTS.tsv) | new state | evidence |
|---|---|---|---|---|---|
| 0x0055ded0 | 60 | source_not_c4, 98.4% | IDENTICAL-FOR-600 | **ADMITTED** EQUIV [SIB], source unchanged (98.4%, the one residual is `[edx+eax-0xc]` vs `[eax+edx-0xc]`; 20 more spellings and struct forms tried, none moves it) | equiv_final.txt; equiv_dyn default SAME 15 / inc 17 / diff 0, seeded INCONCLUSIVE 32 |
| 0x0055b940 | 39 | source_not_c4, 23.4% | CRASH (eip 0) | **C4 by match** (promotion TSV): source rewritten from the listing, 329 B BYTE-IDENTICAL, relocheck OK 5/0 | match_final.txt, c4_reclass_dryrun.txt |
| 0x0055bbf0 | 39 | source_not_c4, 15.9% | CRASH (read 0xc at body+0x1c) | **PROVISIONAL** (P3), source rewritten, 66.7% | PROVISIONAL.tsv line, equiv_final.txt |
| 0x00559c40 | 36 | source_not_c4, 42.4% | IDENTICAL-FOR-600 (old source) | **PROVISIONAL** (P3), source rewritten, 66.1% | PROVISIONAL.tsv line |
| 0x004bb7a0 | 35 | no_source | not run | **PROVISIONAL**: new source, Lua 4.0 `read_string` verbatim, 99.6% (one store scheduled across a push), relocheck OK 11/0; equiv.py did not return in 90 min (stopped) | re/match/walls58/004bb7a0.c |
| 0x004bcfc0 | 35 | no_source | not run | **C4 by match** (promotion TSV): Lua 4.0 `code_string`, 31 B BYTE-IDENTICAL, relocheck OK 2/0 | re/match/walls58/004bcfc0.c |
| 0x004acd00 `_memmove` | 30 | no_source | - | **untouched**: no route (section 3) | crt_boot.tsv (raw), asmsym check below |
| 0x004a5c8a `__cftof` | 11 | no_source | - | **untouched**: no route (section 3) | verify/c4rlibid_20261107/crt_libcmt.tsv |
| 0x004ad03d `__fptostr` | 11 | no_source | - | **untouched** (section 3) | same |
| 0x004ad16e `__fltout2` | 11 | no_source | - | **untouched** (section 3) | same |
| 0x004b0a43 `$I10_OUTPUT` | 11 | no_source | - | **untouched** (section 3) | same |
| 0x004a3a90 `_strncmp` | 2 | no_source | - | **untouched** (section 3) | same |
| 0x0055f520 | 2 | source_not_c4 | IDENTICAL-FOR-600 | **moved to FIX-0055F800-CRASH by L0** | - |
| 0x0055f670 | 1 | source_not_c4 | IDENTICAL-FOR-600 | **moved to FIX-0055F800-CRASH by L0** | - |
| 0x00567350 | 1 | source_not_c4, 8.2% | IDENTICAL-FOR-600 (this source) | **PROVISIONAL**, existing source unchanged | PROVISIONAL.tsv line |
| 0x005676f0 | 1 | source_not_c4, 4.0% | IDENTICAL-FOR-600 (this source) | **PROVISIONAL**, existing source unchanged | PROVISIONAL.tsv line |
| 0x00568d20 | 1 | source_not_c4, 51.4% | IDENTICAL-FOR-600 (this source) | **PROVISIONAL**, existing source unchanged | PROVISIONAL.tsv line |
| 0x00574920 | 1 | source_not_c4, 12.5% | NOT-WIRED | **PROVISIONAL**, source rewritten (`__try` + inline asm CPUID); whole symbol 129 B BYTE-IDENTICAL, not C4 (asm-only body in a C frame) | match_final.txt |
| 0x00574a20 | 1 | source_not_c4, 48.1% | NOT-WIRED | **PROVISIONAL** (P3), source rewritten, 96.2% | PROVISIONAL.tsv line |

**Count over the 17:** C4 by match 2 (0x0055b940, 0x004bcfc0); libid 0; replay-C4 0; ADMITTED 1 (0x0055ded0); PROVISIONAL
8 (0x0055bbf0, 0x00559c40, 0x004bb7a0, 0x00567350, 0x005676f0, 0x00568d20, 0x00574920, 0x00574a20); untouched 6 (0x004acd00 and the five CRT rows). Moved (any new state) 11 of 17.

## 2. What each new source fixes

- **0x0055b940** (PhysicsBodySetMass). The raw Ghidra body passed `&local_1c` to FUN_0055bbf0, which writes 7 floats
  (inertia + axes quaternion) through it, while the 7 Ghidra scalars were laid out by the compiler freely. That matches the
  replay CRASH with eip 0 and no body address on the stack [UNCERTAIN: cause by reading, register line]. The new source uses
  struct locals (`V3 com` at the frame base, `Principal pr` at +0xc, the layout of the pushes at 0x0055b943..0x0055b954),
  float literals 0.0f / FLT_MIN / FLT_MAX for 0x005d757c / 0x005ceabc / 0x005ceac0 (bytes read from the anchor: 00000000,
  00008000, ffff7f7f). 100% on the first compile.
- **0x0055bbf0**. The h1 body read `param_1[0x17]` (the +0x5c vtable pointer) as a float and converted it through `_ftol`
  before the indirect call; the replay CRASH reads 0xc at body+0x1c. The new source: vtable call `(b, q, &v)` with the float
  result kept, the `+0x40 & 2` test, `FUN_00546b10(&t, b)`, RtQuatMultiply macro form (dot, cross, two IncrementScaled) into a
  temporary copied back to `q+0xc` (the four integer moves 0x0055bcd5..0x0055bcf3), then the point transform. Frame, calls,
  sum trees and stores match; every fmul has its operands the other way round (`fld local; fmul [edi+..]` vs
  `fld [edi+..]; fmul local`). Declaration order, pointer temps, operand order in the source and the rw9044 toolchain do not
  move it (6 variants). x87 order is never admitted, so PROVISIONAL. equiv_dyn: memory writes, call events, fpsw and ST0 equal
  in all 32 random runs; 15 runs differ only in popped ST5..ST7.
- **0x00559c40** (PhysicsSceneBodyRegister). Typed scene / body structs, byte-offset bit-array indexing, the 0x10 / 0x14 /
  0x18 vtable slots. 42.4 -> 66.1%. equiv: `call-regargs` at the 0x18 vtable call; with `--relax-icall` (information only, an
  admission needing it is a decision row) still NOT-PROVEN at the branch on that call's result. equiv_dyn SAME 32/32.
- **0x004bb7a0** = Lua 4.0 `read_string` (llex.c:229), body copied verbatim from the vendored `mashedmod/deps/lua-4.0`. Identity:
  `luaO_openspace(L, 0x8a)` at 0x004bb7b1 (checkbuffer 10 + EXTRABUFF 128), TK_STRING 0x11b at 0x004bb9a3 / 0x004bb9d6, the
  escape switch, `luaS_newlstr(L, Mbuffer+1, l-3)` at 0x004bba4a. 99.6%, 254/254 instructions: one constant store
  `mov [esp+0x18], 0xb` (l+10 kept in the dead LS argument slot) is scheduled after `push ebx` in the original, before it in
  ours (7 bytes). relocheck OK 11/0. The DDK `<ctype.h>` isdigit is written out (`__mb_cur_max` 0x006169e0, `_pctype`
  0x006169cc, `_isctype` 0x004b0068).
- **0x004bcfc0** = Lua 4.0 `code_string` (lparser.c:134): calls 0x004bcfe0 `string_constant(ls->fs, s)` then 0x004bf0f0
  `luaK_kstr`. The libid pass had paired this address with `new_localvarstr` (`verify/c4rlibid_20261107/lua.tsv`), the
  wrong function.
- **0x00574a20**. The raw body called a Ghidra pseudo-intrinsic `cpuid_Version_info` and an unresolved `strncmp`. New:
  strncmp = 0x004a3a90, CPUID leaf 1 EDX bit 25 as inline asm, strings through their image addresses 0x00618448 /
  0x00618438. 96.2%: the original zeroes `0x007dc8d4` through EAX; the source returns int (0, or 0x005749b0's result) to get
  that [UNCERTAIN: callers ignore EAX, register line]. equiv: `unsupported: instruction cpuid`; equiv_dyn SAME 32/32.
- **0x00574920**. `__try { __asm cpuid leaf 0 }` / `__except(1) return 0`. Whole symbol 129 B BYTE-IDENTICAL (relocheck OK 1,
  `__except_handler3` / `__except_list` unchecked): the 71.1% instruction score is the extent cut, pc_funcs ends the function at
  0x0057497e before its own filter and handler (0x0057497e..0x005749a0). Not C4 by match: a body that is only inline asm in a
  C frame (re/CONFIDENCE.md, SimGolf G26).
- All 11 sources listed above compile as C++ under VS2022 with `/TP /DMATCH_PORT=1 /arch:IA32` (CXX-OK 11/11, logs in
  `D:\MashedWT\RACE-LOAD-WALLS-PHYS-CRT_data\cxx\`).

## 3. Why six walls are untouched (no route this session)

- **0x004acd00 `_memmove`** (boot row, 672 B). libmatch never pairs it: libmatch indexes only COFF function symbols (type
  0x20) and MASM objects carry type 0. Compared directly (scratch script, relocations masked): DDK `libcmt.lib`
  `obj\i386\memmove.obj` `_memmove` is 821 B with comp.id 64/9210 and differs from +0x1c (411 bytes). The anchor's MASM
  objects are 64/9466 (RESULT_LIB-IDENTITY Rich header), so the game's memmove is a later CRT revision. match.py compiles C
  only, and an asm transcription is not C4. No route.
- **0x004a5c8a `__cftof`, 0x004ad03d `__fptostr`, 0x004ad16e `__fltout2`, 0x004b0a43 `$I10_OUTPUT`, 0x004a3a90 `_strncmp`**.
  libid against the DDK libcmt `differs` (crt_libcmt.tsv: frame `sub esp, 0x2c` vs `0x28` for the first, a branch
  displacement after an earlier size change for the others). The anchor's `__cftof` keeps an ebp frame with a /GS cookie
  (`mov eax, [0x00616038]; xor eax, [ebp+4]` at 0x004a5c90) and passes `pflt` to the static 0x004a5bee in EAX
  (0x004a5cd6..0x004a5cd9). The CRT source of that revision is not vendored (L-67 waives CRT for the port count). `_strncmp`
  uses `jecxz` (an asm member). A C source under match.py with `/GS` was not tried (unfinished scope, section 6).

## 4. Match tables, promotions, register

- `re/match/ADMITTED.tsv`: + 0x0055ded0 (EQUIV [SIB], tool commit 1ed7ceb1a, source commit 54512417d).
- `re/match/PROVISIONAL.tsv`: + 0x0055bbf0, 0x00559c40, 0x00567350, 0x005676f0, 0x00568d20, 0x00574920, 0x00574a20, 0x004bb7a0, one row
  per RVA, `cut -f1 | sort | uniq -d` empty on the committed file.
- `re/promotions/RACE-LOAD-WALLS-PHYS-CRT.tsv`: 0x0055b940, 0x004bcfc0 route match. `c4_reclass.py batch --tsv` dry run:
  2 PASS, 0 refused (`c4_reclass_dryrun.txt`).
- `re/orchestrator/UNCERTAIN_REGISTER.md`: 3 lines (P3 sources of 0x0055bbf0 / 0x00559c40; the two replay CRASH causes;
  0x00574a20's int return).

## 5. Checks run

| check | result |
|---|---|
| match.py (and --bytes) on all 11 sources | `match_final.txt` (0x0055b940, 0x004bcfc0 BYTE-IDENTICAL; 0x00574920 whole symbol BYTE-IDENTICAL) |
| relocheck.py on all 11 | OK on 9; BAD on 0x00559c40 and 0x00574a20 (instruction shift of a non-100% body) |
| equiv.py (tool 1ed7ceb1a) | `equiv_final.txt` (8 functions); 0x004bb7a0: no verdict, stopped at the 90 min limit |
| equiv_dyn.py | 0x0055ded0 SAME 15/inc 17; 0x0055bbf0 same 17 / diff 15 (popped x87 slots only); 0x00559c40 SAME 32; 0x00574a20 SAME 32; 0x00574920 DIFFERS 32/32 at memory 0x00000000 only (8 B, the fs:[0] SEH chain slot under the harness; scope table and `__except_handler3` relocations are relocheck-unchecked) [UNCERTAIN: no other difference examined]; 0x004bb7a0 not returned in 30 min (stopped) |
| c4_reclass.py batch --tsv (dry run) | 2 PASS |
| VS2022 C++ compile of the 11 sources | CXX-OK 11/11 |
| cut_join.py on prov_anchor.json 4043240e0ec2b0b1 | 82 walls; c4_unbound 52, source_not_c4 21, no_source 8, no_row 1 (`cut_summary_after.txt`, `cut_walls_after.tsv`) |
| ddkobj check, build, selftest, game arm, Frida | not run (match-only row; no exe TU includes a changed source). Frida temp folders: no harness run, 0 created, 0 deleted |

Raw data (not committed): `D:\MashedWT\RACE-LOAD-WALLS-PHYS-CRT_data\`: crt_boot.tsv (libmatch boot rows vs DDK libcmt,
sha256 ea034abd69e6b97504e825b0d7751f7064a1f4a8b75d6cfe4ea5ff2466cf1ca0), equiv_004bb7a0.txt (empty: stopped), cxx\*.log,
prov_drop_full.txt. Census read: D:/MashedWT/RACE-PIZ-DEVICE_data/census/c1/prov_anchor.json sha256
4043240e0ec2b0b1b848a1e4d41ec86cd95128796b601d1f1ff0c6fb2d8f8fbb. `prov_drop.py` dry run: no DROP among the rows added
here (all KEEP not-included, no exe TU includes them; `prov_drop.txt`).

## 6. Unfinished scope (new open row RACE-LOAD-WALLS-PHYS-CRT-2)

- 0x0055ded0 SIB order (98.4%), 0x004bb7a0 push/store schedule (99.6%), 0x00574a20 zero store through EAX (96.2%): near
  misses to C4.
- 0x0055bbf0 fmul operand order (66.7%), 0x00559c40 (66.1%): x87 / scheduling; in-situ replay of the new sources.
- 0x00567350 (8.2%), 0x005676f0 (4.0%), 0x00568d20 (51.4%): raw sources not worked.
- The five CRT walls and `_memmove`: try match.py with `/GS` on C sources of the VS.NET 2002 CRT float-format path (the
  register-passed static callee 0x004a5bee is already identical to the DDK member, so the convention is reproducible from
  some build), or file them as no-route under L-67.
