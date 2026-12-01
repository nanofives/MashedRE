"""EQUIV-CHKSTK-EVENT-EQ: numeric check of the three rewrite identities added to equiv.py on random 32-bit values.
R1 and(ins(b, v, 0), k) == and(zx(v), k) when k has no bit at or above v.w
R1b and(ins(b, v, lo), k) == and(b, k) when k has no bit inside [lo, lo+v.w)
R2 and(zx(v), k) == zx(v) when k covers MASK[v.w]; else == and(zx(v), k & MASK[v.w])
R3 zx(ext(t, 0, n)) == t when t has no bit at or above n (and with a constant below 2**n, or zx of <= n bits)"""
import random

M32 = 0xFFFFFFFF
random.seed(20261201)
bad = 0
N = 200000
for _ in range(N):
    b = random.getrandbits(32)
    for vw in (8, 16):
        v = random.getrandbits(vw)
        mv = (1 << vw) - 1
        lo = random.choice((0, 8, 16)) if vw == 8 else random.choice((0, 16))
        ins = (b & ~(mv << lo) & M32) | (v << lo)
        k = random.getrandbits(vw)                       # bits only below vw
        bad += (ins & k) != (v & k) if lo == 0 else 0
        fld = mv << lo
        k2 = random.getrandbits(32) & ~fld & M32        # bits only outside the field
        bad += (ins & k2) != (b & k2)
        k3 = random.getrandbits(32) | mv                 # covers v
        bad += (v & k3) != v
        k4 = random.getrandbits(32)
        bad += (v & k4) != (v & (k4 & mv))
    for n in (8, 16):
        kc = random.getrandbits(n)
        t = b & kc                                       # an and with a constant below 2**n
        bad += (t & ((1 << n) - 1)) != t
print(f"{N} rounds, {bad} mismatches")
