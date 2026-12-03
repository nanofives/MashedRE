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
- Lever: the RW memory-function signature, `void *FUN_004ccef0(unsigned int param_1, unsigned int hint)` with `hint` unread. The
  caller's argument area (8 B) is larger than the callee's (4 B), the tail call is not taken, and the body compiles to the original
  under the TU's recorded /O2 /Ob1 /G5. The hand body RwCoreHand_004ccef0 (RwCore/RwCore_Hand.cpp:38) already has the same pair.
- match.py --bytes: 100.0%, 14 B whole symbol, 0 differing unmasked bytes, BYTE-IDENTICAL. relocheck.py: OK (checked 1, unchecked 0).
- Promotion: re/promotions/RWCORE-HAND-3-AFTER-ANCHOR.tsv (route match); `c4_reclass.py batch --tsv` dry run: PASS, C1 -> C4.
- No exe TU includes re/match/s20/004ccef0.c (grep: only a comment in re/tools/bind/state/audio/rules.tsv:88), so this commit moves
  no build. Switching RwCore_004cce20.cpp:10 / PortTop_005aea60.cpp:11 from RwCoreHand_004ccef0 to this body is the stack's step;
  the body calls 0x004a45fb (CRT malloc) where the hand body calls std::malloc.
