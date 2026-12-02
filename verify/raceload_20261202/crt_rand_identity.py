"""BIND-DDKCRT-ROUTE: code-level identity of the original's _rand (0x005c229b) and _srand (0x005c228e) against the XP DDK
libcmt rand.obj the ddkcrt route links, the same two legs RACE-LOAD-STOP-00574920 ran for strncmp
(verify/raceload_20261201/crt_strncmp_identity.py):

  1. bytes: each symbol of rand.obj against original/MASHED.exe.unpatched at its rva, relocation fields masked
     (re/tools/ddkobj/mathprobe/crtmath_identity.py compare); the masked field's target: the object's relocation names
     __getptd, the image's call goes to 0x004a8828, and 0x004a8828 is compared with libcmt tidtable.obj __getptd the same
     way. Listings of both sides are printed.
  2. differential run: unicorn runs the image bytes and the rand.obj bytes on the same seeds. Both call one stub at
     0x004a8828 (`mov eax, [cell]; ret`: returns the per-thread block whose pointer the harness writes to the cell before
     each call), the object's relocation is pointed at the stub. Per seed: srand(seed) through the image's 0x005c228e and
     through the object's _srand into two separate blocks, then 64 rand()
     calls on each side. Compared per call: EAX image == EAX object, block +0x14 image == object, and both against the
     LCG model (state * 0x343fd + 0x269ec3, (state >> 16) & 0x7fff). Seeds: 1 (the initial state the original stores at
     0x004a8870 / 0x004a8a52 / 0x004a8820), 0x12345678 (the replay pin, detorig.py cfg holdrand), 0, 0xffffffff, random.

  py -3.12 verify/raceload_20261202/crt_rand_identity.py [--n 2000]
"""
import argparse
import pathlib
import random
import struct
import sys

HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parents[1]
sys.path.insert(0, str(ROOT / "verify" / "bindcrtstring_20261112"))
sys.path.insert(0, str(ROOT / "re" / "tools" / "match"))
sys.path.insert(0, str(ROOT / "re" / "tools" / "ddkobj"))
sys.path.insert(0, str(ROOT / "re" / "tools" / "ddkobj" / "mathprobe"))
import crt_string_identity as C  # noqa: E402
import coffpe  # noqa: E402
import crtmath_identity as CMI  # noqa: E402
import unicorn  # noqa: E402
from unicorn import x86_const as U  # noqa: E402

GETPTD = 0x004a8828
FUNCS = [(0x005c229b, "_rand"), (0x005c228e, "_srand")]
WORK = ROOT / "mashedmod" / "build" / "ddkcrt_identity"


def lcg(s):
    s = (s * 0x343fd + 0x269ec3) & 0xffffffff
    return s, (s >> 16) & 0x7fff


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--n", type=int, default=2000, help="random seeds after the fixed ones")
    a = ap.parse_args()
    img = coffpe.Image()
    ok = True
    # leg 1: bytes
    co = CMI.extract("rand.obj", WORK)
    obj = C.member("rand.obj")
    fns = {f["name"]: f for f in obj.functions()}
    for va, sym in FUNCS:
        v, at, n = CMI.compare(co, sym, va)
        f = fns[sym]
        sec = obj.sections[f["sec"] - 1]
        relocs = sec["relocs"]
        ins = list(C.CS.disasm(img.read(va, n), va))
        call = next(i for i in ins if i.mnemonic == "call")
        print(f"{sym} 0x{va:08x}: {v} ({n} B, relocation fields masked: {len(relocs)} at +"
              f"{', +'.join(hex(r[0]) for r in relocs)}); image call target {call.op_str}")
        for i in ins:
            print(f"    {i.address:08x}: {i.bytes.hex():<14} {i.mnemonic} {i.op_str}")
        ok &= v == "IDENTICAL" and int(call.op_str, 16) == GETPTD
    # the relocation's symbol, by name
    rsyms = sorted({s.name for s in co.syms if s.sec == 0 and s.cls == 2})
    print(f"rand.obj undefined externals: {rsyms}")
    ok &= rsyms == ["__getptd"]
    tid = CMI.extract("tidtable.obj", WORK)
    v, at, n = CMI.compare(tid, "__getptd", GETPTD)
    print(f"__getptd 0x{GETPTD:08x} vs tidtable.obj __getptd: {v} ({n} B{'' if at is None else f', first diff +{at:#x}'})")
    ok &= v == "IDENTICAL"
    # leg 2: differential run
    mu = unicorn.Uc(unicorn.UC_ARCH_X86, unicorn.UC_MODE_32)
    page = 0x005c2000
    mu.mem_map(page, 0x1000)
    mu.mem_write(page, img.read(page, 0x1000))
    mu.mem_map(GETPTD & ~0xfff, 0x1000)
    PTD = 0x20000000
    mu.mem_map(PTD, 0x1000)
    lib_base = 0x10000000
    mu.mem_map(lib_base, 0x1000)
    lib_entry = {}
    off = 0
    for _va, sym in FUNCS:
        f = fns[sym]
        sec = obj.sections[f["sec"] - 1]
        code = bytearray(sec["data"])
        for r in sec["relocs"]:   # (offset, symbol index, type 20 = REL32): point the call at the stub
            at_ = lib_base + off + r[0]
            struct.pack_into("<i", code, r[0], GETPTD - (at_ + 4))
        mu.mem_write(lib_base + off, bytes(code))
        lib_entry[sym] = lib_base + off + f["off"]
        off += (len(code) + 15) & ~15
    CELL = PTD + 0xff0
    mu.mem_write(GETPTD, b"\xa1" + struct.pack("<I", CELL) + b"\xc3")   # mov eax, [CELL]; ret
    STACK, STOP = 0x30000000, 0x40000000
    mu.mem_map(STACK, 0x10000)
    mu.mem_map(STOP, 0x1000)
    mu.mem_write(STOP, b"\xc3")

    def call(entry, ptd, args=()):
        mu.mem_write(CELL, struct.pack("<I", ptd))   # the stub reads the block pointer from data (no code rewrite: TB cache)
        esp = STACK + 0x8000
        for x in reversed(args):
            esp -= 4
            mu.mem_write(esp, struct.pack("<I", x & 0xffffffff))
        esp -= 4
        mu.mem_write(esp, struct.pack("<I", STOP))
        mu.reg_write(U.UC_X86_REG_ESP, esp)
        for r in (U.UC_X86_REG_EBX, U.UC_X86_REG_ESI, U.UC_X86_REG_EDI, U.UC_X86_REG_EBP):
            mu.reg_write(r, 0x5a5a5a5a)
        mu.emu_start(entry, STOP, count=1000)
        assert all(mu.reg_read(r) == 0x5a5a5a5a for r in (U.UC_X86_REG_EBX, U.UC_X86_REG_ESI, U.UC_X86_REG_EDI))
        assert mu.reg_read(U.UC_X86_REG_ESP) == esp + 4
        return mu.reg_read(U.UC_X86_REG_EAX)

    def st(ptd):
        return struct.unpack("<I", mu.mem_read(ptd + 0x14, 4))[0]

    rng = random.Random(1)
    seeds = [1, 0x12345678, 0, 0xffffffff, 0x7fff, 0x80000000] + [rng.getrandbits(32) for _ in range(a.n)]
    PA, PB = PTD, PTD + 0x100
    calls = bad_eax = bad_state = bad_model = 0
    first = None
    for sd in seeds:
        mu.mem_write(PTD, b"\x00" * 0x200)
        call(0x005c228e, PA, [sd])
        call(lib_entry["_srand"], PB, [sd])
        bad_state += st(PA) != st(PB) or st(PA) != sd
        m = sd
        for k in range(64):
            ea = call(0x005c229b, PA)
            eb = call(lib_entry["_rand"], PB)
            m, want = lcg(m)
            calls += 1
            bad_eax += ea != eb
            bad_state += st(PA) != st(PB)
            bad_model += ea != want or st(PA) != m
            if first is None and (ea != eb or st(PA) != st(PB) or ea != want or st(PA) != m):
                first = (hex(sd), k, hex(ea), hex(eb), hex(want), hex(st(PA)), hex(st(PB)), hex(m))
    print(f"differential: {len(seeds)} seeds x 64 rand calls = {calls} calls; EAX image != object {bad_eax}; "
          f"+0x14 state image != object (or != seed after srand) {bad_state}; image != LCG model {bad_model}"
          + (f"; first {first}" if first else ""))
    # the first values from the initial state 1 (the original's state before any srand)
    m, seq = 1, []
    for _ in range(8):
        m, v = lcg(m)
        seq.append(v)
    print(f"from _holdrand 1: first 8 rand() = {seq}")
    ok &= not (bad_eax or bad_state or bad_model)
    print(f"VERDICT _rand/_srand: bytes {'IDENTICAL' if ok else 'CHECK'} (relocations masked, call target __getptd 0x004a8828 "
          f"= tidtable.obj __getptd) + {'DIFF-RUN-CLEAN' if not (bad_eax or bad_state or bad_model) else 'DIFF-RUN-FAIL'}")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
