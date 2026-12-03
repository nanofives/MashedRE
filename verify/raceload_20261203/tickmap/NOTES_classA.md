# RACE-TICK-MAP-62 deliverable 1: class-A table (MAPPING row, rule 26). Not a score, not evidence for a bind (rules 29, 44).

Table: `classA_tickmap.tsv` (builder `classA.py`). Window on ref1 = race anchor (tick 300, N 3633, dn_warp 108) -> 0x004111c0
enter#2 (N 3644, tick 301), i.e. the end of the first race tick and the first render frame. States on head 50a1fec43.

Census (ref1 = MASHED.exe b9977dab in D:\MashedWT\RACE-TICK-MAP-62_root, original\mashed_image.bin 81CC7775...):
counter list `census_list.py` (copy of framewall's, plus the 64 audio-tick callee stops of Match/PortTop_AudioStops.cpp):
429 walls + markers, 350 instrumented, 0 install failures, 79 not instrumented (`not_instrumented.tsv`: 71 RW-core missing,
5 race-frame stops, 3 audio stops at addresses with no pc_funcs entry). Arms w2 (320 ticks, window), w1 (600 ticks), w3 (320 ticks,
first-call snaps for the order column); raw sha256 in `RAW_SHA256.txt`. Classes (`classes_w2_w1.tsv`): A 32, L 26, B 87, C 196, M 6,
markers 3.

States (`states_w2_w1.tsv`, wall_states.py; classA.py adds PROVISIONAL from re/match/PROVISIONAL.tsv and splits bound by C4):
c4-bound 15 / 1,750 B, c4_unbound 5 / 1,244 B, PROVISIONAL 4 / 1,140 B, source_not_c4 6 / 4,533 B, no_row 2 / 435 B, no_source 0.
9 of the 15 c4-bound rows are stops in no plan (stop_in '-'): bound in renderframe and listed only in RwCore_Missing.cpp.
[UNCERTAIN] whether they stop on the RFWA path: no arm reached the render frame on this head (test: a mapping arm that passes
0x0045ba10; line in UNCERTAIN_REGISTER when the RESULT is written).

Owner: 0x0045ba10 (class A) and 0x004b5750 (class C on ref1: 0 calls in 600 ticks) belong to orch/RACE-BIND-62.

Port-side mapping, MAPPING ARM (unsourced calls returned 0), `reached_walls_m3.tsv`: RO_RFWCCCMAP-m3 on the head's committed object build
ddk_head_5696ba4e7.exe (sha256 2b9e9320..., the exe of scored arm RO_RFWA-s63) reaches the anchor at tick 300, then counts 0x0045ba10
(caller 0x0045be90) and 0x00418990 (caller 0x004111c0), then AVs at exe+0x2BEF4 reading 0x18 (m1 and m3 identical). CORRECTION (DIAG_clean_build_crash.md): the exe called "ddk_m62.exe, clean object build" below was the clean VS2022 exe
(mashedmod/build/mashed_re.exe, 7bd07cba). The clean object build of 50a1fec43 (ddkobj_clean_50a1fec43.exe f01993d4) passes the race load
like the s63 exe (RO_RFWA-c1), and its mapping arm m5 ends at the same AV, exe+0x2BEF4 = PortTop_Bound_004b4130+0x4.
Superseded text: No linker map exists
for that exe. A clean object build of the same tree in this worktree (ddk_m62.exe 7bd07cba, map kept) AVs earlier, in the race load:
exe+0x131695 = D3d9Render::Rwl_StreamFindChunk+0xf5, writing 0x001F53E8 (inside PortTop_Bound_00479330) while textures.txd loads
(m2 and m4 identical). [UNCERTAIN] why the clean build and the incremental head exe differ; not investigated in this row.
