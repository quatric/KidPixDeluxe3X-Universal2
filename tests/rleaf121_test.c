#include "../src/Engine/RLeaf121.h"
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
static void wb(uint32_t a, uint8_t v)
{
    M[a] = v;
}
static const RGuest70 G = {r32, r16, w32, w16, wb};
static uint32_t L[64], B[64], nL, vcn, vS[8], vB[8], vA[8];
static uint32_t cb(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    if (nL < 64) {
        L[nL] = a;
        B[nL] = b;
    }
    nL++;
    return a ? 5 : 0;
}
static uint32_t zero(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return 0;
}
static uint32_t app(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    uint32_t end = r32(a + 4);
    w32(end, r32(b));
    w32(end + 4, r32(b + 4));
    w32(a + 4, end + 8);
    nL++;
    return 0;
}
static uint32_t vc(uint32_t self, uint32_t slot, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    if (vcn < 8) {
        vS[vcn] = slot;
        vA[vcn] = a;
        vB[vcn] = b;
    }
    vcn++;
    return 0;
}
static uint32_t one(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return 1;
}
static uint32_t owner0(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return 0;
}
static uint32_t ownerx(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return 0x50;
}
static double nowv(void)
{
    return 10.0;
}
static double tf;
static uint32_t tcb, tinfo;
static uint32_t mk(uint32_t alloc, double fire, double interval, uint32_t flags, uint32_t order, uint32_t callback,
                   uint32_t info)
{
    tf = fire;
    tcb = callback;
    tinfo = info;
    return 0x66;
}
static uint32_t cur(void)
{
    return 0x1234;
}

int main(void)
{
    /* wheel step: geometry p = 0x1000, one row (last = 0) */
    memset(M, 0, sizeof M);
    w16(0x1000 + 0x6a, 1);
    w16(0x1000 + 0x254, 10);
    w16(0x1000 + 0x256, 20);
    w16(0x1000 + 0x258, 100);
    w16(0x1000 + 0x25a, 200);
    w16(0x2000, 7); /* wheel global */
    uint32_t pt = (uint32_t)(50 & 0xffff) | ((uint32_t)100 << 16);
    vcn = 0;
    CHECK(RWheelStep(&G, 0x1000, 7, 3, pt, 0x40, 0x2000, ownerx, vc, zero) == 1);
    CHECK(vcn == 2 && vS[0] == 0x148 && vS[1] == 0x68 && vA[1] == 1); /* the wheel matches: delta -3 < 1 */
    vcn = 0;
    CHECK(RWheelStep(&G, 0x1000, 5, 3, pt, 0x40, 0x2000, ownerx, vc, zero) == 1 && vA[1] == 0); /* 3 < 1 is false */
    w16(0x1000 + 0x6f0, 1);
    vcn = 0;
    CHECK(RWheelStep(&G, 0x1000, 5, 3, pt, 0x40, 0x2000, ownerx, vc, zero) == 1 && vcn == 1);
    w16(0x1000 + 0x6f0, 0);
    uint32_t out_pt = (uint32_t)(5 & 0xffff) | ((uint32_t)100 << 16);
    CHECK(RWheelStep(&G, 0x1000, 5, 3, out_pt, 0x40, 0x2000, ownerx, vc, zero) == 0);
    CHECK(RWheelStep(&G, 0x1000, 5, 3, pt, 0x40, 0x2000, owner0, vc, zero) == 0);
    CHECK(RWheelStep(&G, 0x1000, 5, 3, pt, 0x40, 0x2000, ownerx, vc, one) == 0); /* busy */
    /* listener add: empty vector at 0x3000.. entries from 0x3100 */
    memset(M, 0, sizeof M);
    w32(0x3000 + 4, 0x3100);
    w32(0x3000 + 8, 0x3100);
    nL = 0;
    vcn = 0;
    RListenerAdd(&G, 0x3000, 0x11, 0x22, 0x3800, cb, app, vc);
    CHECK(r32(0x3100) == 0x11 && r32(0x3104) == 0x22 && M[0x3000 + 0x10] == 1 && vcn == 1 && vS[0] == 0x10 &&
          vA[0] == 0x1fcc0c && vB[0] == 0x3000);
    w32(0x3000 + 8, 0x3108); /* the entry is present now: no append */
    nL = 0;
    vcn = 0;
    RListenerAdd(&G, 0x3000, 0x11, 0x22, 0x3800, cb, app, vc);
    CHECK(nL == 0 && vcn == 0);
    nL = 0;
    RListenerAdd(&G, 0x3000, 0, 0x22, 0x3800, cb, app, vc);
    CHECK(nL == 1 && L[0] == 0xffffffce);
    /* listener remove */
    nL = 0;
    vcn = 0;
    RListenerRemove(&G, 0x3000, 0x11, 0x22, cb, cb, vc);
    CHECK(nL == 2 && L[0] == 0x3004 && B[0] == 0x3100 && vcn == 1 && vS[0] == 0x14 && M[0x3000 + 0x10] == 0);
    nL = 0;
    vcn = 0;
    M[0x3000 + 0x10] = 1;
    RListenerRemove(&G, 0x3000, 0x99, 0x22, cb, zero, vc);
    CHECK(nL == 0 && vcn == 0 && M[0x3000 + 0x10] == 1);
    /* restart timer */
    memset(M, 0, sizeof M);
    w32(0x4000 + 0x238, 0x55);
    w32(0x4000 + 0x2c, 0x77);
    nL = 0;
    RRestartTimer121(&G, 0x4000, 9, 4, 0x4800, cb, cb, cb, nowv, mk, cur, cb);
    CHECK(tf == 10.5 && tcb == 0x44d04 && tinfo == 0x4800 && r32(0x4800 + 4) == 0x77 && r32(0x4000 + 0x238) == 0x66);
    CHECK(nL == 4 && L[0] == 0x4000 && L[1] == 0x55 && L[2] == 0x55 && L[3] == 0x1234);
    printf(fails ? "FAILED %d\n" : "OK\n", fails);
    return fails != 0;
}
