"""RACE-LOAD-STOP-00574920: code-level identity of the original's strncmp (0x004a3a90) for the crt route.

Reuses the two legs of verify/bindcrtstring_20261112/crt_string_identity.py (BIND-CRT-STRING):
  1. normalized listing of the image span against the DDK libcmt strncmp.obj .text (inc/dec -> add/sub 1, branch
     targets by instruction index, CF check at every rewritten site);
  2. differential run: unicorn runs the image bytes and the DDK object bytes on the same inputs (random strings, every
     alignment 0..3 of both pointers, n = 0, n past both terminators, equal prefixes, bytes >= 0x80), and the exe-side
     CRT (ucrtbase.dll strncmp, the same UCRT code the VS2022 static CRT links) runs on the same inputs through ctypes.
     Reported: exact EAX equality image vs DDK, sign equality image vs Python's C-standard result, and image vs ucrtbase
     on exact value and on sign.
  3. callers: every E8 rel32 call to 0x004a3a90 in the image's .text, with the instructions after the call up to the
     first read of EAX (does the caller use more than the zero / sign of the result).

  py -3.12 verify/raceload_20261201/crt_strncmp_identity.py [--n 4000]
"""
import argparse
import ctypes
import pathlib
import random
import struct
import sys

HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parents[1]
sys.path.insert(0, str(ROOT / "verify" / "bindcrtstring_20261112"))
sys.path.insert(0, str(ROOT / "re" / "tools" / "match"))
import crt_string_identity as C  # noqa: E402
import coffpe  # noqa: E402

VA, OBJ, SYM = 0x004a3a90, "strncmp.obj", "_strncmp"


def sign(v):
    v = ctypes.c_int32(v & 0xffffffff).value
    return (v > 0) - (v < 0)


def rand_pair(rng):
    alpha = rng.choice([b"ab", b"abc", bytes(range(1, 256)), b"Gen", b"GenuineIntelAuthenticAMD"])
    a = bytes(rng.choice(alpha) for _ in range(rng.choice([0, 1, 2, 3, 4, 7, 8, 12, 16, rng.randint(0, 64)])))
    mode = rng.randrange(4)
    if mode == 0:
        b = a
    elif mode == 1 and a:
        k = rng.randrange(len(a))
        b = a[:k] + bytes([rng.choice(alpha)]) + a[k + 1:]
    elif mode == 2:
        b = a[:rng.randint(0, len(a))]
    else:
        b = bytes(rng.choice(alpha) for _ in range(rng.randint(0, 64)))
    if rng.random() < 0.5:
        a, b = b, a
    n = rng.choice([0, 1, 2, 3, 4, 5, 8, 12, 13, rng.randint(0, 80), 0x7fffffff, 0xffffffff])
    return a, b, n


def callers(img):
    import capstone
    out = []
    text = img.read(0x00401000, 0x1c0000)
    for i in range(len(text) - 5):
        if text[i] == 0xE8:
            tgt = (0x00401000 + i + 5 + struct.unpack_from("<i", text, i + 1)[0]) & 0xffffffff
            if tgt == VA:
                site = 0x00401000 + i
                ins = list(C.CS.disasm(img.read(site + 5, 24), site + 5))[:4]
                out.append((site, "; ".join(f"{x.mnemonic} {x.op_str}" for x in ins)))
    return out


def norm2(insns):
    """inc/dec r -> add/sub r, 1, then merge runs of `sub r, 1` / `add r, 1` on the same register into one `sub r, k`;
    branch targets by index in the merged listing. Returns the listing and the merged sites (index of the merged insn,
    address of its last original insn)."""
    from capstone import x86
    merged, addr_to_idx, sites = [], {}, []
    k = 0
    while k < len(insns):
        i = insns[k]
        if i.mnemonic in ("inc", "dec") and len(i.operands) == 1 and i.operands[0].type == x86.X86_OP_REG:
            j = k
            while j + 1 < len(insns) and insns[j + 1].mnemonic == i.mnemonic and insns[j + 1].op_str == i.op_str:
                j += 1
            addr_to_idx[i.address] = len(merged)
            merged.append(["add" if i.mnemonic == "inc" else "sub", f"{i.op_str}, {j - k + 1}", None, insns[j]])
            sites.append(len(merged) - 1)
            k = j + 1
            continue
        if i.mnemonic in ("add", "sub") and len(i.operands) == 2 and i.operands[1].type == x86.X86_OP_IMM \
                and i.operands[0].type == x86.X86_OP_REG:
            sites.append(len(merged))
        addr_to_idx[i.address] = len(merged)
        tgt = i.operands[0].imm if i.group(1) and i.operands and i.operands[0].type == x86.X86_OP_IMM else None
        merged.append([i.mnemonic, i.op_str, tgt, i])
        k += 1
    out = [f"{m} @{addr_to_idx.get(t, 'ext')}" if t is not None else f"{m} {op}" for m, op, t, _ in merged]
    return out, sites, merged


def flags_dead_after(merged, k, cs):
    """from merged insn k: the next flag reader or writer in the listing, then (at ret) the first instruction after
    every caller's call (cs: list of (site, text))."""
    for j in range(k + 1, len(merged)):
        m = merged[j][0]
        if m.startswith(C.CF_READERS_PREFIX) or m.startswith(("j", "set", "cmov", "adc", "sbb", "pushf")):
            return False, f"{m} at +{j - k}"
        if m in C.CF_WRITERS:
            return True, f"{m} at +{j - k}"
        if m == "ret":
            firsts = {t.split(";")[0].strip() for _, t in cs}
            ok = all(f.split()[0] in C.CF_WRITERS for f in firsts)
            return ok, f"ret, then at every caller: {sorted(firsts)}"
    return False, "end of listing"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--n", type=int, default=4000)
    a = ap.parse_args()
    img = coffpe.Image()
    leg = C.listing_leg(img, VA, OBJ, SYM)
    print(f"{SYM} va=0x{VA:08x} obj={leg['obj']} span=0x{leg['span'][0]:08x}..0x{leg['span'][1]:08x} "
          f"insns={leg['insns']} lib_bytes={leg['lib_bytes']} img_bytes={leg['img_bytes']} relocs={leg['relocs']}")
    print(f"  listing: raw_identical={leg['raw_identical']} normalized_equal={leg['normalized_equal']} "
          f"first_diff={leg['first_diff']} {leg['first_pair'] or ''} inc/dec lib={leg['lib_inc_dec']} img={leg['img_inc_dec']}")
    for k, ok, why in leg["cf_checks"]:
        print(f"  cf insn#{k}: {'ok' if ok else 'FAIL'} ({why})")
    ucrt = ctypes.CDLL("ucrtbase.dll").strncmp
    ucrt.restype, ucrt.argtypes = ctypes.c_int, [ctypes.c_char_p, ctypes.c_char_p, ctypes.c_size_t]
    rng = random.Random(1)
    emu = C.Emu(img, VA, leg["lib_code"])
    lib_entry = C.Emu.CODE_LIB + leg["lib_entry"]
    runs = bad_lib = bad_std = bad_ucrt_sign = ucrt_exact = 0
    img_vals, first = set(), None
    for t in range(a.n):
        s1, s2, n = rand_pair(rng)
        p1 = C.Emu.DATA + 0x100 + (t % 4)
        p2 = C.Emu.DATA + 0x800 + ((t // 4) % 4)
        emu.mu.mem_write(C.Emu.DATA, b"\x11" * 0x1000)
        emu.mu.mem_write(p1, s1 + b"\0")
        emu.mu.mem_write(p2, s2 + b"\0")
        gi = emu.call(VA, [p1, p2, n])
        gl = emu.call(lib_entry, [p1, p2, n])
        m = min(n, max(len(s1), len(s2)) + 1)
        x, y = (s1 + b"\0")[:m], (s2 + b"\0")[:m]
        k = next((j for j in range(min(len(x), len(y))) if x[j] != y[j] or x[j] == 0), None)
        want = 0 if k is None or x[k] == y[k] else (1 if x[k] > y[k] else -1)
        gu = ucrt(s1, s2, n if n <= 0xffffffff else 0xffffffff)
        runs += 1
        img_vals.add(ctypes.c_int32(gi).value)
        bad_lib += gi != gl
        bad_std += sign(gi) != want
        bad_ucrt_sign += sign(gi) != sign(gu)
        ucrt_exact += ctypes.c_int32(gi).value == gu
        if first is None and (gi != gl or sign(gi) != want or sign(gi) != sign(gu)):
            first = (t, s1[:16], s2[:16], n, hex(gi), hex(gl), gu, want)
    vals = sorted(img_vals)
    print(f"  differential: {runs} runs; image!=ddk exact {bad_lib}; image sign!=C-standard {bad_std}; "
          f"image sign!=ucrtbase sign {bad_ucrt_sign}; image==ucrtbase exact {ucrt_exact}/{runs}"
          + (f" first={first}" if first else ""))
    print(f"  image EAX values seen: {vals if len(vals) <= 12 else (vals[:6], '...', vals[-6:], len(vals))}")
    cs = callers(img)
    print(f"  callers (E8 rel32 to 0x{VA:08x} in .text): {len(cs)}")
    for site, after in cs:
        print(f"    0x{site:08x}: {after}")
    # leg 1b: merged-run normalization (dec r; dec r == sub r, 2), with the flags written by the rewritten site dead
    obj = C.member(OBJ)
    fn = [f for f in obj.functions() if f["name"] == SYM][0]
    data = obj.sections[fn["sec"] - 1]["data"].rstrip(b"\xcc\x90")
    la = list(C.CS.disasm(data, 0))
    lb = list(C.CS.disasm(img.read(VA, len(data) + 64), VA))
    na, sa, ma = norm2(la)
    nb_all, sb, mb = norm2(lb)
    nb = nb_all[:len(na)]
    eq2 = na == nb
    diff_sites = sorted(k for k in set(sa) ^ set(sb) if k < len(na)) + [k for k in range(len(na)) if k < len(nb)
                                                                       and na[k] != nb[k]]
    dead = [(k, *flags_dead_after(ma, k, cs)) for k in sorted(set(k for k in range(len(na)) if
                                                                      ma[k][0] in ("add", "sub") and
                                                                      (ma[k][1] != mb[k][1] or ma[k][3].mnemonic != mb[k][3].mnemonic)))]
    print(f"  listing (merged inc/dec runs): equal={eq2} insns lib={len(na)} img={len(nb)}"
          + ("" if eq2 else f" first_diff={next(k for k in range(len(na)) if na[k] != nb[k])}"))
    for k, ok_, why in dead:
        print(f"  rewritten site #{k} ({ma[k][3].mnemonic} {ma[k][3].op_str} x{ma[k][1].split(', ')[-1]} in lib, "
              f"{mb[k][3].mnemonic} {mb[k][3].op_str} in image): flags {'dead' if ok_ else 'LIVE'} ({why})")
    listing_ok = leg["raw_identical"] or (eq2 and all(o for _, o, _ in dead))
    run_ok = not (bad_lib or bad_std or bad_ucrt_sign)
    print(f"  VERDICT {SYM}: listing {'IDENTICAL' if leg['raw_identical'] else 'EQUIVALENT-DECPAIR-SUB' if listing_ok else 'DIFFERENT'}"
          f" + {'DIFF-RUN-CLEAN' if run_ok else 'DIFF-RUN-FAIL'}")
    return 0 if listing_ok and run_ok else 1


if __name__ == "__main__":
    sys.exit(main())
