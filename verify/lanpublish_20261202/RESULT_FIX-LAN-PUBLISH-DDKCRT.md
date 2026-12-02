met

# FIX-LAN-PUBLISH-DDKCRT (run 59)

## Cause
After BIND-DDKCRT-ROUTE, mashedmod/build.bat (lines 255-263) runs `py -3.12 re\tools\bind\ddkcrt_lib.py`. publish.sh builds from a
`git archive` of the paths in scripts/lan_release/archive_paths.txt, which did not carry that script, its imports
(re/tools/ddkobj/coffedit.py, mathprobe/ddkcrt_rename.py, mathprobe/crtmath_identity.py, re/tools/match/match.py) or
re/tools/bind/state/*/rules.tsv. So the LAN build failed ("ddkcrt lib build failed").
Second gap: match.py finds the untracked `original/MASHED.exe.unpatched` and `tools/vc7ddk` through `ROOT` (the archive itself)
unless `MASHED_MATCH_MAIN` is set. `ddkcrt_rename.DDK` is an absolute path to the main checkout's tools/vc7ddk, so that part already worked.

## Claim check: does the default VS2022 exe need the lib? Yes.
`Match/PortTop_00564310.cpp:9` has `#define _rand ddkcrt_rand`. `Match/PortTop_Replay.cpp` declares and calls `ddkcrt_rand`,
`ddkcrt_srand`, `ddkcrt__getptd` (lines 67-69, 245-246, 474-485). `PortTop_DdkCrt.cpp` defines the `__getptd` shim. The symbols
come from ddkcrt_exe.lib (`DDKCRT_LIB` on the link line, build.bat:301). A "skip the lib" guard would break the default link.

## Fix: option (a)
- archive_paths.txt: add re/tools/bind/ddkcrt_lib.py, re/tools/bind/state, re/tools/ddkobj/coffedit.py,
  re/tools/ddkobj/mathprobe/ddkcrt_rename.py, re/tools/ddkobj/mathprobe/crtmath_identity.py, re/tools/match/match.py (about 0.7 MB).
- publish.sh: before the build, check `$ROOT/tools/vc7ddk/lib/wxp/i386/libcmt.lib` and `$ROOT/original/MASHED.exe.unpatched`
  exist (exit 1 with a message if not), and `export MASHED_MATCH_MAIN="$ROOT"`.
No change to build.bat, sources, the lib content or the exe link, so default exe behaviour and gate hashes are unchanged.

## Why not (b)
Reusing a prebuilt lib from the main tree would skip the per-build identity check against the original and could go stale
against rules.tsv. (a) rebuilds it in seconds from the archive, still fails loudly, and keeps the clean-archive property.

## Checks
1. Clean-archive build (same steps as publish.sh: `git archive HEAD <paths>` to a scratch folder, `MASHED_NO_DEPLOY=1`,
   `MASHED_MATCH_MAIN` set, build.bat; no staging, no deploy, publish.sh itself not run): `Build OK`, rc=0.
   `[ddkcrt] 0x005c229b rand.obj:_rand -> ddkcrt_rand: IDENTICAL (34 B)`; `ddkcrt_exe.lib: members ['rand.obj'], renamed
   ['_ddkcrt_rand', '_ddkcrt_srand'], shims {'__getptd': ['rand.obj']}, externals left none`; mashed_re.exe 4,494,336 B.
2. build.bat in the worktree (MASHED_NO_DEPLOY=1): same two [ddkcrt] lines, `=== Build OK ===`, rc=0.
3. `py -3.12 scripts/lan_release/archive_lint.py`: include-closure 0 unresolved PASS, rva-lint NEW=0 PASS, inline-asm-abs PASS,
   `[archive-lint] OK -- clean git archive of 5a0c1d452`.
Not run: the full publish (staging/deploy). L0 publishes after the merge.

Note: the worktree add was interrupted by a session restart and left an empty index; fixed with `git reset` (mixed, nothing in the
work tree touched).
