#include "../src/Engine/RLeaf148.h"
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
static float gf(uint32_t a)
{
    float f;
    memcpy(&f, M + a, 4);
    return f;
}
static double get2(uint32_t a, uint32_t b)
{
    return 0.5;
}
static double mx(void)
{
    return 100;
}
static double mnx(void)
{
    return 10;
}
static double my(void)
{
    return 50;
}
static double mny(void)
{
    return 5;
}
static uint32_t vslot, varg;
static uint32_t vc(uint32_t self, uint32_t slot, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    vslot = slot;
    varg = a;
    return 0;
}

int main(void)
{
    /* one triple, n = 2 columns, 8 floats (m = 8, size 32 bytes), stride 2 floats: 4 per pass -> exactly one pass per
     * column */
    w32(0x100, 1);
    w32(0x104, 2);
    w32(0x108, 32);
    w32(0x10c, 0x400);
    for (int i = 0; i < 9; i++)
        sf(0x400 + 4 * i, (float)(i + 1));
    RScaleStridedRecords(&G, 0x100, 0, 0, get2);
    CHECK(gf(0x400) == 0.5f && gf(0x400 + 8) == 1.5f && gf(0x400 + 16) == 2.5f && gf(0x400 + 24) == 3.5f);
    CHECK(gf(0x400 + 4) == 1.0f && gf(0x400 + 12) == 2.0f && gf(0x400 + 28) == 4.0f);
    /* transform: matrix a=2 b=0 c=0 d=2 tx=1 ty=1 applied to (20, 3): (41, 7) -> x above max 100? no -> 41; y 7 */
    float m[6] = {2, 0, 0, 2, 1, 1};
    memcpy(M + 0x600, m, 24);
    w32(0x500 + 4, 0x600);
    sf(0x700, 20);
    sf(0x704, 3);
    RClampTransformedPoint(&G, 0x500, 0x700, 0x800, mx, mnx, my, mny, vc);
    CHECK(gf(0x800) == 41.0f && gf(0x804) == 7.0f && vslot == 0xc && varg == 0x800);
    sf(0x700, 80);
    sf(0x704, -20);
    RClampTransformedPoint(&G, 0x500, 0x700, 0x800, mx, mnx, my, mny, vc);
    CHECK(gf(0x800) == 100.0f && gf(0x804) == 5.0f);
    sf(0x700, -20);
    sf(0x704, 60);
    RClampTransformedPoint(&G, 0x500, 0x700, 0x800, mx, mnx, my, mny, vc);
    CHECK(gf(0x800) == 10.0f && gf(0x804) == 50.0f);
    if (!fails) printf("rleaf148 OK\n");
    return fails != 0;
}
