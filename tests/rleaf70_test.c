#include "../src/Engine/RLeaf70.h"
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
static uint32_t ga, gb;
static int gc;
static void c1(uint32_t o)
{
    ga = o;
}
static void c2(uint32_t a, uint32_t b)
{
    ga = a;
    gb = b;
}
static void cs(int16_t v)
{
    gc = v;
}
static void c3(uint32_t t, int f, int s)
{
    ga = t;
    gc = f * 1000 + s;
}
static void c4(uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    ga = a;
    gb = b + c + d;
}
static uint32_t qa(uint32_t w)
{
    return w;
}
static int qb;
static int qbf(void)
{
    return qb;
}
static int pr;
static int probe(uint32_t w, uint32_t i)
{
    (void)w;
    (void)i;
    return pr;
}
static int c6n;
static void c6(uint32_t o, int a, int b, int c, int d, int e)
{
    (void)o;
    (void)a;
    (void)b;
    (void)c;
    (void)d;
    c6n += e;
}
int main(void)
{
    uint32_t o = 0x1000;
    w32(o + 0xa0, 0x2000);
    w16(0x2000 + 0x146, 1);
    RCallIfOwnerShort(&G, o, c0);
    CHECK(cn == 1);
    w16(0x2000 + 0x146, 0);
    RCallIfOwnerShort(&G, o, c0);
    CHECK(cn == 1);
    w32(0x2000 + 0x168, (uint32_t)-5);
    RCallIfOwnerSmall(&G, o, c0);
    CHECK(cn == 2);
    w32(0x2000 + 0x168, 0x1c);
    RCallIfOwnerSmall(&G, o, c0);
    CHECK(cn == 2);
    w32(o + 200, 0x3000);
    w32(0x3000 + 0xd4, o);
    RCallIfBackLink(&G, o, c0);
    CHECK(cn == 3);
    w32(0x3000 + 0xd4, 1);
    RCallIfBackLink(&G, o, c0);
    CHECK(cn == 3);
    RCallPairIfWord(&G, o, c1, c0);
    CHECK(ga == o && cn == 4);
    w16(0x3000 + 0x1a, 1);
    RCallIfInnerShort(&G, o, c0);
    CHECK(cn == 5);
    w16(o + 0x11a, 1);
    w32(o + 0x8c, 0x4000);
    w16(o + 0xbc, 9);
    CHECK(RMarkAndCall(&G, o, cs) == 1 && gc == 9 && r16(0x4000 + 0x72) == 1);
    w32(o + 0x144, 6);
    w32(o + 100, 8);
    RBaseThenRelease(&G, o, c1, c2);
    CHECK(ga == 8 && gb == 6 && r32(o + 0x144) == 0);
    ga = 0;
    RBaseThenRelease(&G, o, c1, c2);
    CHECK(ga == o);
    w32(o + 0xfc, 0x5000);
    w32(0x5000 + 0x48, 0x6000);
    w32(0x6000 + 0xff88, 0x7000);
    w32(o + 0x7c, 0x8000);
    w32(0x8000 + 0x68, 123);
    RBaseThenCopyWord(&G, o, c1);
    CHECK(r32(0x7000 + 0x68) == 123);
    w16(o + 0x14a, 1);
    w16(0x8000 + 0x38, 4);
    RCallIfChain(&G, o, 1, c3);
    CHECK(ga == 0x7000 && gc == 1004);
    w16(o + 0x14a, 0);
    ga = 0;
    RCallIfChain(&G, o, 0, c3);
    CHECK(ga == 0);
    w32(0x9000, 0xa000);
    w32(0x9004, 0x9010);
    w32(0x9010, 0xb000);
    w16(0x9010 + 0x38, 3);
    RSwapIfSet(&G, 0x9000, 0x9004, c3);
    CHECK(ga == 0xa000 && gc == 3 && r32(0x9004) == 0xa000);
    w32(0x9000, 0);
    ga = 0;
    RSwapIfSet(&G, 0x9000, 0x9004, c3);
    CHECK(ga == 0);
    RSwapIfSet(&G, 0, 0x9004, c3);
    RCallIfFresh(&G, 0xc000, 1, 2, 3, c4);
    CHECK(ga == 0xc000 && gb == 6 && r16(0xc006) == 1);
    ga = 0;
    w16(0xc000 + 0x3c, 1);
    RCallIfFresh(&G, 0xc000, 1, 2, 3, c4);
    CHECK(ga == 0);
    RCallIfFresh(&G, 0, 1, 2, 3, c4);
    w32(0xd000 + 0x4c, 77);
    w32(0xd000 + 0x10, 0xe000);
    RResetItem(&G, 0xd000, c1);
    CHECK(ga == 77 && r32(0xe000 + 0x48) == 99999999 && r16(0xd000 + 0x22) == 0);
    RResetItem(&G, 0, c1);
    w32(0x3000 + 0x60, 0xf000);
    w32(0xf000 + 0x20, 0x10000);
    RFlagAndCall(&G, o, c0);
    CHECK(r16(0xf000 + 0x1a) == 1 && r32(0x10000 + 0x48) == 999999 && r16(o + 0x58) == 1 && M[o + 0x70] == 1 &&
          cn == 6);
    w32(o + 0x34, 0xff);
    qb = 0;
    CHECK(RQueryUnless(&G, o, qa, qbf, 0) == 0xff && RQueryUnless(&G, o, qa, qbf, 1) == 1);
    qb = 1;
    CHECK(RQueryUnless(&G, o, qa, qbf, 0) == 0);
    w32(o + 0x34, 0);
    qb = 0;
    CHECK(RQueryUnless(&G, o, qa, qbf, 0) == 0);
    w32(o + 0x200, 0x11000);
    RStoreInner96(&G, o, 5);
    CHECK(r16(0x11000 + 0x96) == 5);
    w32(o + 0x204, 0x12000);
    RStoreInner4(&G, o, 6);
    CHECK(r16(0x12004) == 6);
    w32(o + 0x204, 0);
    RStoreInner4(&G, o, 7);
    pr = 0;
    RProbeThenCall(&G, o, 1, probe, c6);
    CHECK(c6n == 1);
    pr = 1;
    RProbeThenCall(&G, o, 1, probe, c6);
    CHECK(c6n == 1);
    if (!fails) printf("rleaf70 ok\n");
    return fails != 0;
}
