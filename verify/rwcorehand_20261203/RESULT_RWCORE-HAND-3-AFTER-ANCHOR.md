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
  stack with fmul st(n) / fxch (0x005cb2a0..0x005cb402). No compiler emits `push eax` in a prologue, so no C source can byte-match
  it; re/match/s28/005cb2a0.c stays at 15.6% (match.py --bytes 2026-12-03: 384 of 405 B differ, relocheck OK).
- libid: no RenderWare library object or assembly source is vendored (every c4=libid row in hooks.csv is d3dx9, DirectShow,
  libpng, Lua, CRT, qhull or zlib; no rwcore*.lib or *.asm under mashedmod/deps, re/prior_art).
- The exe's body RwCoreHand_005cb2a0 (RwCore/RwCore_Hand.cpp:197, naked __asm) is byte-identical to the original: 0 of 355 B
  differ (clean object build of 5808ab292, mashed_re_ddk.exe at its map address, against MASHED.exe.unpatched). It is a verbatim
  transcription, so the match route refuses it (CLAUDE.md: a naked inline-asm transcription is not C4).
- In-situ ref1 replay: not run. The body is the original's own 355 bytes, so a swap into the original replays identical code.
- PROVISIONAL.tsv: the existing 0x005cb2a0 line is replaced (one row per RVA): instructions that differ = none (0 of 355 B),
  status provisional, never C4. No promotion row.
