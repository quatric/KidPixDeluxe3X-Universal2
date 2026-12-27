#include "../src/Engine/RLeaf57.h"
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
static uint32_t mh, ah;
static void mk(uint32_t h)
{
    mh = h;
}
static void ap(uint32_t h)
{
    ah = h;
}
static int logged;
static void lg(const char *m, const char *t, int l)
{
    (void)m;
    logged += l + (int)strlen(t);
}
static int calls;
static void c0(void)
{
    calls++;
}
static uint32_t c1(void)
{
    calls++;
    return 5;
}
static int lk(int a, int b)
{
    return a + b;
}
static int sh, ss;
static void cs(uint8_t *o, int s, uint32_t v)
{
    (void)o;
    sh = s;
    ss = (int)v;
}
static void cz(uint8_t *o, int z, int s)
{
    (void)o;
    sh = z;
    ss = s;
}
static uint32_t gg(void)
{
    return 3;
}
static uint32_t ga, gb;
static int gs;
static void sa(uint32_t g, uint32_t h, int s)
{
    ga = g;
    gb = h;
    gs = s;
}
static int nz(uint32_t a, uint32_t b)
{
    return a + b != 0;
}
static int eq(uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    return a == c && b == d;
}
int main(void)
{
    static uint8_t o[0x10000];
    memset(o, 0, sizeof o);
    w32(o, 0x4c, 1);
    w32(o, 0x3e, 2);
    RToggleFlags(o, 3, mk, ap);
    CHECK(r16(o, 0x32) == -1 && r16(o, 0x34) == -1 && mh == 1 && ah == 2);
    RToggleFlags(o, 1, mk, ap);
    CHECK(r16(o, 0x32) == 0 && r16(o, 0x34) == -1);
    CHECK(RLogIfFail(0, "x", lg) == 0 && logged == 0 && RLogIfFail(2, "x", lg) == 1 && logged == 13);
    RCallThenClear160(o, c0);
    w16(o, 0x160, 3);
    RCallThenClear160(o, c0);
    CHECK(r16(o, 0x160) == 0);
    CHECK(RSetFlag1e6Call(o, c1) == 5 && r16(o, 0x1e6) == 1);
    CHECK(RCallMakeStore(o, c0, c1) == 0x378 && r32(o, 0x19c) == 5);
    w16(o, 0x186, 0);
    CHECK(RLookupIsZero(o, 0x186, 1, lk) == 1);
    w32(o, 0x19c, 4);
    CHECK(RLookupIsZero(o, 0x19c, 0, lk) == 0);
    w16(o, 0xfa4c, 7);
    RCallWithShortFa4c(o, 9, cs);
    CHECK(sh == 7 && ss == 9);
    w16(o, 0xfa48, 6);
    RCallWithShortFa48(o, cz);
    CHECK(sh == 0 && ss == 6);
    RStorePackedFloats(o, (3u << 16) | 4, c0);
    CHECK(rf(o, 0x120) == 4.0f && rf(o, 0x124) == 3.0f);
    w16(o, 0x13c, 1);
    RStorePackedFloats(o, 0, c0);
    CHECK(rf(o, 0x120) == 4.0f);
    w32(o, 0x40, 8);
    RSetShort5aApply(o, 5, gg, sa);
    CHECK(r16(o, 0x5a) == 5 && ga == 3 && gb == 8 && gs == 5);
    ga = 0;
    RSetShort5aApply(o, 5, gg, sa);
    CHECK(ga == 0);
    w32(o, 4, 1);
    w32(o, 8, 2);
    uint32_t ab[2] = {1, 2};
    CHECK(RPairNonZeroEqual(o, ab, nz, eq) == 1);
    ab[1] = 3;
    CHECK(RPairNonZeroEqual(o, ab, nz, eq) == 0);
    ab[0] = 0;
    ab[1] = 0;
    CHECK(RPairNonZeroEqual(o, ab, nz, eq) == 0);
    if (!fails) printf("rleaf57 ok\n");
    return fails != 0;
}
