#include "../src/Engine/RLeaf188.h"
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
static uint8_t M[0x4000];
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
#define A8 uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h
static double gd(uint32_t a)
{
    double d;
    memcpy(&d, M + a, 8);
    return d;
}
static void pd(uint32_t a, double d)
{
    memcpy(M + a, &d, 8);
}
/* invert: copy (a stand-in that doubles every element); mul: product = const[0] * inv[i] for the first six */
static uint32_t invf(A8)
{
    for (int i = 0; i < 9; i++)
        pd(a + i * 8, gd(b + i * 8) * 2);
    return 0;
}
static uint32_t mulf(A8)
{
    for (int i = 0; i < 9; i++)
        pd(a + i * 8, gd(b) * gd(c + i * 8) + i * 0.0);
    return 0;
}

int main(void)
{
    uint32_t in = 0x100;
    w32(in, 0x10000);
    w32(in + 4, 0x20000);
    w32(in + 8, 0x30000);
    w32(in + 12, 0x40000);
    w32(in + 16, 5);
    w32(in + 20, 6);
    pd(0x400, 3.0);
    RBuildFixedMatrix(&G, 0x200, in, 0x400, 0x1000, invf, mulf);
    /* matrix = (1, 3, 5, 2, 4, 6, 0, 0, 1) then doubled, then times 3: 6, 18, 30, 12, 24, 36 */
    CHECK(gd(0x200) == 6 && gd(0x208) == 18 && r32(0x210) == 0 && r32(0x214) == 0);
    CHECK(gd(0x218) == 30 && gd(0x220) == 12 && gd(0x228) == 24 && gd(0x238) == 36 && r32(0x230) == 0 &&
          r32(0x234) == 0);
    CHECK(gd(0x1000) == 1 && gd(0x1008) == 3 && gd(0x1010) == 5 && gd(0x1018) == 2 && gd(0x1020) == 4 &&
          gd(0x1028) == 6 && gd(0x1040) == 1);
    RBuildScaledMatrix(&G, 0x200, in, 4, 8, 0x400, 0x1000, invf, mulf);
    CHECK(gd(0x400) == 0.25 && gd(0x420) == 0.125);
    return fails != 0 ? 1 : (printf("rleaf188 OK\n"), 0);
}
