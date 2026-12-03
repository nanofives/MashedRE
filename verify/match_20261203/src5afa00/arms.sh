cd D:/MashedWT/RACE-TICK-SRC-005AFA00
R=verify/match_20261203/src5afa00/run_orig.py
py -3.12 $R c1
py -3.12 $R b1 --prov D:/MashedWT/RACE-TICK-SRC-005AFA00_data/prov_5afa00.json --prov-rvas 0x005afa00 --prov-count 0x005afa00
py -3.12 $R c2
py -3.12 $R b2 --prov D:/MashedWT/RACE-TICK-SRC-005AFA00_data/prov_5afa00.json --prov-rvas 0x005afa00 --prov-count 0x005afa00
py -3.12 $R c3
py -3.12 $R b3 --prov D:/MashedWT/RACE-TICK-SRC-005AFA00_data/prov_5afa00.json --prov-rvas 0x005afa00 --prov-count 0x005afa00
py -3.12 $R x1 --prov-count 0x005afa00
