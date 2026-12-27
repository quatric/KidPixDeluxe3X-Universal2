#include <stdio.h>
#include <string.h>
#include "../src/Effects/KPAnaglyph.h"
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
    // two 2x2 pictures (row 12 bytes, 4 spare): pixel (1,0) differs in green by 10, pixel (0,1) in alpha only
    uint8_t l[2][12], r[2][12], o[2][12];
    memset(l, 0, sizeof l);
    memset(r, 0, sizeof r);
    memset(o, 0x77, sizeof o);
    for (int y = 0; y < 2; y++)
        for (int x = 0; x < 2; x++) {
            uint8_t *p = &l[y][x * 4];
            p[0] = 255;
            p[1] = 10;
            p[2] = 20;
            p[3] = 30;
            memcpy(&r[y][x * 4], p, 4);
        }
    l[0][4 + 2] = 30; // (1,0): G 30 against 20
    l[1][0] = 200;    // (0,1): alpha only
    CHECK(KPAnaglyphDifference(&l[0][0], 12, &r[0][0], 12, 2, 2, &o[0][0], 12, 0));
    CHECK(o[0][0] == 0 && o[0][1] == 0x77);                  // equal: alpha cleared, colour untouched
    CHECK(o[0][4] == 255 && o[0][6] == 30 && o[0][5] == 10); // different: the left pixel
    CHECK(o[1][0] == 0 && o[1][4] == 0);                     // alpha alone is not a difference
    CHECK(o[0][8] == 0x77 && o[1][11] == 0x77);              // spare bytes beyond the width stay
    memset(o, 0x77, sizeof o);
    CHECK(KPAnaglyphDifference(&l[0][0], 12, &r[0][0], 12, 2, 2, &o[0][0], 12,
                               0.05)); // 10/255 = 0.039: under the threshold
    CHECK(o[0][0] == 0 && o[0][4] == 0);
    memset(o, 0x77, sizeof o);
    CHECK(KPAnaglyphDifference(&l[0][0], 12, &r[0][0], 12, 2, 2, &o[0][0], 12, 0.03) && o[0][4] == 255);
    CHECK(!KPAnaglyphDifference(&l[0][0], 12, &r[0][0], 12, 2, 2, &o[0][0], 12, -1));
    CHECK(!KPAnaglyphDifference(&l[0][0], 4, &r[0][0], 12, 2, 2, &o[0][0], 12, 0));
    CHECK(!KPAnaglyphDifference(NULL, 12, &r[0][0], 12, 2, 2, &o[0][0], 12, 0));
    printf(fails ? "kpanaglyph: %d failures\n" : "kpanaglyph: ok\n", fails);
    return fails != 0;
}
