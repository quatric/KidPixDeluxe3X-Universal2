#include "../src/Engine/RLeaf73.h"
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
static int16_t gt(uint32_t o)
{
    (void)o;
    return 21;
}
static RMsg73 got;
static void sn(uint32_t o, const RMsg73 *m)
{
    (void)o;
    got = *m;
}
static uint32_t ga, gb, gc, gd, ge, gf;
static int32_t gs;
static void cs(uint32_t a, uint32_t b, int32_t c, uint32_t d, const uint16_t *r, uint32_t x, uint32_t y, uint32_t z)
{
    ga = a;
    gb = b;
    gs = c;
    gd = d;
    ge = (uint32_t)(r != 0);
    gf = x + y + z;
    (void)gc;
}
static int kind;
static uint8_t kb[12];
static void sv(int k, const void *b)
{
    kind = k;
    memcpy(kb, b, 12);
}
int main(void)
{
    CHECK(RMaskIfNonZero(0) == 0 && RMaskIfNonZero(3) == 0x700 && RMaskIfNonZero(-1) == 0x700);
    CHECK(RZeroToMinusOne16(0) == 0xffff && RZeroToMinusOne16(5) == 1);
    uint32_t o = 0x1000;
    RSendFlagMsg(&G, o, 0, gt, sn);
    CHECK(got.code == 4 && got.value == 21 && got.extra == 0 && r16(o + 0x12) == 0);
    RSendFlagMsg(&G, o, 7, gt, sn);
    CHECK(got.code == 3 && r16(o + 0x12) == 7);
    w32(o + 0x18, 0x2000);
    w32(0x2000, 0x3000);
    w16(0x3000 + 0x20, 4);
    w16(0x3000 + 0x22, 10);
    CHECK(RInnerExtent(&G, o) == 6);
    w32(o + 0x24, 0x2100);
    w32(0x2100, 0x3100);
    w16(0x3100 + 0x14, 8);
    CHECK(RInnerShortPlus1(&G, o) == 9);
    w16(0x3000 + 0x60 + 6, -3);
    CHECK(RInnerShortAt(&G, o, 3) == -3);
    RInitSlots(&G, 0x4000, 9, c0);
    CHECK(r32(0x4000) == 9 && r32(0x4008) == 0 && r32(0x400c) == 0xffffffff && r32(0x4010) == 0xffffffff &&
          r32(0x4014) == 0xffffffff && r32(0x4018) == 0xffffffff && r32(0x4020) == 0 && r32(0x4024) == 0 && cn == 1);
    w32(0x5000 + 0x20, 8);
    w32(0x5000 + 0x10, 8);
    w32(0x5100 + 0x1c, 4);
    RBumpStates(&G, 0x5000, 0x5100, c0);
    CHECK(r32(0x5020) == 1 && r32(0x5010) == 0 && r32(0x511c) == 5 && cn == 2);
    uint16_t p[8] = {0x0102, 0x0304, 0xfeff, 0x0506, 7, 8, 9, 10};
    RCallSwapped4(p, 1, 2, 3, cs);
    CHECK(ga == 0x0201 && gb == 0x0403 && gs == -2 && gd == 0x0605 && ge == 1 && gf == 6);
    w32(o + 0x20, 0x100);
    w32(o + 4, 0x40);
    w32(o + 8, 0x50);
    RRebaseBuffer(&G, o, 0x30);
    CHECK(r32(o + 0x10) == 0x100 && r32(o + 0x14) == 0x110 && r32(o + 0x18) == 0x130 && r32(o + 4) == 0x100 &&
          r32(o + 0xc) == 0x130);
    uint32_t src[4] = {1, 2, 3, 4};
    w16(0x6000, 5);
    w16(0x6002, 5);
    RStoreRectAndClear(&G, o, src, 9, 11, 0x6000, 0x6002, c0);
    CHECK(r32(o + 8) == 1 && r32(o + 0x14) == 4 && r16(o + 0x18) == 9 && r32(o + 0x1c) == 11 && r16(0x6000) == 0 &&
          r16(0x6002) == 0 && cn == 3);
    w32(o + 0x54, 0x20);
    RSetResultAndKind(&G, o, 77);
    CHECK(r32(o + 0x20) == 77 && r32(o + 0x30) == 0x8058);
    w32(o + 0x54, 0x10);
    RSetResultAndKind(&G, o, 78);
    CHECK(r32(o + 0x30) == 0x8057);
    RSendShortVia(0x1234, sv);
    CHECK(kind == 2 && kb[0] == 0x34 && kb[1] == 0x12 && kb[2] == 0);
    RSendByteVia(9, sv);
    CHECK(kind == 1 && kb[0] == 9 && kb[1] == 0);
    if (!fails) printf("rleaf73 ok\n");
    return fails != 0;
}
