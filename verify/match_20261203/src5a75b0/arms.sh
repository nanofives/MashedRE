cd D:/MashedWT/RACE-TICK-SRC-005A75B0
R=verify/match_20261203/src5a75b0/run_orig.py
py -3.12 $R c1
py -3.12 $R b1 --prov D:/MashedWT/RACE-TICK-SRC-005A75B0_data/prov_5a75b0_v6.json --prov-rvas 0x005a75b0 --prov-count 0x005a75b0
py -3.12 $R c2
py -3.12 $R b2 --prov D:/MashedWT/RACE-TICK-SRC-005A75B0_data/prov_5a75b0_v6.json --prov-rvas 0x005a75b0 --prov-count 0x005a75b0
py -3.12 $R c3
py -3.12 $R b3 --prov D:/MashedWT/RACE-TICK-SRC-005A75B0_data/prov_5a75b0_v6.json --prov-rvas 0x005a75b0 --prov-count 0x005a75b0
py -3.12 $R x1 --prov-count 0x005a75b0
