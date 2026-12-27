#include "../src/Engine/RLeaf139.h"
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
#define A8 uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h
static uint32_t bufOut, lenOut, trace[8];
static uint32_t findf(A8)
{
    w32(a + 4, lenOut);
    w32(a + 8, bufOut);
    return 0;
}
static uint32_t nonef(A8)
{
    trace[0] = c;
    return 0;
}
static uint32_t withf(A8)
{
    trace[1] = c;
    trace[2] = d;
    trace[3] = e;
    return 0;
}
static uint32_t relf(A8)
{
    trace[4] = a;
    return 0;
}
static uint32_t gdata(A8)
{
    if (c == 0x73656c65) {
        w16(e, 1);
        w16(e + 2, 3);
    } else
        w32(e, 0x9000);
    return 0;
}
static uint32_t cp(A8)
{
    return 0x9100;
}
static uint32_t delr[3];
static uint32_t dl(A8)
{
    delr[0] = a;
    delr[1] = b;
    delr[2] = c;
    return 0;
}
static int32_t ival;
static uint32_t gi(A8)
{
    return (uint32_t)ival;
}
static uint32_t nrel;
static uint32_t rels[4];
static uint32_t rl(A8)
{
    rels[nrel++] = a;
    return 0;
}
static uint32_t chk, initRet, regd;
static uint32_t chkf(A8)
{
    return chk;
}
static uint32_t alf(A8)
{
    return 0x5000;
}
static uint32_t inf(A8)
{
    return initRet;
}
static uint32_t regf(A8)
{
    regd = c;
    return 0;
}
static uint32_t vslot, vself;
static uint32_t vc(uint32_t self, uint32_t slot, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    vself = self;
    vslot = slot;
    return 0;
}
static uint32_t tbl;
static uint32_t getf(A8)
{
    return tbl;
}
static uint32_t prepf(A8)
{
    return 0x12;
}
static uint32_t fixc[3];
static uint32_t fixf(A8)
{
    fixc[0] = e;
    fixc[1] = f;
    fixc[2] = a;
    return 0;
}
static uint32_t finf(A8)
{
    return 0x100 + b;
}

int main(void)
{
    bufOut = 0;
    RLookupDispatch(&G, 1, 0x1234, 0x100, findf, nonef, withf, relf);
    CHECK(trace[0] == 0x34 && trace[4] == 0);
    bufOut = 0x400;
    lenOut = 9;
    RLookupDispatch(&G, 1, 0x1234, 0x100, findf, nonef, withf, relf);
    CHECK(trace[1] == 0x400 && trace[2] == 9 && trace[3] == 0x34 && trace[4] == 0x400);
    /* selection 1..3 of text; value check */
    ival = 5;
    CHECK(RSelectionInRange(&G, 7, 0xA, 0xA, 0xB, 1, 9, 0x200, gdata, cp, dl, gi, rl) == 1);
    CHECK(delr[0] == 0x9100 && delr[1] == 1 && delr[2] == 2 && nrel == 2 && rels[0] == 0x9100 && rels[1] == 0x9000);
    ival = 50;
    nrel = 0;
    CHECK(RSelectionInRange(&G, 7, 0xB, 0xA, 0xB, 1, 9, 0x200, gdata, cp, dl, gi, rl) == 0);
    nrel = 0;
    CHECK(RSelectionInRange(&G, 7, 0xC, 0xA, 0xB, 1, 9, 0x200, gdata, cp, dl, gi, rl) == 1 && nrel == 1);
    /* create registered */
    w32(0x300, 11);
    w32(0x304, 22);
    w32(0x500 + 0x28, 0x77);
    chk = 0;
    initRet = 0;
    CHECK(RCreateRegistered(&G, 0x500, 3, 4, 0x600, 0x300, 0xabc, 0x700, chkf, alf, inf, regf, vc) == 0);
    CHECK(r32(0x600) == 11 && r32(0x5000) == 0xabc && r32(0x5004) == 11 && r32(0x5008) == 22 && regd == 0x700);
    initRet = 5;
    w32(0x600, 0);
    CHECK(RCreateRegistered(&G, 0x500, 3, 4, 0x600, 0x300, 0xabc, 0x700, chkf, alf, inf, regf, vc) == 5);
    CHECK(vself == 0x5000 && vslot == 4 && r32(0x600) == 11 && r32(0x604) == 22);
    chk = 0xffff;
    CHECK(RCreateRegistered(&G, 0x500, 3, 4, 0x600, 0x300, 0xabc, 0x700, chkf, alf, inf, regf, vc) == -1);
    /* keyed entries: two groups */
    tbl = 0xa00;
    w16(0xa02, 2);
    w16(0xa08, 0x20);
    w16(0xa10, 0x40);
    w16(0xa20, 2);
    w16(0xa24, 5);
    w16(0xa28, 6);
    w16(0xa40, 1);
    w16(0xa44, 9);
    CHECK(RFindKeyedEntry(&G, 3, 9, 0xb00, getf, prepf, fixf, finf) == 0x100 + 0x12);
    CHECK(fixc[0] == 0 && fixc[1] == 1 && fixc[2] == 9);
    CHECK(RFindKeyedEntry(&G, 3, 6, 0xb00, getf, prepf, fixf, finf) == 0x112 && fixc[0] == 1 && fixc[1] == 0);
    CHECK(RFindKeyedEntry(&G, 3, 77, 0xb00, getf, prepf, fixf, finf) == 0x28a3);
    if (!fails) printf("rleaf139 OK\n");
    return fails != 0;
}
