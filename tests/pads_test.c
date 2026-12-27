#include <stdio.h>
#include <stdlib.h>
#include "../src/Effects/KPPads.h"
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
int main(void)
{
    const char *path = getenv("KP3D_BRUSHES");
    KPPad pad;
    CHECK(KPPadGet(1001, &pad) == -1); // nothing open yet
    if (!path) {
        printf("skipped (set KP3D_BRUSHES to Data/Tools/Brushes.MHK)\n");
        return 0;
    }
    CHECK(KPPadsOpen(path) == 0);
    CHECK(KPPadGet(1001, &pad) == 0 && pad.width == 12 && pad.height == 12);
    CHECK(KPPadGet(1004, &pad) == 0 && pad.width == 17 && pad.height == 16);
    CHECK(KPPadForBrush(1001, 2, &pad) == 0 && pad.width == 29); // 1003 is the large one of that family
    CHECK(KPPadForBrush(1001, 9, &pad) == 0 && pad.width == 29); // size indexes beyond 2 are clamped
    CHECK(KPPadGet(9999, &pad) == -1);
    // a real pad has coverage in the middle and nothing in the corner
    KPPadGet(1003, &pad);
    CHECK(pad.coverage[0] == 0);
    int top = 0;
    for (int i = 0; i < pad.width * pad.height; i++)
        if (pad.coverage[i] > top) top = pad.coverage[i];
    CHECK(top >= 16 && top <= 255); // airbrush pads hold small coverages that build up over many stamps
    CHECK(KPPadSizeIndex(8) == 0 && KPPadSizeIndex(20) == 1 && KPPadSizeIndex(80) == 2);
    KPPadsClose();
    CHECK(KPPadGet(1001, &pad) == -1);
    printf(fails ? "%d failures\n" : "all passed\n", fails);
    return fails != 0;
}
