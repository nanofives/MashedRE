"""HB-ORACLE-RWPAD-CLASS offline trial: score runs with extra VARIANT words added in memory (the committed set file is not touched).
    py -3.12 verify/oracle_allowed_20261203/pad_trial.py <block>:<w,w,...>[;<block>:...] <run> <ref1> <ref2> [<run> <ref1> <ref2> ...]
"""
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "re" / "frida"))
import prov_compare as pc  # noqa: E402

for part in sys.argv[1].split(";"):
    blk, ws = part.split(":")
    blk, ws = int(blk, 16), {int(w, 16) for w in ws.split(",")}
    old = pc.VARIANT_BLOCKS.get(blk, (set(), False))
    pc.VARIANT_BLOCKS[blk] = (set(old[0]) | ws, old[1])
    pc.VARIANT_WORDS.update(ws)
    pc.VARIANT_NAME[blk] = "variant RWPAD-trial"
a = sys.argv[2:]
for i in range(0, len(a), 3):
    r = pc.verdict(a[i], a[i + 1], a[i + 2])
    f = r.get("first") or {}
    print(Path(a[i]).name, "vs", Path(a[i + 1]).name, r["verdict"], r["identical_for"], ",".join(b[0] for b in f.get("blocks", [])[:4]),
          "|", "; ".join(n for n in r.get("notes", [])[:3])[:300])
