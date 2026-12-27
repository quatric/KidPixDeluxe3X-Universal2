#include "../src/Engine/RLeaf153.h"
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
static uint32_t asz, built[6];
static uint32_t allocf(A8)
{
    asz = a;
    return 0x3000 + a;
}
#define CT(n)                                                                                                          \
    static uint32_t ct##n(A8)                                                                                          \
    {                                                                                                                  \
        built[n] = a;                                                                                                  \
        return 0;                                                                                                      \
    }
CT(1) CT(2) CT(3) CT(4) CT(5) static int statFail, statCalls;
static RTm153 theTm = {7, 8, 9, 10, 4, 120};
static int hasTm = 1;
static int statf(uint32_t path)
{
    statCalls++;
    if (statFail == 4 && statCalls == 1) return 4;
    if (statFail == 2) return 2;
    return 0;
}
static int ltf(RTm153 *tm)
{
    if (!hasTm) return 0;
    *tm = theTm;
    return 1;
}
static uint32_t errc(A8)
{
    return 0x777;
}
static uint32_t lastErr;
static uint32_t seterr(A8)
{
    lastErr = a;
    return a;
}

int main(void)
{
    RCall8 ctors[5] = {0, ct1, ct2, ct3, ct4};
    ctors[0] = ct1;
    ctors[1] = ct2;
    ctors[2] = ct3;
    ctors[3] = ct4;
    ctors[4] = ct5;
    for (uint32_t k = 0; k <= 6; k++) {
        memset(M + 0x100, 0xff, 0x40);
        asz = 0;
        RTypedStateInit(&G, 0x100, k, 0x55, allocf, ctors);
        CHECK(r32(0x100) == 0x55 && r32(0x108) == k && r32(0x110) == 0 && r32(0x128) == 0);
        if (k >= 1 && k <= 5)
            CHECK(r32(0x104) == 0x3000 + asz && built[k] == 0x3000 + asz);
        else
            CHECK(asz == 0);
    }
    CHECK(asz == 0);
    RTypedStateInit(&G, 0x100, 4, 1, allocf, ctors);
    CHECK(asz == 0x24);
    /* mod time */
    w32(0x200, 0x300);
    w32(0x304, 0x400);
    RFileModTime(&G, 0x200, 0x500, statf, ltf, errc, seterr);
    CHECK(lastErr == 0 && M[0x500] == 7 && M[0x504] == 5 && M[0x505] == 40 && M[0x503] == 10);
    statFail = 4;
    statCalls = 0;
    RFileModTime(&G, 0x200, 0x500, statf, ltf, errc, seterr);
    CHECK(lastErr == 0 && statCalls == 2);
    statFail = 2;
    RFileModTime(&G, 0x200, 0x500, statf, ltf, errc, seterr);
    CHECK(lastErr == 0x777);
    statFail = 0;
    hasTm = 0;
    RFileModTime(&G, 0x200, 0x500, statf, ltf, errc, seterr);
    CHECK(lastErr == 0x2843);
    hasTm = 1;
    w32(0x300 + 4, 0);
    RFileModTime(&G, 0x200, 0x500, statf, ltf, errc, seterr);
    CHECK(lastErr == 0x2843);
    w32(0x304, 0x400);
    /* equals */
    M[0x600] = 7;
    M[0x601] = 8;
    M[0x602] = 9;
    M[0x603] = 10;
    M[0x604] = 5;
    M[0x605] = 40;
    CHECK(RFileModTimeEquals(&G, 0x200, 0x600, statf, ltf, errc, seterr) == 1);
    M[0x605] = 41;
    CHECK(RFileModTimeEquals(&G, 0x200, 0x600, statf, ltf, errc, seterr) == 0);
    theTm.year = 70;
    M[0x605] = 0;
    CHECK(RFileModTimeEquals(&G, 0x200, 0x600, statf, ltf, errc, seterr) == 1);
    statFail = 2;
    CHECK(RFileModTimeEquals(&G, 0x200, 0x600, statf, ltf, errc, seterr) == 0x777);
    return fails != 0 ? 1 : (printf("rleaf153 OK\n"), 0);
}
