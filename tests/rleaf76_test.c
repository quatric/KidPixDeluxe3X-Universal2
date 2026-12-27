#include "../src/Engine/RLeaf76.h"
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
static struct {
    uint32_t self, slot, a, b, c;
} L[8];
static int nl;
static uint32_t ret;
static uint32_t vc(uint32_t s, uint32_t sl, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    (void)d;
    (void)e;
    L[nl].self = s;
    L[nl].slot = sl;
    L[nl].a = a;
    L[nl].b = b;
    L[nl].c = c;
    nl++;
    return ret;
}
static int cn;
static void c0(void)
{
    cn++;
}
static uint32_t mk(void)
{
    cn++;
    return 33;
}
static uint8_t mb(void)
{
    cn++;
    return 4;
}
static void ia(uint32_t *g)
{
    *g = 8;
    cn++;
}
static uint32_t cl2(uint32_t a, uint32_t b)
{
    return a * 100 + b;
}
static uint32_t ga, gb;
static void h1(uint32_t h)
{
    ga = h;
}
static void h2(uint32_t h)
{
    gb = h;
}
static uint32_t cg(uint32_t h)
{
    return h + 1;
}
static uint32_t fd(uint32_t f, uint32_t i)
{
    return f + i;
}
static void cz(uint32_t f, int z)
{
    ga = f;
    gb = (uint32_t)z;
}
static void cv(uint32_t w, int v)
{
    ga = w;
    gb = (uint32_t)v;
}
static void cz3(uint32_t h, int a, int b)
{
    ga = h;
    gb = (uint32_t)(a + b);
}
static uint32_t gt(int z)
{
    (void)z;
    return 0x77;
}
int main(void)
{
    uint32_t g = 0;
    CHECK(RSetGlobalThenCall(&g, 2, 1, 5, cl2) == 105 && g == 2);
    uint32_t g0 = 0, g1 = 0, p[2] = {3, 4};
    CHECK(RStorePairGlobals(&g0, &g1, p) == 0 && g0 == 3 && g1 == 4);
    g = 0;
    cn = 0;
    CHECK(RLazyInit(&g, c0) == 0 && cn == 1);
    g = 5;
    CHECK(RLazyInit(&g, c0) == 5 && cn == 1);
    g = 0;
    CHECK(RLazyInitWithAddr(&g, ia) == 8 && cn == 2);
    CHECK(RLazyInitWithAddr(&g, ia) == 8 && cn == 2);
    g = 0;
    CHECK(RLazyMake(&g, mk) == 33 && cn == 3);
    CHECK(RLazyMake(&g, mk) == 33 && cn == 3);
    g = 0;
    ROnceFlag(&g, c0);
    CHECK(g == 1 && cn == 4);
    ROnceFlag(&g, c0);
    CHECK(cn == 4);
    uint8_t fl = 0;
    CHECK(RLazyByteFlag(&fl, mb) == 1 && fl == 4 && cn == 5);
    CHECK(RLazyByteFlag(&fl, mb) == 1 && cn == 5);
    uint8_t ts = 0;
    CHECK(RTestAndSet(&ts) == 0 && ts == 1 && RTestAndSet(&ts) == 1);
    CHECK(RTestAndClear(&ts) == 1 && ts == 0 && RTestAndClear(&ts) == 0);
    g = 9;
    ga = 0;
    RReleaseGlobal(&g, h1);
    CHECK(ga == 9 && g == 0);
    ga = 0;
    RReleaseGlobal(&g, h1);
    CHECK(ga == 0);
    g = 4;
    CHECK(RCallIfGlobal(&g, cg) == 5);
    g = 0;
    CHECK(RCallIfGlobal(&g, cg) == 0);
    g = 6;
    nl = 0;
    RSlotOfGlobal(&g, 0x18, vc);
    CHECK(nl == 1 && L[0].self == 6 && L[0].slot == 0x18);
    g = 0;
    RSlotOfGlobal(&g, 0x7c, vc);
    CHECK(nl == 1);
    uint32_t o = 0x1000;
    RFindAndTag(&G, o, 2, 0x5000, fd);
    CHECK(r32(o + 4 + 2 + 0x28) == 0x5000);
    uint32_t zero = 0;
    (void)zero;
    RStoreShortAndLinked(&G, o, 5, 0x2000);
    CHECK(r16(o + 0xfa) == 5 && r16(0x2000 + 0x6c) == 5);
    RStoreShortAndLinked(&G, o, 6, 0);
    CHECK(r16(o + 0xfa) == 6 && r16(0x2000 + 0x6c) == 5);
    w32(0x3000 + 4, 99);
    w32(o + 0x58, 0);
    RDefaultFromLink(&G, o, 0x3000);
    CHECK(r32(o + 0x58) == 99);
    w32(0x3000 + 4, 5);
    RDefaultFromLink(&G, o, 0x3000);
    CHECK(r32(o + 0x58) == 99);
    g = 7;
    w16(o + 0x18, 3);
    RDropGlobalAndClear(&G, &g, o, h1, h2);
    CHECK(ga == 7 && gb == 7 && g == 0 && r16(o + 0x18) == 0);
    w8(o + 0x854, 1);
    ga = 0;
    RCallIfByte854(&G, o, cz);
    CHECK(ga == o + 0x852 && gb == 0);
    w8(o + 0x854, 0);
    ga = 0;
    RCallIfByte854(&G, o, cz);
    CHECK(ga == 0);
    w32(o + 4, 0x44);
    RCallWithWord4(&G, o, 0xff, cv);
    CHECK(ga == 0x44 && gb == 0xff);
    w32(o + 4, 0);
    ga = 0;
    RCallWithWord4(&G, o, 0, cv);
    CHECK(ga == 0);
    g = 3;
    RCallIfGlobalZeros(&g, cz3);
    CHECK(ga == 3 && gb == 0);
    g = 0;
    ga = 0;
    RCallIfGlobalZeros(&g, cz3);
    CHECK(ga == 0);
    nl = 0;
    w16(0x6000 + 0x34, 0);
    RSlotIfShortZero(&G, 0x6000, vc);
    CHECK(nl == 1 && L[0].slot == 0x2c && L[0].b == 1);
    w16(0x6000 + 0x34, 1);
    RSlotIfShortZero(&G, 0x6000, vc);
    RSlotIfShortZero(&G, 0, vc);
    CHECK(nl == 1);
    w32(o + 0xcc, 0x7000);
    RSlotOfLinkWith(&G, o, 5, vc);
    CHECK(nl == 2 && L[1].self == 0x7000 && L[1].slot == 0x9c && L[1].a == o && L[1].b == 5);
    w32(o + 0xcc, 0);
    RSlotOfLinkWith(&G, o, 5, vc);
    CHECK(nl == 2);
    ret = 12;
    CHECK(RSlotOrZero(0, 1, vc) == 0 && RSlotOrZero(4, 1, vc) == 12 && L[2].slot == 0xc);
    CHECK(RSlotOrOne(0, 1, 2, 3, vc) == 1 && RSlotOrOne(4, 1, 2, 3, vc) == 12 && L[3].slot == 0x10 && L[3].c == 3);
    RSlotOfGot(vc, gt);
    CHECK(L[4].self == 0x77 && L[4].slot == 4);
    if (!fails) printf("rleaf76 ok\n");
    return fails != 0;
}
