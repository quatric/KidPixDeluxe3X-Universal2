#include "../src/Engine/RLeaf49.h"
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
static uint32_t pm;
static void po(uint32_t m)
{
    pm = m;
}
static uint32_t sa, sb;
static void pf(uint32_t a, uint32_t b)
{
    sa += a;
    sb += b;
}
static uint32_t asked[8];
static int na;
static int ask(uint32_t k)
{
    asked[na++] = k;
    return k == 0x74415458 ? 5 : 0;
}
static int fin;
static void fi(void)
{
    fin++;
}
static char lt(uint32_t a, uint32_t b)
{
    return a < b;
}
static int sync_n;
static void sy(void)
{
    sync_n++;
}
static uint16_t ap0, ap1;
static int apn;
static void apl(uint8_t *at, uint16_t v)
{
    (void)at;
    if (apn++)
        ap1 = v;
    else
        ap0 = v;
}
static uint32_t rel;
static void rl(uint32_t h)
{
    rel = h;
}
static int16_t usedv;
static int16_t us(uint32_t h)
{
    (void)h;
    return usedv;
}
int main(void)
{
    CHECK(REscapeKeyPost(0x1b, po) == 1 && pm == 0x573);
    pm = 0;
    REscapeKeyPost(1, po);
    CHECK(pm == 0);
    uint8_t o[0x400] = {0};
    w16(o, 0x6a, 2);
    w32(o, 0x37c, 1);
    w32(o, 0x380, 2);
    w32(o, 0x384, 3);
    w32(o, 0x388, 4);
    RForEachPairAt37c(o, pf);
    CHECK(sa == 4 && sb == 6);
    uint32_t keys[2] = {1, 2};
    CHECK(RAskKeysThenFixed(keys, keys + 2, ask, fi) == 5 && na == 4 && fin == 0);
    uint32_t a[6] = {5, 2, 9, 1, 7, 3};
    RInsertionSortWords(a, a + 6, lt);
    CHECK(a[0] == 1 && a[1] == 2 && a[2] == 3 && a[3] == 5 && a[4] == 7 && a[5] == 9);
    uint8_t b[16] = {0};
    CHECK(RCountPlusU16(b, b, 3) == 3 && RCountPlusU16(b, b + 16, 3) == 7);
    uint8_t items[0x30] = {0};
    w16(items, 0xc, 11);
    w16(items, 0x18 + 0xc, 12);
    CHECK(RStride24ShortAt(items, items + 0x30, 1, sy) == 12 && RStride24ShortAt(items, items + 0x30, 2, sy) == 0);
    RSetEightShorts(o, 9, apl);
    CHECK(ap0 == 9 && ap1 == 9 && r16(o, 0x36) == 9 && r16(o, 0xde) == 9 && r16(o, 0x4e) == 9);
    w32(o, 0x7c, 6);
    RReleaseIfSame(o, 7, rl);
    CHECK(rel == 0 && r32(o, 0x7c) == 6);
    RReleaseIfSame(o, 6, rl);
    CHECK(rel == 6 && r32(o, 0x7c) == 0);
    w32(o, 0x54, 4);
    rel = 0;
    usedv = 1;
    RReleaseUnlessUsed(o, us, rl);
    CHECK(rel == 0 && r32(o, 0x54) == 0);
    w32(o, 0x54, 4);
    usedv = 0;
    RReleaseUnlessUsed(o, us, rl);
    CHECK(rel == 4);
    w32(o, 4, 8);
    rel = 0;
    RTwoCallsClear4(o, rl, rl);
    CHECK(rel == 8 && r32(o, 4) == 0);
    memset(o, 0, 0x40);
    w16(o, 0x14, 0);
    w16(o, 0x16, 0);
    w16(o, 0x18, 100);
    w16(o, 0x1a, 60);
    w16(o, 0x1c, 4);
    RTileRectCell(o, 2, sy);
    CHECK(r16(o, 0x14) == 50 && r16(o, 0x16) == 30 && r16(o, 0x18) == 100 && r16(o, 0x1a) == 60);
    if (!fails) printf("rleaf49 ok\n");
    return fails != 0;
}
