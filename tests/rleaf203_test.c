#include "../src/Engine/RLeaf203.h"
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
static uint8_t M[0x4000];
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
#define A8 uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h
static uint32_t castTo, makeRet, acceptRet, lookupRet, nAttach, nFinish, lastR0, lastR1, attachFollow;
static uint32_t castf(A8)
{
    return castTo;
}
static uint32_t typef(A8)
{
    return 0x33;
}
static uint32_t makef(A8)
{
    return makeRet;
}
static uint32_t acceptf(A8)
{
    lastR0 = c;
    lastR1 = d;
    return acceptRet;
}
static uint32_t lookf(A8)
{
    return lookupRet;
}
static uint32_t attf(A8)
{
    nAttach++;
    attachFollow = c;
    return 0;
}
static uint32_t finf(A8)
{
    nFinish++;
    return 0;
}
static int nFreeSlot, nDispose, nTail, nFreeArr, nInner, nRel;
static uint32_t freeSlot(A8)
{
    nFreeSlot++;
    return 0;
}
static uint32_t chk(A8)
{
    return a == 0x1234;
}
static uint32_t disp(A8)
{
    nDispose++;
    return 0;
}
static uint32_t freeArr(A8)
{
    nFreeArr++;
    return 0;
}
static uint32_t inner(A8)
{
    nInner++;
    return 0;
}
static uint32_t tail(A8)
{
    nTail++;
    return 0;
}
static uint32_t rel(A8)
{
    nRel++;
    return 0;
}
int main(void)
{
    uint32_t self = 0x1000, doc = 0x1400, item = 0x1600, rec = 0x1800;
    castTo = rec;
    w32(rec + 0x14, item);
    w32(rec + 0x18, 0x77);
    w32(self + 0x6c, (uint32_t)10 | (20u << 16));
    w32(self + 0x70, (uint32_t)110 | (220u << 16));
    w32(item + 0x20, 0);
    w32(item + 0x24, (uint32_t)40 | (60u << 16));
    makeRet = 0x1a00;
    acceptRet = 1;
    lookupRet = 5;
    w32(doc + 8, 3);
    RPlaceCenteredItem(&G, self, doc, 9, 0, 0x1c00, castf, typef, makef, acceptf, lookf, attf, finf);
    /* x = 10 + (100 - 40) / 2 = 40; y = 20 + (200 - 60) / 2 = 90 */
    CHECK(r32(0x1c00) == (40u | (90u << 16)) && r32(0x1c04) == (80u | (150u << 16)));
    CHECK(r16(0x1a00 + 0xc) == 0x33 && nAttach == 1 && attachFollow == 0x77 && nFinish == 1);
    /* user rect is copied */
    w32(0x1e00, 1);
    w32(0x1e04, 2);
    RPlaceCenteredItem(&G, self, doc, 9, 0x1e00, 0x1c00, castf, typef, makef, acceptf, lookf, attf, finf);
    CHECK(lastR0 == 1 && lastR1 == 2);
    /* accept refuses, or no object: nothing more happens */
    acceptRet = 0;
    RPlaceCenteredItem(&G, self, doc, 9, 0, 0x1c00, castf, typef, makef, acceptf, lookf, attf, finf);
    makeRet = 0;
    RPlaceCenteredItem(&G, self, doc, 9, 0, 0x1c00, castf, typef, makef, acceptf, lookf, attf, finf);
    castTo = 0;
    RPlaceCenteredItem(&G, self, doc, 9, 0, 0x1c00, castf, typef, makef, acceptf, lookf, attf, finf);
    CHECK(nFinish == 2 && nAttach == 2);
    /* teardown */
    RPaletteTeardownOps ops = {inner, freeSlot, chk, disp, freeArr, tail, tail, tail, tail, tail, tail, tail, rel};
    uint32_t w = 0x2000;
    w32(w + 0x64, 0x2f00);
    w32(w + 0x220, 5);
    w32(w + 0x20c, 0x2400);
    w32(0x2400, 1);
    w32(0x2400 + 4 * 5, 1);
    w32(w + (0x23 + 2 * 3) * 4, 0x1234);
    w32(w + (0x24 + 2 * 3) * 4, 0x4321);
    w32(0x2c00, 0xdead);
    w32(0x2c04, 0xbeef);
    RPaletteWindowDestroy(&G, w, 0xa0, 0xa2, 0xa7, 0x2c00, &ops);
    CHECK(r32(w) == 0xa0 && r32(w + 8) == 0xa2 && r32(w + 0x1c) == 0xa7);
    CHECK(r32(w + 0x64) == 0 && nRel == 1 && r32(w + 0x220) == 0 && r32(w + 0x20c) == 0);
    CHECK(nInner == 1 && nFreeSlot == 2 && nDispose == 1 && nFreeArr == 1 && nTail == 7);
    CHECK(r32(w + (0x23 + 6) * 4) == 0xdead && r32(w + (0x24 + 6) * 4) == 0xbeef && r32(0x2400) == 0);
    return fails != 0 ? 1 : (printf("rleaf203 OK\n"), 0);
}
