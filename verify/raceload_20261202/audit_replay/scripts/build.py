import subprocess, json, csv, io, re, collections
exec(open("ex3.py").read().split("U={}")[0])
U=json.load(open("U.json"))
def gitlog(path):
    o=subprocess.run(["git","-C",W,"log","-1","--format=%ct",R,"--",path],capture_output=True).stdout.decode().strip()
    return int(o) if o else 0
ledger=collections.defaultdict(list)
for r in tsv("re/analysis/match_ledger.tsv"): ledger[rv(r["rva"])].append(r)
led_t=gitlog("re/analysis/match_ledger.tsv")
prom={rv(r["rva"]):r for r in tsv("verify/provinsitu_ref1_20261121/PROMOTIONS.tsv")}
ver={rv(r["rva"]):r for r in tsv("verify/provinsitu_ref1_20261121/VERDICTS.tsv")}
cen=collections.defaultdict(dict)
for r in tsv("verify/census_20261116/census_T2-RACETICK-CENSUS.tsv"): cen[rv(r["rva"])][r["phase"]]=int(r["calls"])
pv={rv(r["rva"]):r for r in tsv("verify/provinsitu_20261111/PROV_VERDICTS.tsv")}
wall={rv(r["target"]):r for r in tsv("verify/raceload_20261201/stop563020/wall_table_classes.tsv")}
summ=show("verify/raceload_20261202/restack/ddkobj_summary.txt")
diff_set=set(re.findall(r"0x[0-9a-f]{8}", summ.split("DIFFERENT 89")[1].split("]")[0]))
print("diff set",len(diff_set))
rows=[]; stale_match=[]
for k,d in U.items():
    h=hooks.get(k) or {}
    isrep="c4=frida-replay" in (h.get("notes") or "")
    p=prov.get(k)
    kinds={pr:v for pr,v in d.items()}
    binds={pr:v for pr,v in kinds.items() if v[0]=="bind"}
    cls={v[1] for v in binds.values()}
    if binds and cls=={"match"}:
        stale_match.append((k,p["source"] if p else "",list(binds.values())[0][2],p["best_pct"] if p else "")); continue
    src=None
    for v in binds.values(): src=v[2]
    kind="bind" if binds else "reuse"
    if not src: src=list(kinds.values())[0][2]
    profs=",".join(f"{pr}:{v[0]}" for pr,v in sorted(kinds.items()))
    # route
    if k in adm: route="ADMITTED"+(" + c4=frida-replay" if isrep else "")
    else:
        parts=[]
        if isrep: parts.append("c4=frida-replay")
        if p and p["status"]=="provisional":
            rp=p["replay_prov_insitu"]
            parts.append("PROVISIONAL"+(" (prov-insitu "+rp.split(" ")[0]+")" if rp.startswith("IDENTICAL") else " (prov-insitu: "+rp[:24]+")"))
        route=" + ".join(parts) or "?"
    # percent
    pct=None; pctsrc=""; note=[]
    L=[r for r in ledger.get(k,[]) if r["source"]==src] or ledger.get(k,[])
    lr=L[0] if L else None
    if p and p["source"]==src and p["best_pct"] not in ("",):
        pct=float(p["best_pct"]); pctsrc="re/match/PROVISIONAL.tsv best_pct"
    elif lr: pct=float(lr["best_pct"]); pctsrc="re/analysis/match_ledger.tsv best_pct"
    elif k in prom: pct=float(prom[k]["link_pct"]); pctsrc="verify/provinsitu_ref1_20261121/PROMOTIONS.tsv link_pct"
    if lr and pctsrc.startswith("re/match/PROV") and abs(float(lr["best_pct"])-pct)>0.05:
        note.append(f"ledger says {lr['best_pct']}")
    if lr and "ledger" in pctsrc:
        st=gitlog(src)
        if st>led_t: note.append("source newer than ledger")
    detail=[]
    if lr and lr["bytes_bad"] not in ("","0") : detail.append(f"match.py: {lr['bytes_bad']} differing unmasked bytes of {lr['bytes_n']}, relocheck {lr['relocheck']} (match_ledger.tsv)")
    if p and p["status"]=="provisional":
        if p["equiv_first_difference"]: detail.append("equiv first difference: "+p["equiv_first_difference"][:160])
        if p["diagnosis"]: detail.append("diagnosis: "+p["diagnosis"][:200])
    dd="DIFFERENT" if k in diff_set else ("skip:provisional (VS2022 body, not byte-checked)" if p and p["status"]=="provisional" else "not in DIFFERENT list of the 89 (per-RVA file not committed)")
    # ref1
    c=cen.get(k); w=wall.get(k)
    if c: r1=("Y" if (c.get("race-load",0)+c.get("race-tick",0))>0 else "N"); r1d="census race-load %d / race-tick %d"%(c.get("race-load",0),c.get("race-tick",0)); calls=c.get("race-load",0)+c.get("race-tick",0)
    elif w and w["arm_total"] not in ("","-"): calls=int(w["arm_total"]); r1="Y" if calls>0 else "N"; r1d="slot census arm s1 before warp %s / to anchor %s / total %s"%(w["arm_before_warp"],w["arm_to_anchor"],w["arm_total"])
    else: calls=-1; r1="not measured"; r1d="no row in census_T2-RACETICK-CENSUS.tsv or wall_table_classes.tsv"
    if k in prom: r1d+="; replay run calls_run %s"%prom[k]["calls_run"]
    elif k in ver and ver[k].get("calls_run"): r1d+="; replay run calls_run %s (%s)"%(ver[k]["calls_run"],ver[k]["verdict"])
    rs="not in PROMOTIONS.tsv / PROV_VERDICTS.tsv"; rt=""
    if k in prom: rs=("same source" if prom[k]["source"]==src else "DIFFERENT: replay verified "+prom[k]["source"]); rt=prom[k]["link_pct"]+" (PROMOTIONS.tsv ref1 @5d850fb38)"
    elif k in pv: rs=("same source" if pv[k]["source"]==src else "DIFFERENT: replay verified "+pv[k]["source"]); rt=pv[k]["best_pct"]+" (PROV_VERDICTS.tsv @5d850fb38) "+pv[k]["verdict"]
    if rt and pct is not None:
        try:
            if abs(float(rt.split()[0])-pct)>0.05: rs+="; percent at replay "+rt.split()[0]+" vs now "+str(pct)
        except: pass
    rows.append(dict(rs=rs,rt=rt,rva=k,name=h.get("name",""),source=src,kind=kind,route=route,profile=profs,pct=pct,pctsrc=pctsrc,note="; ".join(note),dd=dd,detail=" | ".join(detail) or "not recorded in a committed file",r1=r1,r1d=r1d,calls=calls,isrep=isrep))
def exp(r): return max(r["calls"],0)*(100-(r["pct"] if r["pct"] is not None else 0))/100
def key(r):
    pct=r["pct"] if r["pct"] is not None else -1
    if r["kind"]=="reuse": return (9,0,0)
    if r["pct"] is not None and pct>=99.95: return (8,0,0)
    ex = r["r1"]=="Y"
    if r["isrep"] and ex and pct<90: return (1,-exp(r),pct)
    if ex and pct<90: return (2,-exp(r),pct)
    if ex: return (3,-exp(r),pct)
    return (4,pct,-r["calls"])
rows.sort(key=key)
for i,r in enumerate(rows,1): r["order"]=i if r["kind"]=="bind" and (r["pct"] is None or r["pct"]<99.95) else ""
json.dump(rows,open("rows.json","w"),indent=1)
json.dump(stale_match,open("stale.json","w"))
print(len(rows),len(stale_match))
for r in rows: print(r["order"],r["rva"],r["kind"],r["route"][:40],r["pct"],r["dd"][:9],r["r1"],r["calls"],r["note"],r["rs"][:60])
