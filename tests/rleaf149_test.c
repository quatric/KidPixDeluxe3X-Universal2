#include "../src/Engine/RLeaf149.h"
#include <stdio.h>
#include <math.h>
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
    double m[9] = {2, 0, 1, 1, 3, 2, 1, 1, 1}; /* det = 2*(3-2) - 0 + 1*(1-3) = 0 ... use another */
    double a[9] = {2, 1, 0, 0, 1, 3, 1, 0, 1};
    double d = 2 * (1 * 1 - 3 * 0) - 1 * (0 * 1 - 3 * 1) + 0;
    CHECK(fabs(RDet3x3(a) - d) < 1e-12);
    CHECK(fabs(RDet3x3(m) - (2 * (3 - 2) - 0 + 1 * (1 - 3))) < 1e-12);
    double inv[9], prod[9];
    RInverse3x3(inv, a);
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++) {
            double s = 0;
            for (int k = 0; k < 3; k++)
                s += a[i * 3 + k] * inv[k * 3 + j];
            prod[i * 3 + j] = s;
            CHECK(fabs(s - (i == j)) < 1e-12);
        }
    float hs[3];
    float red[3] = {1, 0, 0}, grn[3] = {0, 1, 0}, blu[3] = {0, 0, 1}, gry[3] = {0.5f, 0.5f, 0.5f}, blk[3] = {0, 0, 0},
          mag[3] = {1, 0, 1};
    RRgbToHsb(red, hs);
    CHECK(hs[0] == 0 && hs[1] == 1 && hs[2] == 1);
    RRgbToHsb(grn, hs);
    CHECK(fabsf(hs[0] - 1.0f / 3) < 1e-6 && hs[1] == 1);
    RRgbToHsb(blu, hs);
    CHECK(fabsf(hs[0] - 2.0f / 3) < 1e-6);
    RRgbToHsb(gry, hs);
    CHECK(hs[0] == 0 && hs[1] == 0 && hs[2] == 0.5f);
    RRgbToHsb(blk, hs);
    CHECK(hs[0] == 0 && hs[1] == 0 && hs[2] == 0);
    RRgbToHsb(mag, hs);
    CHECK(fabsf(hs[0] - 5.0f / 6) < 1e-6);
    if (!fails) printf("rleaf149 OK\n");
    return fails != 0;
}
