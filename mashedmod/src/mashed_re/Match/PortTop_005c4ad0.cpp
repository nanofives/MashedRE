// HUDINIT-A (L-111 step 1, chain 1 of 0x00427ca0 FontText_HudInit: the Rt2d open 0x00552b60): exe-only port body of
// rva 0x005c4ad0 (cdecl (count, hint) -> list header or 0).
// Not the matched source: re/match/s28/005c4ad0.c scores 96.7% (regs 96.7%, ops 100%, 12 differing bytes, register
// allocation). That residual is not the L-115 class (SIB base/index order only), so the source does not run. This body is
// written from that decompiled text, statement for statement:
//  - h = RwGlobals +0x108 malloc(0x10, 0x30000); 0 -> the error report (0x004d7ff0(0x80000013, 0x10), then 0x004d8480 on
//    the record {1, that}) and return 0;
//  - h[3] = count, h[1] = 0, h[2] = 0x14, h[0] = +0x108 malloc(count * 0x14, hint | 0x1000000); 0 -> the error report
//    (0x004d7ff0(0x80000013, h[3] * h[2])), +0x10c free(h), return 0;
//  - return h.
// 0x004d7ff0 = Orig_004d7ff0 (matched, Match/PortTop_004d7ff0.cpp). 0x004d8480 = the stand-in PortTop_StandIn04C_004d8480
// (PORT-TOP-04C, logs and does nothing, so the record it would read is not built). Both run only when a malloc fails.
// Caller: the matched 0x00553f40 (Match/PortTop_00553f40.cpp), from the Rt2d open, MASHED_ORIG_TOP with
// MASHED_ORIG_TOP_RWMOD=1 only.
#ifdef MASHED_STANDALONE
#include <cstdint>

extern "C" {
unsigned int Orig_004d7ff0(unsigned int code, int value);   // matched, Match/PortTop_004d7ff0.cpp
int PortTop_StandIn04C_004d8480();                          // stand-in, Match/PortTop_StandIns04C.cpp

int* PortTop_Port_005c4ad0(int count, unsigned int hint) {
    using MallocFn = void* (__cdecl*)(unsigned int, unsigned int);
    using FreeFn = void (__cdecl*)(void*);
    const std::uintptr_t rwg = *reinterpret_cast<const std::uintptr_t*>(static_cast<std::uintptr_t>(0x007d3ff8u));
    const MallocFn rwmalloc = *reinterpret_cast<const MallocFn*>(rwg + 0x108u);
    const FreeFn rwfree = *reinterpret_cast<const FreeFn*>(rwg + 0x10cu);
    int* const h = static_cast<int*>(rwmalloc(0x10u, 0x30000u));
    if (h == nullptr) {
        (void)Orig_004d7ff0(0x80000013u, 0x10);
        PortTop_StandIn04C_004d8480();
        return nullptr;
    }
    h[3] = count;
    h[1] = 0;
    h[2] = 0x14;
    void* const data = rwmalloc(static_cast<unsigned int>(count * 0x14), hint | 0x1000000u);
    h[0] = static_cast<int>(reinterpret_cast<std::uintptr_t>(data));
    if (data == nullptr) {
        (void)Orig_004d7ff0(0x80000013u, h[3] * h[2]);
        PortTop_StandIn04C_004d8480();
        rwfree(h);
        return nullptr;
    }
    return h;
}
}  // extern "C"
#endif  // MASHED_STANDALONE
