// HUDINIT-A (L-111 step 1, chain 1 of 0x00427ca0 FontText_HudInit: the Rt2d open 0x00552b60): exe-only port body of
// rva 0x00555360 (cdecl () -> 1, or 0 when a freelist or the path buffer is 0).
// Not the matched source: re/match/s24/00555360.c scores 94.4% (89/90 instructions; the residual is the three failed-check
// returns, which the original ends each with its own jne / ret). That residual is not the L-115 class (SIB base/index
// order only), so the source does not run. This body is written from that decompiled text, statement for statement:
//  - DAT_00912a08 = 0x004cc9e0(0x144, [0x00623e94], 4, [0x00623e98], 0x007dc7a0, 0x40199); 0 -> return 0;
//  - DAT_00912a14 = 0x004cc9e0(0xc, [0x00623e9c], 4, [0x00623ea0], 0x007dc7c4, 0x40190); 0 -> return 0;
//  - DAT_00912a0c = RwGlobals +0x108 malloc(0x51, 0x1040190); 0 -> return 0; DAT_00912a10 = 0x51;
//  - len = +0xf4 strlen(the string at 0x00623ea4) + 1; len > DAT_00912a10 -> +0x110 realloc(DAT_00912a0c, len, 0x1040190):
//    0 skips the copy, else DAT_00912a0c = it, DAT_00912a10 = len; then +0xcc strcpy(DAT_00912a0c, 0x00623ea4);
//  - the 64-quad index table at 0x00912700: entry i (6 shorts) = {v, v + 2, v + 3, v, v + 3, v + 1}, v = 4 * i;
//  - DAT_00912a18 = 0, DAT_00912a1c = DAT_00912a20 = RwTexDictionaryCreate(), DAT_0091325c = DAT_00913260 = 0,
//    DAT_00913100 = 0x00555910 (the font-file reader); return 1.
// Callees: 0x004cc9e0 = Orig_004cc9e0 (matched thunk, Match/PortTop_004cc9e0.cpp, -> the 0x004cc820 port body);
// 0x004c5890 = MashedRw_TexDictionaryCreate_004c5890 (LibRw/RwApiBind.cpp, rw::TexDictionary::create: the dictionary is
// librw's, lead decision for HUDINIT-A; the matched 0x00427620 destroys the 0x00912a20 one through librw);
// 0x00555910 is stored, not called: the stand-in PortTop_StandInHIA_00555910 (Match/PortTop_StandInsHIA.cpp), HUDINIT-C.
// RwGlobals +0xf4 is bound only with MASHED_ORIG_TOP_RWMOD=1. Caller: the matched Rt2d open 0x00552b60
// (Match/PortTop_00552b60.cpp), MASHED_ORIG_TOP with MASHED_ORIG_TOP_RWMOD=1 only.
#ifdef MASHED_STANDALONE
#include <cstdint>

extern "C" {
unsigned int* Orig_004cc9e0(int size, unsigned int perBlock, unsigned int align, int prealloc, unsigned int* header,
                            unsigned int hint);
int MashedRw_TexDictionaryCreate_004c5890(void);
int PortTop_StandInHIA_00555910();

int PortTop_Port_00555360(void) {
    using MallocFn = void* (__cdecl*)(unsigned int, unsigned int);
    using ReallocFn = void* (__cdecl*)(void*, unsigned int, unsigned int);
    using StrlenFn = unsigned int (__cdecl*)(const char*);
    using StrcpyFn = char* (__cdecl*)(char*, const char*);
    auto U = [](std::uint32_t a) -> std::uint32_t& { return *reinterpret_cast<std::uint32_t*>(static_cast<std::uintptr_t>(a)); };
    auto P = [](std::uint32_t a) { return reinterpret_cast<unsigned int*>(static_cast<std::uintptr_t>(a)); };
    const std::uintptr_t rwg = U(0x007d3ff8u);
    const char* const fonts = reinterpret_cast<const char*>(static_cast<std::uintptr_t>(0x00623ea4u));

    unsigned int* const fl = Orig_004cc9e0(0x144, U(0x00623e94u), 4, static_cast<int>(U(0x00623e98u)), P(0x007dc7a0u), 0x40199u);
    U(0x00912a08u) = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(fl));
    if (fl == nullptr) return 0;
    unsigned int* const fl2 = Orig_004cc9e0(0xc, U(0x00623e9cu), 4, static_cast<int>(U(0x00623ea0u)), P(0x007dc7c4u), 0x40190u);
    U(0x00912a14u) = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(fl2));
    if (fl2 == nullptr) return 0;
    char* buf = static_cast<char*>((*reinterpret_cast<const MallocFn*>(rwg + 0x108u))(0x51u, 0x1040190u));
    U(0x00912a0cu) = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(buf));
    if (buf == nullptr) return 0;
    U(0x00912a10u) = 0x51u;
    const unsigned int len = (*reinterpret_cast<const StrlenFn*>(rwg + 0xf4u))(fonts) + 1u;
    bool copy = true;
    if (len > U(0x00912a10u)) {
        char* const p = static_cast<char*>((*reinterpret_cast<const ReallocFn*>(rwg + 0x110u))(buf, len, 0x1040190u));
        if (p == nullptr) {
            copy = false;
        } else {
            buf = p;
            U(0x00912a0cu) = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(p));
            U(0x00912a10u) = len;
        }
    }
    if (copy) (*reinterpret_cast<const StrcpyFn*>(rwg + 0xccu))(buf, fonts);
    short* const idx = reinterpret_cast<short*>(static_cast<std::uintptr_t>(0x00912700u));
    short v = 0;
    for (int i = 0; i < 0x40; i++) {
        idx[i * 6 + 0] = v;
        idx[i * 6 + 2] = static_cast<short>(v + 3);
        idx[i * 6 + 1] = static_cast<short>(v + 2);
        idx[i * 6 + 3] = v;
        idx[i * 6 + 4] = static_cast<short>(v + 3);
        idx[i * 6 + 5] = static_cast<short>(v + 1);
        v = static_cast<short>(v + 4);
    }
    U(0x00912a18u) = 0;
    U(0x00912a1cu) = static_cast<std::uint32_t>(MashedRw_TexDictionaryCreate_004c5890());
    U(0x00912a20u) = U(0x00912a1cu);
    U(0x0091325cu) = 0;
    U(0x00913260u) = 0;
    U(0x00913100u) = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&PortTop_StandInHIA_00555910));
    return 1;
}
}  // extern "C"
#endif  // MASHED_STANDALONE
