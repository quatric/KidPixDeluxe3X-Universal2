#include "../src/Engine/RLeaf182.h"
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
static uint32_t nodev;
static uint32_t findf(A8)
{
    return nodev;
}
static uint32_t countf(A8)
{
    return 7;
}
static uint32_t splitf(A8)
{
    float v = 2.5f;
    memcpy(M + b, &v, 4);
    M[c] = 0;
    return 0;
}
static uint32_t bufnext = 0x2000;
static uint32_t allocf(A8)
{
    uint32_t r = bufnext;
    bufnext += 0x40;
    return r;
}
static uint32_t namef(A8)
{
    strcpy((char *)M + 0x1f00, M[b] ? "foot" : "inch");
    return 0x1f00;
}
static uint32_t finf(A8)
{
    return 0;
}
static uint32_t getcurf(A8)
{
    return 5;
}
static uint32_t levelf(A8)
{
    return b == 0xffffffffu ? 9 : 0;
}
static double curf(uint32_t a)
{
    return 3.25;
}
static uint32_t applyN;
static uint32_t applyf(A8)
{
    applyN = b;
    return 0;
}
static uint32_t initN, destroyed, thrown, nfree, freed;
static uint32_t initf(A8)
{
    initN = a;
    return 0;
}
static double ratef(uint32_t a)
{
    return 0.5;
}
static uint32_t destf(A8)
{
    destroyed = a;
    return 0;
}
static uint32_t vflag;
static uint32_t vc(uint32_t s, uint32_t sl, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    vflag = b;
    return 0x31;
}
static uint32_t setupf(A8)
{
    w32(a, 0x3000);
    return 0;
}
static uint32_t attf(A8)
{
    return 0;
}
static uint32_t freef(A8)
{
    freed = a;
    nfree++;
    return 0;
}
static uint32_t finishf(A8)
{
    return 0;
}
static uint32_t throwf(A8)
{
    thrown = a;
    return 0;
}

int main(void)
{
    /* node at 0x100: word 0 = 1, string at 0x120 (length word at 0x114), count 7, word +12 = 0x55 */
    w32(0x100, 1);
    w32(0x104, 0x120);
    w32(0x114, 3);
    w32(0x10c, 0x55);
    nodev = 0x100;
    RLookupMapEntry(&G, 0x200, 5, 6, findf, countf);
    CHECK(r32(0x200) == 0x120 && r32(0x204) == 1 && r32(0x208) == 7 && r32(0x20c) == 0x55);
    w32(0x114, 0);
    RLookupMapEntry(&G, 0x200, 5, 6, findf, countf);
    CHECK(r32(0x200) == 0);
    nodev = 0;
    RLookupMapEntry(&G, 0x200, 5, 6, findf, countf);
    CHECK(r32(0x204) == 0 && r32(0x208) == 0);
    RZoomLabel(&G, 0x300, 0x400, 1, 0x380, splitf, allocf, namef, finf);
    CHECK(strcmp((char *)M + r32(0x380), "2.5 inch") == 0);
    RZoomLabel(&G, 0x300, 0x400, 0, 0x380, splitf, allocf, namef, finf);
    CHECK(r32(0x300) == 0);
    M[0x400 + 0x568] = 1;
    RZoomLabel(&G, 0x300, 0x400, 1, 0x380, splitf, allocf, namef, finf);
    CHECK(1);
    RZoomLabelCurrent(&G, 0x300, 0x400, 1, 0x380, getcurf, levelf, curf, applyf, allocf, namef, finf);
    CHECK(strcmp((char *)M + r32(0x380), "3.2 inch") == 0 || strcmp((char *)M + r32(0x380), "3.3 inch") == 0);
    CHECK(applyN == 0x40500000 && M[0x400 + 0x568] == 0);
    /* timer */
    RToggleTimer(&G, 0x500, 0x1234, allocf, initf, ratef, destf);
    uint32_t t = r32(0x500 + 0x164);
    CHECK(t != 0 && r32(t) == 0x1234 && r32(t + 8) == 0x500 && r32(t + 16) == 4);
    RToggleTimer(&G, 0x500, 0x1234, allocf, initf, ratef, destf);
    CHECK(r32(0x500 + 0x164) == t);
    M[0x500 + 0x168] = 1;
    RToggleTimer(&G, 0x500, 0x1234, allocf, initf, ratef, destf);
    CHECK(destroyed == 0x500 && r32(0x500 + 0x164) == 0);
    M[0x600 + 0x168] = 0; /* slow rate -> at least 1 */
    /* stream */
    w16(0x700 + 0xd4, -1);
    w32(0x800 + 0x54, 2);
    RSetupStream(&G, 0x800, 0x700, 1, 9, 0x900, 0xcb, vc, setupf, attf, freef, finishf, throwf);
    CHECK(vflag == 1 && r32(0x800 + 0x3c) == 0x31 && r32(0x900 + 20) == 0xcb && r32(0x900 + 24) == 0x700 &&
          r32(0x900 + 12) == 1 && freed == 0x3000);
    RSetupStream(&G, 0x800, 0, 1, 9, 0x900, 0xcb, vc, setupf, attf, freef, finishf, throwf);
    CHECK(thrown == 0xffffff8e && nfree == 1);
    return fails != 0 ? 1 : (printf("rleaf182 OK\n"), 0);
}
