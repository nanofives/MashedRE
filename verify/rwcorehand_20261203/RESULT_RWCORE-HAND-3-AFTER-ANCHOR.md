# RESULT RWCORE-HAND-3-AFTER-ANCHOR (run 62, claude3, Opus 5.5 medium, 2026-12-03)

The three RW-core hand bodies that run after the race anchor on RFWA (verify/raceload_20261203/placeholders/PLACEHOLDERS_followup.md
on orch/PLACEHOLDERS-RFWA-62), smallest first. Branch orch/RWCORE-HAND-3-AFTER-ANCHOR from orch/integration f4cd2d7c6, worktree
D:\MashedWT\RWCORE-HAND-3-AFTER-ANCHOR; match.py / relocheck with MASHED_MATCH_MAIN = the main checkout (read-only; tools\vc7ddk).
RwCore defines are not edited (the stack worker switches them). Note for Git Bash: MSYS_NO_PATHCONV=1 is needed, or `--flags "/O2"`
becomes a path.

## 1. 0x004ccef0 (14 B, RwGlobals +0x108 malloc thunk): BYTE-IDENTICAL, relocheck OK

- Before: re/match/s20/004ccef0.c 0.0%: the DDK emits `jmp 0x004a45fb` (tail call); the original is `mov eax,[esp+4] / push eax /
  call 0x004a45fb / add esp,4 / ret` (0x004ccef0..0x004ccefd).
- Flags tried with the one-parameter source (all DDK): /O2 /Ob1 /G5, /O1, /O2 /Oy-, /Og /Oi /Ot, /Ot, /Oi, /G6, /Od, /GZ, /Ogty,
  /Ogsy, /Oxs: none gives the original (best 50%, /Od and /Ot forms).
- Lever: the RW memory-function signature, `void *FUN_004ccef0(unsigned int param_1, unsigned int hint)` with `hint` unread. With
  two parameters the DDK keeps call / add esp,4 / ret under the TU's recorded /O2 /Ob1 /G5 (observed with match.py; why cl 13.00
  drops the tail call here is not established). Variants with a local (`p = ...; return p;`) and `(void)hint;` give the same bytes. The hand body RwCoreHand_004ccef0 (RwCore/RwCore_Hand.cpp:38) already has the same pair.
- match.py --bytes: 100.0%, 14 B whole symbol, 0 differing unmasked bytes, BYTE-IDENTICAL. relocheck.py: OK (checked 1, unchecked 0).
- Promotion: re/promotions/RWCORE-HAND-3-AFTER-ANCHOR.tsv (route match); `c4_reclass.py batch --tsv` dry run: PASS, C1 -> C4.
- No exe TU includes re/match/s20/004ccef0.c (grep: only a comment in re/tools/bind/state/audio/rules.tsv:88), so this commit moves
  no build. Switching RwCore_004cce20.cpp:10 / PortTop_005aea60.cpp:11 from RwCoreHand_004ccef0 to this body is the stack's step;
  the body calls 0x004a45fb (CRT malloc) where the hand body calls std::malloc.

## 2. 0x005cb2a0 (355 B, 4x3 matrix multiply, RwGlobals matrix slot): no C4 route; the hand body is byte-identical

- The original is hand-written x87 assembly: `push ebp / mov ebp,esp / push eax / push ebx / push ecx`, operands kept on the FPU
  stack with fmul st(n) / fxch (0x005cb2a0..0x005cb402). The existing C source re/match/s28/005cb2a0.c stays at 15.6% (match.py
  --bytes 2026-12-03: 384 of 405 B differ, relocheck OK). [UNCERTAIN] that no C source can reproduce a prologue that saves eax / ebx /
  ecx: this rests on the listing and on the source header's "hand-written x87 assembly" (MATCH-S28), not on an exhaustive search.
- libid: no RenderWare library object or assembly source is vendored (every c4=libid row in hooks.csv is d3dx9, DirectShow,
  libpng, Lua, CRT, qhull or zlib; no rwcore*.lib or *.asm under mashedmod/deps, re/prior_art).
- The exe's body RwCoreHand_005cb2a0 (RwCore/RwCore_Hand.cpp:197, naked __asm) is byte-identical to the original: 0 of 355 B
  differ (clean object build of 5808ab292, mashed_re_ddk.exe at its map address, against MASHED.exe.unpatched). It is a verbatim
  transcription, so the match route refuses it (CLAUDE.md: a naked inline-asm transcription is not C4).
- In-situ ref1 replay: not run. The body is the original's own 355 bytes, so a swap into the original replays identical code.
- PROVISIONAL.tsv: the existing 0x005cb2a0 line is replaced (one row per RVA): instructions that differ = none (0 of 355 B),
  status provisional, never C4. No promotion row.

## 3. 0x004cca80 (286 B, RW free-list entry allocator): not matched; best source 43.6%, in-situ replay IDENTICAL-FOR-N 600 of 600, PROVISIONAL

- New source re/match/rwl01/004cca80.c from the listing 0x004cca80..0x004ccb9d (hooks.csv C1, no source before). Record r: +0 entry
  size, +4 entries per block, +8 bitmap bytes, +0xc alignment, +0x10 block list; installed at 0x007d3fe0 by RwEngineInit 0x004c32b0.
- Variants tried (scratch, D:/MashedWT/RWCORE-HAND-3-AFTER-ANCHOR_data/try, about 25 under /O2 /Ob1 /G5): loop shapes (result in the
  block-loop condition, in the byte-loop condition or as a break), a mask local, a head local, declaration order, the byte as uchar /
  uint / char, heapSize read through fl, the size expression grouped or through a local. Scores 12.8% to 43.6%. Best: byte as uint,
  result in the block-loop condition, size through a local: 43.6% (regs 68.2%, ops 79.1%), 110 against 107 instructions.
- match.py --bytes: 43.6%, 287 B, 254 differing bytes from +0x12. relocheck: BAD at +0x98, the code shift after the first difference.
- Instructions that differ (PROVISIONAL.tsv line): the byte value zero-extended in edx where the original keeps it in bl; the
  found-entry block laid out before the bitmap loop body; &fl->blockList in ecx (original esi) and recomputed for the link; the
  RwGlobals load scheduled before lea / push at the +0x108 call; the final address uses ebx where the original reloads [esp+0x10].
- In-situ ref1 replay (provlink.py --rvas 0x004cca80: OK, 288 B; verify/rwcorehand_20261203/run_orig.py ip1 = the ref1 argv +
  --prov / --prov-rvas / --prov-count; root REPLAY-SIMRETURN-COMPARE-62_oroot): prov_compare.py ip1 against the same-day no-body pair
  s0 / s1 (REPLAY-SIMRETURN-COMPARE-62): IDENTICAL-FOR-N 600 of 600 (menu 300, race 300), allowed blocks 10 (cmp_ip1_s0_s1.json).
  Body executed: 3,152 calls warp -> anchor, 55,906 calls after the warp (prov.json; 6,845 calls before the warp ran the original).
- PROVISIONAL.tsv: the 0x004cca80 line (was the hand body RwCoreHand_004cca80) replaced by this source, status provisional. Not C4.
  The write-set leg was not run (PROVISIONAL, not a replay-C4 claim).

## 4. Checks

| check | result |
|---|---|
| 0x004ccef0 match.py --bytes / relocheck | BYTE-IDENTICAL 14 B / OK |
| c4_reclass.py batch --tsv (dry run) | 1 pass, 0 refused |
| 0x005cb2a0 exe body vs original | 0 of 355 B differ |
| 0x004cca80 match.py / relocheck | 43.6% / BAD (shift) |
| 0x004cca80 in-situ replay | IDENTICAL-FOR-N 600 of 600, body executed |
| PROVISIONAL.tsv duplicate RVAs | none |
| frida-<hash> folders | 1 new (run ip1), 1 deleted |

Not done: no build (no exe TU includes the three sources; RwCore defines unchanged, the stack worker switches them). Raw sha256:
RAW_SHA256.txt.
