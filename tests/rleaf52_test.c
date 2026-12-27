#include "../src/Engine/RLeaf52.h"
#include <stdio.h>
#include <string.h>
#include <math.h>
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
static void w32(uint8_t *o, int off, uint32_t v)
{
    memcpy(o + off, &v, 4);
}
static uint32_t r32(const uint8_t *o, int off)
{
    uint32_t v;
    memcpy(&v, o + off, 4);
    return v;
}
static void w16(uint8_t *o, int off, int16_t v)
{
    memcpy(o + off, &v, 2);
}
static int16_t r16(const uint8_t *o, int off)
{
    int16_t v;
    memcpy(&v, o + off, 2);
    return v;
}
static float rf(const uint8_t *o, int off)
{
    float v;
    memcpy(&v, o + off, 4);
    return v;
}
static int calls;
static void c0(void)
{
    calls++;
}
static uint32_t rel;
static void rl(uint32_t h)
{
    rel = h;
}
static int16_t sk(int a, uint32_t b, int k)
{
    return (int16_t)(a + (int)b + k);
}
static uint32_t al(uint32_t a, int c, int z1, int z2, int o1, int o2)
{
    return a + (uint32_t)c + (uint32_t)(z1 + z2 + o1 + o2);
}
int main(void)
{
    uint8_t o[0x1000];
    memset(o, 0, sizeof o);
    RSetWordAt(o, 0x7c, 5);
    CHECK(r32(o, 0x7c) == 5);
    w32(o, 0xc4, 9);
    CHECK(RGetWordC4(o) == 9);
    CHECK(RByteToTen(o) == 0);
    o[0x1b] = 1;
    CHECK(RByteToTen(o) == 10);
    w32(o, 0x5c, 0x40);
    w32(o, 0x58, 0x10);
    CHECK(RSpanShort16(o) == 3);
    RSetShortThenCall(o, 7, c0);
    CHECK(r16(o, 0x20e) == 7 && calls == 1);
    w16(o, 0x2c, 1);
    CHECK(RShortPositive2c(o) == 1);
    w16(o, 0x2c, 0);
    CHECK(RShortPositive2c(o) == 0);
    w32(o, 8, 0x74545854);
    CHECK(RMessageIs(o, 0x74545854) && !RMessageIs(o, 1));
    uint32_t a = 9, b = 9, c = 9;
    RZeroThree(&a, &b, &c);
    CHECK(a == 0 && b == 0 && c == 0);
    RFFThree(&a, &b, &c);
    CHECK(a == 0xff && c == 0xff);
    w16(o, 0x122, 3);
    w16(o, 0x126, 4);
    uint16_t s1, s2;
    RTwoShortsOut(o, 0x122, 0x126, &s1, &s2);
    CHECK(s1 == 3 && s2 == 4);
    w16(o, 0x5c, 1);
    CHECK(RShortPlusConst(o, 0x5c, 0xdf9) == 0xdfa);
    w16(o, 4, 0);
    CHECK(RShortPlusConst(o, 4, -1) == -1);
    w32(o, 8, 0x1e);
    CHECK(RChooseId1e(o) == 0xdca);
    w32(o, 8, 0);
    CHECK(RChooseId1e(o) == 0xdcb);
    for (int i = 0; i < 5; i++)
        w16(o, 0xfa4 + i * 2, 1);
    RClearFiveShorts(o);
    CHECK(r16(o, 0xfa4) == 0 && r16(o, 0xfa8) == 0 && r16(o, 0xfac) == 0);
    w32(o, 4, 3);
    RCallThenClearWord4(o, c0);
    CHECK(r32(o, 4) == 0);
    w32(o, 4, 6);
    RReleaseWord4(o, rl);
    CHECK(rel == 6 && r32(o, 4) == 0);
    CHECK(RShortResultK(sk, 1, 2, 1) == 4);
    CHECK(RCallAlertArgs(al, 1, 2) == 5);
    w16(o, 0x3c, 1);
    w16(o, 0x3e, 2);
    w16(o, 0x40, 3);
    RDoubleThreeShorts(o, c0);
    CHECK(r16(o, 0x3c) == 2 && r16(o, 0x3e) == 4 && r16(o, 0x40) == 6);
    RSetModeAfter(o, c0, 1, 0x14);
    CHECK(r16(o, 0x30) == 2 && r32(o, 0xf0) == 0x14);
    w16(o, 0x30, 0);
    RSetModeAfter(o, c0, 0, 0x32);
    CHECK(r16(o, 0x30) == 0 && r32(o, 0xf0) == 0x32);
    w16(o, 0x3a, 7);
    RFloatFromShort3a(o, c0);
    CHECK(rf(o, 0xf8) == 7.0f);
    RFloatFromShort3a(o, NULL);
    w32(o, 8, 77);
    RSelectWord(o, 1);
    CHECK(r32(o, 0x10) == 77);
    w16(o, 0x18c, 50);
    w16(o, 0x18a, 4);
    w16(o, 0x196, 2);
    w16(o, 0x19a, 1);
    RUpdateScales(o);
    CHECK(fabsf(rf(o, 0x164) - 0.5f) < 1e-6 && fabsf(rf(o, 0x168) - 0.5f) < 1e-6 &&
          fabsf(rf(o, 0x16c) - 0.25f) < 1e-6 && fabsf(rf(o, 0x170) - 1.0f / 508.0f) < 1e-9 &&
          fabsf(rf(o, 0x174) - 1.0f / 254.0f) < 1e-9);
    if (!fails) printf("rleaf52 ok\n");
    return fails != 0;
}
