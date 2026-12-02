Anchor-aligned ref1 compare of the committed object build (RO_ROLOADRWCA-b2): IDENTICAL-FOR-N 0 of 0, no first divergent block, because the port side has 0 records after the race anchor (ticks.bin ends at tick 283, meta ticks.total 300, anchor at tick 300). Full-run compare unchanged: IDENTICAL-FOR-N 1 of 283, first divergent record 0, first NEW block 0x007f0c00.

# RESULT REPLAY-ANCHOR-ALIGNED-COMPARE (run 60, G1 point 3c-a, tool row)

Worker claude-opus-5-5 medium on claude2. Branch `orch/REPLAY-ANCHOR-ALIGNED-COMPARE` from orch/integration ff689c541.
Worktree `.worktrees\REPLAY-ANCHOR-ALIGNED-COMPARE` (C:). No build, no game arm, no Frida run: the tool ran on existing records.
Raw output `D:\MashedWT\REPLAY-ANCHOR-ALIGNED-COMPARE_data`.

## 1. Tool change (a flag, not a new harness)

`re/frida/detorig_firstdiv.py --align-anchor`:
- each side is sliced to the records after its own race anchor: the anchor tick is meta `race.tick`, and the first race
  record is the first with tick > race.tick (record i is taken at the boundary before tick recs[i,0]'s frame; on ref1 this is
  index 300, tick 301, the start of phase 3 in `tick_phases`).
- tick counters and dump ticks are re-based on the anchor tick (tick 1 = first race record), so the rest of the report (NEW-block
  verdict, first divergent record, dumps, writers, re-run plan) runs unchanged on the aligned records.
- the load-length offset is printed as its own line, not hidden: `load-length offset declared: ref dn_warp X vs run dn_warp Y`.
  The records are aligned on the anchor tick, not on the clock-frame count inside it.
- per side it prints records in ticks.bin, meta ticks.total, last record tick and records after the anchor; with 0 records on
  either side it reports `no record to compare ... IDENTICAL-FOR-N 0 of 0` (json verdict `NO-RECORDS-AFTER-ANCHOR`).
- without the flag the tool is unchanged.

## 2. Checks run

Masks `re/frida/warp_normalize.tsv,re/frida/replay_masks.tsv`, ignore `0x00614400-0x00614800,0x00771800-0x00771c00` (the
command of RESULT_BIND-DDKCRT-ROUTE.md section 4), `--no-statics`.

| check | result |
|---|---|
| aligned, ref1 vs RO_ROLOADRWCA-b2 (`fd_aligned_ref1_RO_ROLOADRWCA-b2.md`) | ref1: anchor tick 300, dn_warp **108**, 600 records, 300 after the anchor. b2: anchor tick 300, dn_warp **3**, 283 records (last tick 283, meta ticks.total 300), **0 after the anchor**. Offset +105 clock frames declared. **IDENTICAL-FOR-N 0 of 0**, no divergent record, no block |
| full run, same pair, no flag (regression) | IDENTICAL-FOR-N **1 of 283**, first divergent record 0 (tick 1), first NEW block 0x7f0c00 at record 1, 75 counted blocks / 68 raw words: identical to fd_ref1_RO_ROLOADRWCA-b2.md |
| positive control, aligned, ref1 vs ref2 (both original, `fd_aligned_ref1_ref2.md`) | both anchor tick 300, dn_warp 108, 300 records after the anchor; offset +0; 7 constant blocks explained at aligned tick 1 (the ckpt205 dumps at tick 301); **IDENTICAL-FOR-N 300 of 300**, no divergence |
| full run ref1 vs ref2 | IDENTICAL-FOR-N 600 of 600 |

Load length (rule 25): dn_warp 3 is the measured `race.dn_warp` of RO_ROLOADRWCA-b2 meta.json on the committed object build
of 9d642df10 (BIND-DDKCRT-ROUTE, merged into ff689c541); this row made no new measurement on ff689c541 itself.

## 3. Why the port side has no race record

- RO_ROLOADRWCA-b2 `tick_phases` = [[1, 0, 299]]: every record the trace counted is phase 1 (menu). The arm exits at
  `[RWC_CORE] STOP: rva 0x00426030` in the first render frame after the anchor (RESULT_BIND-DDKCRT-ROUTE.md section 4), before
  the boundary of tick 301, so a tick-301 record is never taken. The aligned compare therefore needs a port arm that runs race
  ticks: the 0x00426030 render-frame wall (RW-core) comes first.
- Measured: b2 `ticks.bin` is **6,291,456 B** = 6 x 1 MiB, 283 whole records of 22,204 B (recw 5551), while meta
  ticks.total is 300. b1 the same (283 vs 300). [UNCERTAIN] the cause is the 1 MiB stdio buffer
  (PortTop_ReplayTrace.cpp:471) never flushed because the STOP exit does not reach ReplayTrace_Finish (fclose at :536); the
  lost tail is ticks 284..300, all before the anchor. Test line in re/orchestrator/UNCERTAIN_REGISTER.md. It does not change
  the aligned verdict (no lost record is after the anchor).

## 4. First differing block

None in the aligned compare (0 records). Owning RVA: none named. The full-run first NEW block stays 0x007f0c00 (record 1).

## 5. Raw files (SHA-256)

- D:/MashedWT/RO-REF-NAME_data/ref1/ticks.bin ff55f400087390fba458d64d8184637f8bd9a0a27cefbb91f5799cc90a1e7bf2
- D:/MashedWT/RO-REF-NAME_data/ref2/ticks.bin ce8abf2ee455313ea06a303aaeea840f2f6e98ec12d988ed3ce14daf275d3621
- D:/MashedWT/BIND-DDKCRT-ROUTE_data/arms/RO_ROLOADRWCA-b2/ticks.bin 29cd38d81a19cb6b915ecee2efd98f393ed9fe87cf913d0d77fde221b0433b16
- D:/MashedWT/REPLAY-ANCHOR-ALIGNED-COMPARE_data/fd_aligned_b2.json ae8b6b934c7e1bf80511b351473c1f9bbb765515dc4733766911db6672ef187c

## 6. Not done / open

- No anchor-aligned race-tick number exists yet: it needs a port arm past 0x00426030 (RW-core first render frame). Not this row.
- Candidate harness row: flush ticks.bin on the STOP exit (or per record) so a stopped arm keeps every record (the UNCERTAIN line above).
- Frida temp folders: no harness run in this row, 0 created, 0 deleted.
