#include "../src/Engine/RLeaf72.h"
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
static uint8_t M[0x20000];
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
static void w8(uint32_t a, uint8_t v)
{
    M[a] = v;
}
static const RGuest70 G = {r32, r16, w32, w16, w8};
static int cn;
static void c0(void)
{
    cn++;
}
static uint32_t ga, gb, gc;
static int gi;
static void t2(uint32_t t, int s)
{
    ga = t;
    gi = s;
}
static void m3(uint32_t t, int on, int z)
{
    ga = t;
    gi = on * 10 + z;
}
static void rf(uint32_t i, int a, int b, int c)
{
    gb = i;
    gc = (uint32_t)(a + b + c);
}
static void f1(uint32_t w)
{
    ga = w;
}
static void f2(uint32_t a, uint32_t b)
{
    gb = a;
    gc = b;
}
static uint32_t nx(uint32_t o, uint32_t a, uint32_t b)
{
    return o + a + b;
}
static uint32_t gt(void)
{
    return 77;
}
static void use(uint32_t a, uint32_t w)
{
    ga = a;
    gb = w;
}
static void ba(uint32_t o)
{
    gc = o;
}
static void st(uint32_t w, int f)
{
    ga = w;
    gi = f;
}
static uint32_t cx(void)
{
    return 0x8000;
}
static void cl4(uint32_t w, uint32_t a, int z, int k)
{
    ga = w;
    gb = a;
    gi = z + k;
}
static void ca(uint32_t f, uint32_t o, int z)
{
    ga = f;
    gb = o;
    gc += (uint32_t)z + 1;
}
static void bs(uint32_t o, uint32_t a, uint32_t i, uint32_t b)
{
    ga = o + a + i + b;
}
static void ini(uint32_t f, int z)
{
    gb = f + (uint32_t)z;
}
static int order;
static void s1(uint32_t o)
{
    (void)o;
    order = order * 10 + 1;
}
static void s2(uint32_t o)
{
    (void)o;
    order = order * 10 + 2;
}
static void s3(uint32_t o, int one)
{
    (void)o;
    order = order * 10 + 3 + one;
}
int main(void)
{
    uint32_t o = 0x1000;
    w32(o + 200, 0x2000);
    w16(0x2000 + 0xdc, 2);
    w32(0x2000 + 0x118, 0x3000);
    w16(0x3000 + 4, 9);
    RLoadTableEntry(&G, o, t2, c0);
    CHECK(ga == 0x2118 && gi == 2 && r16(o + 0xe4) == 9 && cn == 1);
    w32(o + 0x48, 0x4000);
    w32(0x4000 + 0xff88, 0x5000);
    w16(o + 0x34, 0);
    RToggleItem(&G, o, 1, m3, rf);
    CHECK(r16(0x4000 + 0x18) == 1 && ga == 0x5000 && gi == 10 && r16(o + 0x34) == 1 && gc != 3);
    RToggleItem(&G, o, 0, m3, rf);
    CHECK(r16(0x4000 + 0x18) == 0 && gi == 0 && gb == 0x4000 && gc == 2 && r16(o + 0x34) == 0);
    w32(o + 0x54, 0x6000);
    w32(0x6000 + 0xa0, 5);
    w32(0x6000 + 0xa4, 6);
    RNotifyOwnerPair(&G, o, f1, f2);
    CHECK(ga == 0x6000 && gb == 5 && gc == 6);
    w32(o + 0x2f8, 0x7000);
    CHECK(RReleaseThenNext(&G, o, 1, 2, f1, nx) == o + 3 && ga == 0x7000 && r32(o + 0x2f8) == 0);
    w32(o + 0x60, 9);
    w16(o + 100, 4);
    RDropAndClear(&G, o, gt, use, ba);
    CHECK(ga == 77 && gb == 9 && gc == o && r16(o + 100) == 0);
    w32(o + 0x3c, 0xa000);
    w16(o + 0x22, 1);
    w16(o + 0x24, 3);
    RClearAndSet(&G, o, st, f1);
    CHECK(r16(o + 0x24) == 0 && gi == 1 && ga == 0xa000);
    w16(o + 0x22, 0);
    RClearAndSet(&G, o, st, f1);
    CHECK(gi == 0);
    w32(0x8000 + 0x94, 0x9100);
    RSendFromContext(&G, 4, cx, cl4);
    CHECK(ga == 0x9100 && gb == 4 && gi == 0x21 && r32(0x8000 + 0x94) == 0x9100);
    RTakeContextWord(&G, cx, cl4);
    CHECK(ga == 0x9100 && gb == 0 && r32(0x8000 + 0x94) == 0);
    w32(o + 0xb0, 1);
    w32(o + 0x240, 1);
    gc = 0;
    RResetBlock(&G, o, f1, ca, ca);
    CHECK(ga == o + 0x1d0 && gb == o && gc == 2 && r32(o + 0xb0) == 0 && r32(o + 0x240) == 0);
    w32(0xb000 + 0x20, 1);
    RSetStateFive(&G, o, 1, 0xb000, 2, bs, ini, c0);
    CHECK(r32(0xb000 + 0x20) == 5 && gb == o + 0x28 && cn == 2);
    RThreeStep(o, s1, s2, s3);
    CHECK(order == 124);
    if (!fails) printf("rleaf72 ok\n");
    return fails != 0;
}
