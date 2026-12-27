#include <stdio.h>
#include <math.h>
#include "../src/Effects/KPGradient.h"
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
    // two gradients: type 2 with three stops, type 0 with two
    const uint8_t data[] = {
        0,   2,   0,   3, 0, 0, 0, 0, 0, 255, 0, 50, 128, 128, 128, 255, 0, 100, 255,
        255, 255, 255, 0, 0, 0, 2, 0, 0, 255, 0, 0,  255, 0,   100, 0,   0, 255, 255,
    };
    KPGradient g;
    CHECK(KPGradientRead(data, sizeof data, 0, &g) == 0 && g.type == 2 && g.stops == 3);
    CHECK(g.position[1] == 50 && g.color[1][0] == 128 && g.color[2][3] == 255);
    CHECK(KPGradientRead(data, sizeof data, 1, &g) == 0 && g.type == 0 && g.stops == 2 && g.color[1][2] == 255);
    CHECK(KPGradientRead(data, sizeof data, 2, &g) == -1);
    CHECK(KPGradientRead(data, 10, 0, &g) == -1); // cut off

    KPGradientRead(data, sizeof data, 0, &g);
    double pos[KPGRADIENT_MAX_STOPS];
    int src[KPGRADIENT_MAX_STOPS];
    // the pointer in the middle leaves the stops alone
    int n = KPGradientWarp(&g, 0.5, pos, src);
    CHECK(n == 3 && pos[0] == 0 && pos[1] == 50 && fabs(pos[2] - 100) < 1e-9);
    // the pointer at a quarter pulls the middle stop to 25 and keeps the ends
    n = KPGradientWarp(&g, 0.25, pos, src);
    CHECK(n == 3 && fabs(pos[1] - 25) < 1e-9 && fabs(pos[2] - 100) < 1e-9);
    // the pointer at the far end pushes the middle stop to 100 and the run stops there
    n = KPGradientWarp(&g, 1.0, pos, src);
    CHECK(n == 2 && fabs(pos[1] - 100) < 1e-9 && src[1] == 1);
    // the pointer at the near end packs everything at 0 up to the middle stop, the last stays at 100
    n = KPGradientWarp(&g, 0.0, pos, src);
    CHECK(n == 3 && pos[0] == 0 && pos[1] == 0 && fabs(pos[2] - 100) < 1e-9);

    printf(fails ? "%d failures\n" : "all passed\n", fails);
    return fails != 0;
}
