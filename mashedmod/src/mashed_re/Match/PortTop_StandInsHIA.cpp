// HUDINIT-A (L-111 step 1, chain 1 of 0x00427ca0): named stand-ins in the Rt2d open chain. Each logs its first call and returns 0. MASHED_ORIG_TOP with MASHED_ORIG_TOP_RWMOD=1 only.
//  - 0x005c4ad0 (re/match/s28/005c4ad0.c, 96.7%): this one DOES run. Not byte-identical, and L-117 holds it (one of its
//    differences, an independent load / stack store reorder, is in no accepted class: RESULT_L115-HUDINIT-PROOFS.md), so it
//    stays a logging stand-in. It returns 0, the result the source gives when its first allocation fails.
//    (0x00555360 left this file in NEARMATCH-555360: L-117 admitted it, Match/PortTop_00555360.cpp.)
//  - 0x005c4c60 (re/match/s28/005c4c60.c, 93.0%, not run): called by 0x00553f40 only for a node with a non-zero count at
//    +0x4. The only nodes on this path come from 0x005540d0 with +0x4 = 0.
//  - 0x0055deb0 (no matched source): called by 0x00553f40 only for +0x4 == -1 inside a test that needs +0x4 != -1.
#ifdef MASHED_STANDALONE
#include <cstdio>

namespace {
void HiaStandInLog(const char* rva, const char* job, int* once) {
    if (*once) return;
    *once = 1;
    if (std::FILE* f = std::fopen("mashed_re.log", "a")) {
        std::fprintf(f, "[ORIG_TOP] rva %s: stand-in, not run (%s) (HUDINIT-A)\n", rva, job);
        std::fclose(f);
    }
}
}  // namespace

extern "C" {
int PortTop_StandInHIA_005c4ad0() { static int once; HiaStandInLog("0x005c4ad0", "96.7% source, residual outside L-115", &once); return 0; }
// RACE-BIND-62 (run 62, PLACEHOLDERS_RFWA.tsv @ 51a165d0e): 0x005c4ad0 is C4 by match now; its exe body RwCore_005c4ad0 runs on the RW core frame route
// (RwCore_FrameRoute: MASHED_RWC_CORE + MASHED_RWC_FRAME), the librw path (MASHED_ORIG_TOP_RWMOD alone) keeps the stand-in.
bool RwCore_FrameRoute(void);
int RwCore_005c4ad0(int p0, unsigned int p1);
int PortTop_SelHIA_005c4ad0(int p0, unsigned int p1) {
    if (RwCore_FrameRoute()) return RwCore_005c4ad0(p0, p1);
    return PortTop_StandInHIA_005c4ad0();
}
int PortTop_StandInHIA_005c4c60() { static int once; HiaStandInLog("0x005c4c60", "0x00553f40 node with a non-zero count", &once); return 0; }
int PortTop_StandInHIA_0055deb0() { static int once; HiaStandInLog("0x0055deb0", "0x00553f40 count -1 read", &once); return 0; }
}  // extern "C"
#endif  // MASHED_STANDALONE
