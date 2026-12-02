import json, csv, os
OUT=r"D:\MashedWT\AUDIT-REPLAY-C4-ON-RACE-PATH\verify\raceload_20261202\audit_replay"
os.makedirs(OUT,exist_ok=True)
rows=json.load(open("rows.json")); stale=json.load(open("stale.json"))
cols=["rva","name","source","c4_route","bound_profile","match_pct","match_pct_source","pct_notes","ddkobj_verdict","differing_instructions","replay_source_check","ref1_exercised","ref1_calls","proposed_order"]
with open(OUT+r"\audit_replay.tsv","w",encoding="utf-8",newline="") as f:
    w=csv.writer(f,delimiter="\t",lineterminator="\n"); w.writerow(cols)
    for r in rows:
        w.writerow([r["rva"],r["name"],r["source"],r["route"]+(" [reuse]" if r["kind"]=="reuse" else ""),r["profile"],"" if r["pct"] is None else r["pct"],r["pctsrc"],r["note"],r["dd"],r["detail"],r["rs"],r["r1"],r["r1d"],r["order"] if r["order"]!="" else ("reuse: not ordered" if r["kind"]=="reuse" else "")])
b=[r for r in rows if r["kind"]=="bind"]
def line(r):
    return "| %s | %s | %s | %s | %s | %s | %s |"%(r["order"],r["rva"],r["route"].replace("PROVISIONAL (prov-insitu","PROV (insitu"),"%.1f"%r["pct"],r["dd"].split(" ")[0] if not r["dd"].startswith("not in") else "not in DIFFERENT list",r["r1"]+(" "+str(r["calls"]) if r["calls"]>=0 else ""),r["profile"].replace("raceload","RL").replace("raceframe","RF"))
tbl="\n".join(line(r) for r in b)
reuse=[r for r in rows if r["kind"]=="reuse"]
rtbl="\n".join("| %s | %s | %.1f | %s | %s |"%(r["rva"],r["route"],r["pct"],r["dd"].split(" ")[0] if not r["dd"].startswith("not in") else "not in DIFFERENT list",r["r1"]+(" "+str(r["calls"]) if r["calls"]>=0 else "")) for r in reuse)
md=open("result_template.md",encoding="utf-8").read().replace("@@TABLE@@",tbl).replace("@@REUSE@@",rtbl).replace("@@NSTALE@@",str(len(stale)))
open(OUT+r"\RESULT_AUDIT-REPLAY-C4-ON-RACE-PATH.md","w",encoding="utf-8",newline="\n").write(md)
print("ok",len(rows),len(b))
