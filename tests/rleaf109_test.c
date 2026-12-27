#include "../src/Engine/RLeaf109.h"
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
static uint8_t M[0x10000];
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
static void wf(uint32_t a, float f)
{
    memcpy(M + a, &f, 4);
}
static float rf(uint32_t a)
{
    float f;
    memcpy(&f, M + a, 4);
    return f;
}
static uint32_t A[16][3], calls, ret;
static uint32_t call(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    if (calls < 16) {
        A[calls][0] = a;
        A[calls][1] = b;
        A[calls][2] = c;
    }
    calls++;
    return ret;
}
static uint32_t deref(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return a + 0x100;
}
static long rnd(void)
{
    return 4;
}
int main(void)
{
    w32(0x100, 0x200);
    w32(0x104, 0x208);
    w32(0x10c, 5);
    memcpy(M + 0x110, &(double){0.5}, 8);
    RFillRandom(&G, 0x100, 10, 0x300, rnd, call);
    CHECK(calls == 3 && rf(0x300) == 2.0f);
    CHECK(RDoubleToU32(1e20) == 0xffffffffu && RDoubleToU32(-5) == 0 && RDoubleToU32(2147483648.0) == 0x80000000u &&
          RDoubleToU32(7.9) == 7);
    RInitTimebase(&G, 0x400, 125, 3);
    CHECK(r32(0x404) == 125 && r32(0x408) == 3 && r32(0x414) == 1 && r32(0x400) == 1);
    double d;
    memcpy(&d, M + 0x418, 8);
    CHECK(d == 3.0 / 125.0 * 1e9);
    calls = 0;
    ret = 0x1000;
    w32(0x500 + 0x1c, 0);
    uint32_t e0 = RChunkAppend(&G, 0x500, 11, 22, call);
    CHECK(e0 == 0x1008 && r32(0x1008) == 11 && r32(0x100c) == 22 && r32(0x1004) == 1 && calls == 1);
    w32(0x1004, 0x3fd);
    ret = 0x3000;
    e0 = RChunkAppend(&G, 0x500, 33, 44, call);
    CHECK(e0 == 0x3008 && r32(0x3000) == 0x1000 && r32(0x3004) == 1 && r32(0x51c) == 0x3000 && calls == 2);
    calls = 0;
    w32(0x600 + 0x1c, 0x700);
    w16(0x704, 1);
    w32(0x700, 0);
    w32(0x700 + 8 + 0x30, 0x77);
    w32(0x700 + 8 + 0x34, 5);
    w32(0x600 + 0x2c, 0x800);
    w32(0x800, 0);
    RFreeRecordChains(&G, 0x600, call, call);
    CHECK(calls == 4 && A[0][0] == 0x77 && A[1][0] == 0x700 && A[2][0] == 0x800 && A[3][0] == 0x600);
    w32(0x900, 0xa00);
    w32(0x904, 0xa00 + 16);
    wf(0xa00, 1);
    wf(0xa04, 1);
    wf(0xa08, 1);
    wf(0xa0c, 2);
    calls = 0;
    RAppendMergedPoint(&G, 0x900, 1.0f, 3.0f, 0xb00, call);
    CHECK(calls == 0 && rf(0xa0c) == 3.0f);
    RAppendMergedPoint(&G, 0x900, 5.0f, 9.0f, 0xb00, call);
    CHECK(calls == 1 && rf(0xb00) == 5.0f);
    w32(0xc000, 0x524d4150);
    w32(0xc000 + 0x18, 9);
    uint32_t e = 0xc000 + 0x1e * 2;
    M[e + 0x5b] = 0x01;
    M[e + 0x58] = 0xaa;
    M[e + 0x59] = 0xbb;
    M[e + 0x5a] = 0xcc;
    w32(e + 0x54, 0x4455);
    M[0xd00] = 0x80;
    M[0xd01] = 0x0f;
    w32(0xd10, 0x77);
    uint32_t oa = 0xe00, ob = 0xe04, oc = 0xe08;
    CHECK(RMapEntryInfo(&G, 3, 0xc000 - 0x100, oa, ob, oc, 0xd00, 0xd01, 0xd10, deref) == 0 && r32(oa) == 9 &&
          r32(ob) == 0x4455 && r32(oc) == (0x01u << 24 | 0xccbbaa) && r32(0xd10) == 0);
    CHECK(RMapEntryInfo(&G, 3, 0, oa, ob, oc, 0xd00, 0xd01, 0xd10, deref) == 0x28d5 && r32(0xd10) == 0x28d5);
    M[e + 0x5b] = 0x81;
    CHECK(RMapEntryInfo(&G, 3, 0xc000 - 0x100, 0, 0, 0, 0xd00, 0xd01, 0xd10, deref) == 0x28d5);
    M[e + 0x5b] = 0x01;
    w32(0xc000 + 0x24, 0xf000 - 0x100);
    w16(0xf000 - 2 + 6, 1);
    CHECK(RMapEntryValue(&G, 3, 0xc000 - 0x100, 0xd00, 0xd01, 0xd10, deref, call) == (0x01u << 24 | 0xccbbaa));
    w16(0xf000 - 2 + 6, -1);
    ret = 0x4321;
    w32(e + 0x5c, 7);
    CHECK(RMapEntryValue(&G, 3, 0xc000 - 0x100, 0xd00, 0xd01, 0xd10, deref, call) == 0x4321);
    CHECK(RMapEntryValue(&G, 3, 0, 0xd00, 0xd01, 0xd10, deref, call) == 0xffff);
    printf(fails ? "FAILED %d\n" : "OK\n", fails);
    return fails != 0;
}
