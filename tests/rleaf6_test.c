#include "../src/Engine/RLeaf6.h"
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
static int sum;
static void each(void *d, int16_t id, void *c)
{
    (void)d;
    (void)c;
    sum += id;
}
int main(void)
{
    int16_t s = 5, o = 9;
    CHECK(RExchangeUnlessMinus1(&s, -1) == 5 && s == 5);
    CHECK(RExchangeUnlessMinus1(&s, 7) == 5 && s == 7);
    CHECK(RExchangeAndClear(&s, &o, 3) == 7 && s == 3 && o == 0);
    char n[32] = "pic";
    RAddKpxSuffix(n);
    CHECK(!strcmp(n, "pic.kpx"));
    RAddKpxSuffix(n);
    CHECK(!strcmp(n, "pic.kpx"));
    int32_t sl = 1;
    int16_t fl = 4;
    RSetResetShort(&sl, &fl, 1);
    CHECK(fl == 4);
    RSetResetShort(&sl, &fl, 2);
    CHECK(sl == 2 && fl == 0);
    int16_t hs[2] = {1, 2};
    CHECK(RPackHsv(hs, 3, 1) == ((1u << 21) | (2u << 10) | 3 | 0x100));
    RSharedBuf b = {2, malloc(4), 4};
    RSharedBufRelease(&b);
    CHECK(b.data);
    RSharedBufRelease(&b);
    CHECK(!b.data && b.len == 0);
    CHECK(RSizeForFS(0x4653) == 0 && RSizeForFS(1) == 0x14);
    CHECK(RSizeForFS2(0x4653) == 0x14 && RSizeForFS2(1) == 0x2d);
    CHECK(RSizeForFV(0x4656) == 0x2d && RSizeForFV(1) == 0x37);
    CHECK(RSizeForFV2(0x4656) == 0x37 && RSizeForFV2(1) == 0x41);
    CHECK(RSizeFor48a8(0x48a9) == 0x57 && RSizeFor48a8(2) == 0);
    CHECK(RSizeFor48a8b(0x48a8) == 0x57 && RSizeFor48a8b(0x48a9) == 99);
    RRange r = {5, 3, 8, 0};
    RRangeSetHi(&r, 2);
    CHECK(r.lo == 2 && r.cur == 2 && r.count == 1);
    RRangeSetLo(&r, 6);
    CHECK(r.hi == 6 && r.cur == 6);
    double d[4] = {1.9, -2.9, 3, 4};
    int16_t sh[4];
    RRectDoubleToShort(d, sh);
    CHECK(sh[0] == 1 && sh[1] == -2);
    int16_t in[4] = {1, 2, 3, 4}, out[4];
    RRectSwapXY(in, out);
    CHECK(out[0] == 2 && out[1] == 1 && out[2] == 4 && out[3] == 3);
    int16_t rr, th;
    RToPolar(3, 4, &rr, &th);
    CHECK(rr == 5 && th == 0);
    RToPolar(0, 0, &rr, &th);
    CHECK(rr == 0 && th == 0);
    CHECK(RDecayStep(10, 5, 0) == 0);
    CHECK(RDecayStep(10, 5, 2) == (21 - 2) * 2);
    CHECK(RDecayStep(1000, 5, 1) == 1);
    float f[4];
    uint16_t be[2] = {0x0100, 0x0200};
    RScaleBE16Pair(f, be, 2.f, 3.f);
    CHECK(f[2] == 2.f && f[3] == 6.f && f[0] == 0);
    CHECK(RMinus1ToZero(-1) == 0 && RMinus1ToZero(4) == 4);
    char u[] = "AbZ@";
    RToLowerAscii(u);
    CHECK(!strcmp(u, "abz@"));
    uint8_t h[0x18];
    RBuildImageHeader(h, 10, 5, 8, 7, "nm");
    CHECK(h[0] == 0 && h[1] == 10 && h[5] == 12 && h[7] == 2 && h[6] == 0x0f && !strcmp((char *)h + 8, "nm"));
    CHECK(h[0x13] == 60 && h[0x17] == 7);
    int16_t t[5][128];
    RInitFiveTables(t[0], t[1], t[2], t[3], t[4]);
    CHECK(t[2][0] == 0 && t[2][1] == -1 && t[2][127] == -1);
    uint16_t st[0x81] = {0, 10, 20, 0xffff};
    int16_t vals[0x80] = {7, 8, 9};
    CHECK(RRangeLookup(st, vals, 5) == 7 && RRangeLookup(st, vals, 15) == 8);
    RFlagNode a = {0}, c = {0};
    a.next = &c;
    c.prev = &a;
    a.id = 1;
    c.id = 2;
    a.data = &a;
    c.data = &c;
    CHECK(!RFlagListAny(0, &a));
    int16_t ow = 0;
    RFlagListSet(&ow, &a, 1, 1);
    CHECK(ow == 1 && a.flag == 1 && c.flag == 1 && RFlagListAny(0, &a));
    RFlagListEach(&a, each, NULL);
    CHECK(sum == 3);
    if (!fails) printf("rleaf6 ok\n");
    return fails != 0;
}
