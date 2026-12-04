"""HB-ORACLE-RWPAD-CLASS: the dwords a body run changes, word by word, from the checkpoint dumps (ckpt200..206).
For each body run: every dword of the given blocks that differs from ALL no-body controls at some checkpoint while the controls agree
among themselves there. Also prints each dword's offset modulo 0x10 (a RwMatrix pad is +0xc of a 16-byte row: +0x1c/+0x2c/+0x3c).
    py -3.12 verify/oracle_allowed_20261203/pad_dwords.py <body_dir> <block,block,...> <ctl_dir> [<ctl_dir> ...]
"""
import struct, sys
from pathlib import Path

DATA_LO = 0x005EA000
body, blocks, ctls = Path(sys.argv[1]), [int(x, 16) for x in sys.argv[2].split(",")], [Path(x) for x in sys.argv[3:]]
TICK = {200: 0, 201: 1, 202: 17, 203: 18, 204: 299, 205: 301, 206: 600}
hits = {}
for ck in sorted(TICK):
    f = f"ckpt{ck}.data.bin"
    if not (body / f).exists() or not all((c / f).exists() for c in ctls):
        continue
    b = (body / f).read_bytes()
    cs = [(c / f).read_bytes() for c in ctls]
    for blk in blocks:
        for w in range(blk, blk + 0x400, 4):
            o = w - DATA_LO
            vb = struct.unpack_from("<I", b, o)[0]
            vc = [struct.unpack_from("<I", c, o)[0] for c in cs]
            if len(set(vc)) == 1 and vb != vc[0]:
                hits.setdefault(w, []).append(f"t{TICK[ck]}:{vc[0]:08x}/{vb:08x}")
            elif len(set(vc)) > 1 and w not in hits:
                hits.setdefault(w, []).append(f"t{TICK[ck]}:controls-differ {','.join(f'{x:x}' for x in vc)}")
for w, v in sorted(hits.items()):
    print(f"0x{w:08x}\t+0x{w & 0xf:x}\t{' '.join(v)}")
print(f"# {body.name}: {len(hits)} dwords in {[hex(b) for b in blocks]} vs {[c.name for c in ctls]}")
