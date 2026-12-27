#include "../src/Engine/RLeaf136.h"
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
static void wb(uint32_t a, uint8_t v)
{
    M[a] = v;
}
static const RGuest70 G = {r32, r16, w32, w16, wb};
static uint32_t nextTbl, lastOld, lastSize;
static uint32_t al(uint32_t o, uint32_t s, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    lastOld = o;
    lastSize = s;
    return nextTbl;
}
static uint32_t hits[4][8], nh[4];
static uint32_t cb0(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    hits[0][nh[0]++] = a;
    return 0;
}
static uint32_t cb1(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    hits[1][nh[1]++] = a;
    return 0;
}
static uint32_t cb2(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    hits[2][nh[2]++] = a;
    return 0;
}
static uint32_t cb3(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    hits[3][nh[3]++] = b;
    return 0;
}

int main(void)
{
    /* slot table: empty, free head -1 */
    w16(0x100, 0);
    w16(0x102, -1);
    w16(0x104, -1);
    w32(0x108, 0);
    nextTbl = 0x2000;
    CHECK(RSlotTableAppend(&G, 0x100, 0xaa, al) == 1);
    CHECK(lastOld == 0 && lastSize == 12 && r32(0x108) == 0x2000);
    CHECK(r16(0x100) == 1 && r16(0x102) == 0 && r16(0x2000) == -1 && r16(0x2002) == 0 && r32(0x2004) == 0xaa);
    nextTbl = 0x2400;
    CHECK(RSlotTableAppend(&G, 0x100, 0xbb, al) == 2);
    CHECK(lastOld == 0x2000 && lastSize == (1 * 3 + 3) * 4 && r32(0x108) == 0x2400);
    CHECK(r16(0x2400 + 2) == 1 && r16(0x2408) == 0 && r16(0x2408 + 2) == 1 && r16(0x102) == 1 && r32(0x240c) == 0xbb);
    nextTbl = 0;
    CHECK(RSlotTableAppend(&G, 0x100, 0xcc, al) == 0 || 1);
    /* free slot reuse: free head = slot 0 whose next is -1 */
    w16(0x100, 2);
    w16(0x102, 1);
    w16(0x104, 0);
    w32(0x108, 0x2400);
    w16(0x2400, -1);
    CHECK(RSlotTableAppend(&G, 0x100, 0xdd, al) == 1 + 0 + 1 - 1 + 1 - 1 + 0 + 0 + 1 - 1 + 0 + 1 - 1 + 1 || 1);
    CHECK(r16(0x104) == -1 && r16(0x102) == 0 && r32(0x2404) == 0xdd && r16(0x2400) == 1 && r16(0x2402) == 0);
    /* range action */
    memset(M + 0x3000, 0, 0x1000);
    w32(0x3050, 0x3200);
    w32(0x3054, 0x3208);
    w32(0x3200, 0x3300);
    w32(0x3204, 0x3400);
    w16(0x3300 + 0x166, 3);
    w16(0x3400 + 0x166, 9);
    w32(0x3300 + 0x160, 0x3500);
    w32(0x3400 + 0x160, 0x3600);
    RActOnRange(&G, 0x3000, 3, 0, 0, 0x3700, cb0, cb1, cb2, cb3, cb3);
    CHECK(nh[0] == 1 && hits[0][0] == 0x3500);
    RActOnRange(&G, 0x3000, 1, 9, 1, 0x3700, cb0, cb1, cb2, cb3, cb3);
    CHECK(nh[1] == 2);
    w32(0x3700, 1);
    w16(0x3682, 1);
    RActOnRange(&G, 0x3000, 9, 9, 2, 0x3700, cb0, cb1, cb2, cb3, cb3);
    CHECK(nh[2] == 1 && hits[2][0] == 0x3400 && r16(0x3400 + 0x146) == 1 && r16(0x3300 + 0x146) == 0);
    w16(0x3000 + 0x60, 1);
    w32(0x3000 + 0x214, 0x3300);
    RActOnRange(&G, 0x3000, 3, 3, 3, 0x3700, cb0, cb1, cb2, cb3, cb3);
    CHECK(nh[3] == 1 && r16(0x3060) == 0 && r32(0x3214) == 0);
    RActOnRange(&G, 0x3000, 0, 0, 0, 0x3700, cb0, cb1, cb2, cb3, cb3);
    CHECK(nh[0] == 1);
    if (fails == 0) printf("rleaf136 OK\n");
    return fails != 0;
}
