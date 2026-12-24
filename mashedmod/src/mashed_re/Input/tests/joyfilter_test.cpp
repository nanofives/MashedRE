// Pure-logic unit test for Input/JoyFilter.h. Exit 0 = pass, 1 = fail.
#include "Input/JoyFilter.h"
#include <cstdio>

static int g_fail = 0;

static void Expect(unsigned long dev, bool keep) {
    const bool got = mashed_re::Input::JoyFilter_TypeIsSteering(dev);
    if (got != keep) {
        std::printf("FAIL: 0x%08lx expected %s got %s\n", dev,
                    keep ? "keep" : "skip", got ? "keep" : "skip");
        g_fail = 1;
    }
}

int main() {
    Expect(0x00010318UL, false);  // Keychron Link (type 0x18 1STPERSON, subtype 3)
    Expect(0x14, true);
    Expect(0x15, true);
    Expect(0x16, true);
    Expect(0x17, true);
    Expect(0x00010214UL, true);
    Expect(0x00010215UL, true);
    Expect(0x00010116UL, true);
    Expect(0x00010317UL, true);
    Expect(0x13, false);
    Expect(0x18, false);
    Expect(0x19, false);
    Expect(0x00010113UL, false);
    Expect(0x00010119UL, false);
    Expect(0, false);
    std::printf(g_fail ? "joyfilter_test: FAIL\n" : "joyfilter_test: all cases passed\n");
    return g_fail;
}
