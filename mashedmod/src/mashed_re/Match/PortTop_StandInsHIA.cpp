// HUDINIT-A (L-111 step 1, chain 1 of 0x00427ca0): named stand-ins for three callees of the Rt2d open chain that do not
// run on this path. Each logs its first call and returns 0. MASHED_ORIG_TOP with MASHED_ORIG_TOP_RWMOD=1 only.
//  - 0x00555910 (re/match/s24/00555910.c, 100%): the font-file reader. 0x00555360 stores its address at 0x00913100 and does
//    not call it. Its callees (0x005551d0, 0x005507b0, 0x00550910, 0x00550a20, 0x00555830, 0x00555af0, 0x00555ff0,
//    0x00556780) belong to the font-read chain, HUDINIT-C.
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
int PortTop_StandInHIA_00555910() { static int once; HiaStandInLog("0x00555910", "font-file reader, HUDINIT-C", &once); return 0; }
int PortTop_StandInHIA_005c4c60() { static int once; HiaStandInLog("0x005c4c60", "0x00553f40 node with a non-zero count", &once); return 0; }
int PortTop_StandInHIA_0055deb0() { static int once; HiaStandInLog("0x0055deb0", "0x00553f40 count -1 read", &once); return 0; }
}  // extern "C"
#endif  // MASHED_STANDALONE
