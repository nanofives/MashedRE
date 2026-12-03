# Merge of orch/RACE-BIND-62 @ cce4a49a3 into orch/RACE-TICK-BULK-BIND-62 (row end, L0 "rebase on the stack tip")

Merged, not rebased: the branch was already pushed, and a rebase would need a force-push. Conflicts and how each was settled:
- add/add on 4 wrappers the stack binds itself (0x0041efc0, 0x005b09c0, 0x005b0df0, 0x005b11f0): stack side taken; the bulk
  plan now reuses those bodies (bound_wins), named in moved.tsv ("merge of orch/RACE-BIND-62").
- BINDINGS.tsv: stack side taken, then `bindings --profile bulk` regenerated it (updated 3, added 210).
- exe_sources.rsp: auto-merge listed the 4 shared wrappers twice (build_objs refused the duplicate basename); the 4 exact
  duplicate lines removed. `sync --dry` after: rsp + 0, allowlist + 0.
- Regenerated with the tool: bulk (`write`, `externs` 0 unguarded, `sync` 0 UNTAGGABLE), `refs --profile raceload`,
  `bindings --profile bulk`, `moved` (5 lines). 5 of my cp2 moved rows removed as stale (0x005ad0b0, 0x005ad6a0, 0x005b1140,
  0x005b1240, 0x005b1250: callees cp2 walked from sources whose rva the stack now binds, so bulk no longer walks them).
- `selftest --applied`: PASS (`final_selftest_applied.txt`).
- VS2022 build OK, object build OK (incremental). ddkobj: IDENTICAL 2707/2885, DIFFERENT 124, refusals 19 (same 3 kinds),
  not-in-map 54 (`merge_ddkobj_summary.json`, delta `merge_ddk_delta_vs_cp2.txt`). Newly DIFFERENT against cp2 (2):
  0x00463640 and 0x005af8f0, both bodies of the stack (RACE-TICK-SRC-AUDIO-62), listed in re/match/ADMITTED.tsv (EQUIV):
  class ADMITTED. No function left IDENTICAL.
