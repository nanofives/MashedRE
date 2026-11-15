"""PORT-TOP-BODY-43DFD0-AV: list the dwords of one 1 KB block that differ between two replay checkpoints (ckptNN.data.bin,
the detorig format, base DATA_LO), with the dword at the tick-1 checkpoint of each side for context.
usage: py -3.12 blockdiff.py <ref_ckpt> <run_ckpt> <block_va> [<ref_ckpt_t1> <run_ckpt_t1>]"""
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(__file__), '..', '..', 're', 'frida'))
from detorig import DATA_LO  # noqa: E402
import numpy as np  # noqa: E402


def words(p):
    return np.fromfile(p, dtype='<u4')


a, b, blk = words(sys.argv[1]), words(sys.argv[2]), int(sys.argv[3], 16)
a1 = words(sys.argv[4]) if len(sys.argv) > 5 else None
b1 = words(sys.argv[5]) if len(sys.argv) > 5 else None
lo = (blk - DATA_LO) // 4
print('DATA_LO 0x%08x, block 0x%08x, words %d / %d' % (DATA_LO, blk, len(a), len(b)))
n = 0
for w in range(lo, lo + 256):
    if a[w] != b[w]:
        n += 1
        ctx = '' if a1 is None else '   (tick-1 ckpt: ref %08x run %08x)' % (a1[w], b1[w])
        print('  0x%08x  ref %08x  run %08x%s' % (DATA_LO + 4 * w, a[w], b[w], ctx))
print('%d dwords differ' % n)
