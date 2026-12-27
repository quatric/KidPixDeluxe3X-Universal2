#include "../src/Engine/RLeaf118.h"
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
static uint32_t L[64], A1[64], nL;
static uint32_t cb(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    if (nL < 64) {
        L[nL] = a;
        A1[nL] = b;
    }
    nL++;
    return a + 7;
}
static uint32_t cnt(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return (uint32_t)-1 + 5;
}
static double scl(uint32_t a, uint32_t b)
{
    return b * 2.0;
}
static uint32_t fixd(double d)
{
    return (uint32_t)(int32_t)(d * 100);
}
static uint32_t seek1(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    L[nL] = a;
    A1[nL++] = b;
    return 0;
}
static double nowv(void)
{
    return 100.0;
}
static double tfire, tint;
static uint32_t talloc, tcb, tinfo;
static uint32_t mk(uint32_t alloc, double fire, double interval, uint32_t flags, uint32_t order, uint32_t callback,
                   uint32_t info)
{
    talloc = alloc;
    tfire = fire;
    tint = interval;
    tcb = callback;
    tinfo = info;
    return 0x66;
}
static uint32_t mk0(uint32_t alloc, double fire, double interval, uint32_t flags, uint32_t order, uint32_t callback,
                    uint32_t info)
{
    return 0;
}
static uint32_t cur(void)
{
    return 0x1234;
}
static uint32_t fetchn, chunks[3];
static uint32_t fetch(uint32_t p, uint32_t s, uint32_t out, uint32_t tag, uint32_t e, uint32_t f, uint32_t g,
                      uint32_t h)
{
    w32(out, fetchn < 2 ? chunks[fetchn] : 0);
    return fetchn++ < 2;
}
static uint32_t vcn;
static uint32_t vcself[8], vcslot[8];
static uint32_t vc(uint32_t self, uint32_t slot, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    if (vcn < 8) {
        vcself[vcn] = self;
        vcslot[vcn] = slot;
    }
    vcn++;
    return slot == 0x1c ? 5 : 0;
}

int main(void)
{
    /* playback step: n = 4, limit 10 -> seek(h, fix(scale(.., 4))) = 800 */
    memset(M, 0, sizeof M);
    w32(0x100 + 0x88, 0x900);
    w32(0x100 + 0xb0, 10);
    w32(0x100 + 0xc0, 1);
    nL = 0;
    RPlaybackStep(&G, 0x100, cnt, scl, fixd, seek1, cb, cb, cb, cb);
    CHECK(L[0] == 0x900 && A1[0] == 800 && nL == 5 && r32(0x100 + 0xc0) == 3);
    nL = 0;
    RPlaybackStep(&G, 0x100, cnt, scl, fixd, seek1, cb, cb, cb, cb);
    CHECK(nL == 0 && r32(0x100 + 0xc0) == 1);
    w32(0x100 + 0xb0, 1);
    w32(0x100 + 0xc0, 0);
    nL = 0;
    RPlaybackStep(&G, 0x100, cnt, scl, fixd, seek1, cb, cb, cb, cb);
    CHECK(nL == 2 && r32(0x100 + 0xc0) == 0);
    RPlaybackStep(&G, 0, cnt, scl, fixd, seek1, cb, cb, cb, cb);
    /* timer */
    memset(M, 0, sizeof M);
    for (int o = 0x38; o <= 0x48; o += 4)
        w32(0x200 + o, 0xdead);
    w8(0x200 + 0x34, 1);
    w32(0x200 + 0x30, 0x55);
    nL = 0;
    RStartRepeatTimer(&G, 0x200, 9, 0.5, 4, 0x1ff04a, nowv, mk, cur, cb, cb);
    CHECK(tfire == 100.5 && tint == 0.5 && talloc == 9 && tcb == 0x1ff04a && tinfo == 0x238);
    CHECK(r32(0x200 + 0x3c) == 0x200 && r32(0x200 + 0x38) == 0 && r32(0x200 + 0x48) == 0);
    CHECK(nL == 2 && L[0] == 0x1234 && A1[0] == 0x66 && L[1] == 0x55);
    CHECK(r32(0x200 + 0x30) == 0x66 && M[0x200 + 0x34] == 1);
    nL = 0;
    w8(0x200 + 0x34, 0);
    RStartRepeatTimer(&G, 0x200, 9, 0.5, 4, 0x1ff04a, nowv, mk0, cur, cb, cb);
    CHECK(nL == 0 && r32(0x200 + 0x30) == 0);
    /* reserve */
    memset(M, 0, sizeof M);
    w32(0x300, 0x800);
    w32(0x304, 0x840);
    w32(0x308, 0x880); /* capacity 4 */
    w32(0x800, 0x1000);
    w32(0x820, 0x2000);
    nL = 0;
    CHECK(RReserveStrings(&G, 0x300, 3, cb, cb, cb) == 0 && nL == 0);
    CHECK(RReserveStrings(&G, 0x300, 0x8000000, cb, cb, cb) == 1);
    nL = 0;
    CHECK(RReserveStrings(&G, 0x300, 8, cb, cb, cb) == 0);
    /* grow returns 0x800 + 7... : grow(p, n, begin, end) = p + 7 */
    CHECK(nL == 4 && L[0] == 0x300 && L[1] == 0x1000 - 0xc && L[2] == 0x2000 - 0xc && L[3] == 0x800);
    CHECK(r32(0x300) == 0x307 && r32(0x304) == 0x307 + 0x40 && r32(0x308) == 0x307 + 0x100);
    /* chunk walk */
    memset(M, 0, sizeof M);
    chunks[0] = 0xa00;
    chunks[1] = 0xb00;
    fetchn = 0;
    vcn = 0;
    nL = 0;
    w32(0xa00 + 0x44, 1);
    w32(0xb00 + 0x44, 0);
    w16(0x400 + 0x7a, 6);
    CHECK(RCollectMovieChunks(&G, 0x400, 0x600, 0x700, fetch, vc, cb) == 0);
    CHECK(vcn == 4 && vcself[0] == 0xa00 && vcslot[0] == 0x1c && vcslot[1] == 0x54 && vcself[2] == 0xb00);
    CHECK(r16(0x600 + 4) == 6 && r16(0x600) == 0 && r16(0x602) == 1); /* last chunk written last */
    CHECK(nL == 1 && L[0] == 0x400 + 0x2c && A1[0] == 1 && r32(0x700) == 0x003489c0);
    fetchn = 0;
    chunks[0] = 0;
    w16(0x400 + 0x7a, 0);
    nL = 0;
    RCollectMovieChunks(&G, 0x400, 0, 0x700, fetch, vc, cb);
    CHECK(nL == 0);
    printf(fails ? "FAILED %d\n" : "OK\n", fails);
    return fails != 0;
}
