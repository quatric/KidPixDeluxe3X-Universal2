#include "../src/Engine/RLeaf150.h"
#include <stdio.h>
#include <string.h>
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
static uint8_t M[0x2000];
static uint32_t r32(uint32_t a)
{
    uint32_t v;
    memcpy(&v, M + a, 4);
    return v;
}
static int16_t r16(uint32_t a)
{
    int16_t v;
    memcpy(&v, M + a, 2);
    return v;
}
static void w32(uint32_t a, uint32_t v)
{
    memcpy(M + a, &v, 4);
}
static void w16(uint32_t a, int16_t v)
{
    memcpy(M + a, &v, 2);
}
static void wb(uint32_t a, uint8_t v)
{
    M[a] = v;
}
static const RGuest70 G = {r32, r16, w32, w16, wb};
static void sf(uint32_t a, float f)
{
    memcpy(M + a, &f, 4);
}
static int nstroke, nfill, nw, nmove, ndraw, ncurve;
static float mv[4][2], cv[4][6];
static void ss(uint32_t c, float g, float a)
{
    nstroke++;
}
static void sfil(uint32_t c, float g, float a)
{
    nfill++;
}
static void lw(uint32_t c, float w)
{
    nw++;
}
static void mt(uint32_t c, float x, float y)
{
    mv[nmove][0] = x;
    mv[nmove][1] = y;
    nmove++;
}
static void lt(uint32_t c, float x, float y) {}
static void dp(void)
{
    ndraw++;
}
static void ct(uint32_t c, float x1, float y1, float x2, float y2, float x3, float y3)
{
    float v[6] = {x1, y1, x2, y2, x3, y3};
    memcpy(cv[ncurve++], v, sizeof v);
}

int main(void)
{
    RCgOps130 cg = {ss, sfil, lw, mt, lt, dp};
    /* one path with 3 elements (72 bytes) */
    w32(0x100 + 0x2c, 0x200);
    w32(0x100 + 0x30, 0x200 + 12);
    w32(0x200, 0x300);
    w32(0x204, 0x300 + 72);
    for (int e = 0; e < 3; e++)
        for (int f = 0; f < 6; f++)
            sf(0x300 + e * 24 + f * 4, (float)(e * 10 + f));
    RStrokeCurves(&G, 0x100, 7, 2, 100, &cg, ct);
    CHECK(nstroke == 1 && nfill == 1 && nw == 1 && ndraw == 1 && nmove == 1 && ncurve == 2);
    CHECK(mv[0][0] == -2.0f && mv[0][1] == 99.0f);
    /* first curve: control1 = element0 +0x10/+0x14 = (4, 5), control2 = element1 +8/+12 = (12, 13), end = element1
     * +0/+4 = (10, 11) */
    CHECK(cv[0][0] == 2.0f && cv[0][1] == 95.0f && cv[0][2] == 10.0f && cv[0][3] == 87.0f && cv[0][4] == 8.0f &&
          cv[0][5] == 89.0f);
    CHECK(cv[1][4] == 18.0f && cv[1][5] == 100.0f - 21.0f);
    if (!fails) printf("rleaf150 OK\n");
    return fails != 0;
}
