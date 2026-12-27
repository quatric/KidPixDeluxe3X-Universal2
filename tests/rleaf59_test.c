#include "../src/Engine/RLeaf59.h"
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
static int calls, other;
static void c0(void)
{
    calls++;
}
static void o0(void)
{
    other++;
}
static uint32_t fb(void)
{
    return 9;
}
static int emp;
static int empty(const double *r)
{
    (void)r;
    return emp;
}
static uint32_t prod;
static uint32_t pr(void)
{
    return prod;
}
static uint32_t fu;
static void fl(uint32_t u)
{
    fu = u;
}
static uint32_t rp3;
static void rn(const uint8_t *o, uint32_t a, uint32_t b, uint32_t c, int one)
{
    (void)o;
    rp3 = a + b * 10 + c * 100 + (uint32_t)one * 1000;
}
static uint32_t ch, cv;
static void ca(uint32_t h, uint32_t v)
{
    ch = h;
    cv = v;
}
static void cz(int z)
{
    (void)z;
    calls++;
}
static uint32_t al(uint32_t n)
{
    return n + 100;
}
static uint32_t fnd;
static uint32_t ff(void)
{
    return fnd;
}
int main(void)
{
    uint32_t sz = 0, fg = 0;
    CHECK(RPropSize4or8(0x1a, 0, &sz, &fg, fb) == 0 && sz == 4 && fg == 1);
    sz = 0;
    CHECK(RPropSize4or8(64000, 1, &sz, &fg, fb) == 0 && sz == 8);
    CHECK(RPropSize4or8(64000, 2, &sz, &fg, fb) == 0 && sz == 8);
    sz = 0;
    CHECK(RPropSize4or8(5, 1, &sz, &fg, fb) == 9);
    CHECK(RAddrOrFallback(0x100, 1, fb) == 0x1f0 && RAddrOrFallback(0x100, 2, fb) == 9);
    RCallWhen(1, c0, o0);
    RCallWhen(0, c0, o0);
    RCallWhen(0, c0, NULL);
    CHECK(calls == 1 && other == 1);
    double r[2] = {1.0, 5.0};
    CHECK(RInRangeNotEmpty(r, 3.0, empty) && !RInRangeNotEmpty(r, 6.0, empty));
    emp = 1;
    CHECK(!RInRangeNotEmpty(r, 3.0, empty));
    CHECK(RSetOrFlag10(0, 0) == 0 && RSetOrFlag10(1, 0) == 1 && RSetOrFlag10(0, 0x10) == 1);
    uint8_t o[0x300] = {0};
    w32(o, 0x188, 2);
    CHECK(!RStateTwoModeOne(o));
    w32(o, 0x1e0, 1);
    CHECK(RStateTwoModeOne(o));
    prod = 2;
    RFillRemainder(5, pr, fl);
    CHECK(fu == 2);
    fu = 0;
    prod = 6;
    RFillRemainder(5, pr, fl);
    CHECK(fu == 0);
    w32(o, 0x44, 7);
    RDefaultThirdRun(o, 1, 0, 3, rn);
    CHECK(rp3 == 1 + 70 + 300 + 1000);
    RDefaultThirdRun(o, 1, 2, 3, rn);
    CHECK(rp3 == 1 + 20 + 300 + 1000);
    CHECK(RErrIfZeroShort(0) == 0x29cc && RErrIfZeroShort(1) == 0);
    CHECK(RCallIfArgReturnZero(1, 0, ca) == 0 && ch == 0);
    RCallIfArgReturnZero(1, 2, ca);
    CHECK(ch == 1 && cv == 2);
    calls = 0;
    CHECK(RCallZeroReturnArg(7, cz) == 7 && calls == 1);
    int16_t blk[12] = {0x180};
    CHECK(RSkipHeader180(blk) == blk + 10);
    blk[0] = 1;
    CHECK(RSkipHeader180(blk) == blk);
    blk[0] = 0x4349;
    CHECK(RIfKind4349(blk) == blk);
    blk[0] = 0;
    CHECK(RIfKind4349(blk) == NULL);
    uint32_t w = 5;
    CHECK(RGuardedAddCode(0, &w, 0x284f, ca) == 0x284f && RGuardedAddCode(2, &w, 0x284f, ca) == 0 && cv == 5);
    memset(o, 0, sizeof o);
    calls = 0;
    RSetFlag16cOnce(o, c0, c0);
    RSetFlag16cOnce(o, c0, c0);
    CHECK(calls == 2 && o[0x16c] == 1);
    CHECK(RCountMinusOne16(0, 12) == 2 && RCountMinusOne16(0, 0) == 0xffff);
    CHECK(RClaimFlag24(o, 9) == 9 && RClaimFlag24(o, 9) == 0 && r16(o, 0x24) == 1);
    w16(o, 4, 2);
    RDecShort4(o);
    CHECK(r16(o, 4) == 1);
    w16(o, 4, 0);
    RDecShort4(o);
    CHECK(r16(o, 4) == 0);
    w32(o, 0xc, 4);
    CHECK(RLazyBuffer8(o, al) == 104 && RLazyBuffer8(o, al) == 104);
    w32(o, 8, 5);
    calls = 0;
    fnd = 5;
    RCallUnlessEnd(o, ff, c0);
    fnd = 6;
    RCallUnlessEnd(o, ff, c0);
    CHECK(calls == 1);
    calls = 0;
    CHECK(RFlaggedTwoCalls(0, 1, c0, c0) == 0 && calls == 0);
    RFlaggedTwoCalls(1, 0, c0, c0);
    CHECK(calls == 1);
    RFlaggedTwoCalls(1, 1, c0, c0);
    CHECK(calls == 3);
    if (!fails) printf("rleaf59 ok\n");
    return fails != 0;
}
