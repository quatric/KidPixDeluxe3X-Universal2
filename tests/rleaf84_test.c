#include "../src/Engine/RLeaf84.h"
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
static uint32_t vself, vslot, va, vb, vcalls;
static uint32_t vc(uint32_t s, uint32_t sl, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    vself = s;
    vslot = sl;
    va = a;
    vb = b;
    vcalls++;
    return 0;
}
int main(void)
{
    uint32_t o = 0x1000;
    CHECK(RSecondShort(1, -5) == -5);
    uint64_t big = 0x1122334455667788ull;
    memcpy(M + o + 0x10, &big, 8);
    CHECK(RQword10(&G, o) == big && RQwordAt(&G, o + 0x10) == big);
    w16(o, -7);
    CHECK(RShortAt(&G, o) == -7);
    w16(o + 0x628, 300);
    CHECK(RShort628(&G, o) == 300.0);
    w16(o + 0x5c4, 50);
    w16(o + 0x5c6, 25);
    CHECK(RPercent5c4(&G, o) == (double)(50.0f / 100.0) && RPercent5c6(&G, o) == (double)(25.0f / 100.0));
    w32(o + 4, 0x2000);
    w32(o + 8, 0x2000 + 12);
    CHECK(RThirdsTimes(&G, o, 1) == 1);
    CHECK(RLastIndex(&G, o) == 2);
    w32(o + 8, 0x2000);
    CHECK(RLastIndex(&G, o) == 0xffff);
    w32(o + 0x20, 0xabcd);
    CHECK(RWordAt(&G, o + 0x20) == 0xabcd);
    CHECK(RConst112() == 112.0 && RZero() == 0.0);
    float f = 2.5f;
    memcpy(M + o + 0x34, &f, 4);
    CHECK(RFloat4(&G, o + 0x30) == 2.5);
    double d = -1.25;
    memcpy(M + o + 0x2c + 0x1c, &d, 8);
    CHECK(RDouble1c(&G, o + 0x2c) == -1.25);
    w32(o + 0x11c, 0x3000);
    f = 0.5f;
    memcpy(M + 0x3060, &f, 4);
    CHECK(RFloatOwner60(&G, o) == 0.5);
    CHECK(RCube(3.0f) == 27.0);
    double pr[2] = {1.5, 4.0};
    memcpy(M + 0x4000, pr, 16);
    CHECK(RSpan(&G, 0x4000) == 2.5);
    w32(0x4100, 5);
    w32(0x4104, 5);
    CHECK(RULessEq(&G, 0x4100, 0x4104) == 1);
    w32(0x4104, 6);
    CHECK(RULessEq(&G, 0x4100, 0x4104) == 0);
    CHECK(RFixedToReal(65536) == (double)(65536.0f * 1.5258789e-05));
    w32(o + 0x54, 0x5000);
    vcalls = 0;
    CHECK(RForwardSlot98(&G, o, -2, 9, vc) == 1 && vself == 0x5000 && vslot == 0x98 && va == 0xfffe && vb == 9 &&
          vcalls == 1);
    w32(o + 0x3a0, 0x77);
    RSlot74WithWord(&G, o, vc);
    CHECK(vself == o && vslot == 0x74 && va == 0x77);
    if (fails) return 1;
    puts("rleaf84 ok");
    return 0;
}
