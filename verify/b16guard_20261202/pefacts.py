"""PE facts for bar (a): image base, DllCharacteristics (NX_COMPAT), each section's range and characteristics, and
which section holds each formerly thunked RVA. usage: py -3.12 pefacts.py <exe> [<exe> ...]"""
import sys
import pefile
RVAS = (0x0042B8B0, 0x0042B8C0, 0x0042D5A0, 0x00472C60, 0x00472F40, 0x004730B0)
for exe in sys.argv[1:]:
    pe = pefile.PE(exe, fast_load=True)
    b = pe.OPTIONAL_HEADER.ImageBase
    dc = pe.OPTIONAL_HEADER.DllCharacteristics
    print(f"{exe}: base 0x{b:08X} SizeOfImage 0x{pe.OPTIONAL_HEADER.SizeOfImage:X} DllCharacteristics 0x{dc:04X} "
          f"NX_COMPAT {int(bool(dc & 0x100))}")
    for s in pe.sections:
        lo = b + s.VirtualAddress
        hi = lo + max(s.Misc_VirtualSize, s.SizeOfRawData)
        tag = " ".join(f"0x{t:08X}" for t in RVAS if lo <= t < hi)
        print(f"  {s.Name.rstrip(bytes(1)).decode():8s} 0x{lo:08X}..0x{hi:08X} chars 0x{s.Characteristics:08X} "
              f"exec {int(bool(s.Characteristics & 0x20000000))} write {int(bool(s.Characteristics & 0x80000000))}  {tag}")
