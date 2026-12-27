#include "../src/Engine/RLeaf19.h"
#include <stdio.h>
#include <string.h>
static int fails, nmove, ndest, nerase, nfill, nbase, na, nb, nset, nuse, nreserve, npush, nfb, nrel;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
static void mv(uint8_t *f, uint8_t *t, uint8_t *d)
{
    (void)f;
    (void)t;
    (void)d;
    nmove++;
}
static uint8_t *mv2(uint8_t *l, uint8_t *e, uint8_t *f)
{
    (void)f;
    (void)l;
    nmove++;
    return e - 4;
}
static void de(uint8_t *a, uint8_t *b)
{
    (void)a;
    (void)b;
    ndest++;
}
static void er(void)
{
    nerase++;
}
static void fi(size_t c)
{
    nfill += (int)c;
}
static char same(const uint8_t *a, const uint8_t *b)
{
    (void)b;
    return a[0];
}
static int fbk(const uint8_t *a, const uint8_t *b)
{
    (void)a;
    (void)b;
    return 42;
}
static void bs(void *o, int v)
{
    (void)o;
    (void)v;
    nbase++;
}
static void fa(void)
{
    na++;
}
static void fb(void)
{
    nb++;
}
static void st(int v)
{
    (void)v;
    nset++;
}
static void *gt(void)
{
    return (void *)8;
}
static void us(void *r, int v)
{
    (void)r;
    (void)v;
    nuse++;
}
static void rs(uint8_t *a, int n)
{
    (void)a;
    nreserve += n;
}
static void ps(uint8_t *a, const uint32_t e[6])
{
    (void)a;
    npush += (int)e[0];
}
static char t1(void)
{
    return 1;
}
static char t0(void)
{
    return 0;
}
static void fbc(uint8_t *o, const uint8_t c[2])
{
    (void)o;
    (void)c;
    nfb++;
}
static uint32_t lk(uint32_t *h, uint32_t hi)
{
    *h = hi ? 5 : 0;
    return 7;
}
static uint32_t fd(uint32_t h, uint32_t a)
{
    return h + a;
}
static void cb(uint32_t *b, uint32_t *f)
{
    (void)f;
    b[0] += 1;
}
static short ts(void)
{
    return 1;
}
static void ar(void *o)
{
    (void)o;
    na++;
}
static void rl(void *h, uint32_t w, int f)
{
    (void)h;
    (void)w;
    (void)f;
    nrel++;
}
int main(void)
{
    uint8_t buf[0x40];
    uint8_t *end = buf + 0x24;
    CHECK(RVectorEraseStride(&end, buf, 0xc, mv) == buf && nmove == 1 && end == buf + 0x18);
    end = buf + 0xc;
    RVectorEraseStride(&end, buf, 0xc, mv);
    CHECK(nmove == 1 && end == buf);
    nmove = 0;
    end = buf + 0x20;
    CHECK(RVectorEraseRange(&end, buf + 8, buf + 16, 4, mv2, de) == buf + 8 && ndest == 1 && end == buf + 0x18);
    RVectorResize(5, 3, er, fi);
    CHECK(nerase == 1 && nfill == 0);
    RVectorResize(5, 9, er, fi);
    CHECK(nfill == 4);
    uint8_t ka[16] = {1}, kb[16] = {0};
    ka[8] = 3;
    kb[8] = 5;
    CHECK(RKeyLess(ka, kb, same, fbk) == 1 && RKeyLess(kb, ka, same, fbk) == 42);
    int o = 0;
    RBaseThenEither(&o, 1, bs, fa, fb);
    CHECK(nbase == 1 && na == 1 && nb == 0);
    RBaseThenEither(&o, 0, bs, fa, fb);
    CHECK(nb == 1);
    uint8_t obj[0x100] = {0};
    RAroundBusyCount(obj, st, gt, us);
    CHECK(nset == 2 && nuse == 1 && obj[0x4e] == 0);
    RPushDefaults(obj, 3, rs, ps);
    CHECK(nreserve == 3 && npush == 3 && obj[0x20] == 1);
    CHECK(RBothHold(t1, t1) == 1 && RBothHold(t1, t0) == 0 && RBothHold(t0, t1) == 0);
    uint8_t dot[2] = {'.', 2}, other[2] = {'x', 2};
    RDotCode(obj, dot, fbc);
    CHECK(obj[0x7c] == 1 && nfb == 0);
    RDotCode(obj, other, fbc);
    CHECK(nfb == 1);
    uint16_t out = 0;
    CHECK(RLookupHigh(0x00020000u, &out, lk, fd) == 7 && out == 5);
    CHECK(RLookupHigh(5, &out, lk, fd) == 0 && out == 0xffff);
    uint32_t blk[0x30] = {0};
    blk[0x84 / 4] = 4;
    blk[0x88 / 4] = 9;
    uint32_t val = 20;
    RScaledBlockCall(blk, &val, 0, cb);
    CHECK(val == 6 * 4);
    na = 0;
    nb = 0;
    RIfTestedRun(&o, ts, ar, fb);
    CHECK(na == 1 && nb == 1);
    obj[0x40] = 1;
    RReleaseWordThenClear(obj, gt, rl);
    CHECK(nrel == 1);
    obj[0x40] = 0;
    RReleaseWordThenClear(obj, gt, rl);
    CHECK(nrel == 1);
    if (!fails) printf("rleaf19 ok\n");
    return fails != 0;
}
