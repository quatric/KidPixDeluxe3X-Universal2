#include "../src/Engine/RLeaf40.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
static uint32_t r32(const uint8_t *o, int off)
{
    uint32_t v;
    memcpy(&v, o + off, 4);
    return v;
}
static void w32(uint8_t *o, int off, uint32_t v)
{
    memcpy(o + off, &v, 4);
}
static void w16(uint8_t *o, int off, int16_t v)
{
    memcpy(o + off, &v, 2);
}
static uint8_t pool[256];
static uint8_t *rel(RVecD *v, size_t n, uint8_t *b, uint8_t *e)
{
    (void)v;
    (void)n;
    memcpy(pool, b, (size_t)(e - b));
    return pool;
}
static int ds, fr;
static void dsf(uint8_t *i)
{
    (void)i;
    ds++;
}
static void frf(uint8_t *b)
{
    (void)b;
    fr++;
}
static int rl;
static void rls(char *p)
{
    free(p);
    rl++;
}
static char *am(size_t n)
{
    return malloc(n);
}
static int cleared;
static void clr(RTreeBox *d)
{
    cleared++;
    d->root = NULL;
}
static RTNode cn[3];
static RTNode *ct(RTreeBox *d, RTNode *s, void *h)
{
    (void)d;
    (void)s;
    (void)h;
    cn[0].left = &cn[1];
    cn[0].right = &cn[2];
    cn[1].left = NULL;
    cn[2].right = NULL;
    cn[1].right = NULL;
    cn[2].left = NULL;
    return &cn[0];
}
static uint32_t nh, nv;
static void nt(uint32_t h, uint32_t v)
{
    nh = h;
    nv = v;
}
static void *al(size_t n)
{
    static uint8_t b[128];
    (void)n;
    return b;
}
static uint32_t cp;
static void cc(void *o, uint32_t p)
{
    (void)o;
    cp = p;
}
static int ini;
static void in(RVecD *d, size_t n, const RVecD *s)
{
    static uint8_t b[64];
    (void)s;
    d->begin = b;
    ini = (int)n;
}
static uint8_t *cpy(const uint8_t *b, const uint8_t *e, uint8_t *to)
{
    return to + (e - b);
}
static size_t rsz;
static void *rea(void *p, size_t n)
{
    rsz = n;
    return realloc(p, n);
}
static uint32_t mk0;
static uint32_t *mk(const uint32_t *k, uint32_t a)
{
    static uint32_t cache;
    (void)k;
    cache = a;
    mk0++;
    return &cache;
}
static int sl, sh;
static void scl(uint32_t h, int lo, int hi)
{
    (void)h;
    sl = lo;
    sh = hi;
}
static int tl;
static void tf(void)
{
    tl++;
}
static uint32_t t1, t2;
static void tw(uint32_t a, uint32_t b)
{
    t1 = a;
    t2 = b;
}
static uint32_t fl;
static void ff(uint32_t h)
{
    fl = h;
}
int main(void)
{
    uint8_t buf[0x30] = {0};
    RVecD v = {buf, buf + 0x18, buf + 0x18};
    CHECK(RVectorReserveDestroy(&v, 4, 0xc, 0x15555555, rel, dsf, frf) == 0 && ds == 2 && fr == 1 && v.begin == pool &&
          v.end == pool + 0x18 && v.cap == pool + 0x30);
    CHECK(RVectorReserveDestroy(&v, 3, 0xc, 0x15555555, rel, dsf, frf) == 0 && ds == 2);
    CHECK(RVectorReserveDestroy(&v, 0x20000000, 0xc, 0x15555555, rel, dsf, frf) == -1);
    RStrBuf sb = {malloc(4), 3};
    RSetStringBuf(&sb, "abc", rls, am);
    CHECK(rl == 0 && strcmp(sb.data, "abc") == 0);
    RSetStringBuf(&sb, "abcdef", rls, am);
    CHECK(rl == 1 && sb.cap == 7 && strcmp(sb.data, "abcdef") == 0);
    free(sb.data);
    RTreeBox d = {{0}, {0}, NULL, NULL, NULL, 0}, s = {{0}, {0}, &cn[0], NULL, NULL, 5};
    RTreeAssign(&d, &d, clr, ct);
    CHECK(cleared == 0);
    RTreeAssign(&d, &s, clr, ct);
    CHECK(cleared == 1 && d.root == &cn[0] && d.leftmost == &cn[1] && d.rightmost == &cn[2] && d.count == 5);
    uint8_t o[0x100] = {0};
    RNotifyThenStore(o, 0x20, 7, nt);
    CHECK(nh == 0 && r32(o, 0x20) == 7);
    w16(o, 0x38, 1);
    w32(o, 0x34, 5);
    RNotifyThenStore(o, 0x24, 9, nt);
    CHECK(nh == 5 && nv == 9 && r32(o, 0x24) == 9);
    CHECK(RCreateWithField(0, 2, al, cc, 0xabc) == NULL);
    uint8_t *c = RCreateWithField(3, 2, al, cc, 0xabc);
    CHECK(c && cp == 2 && r32(c, 0) == 0xabc && r32(c, 0x60) == 3);
    uint8_t sv[0x24], dv[0x24];
    RVecD src = {sv, sv + 0x24, sv + 0x24}, dst = {dv, dv, dv};
    RCopyVectorInit(&dst, &src, 0xc, in, cpy);
    CHECK(ini == 3 && dst.end == dst.begin + 0x24);
    void *blk = malloc(8);
    w32(o, 0x1c, 8);
    RResizeBlock8(o, &blk, 11, rea);
    CHECK(rsz == 0 && r32(o, 0x1c) == 8);
    RResizeBlock8(o, &blk, 21, rea);
    CHECK(rsz == 64 && r32(o, 0x1c) == 16);
    free(blk);
    uint32_t cached = 5;
    uint32_t *slot = &cached;
    uint32_t key[2] = {0, 5};
    RCacheByKeyWord(&slot, key, 77, mk);
    CHECK(mk0 == 0);
    key[1] = 6;
    RCacheByKeyWord(&slot, key, 77, mk);
    CHECK(mk0 == 1 && *slot == 77);
    RCacheByKeyWord(&slot, NULL, 0, mk);
    CHECK(slot == NULL);
    uint8_t g[0x60] = {0};
    w32(g, 0x44, 9);
    CHECK(RGlobalWordOrZero(g, 0x44) == 9 && RGlobalWordOrZero(NULL, 0x44) == 0);
    w32(o, 0x18, 3);
    RSplitShortsCall(o, (6u << 16) | 4, scl, tf);
    CHECK(sl == 4 && sh == 6 && tl == 1);
    uint8_t blkb[0x50] = {0};
    w32(blkb, 0x3a, 1);
    w32(blkb, 0x3e, 2);
    RTwoWordsOf(blkb, tw);
    CHECK(t1 == 1 && t2 == 2);
    memset(o, 0, sizeof o);
    RIfWord30(o, ff);
    CHECK(fl == 0);
    w32(o, 0x30, 8);
    RIfWord30(o, ff);
    CHECK(fl == 8);
    if (!fails) printf("rleaf40 ok\n");
    return fails != 0;
}
