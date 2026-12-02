import subprocess, json, csv, io, re, collections
W = r"D:\MashedWT\AUDIT-REPLAY-C4-ON-RACE-PATH"; R="5d850fb38"
def show(p): return subprocess.run(["git","-C",W,"show",f"{R}:{p}"],capture_output=True,check=True).stdout.decode("utf-8","replace")
def tsv(p):
    ls=[l for l in show(p).splitlines() if l and not l.startswith("#")]
    h=ls[0].split("\t"); return [dict(zip(h,l.split("\t"))) for l in ls[1:]]
def rv(x): return "0x%08x"%int(x,16)
hooks={}
for r in csv.DictReader(io.StringIO(show("hooks.csv"))):
    try: hooks[rv(r["rva"])]=r
    except: pass
prov={rv(r["rva"]):r for r in tsv("re/match/PROVISIONAL.tsv")}
adm={rv(r["rva"]):r for r in tsv("re/match/ADMITTED.tsv")}
print("adm cols",list(tsv("re/match/ADMITTED.tsv")[0].keys()))
plans={p:{rv(k):v for k,v in json.load(open(f"{p}_plan.json")).items()} for p in ("raceload","raceframe")}
U={}
for p,pl in plans.items():
    for k,v in pl.items():
        route=None
        h=hooks.get(k)
        isrep = h and "c4=frida-replay" in h["notes"]
        isprov = k in prov and prov[k]["status"]=="provisional"
        if v[0]=="bind" and v[2] in("replay","provisional","admitted") or (v[0] in("bind","reuse") and (isrep or isprov)):
            U.setdefault(k,{})[p]=(v[0],v[2],v[1])
print(len(U))
c=collections.Counter()
for k,d in U.items():
    h=hooks.get(k); isrep=h and "c4=frida-replay" in h["notes"]; isprov=k in prov
    c[(bool(isrep),isprov,k in adm,tuple(sorted((p,v[0],v[1] if v[0]=='bind' else 'x') for p,v in d.items())))]+=1
for k,v in sorted(c.items(),key=lambda x:-x[1])[:40]: print(v,k)
json.dump(U,open("U.json","w"))
