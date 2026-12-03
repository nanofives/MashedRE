"""REPLAY-SIMRETURN-COMPARE-62 run 63: print dwords at given VAs from every image dump (ckpt*.data.bin) of run directories,
using re/frida/detorig_firstdiv.read_dump (the loader the compare uses).
    py -3.12 verify/raceload_20261203/simret63/dwords.py <va,va,...> <run dir> [<run dir> ...]"""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "re" / "frida"))
from detorig import DATA_LO  # noqa: E402
from detorig_firstdiv import read_dump  # noqa: E402

vas = [int(x, 16) for x in sys.argv[1].split(",")]
for d in sys.argv[2:]:
    for f in sorted(Path(d).glob("**/ckpt*.data.bin")):
        r = read_dump(f)
        vals = []
        for va in vas:
            try:
                vals.append(f"{int(r[(va - DATA_LO) // 4]):08x}")
            except Exception as e:  # noqa: BLE001
                vals.append(f"err:{e}")
        print(f"{f.relative_to(Path(d).parent)}  " + "  ".join(f"{va:#010x}={v}" for va, v in zip(vas, vals)))
