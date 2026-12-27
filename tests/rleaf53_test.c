#include "../src/Engine/RLeaf53.h"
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
static int calls;
static void c0(void)
{
    calls++;
}
static void ini(uint32_t *w, uint32_t p)
{
    w[0] = p;
}
static uint32_t ba, bb, bc, bd;
static int16_t during;
static uint8_t *gobj;
static void bf(uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    ba = a;
    bb = b;
    bc = c;
    bd = d;
    during = r16(gobj, 0x2c);
}
int main(void)
{
    CHECK(strcmp(RNameFor(0x001bcad1), "KPXPrefPanelNib") == 0 &&
          strcmp(RNameFor(0x001e2c18), "SaveAsTemplateAccesseryView") == 0 && RNameFor(1) == NULL);
    uint8_t o[0x400];
    memset(o, 0, sizeof o);
    w32(o, 0x78, 2);
    CHECK(RWord78IsTwo(o));
    CHECK(RByteDIsZero(o) && RByteDErr(o) == 0xffffd59fu);
    o[0xd] = 1;
    CHECK(!RByteDIsZero(o) && RByteDErr(o) == 0);
    o[0x60] = 3;
    CHECK(RBit0At60(o) == 1);
    w16(o, 0x54, 0x0f);
    CHECK(RMaskedEquals54(o, 5) && !RMaskedEquals54(o, 0x10));
    CHECK(RWordCcSet(o));
    w32(o, 0xcc, 0xffffffff);
    CHECK(!RWordCcSet(o));
    double d[2] = {1.5, 1.5};
    CHECK(RFirstEqualsSecond(d));
    d[1] = 2;
    CHECK(!RFirstEqualsSecond(d));
    CHECK(RSecondEqualsFourth(0, 3, 0, 3) && !RSecondEqualsFourth(0, 3, 0, 4) && RSecondNonZero(0, 1) &&
          !RSecondNonZero(1, 0));
    w32(o, 4, 0x80000000);
    CHECK(RTopBitClear4(o) == 0);
    w32(o, 4, 1);
    CHECK(RTopBitClear4(o) == 1);
    uint8_t z[0x20] = {0};
    CHECK(RShortCErr(z) == 0x2a75);
    w16(z, 0xc, 1);
    CHECK(RShortCErr(z) == 0);
    CHECK(RMul(2.9, 3) == 6);
    uint32_t x = 20;
    CHECK(RWordMinus4(&x) == 16 && RWordPlus8(&x) == 28);
    uint32_t a = 72, b = 24;
    CHECK(RDiffDiv24(&a, &b) == 16);
    CHECK(RByteSwapDeref(0x1234) == 0x3412);
    CHECK(RRatio16(1, 2) == 32768);
    w32(o, 4, 5);
    RDecWord4(o);
    CHECK(r32(o, 4) == 4);
    RStoreDivPlus(o, 0x100, 5);
    CHECK(r32(o, 0x30) == 0x3e800 + 5);
    uint32_t t[10];
    memset(t, 0xff, sizeof t);
    RZeroTenThen(t, 7, ini);
    CHECK(t[0] == 7 && t[9] == 0);
    RStoreAligned16(o, 17, c0);
    CHECK(r32(o, 0xc) == 32 && calls == 1);
    uint32_t src[10];
    for (int i = 0; i < 10; i++)
        src[i] = (uint32_t)i + 1;
    RCopyTenToThen(o, src, c0);
    CHECK(r32(o, 0x68 + 36) == 10);
    RSetByte10Then(o, 1, c0);
    CHECK(o[0x10] == 1 && calls == 3);
    w16(o, 0xd4, 3);
    w16(o, 0xe2, 9);
    w16(o, 0xe0, 9);
    w16(o, 0x24, 9);
    RResetShortsAde0(o);
    CHECK(r16(o, 0x22) == 1 && r16(o, 0xe2) == 0 && r16(o, 0xe0) == 0 && r16(o, 0x24) == 0);
    uint8_t blk[12] = {0};
    w32(blk, 4, 6);
    w32(blk, 8, 7);
    gobj = o;
    w16(o, 0x2c, 4);
    RBracketedCount(o, bf, 5, blk, 8);
    CHECK(ba == 5 && bb == 6 && bc == 7 && bd == 8 && during == 5 && r16(o, 0x2c) == 4);
    if (!fails) printf("rleaf53 ok\n");
    return fails != 0;
}
