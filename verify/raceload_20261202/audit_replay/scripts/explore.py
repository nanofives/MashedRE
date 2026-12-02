import subprocess, json, csv, io, re, collections
W = r"D:\MashedWT\AUDIT-REPLAY-C4-ON-RACE-PATH"
R = "5d850fb38"
def show(p):
    return subprocess.run(["git","-C",W,"show",f"{R}:{p}"],capture_output=True,check=True).stdout.decode("utf-8","replace")
hooks = list(csv.DictReader(io.StringIO(show("hooks.csv"))))
rep = [h for h in hooks if "c4=frida-replay" in h["notes"]]
print("hooks rows",len(hooks),"frida-replay",len(rep))
print(collections.Counter(h["confidence"] for h in rep))
prov = [l for l in show("re/match/PROVISIONAL.tsv").splitlines() if l and not l.startswith("#")]
hdr = prov[0].split("\t"); prow=[dict(zip(hdr,l.split("\t"))) for l in prov[1:]]
print("prov rows",len(prow), collections.Counter(r["status"] for r in prow))
print(collections.Counter(r["replay_prov_insitu"][:14] for r in prow).most_common(8))
for prof in ("raceload","raceframe"):
    plan=json.loads(show(f"re/tools/bind/state/{prof}/plan.json"))
    print(prof,len(plan),collections.Counter(v[0] for v in plan.values()), collections.Counter(v[2] if len(v)>2 else None for v in plan.values()))
    json.dump(plan,open(f"{prof}_plan.json","w"))
