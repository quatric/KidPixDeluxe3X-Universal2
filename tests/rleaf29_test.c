#include "../src/Engine/RLeaf29.h"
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
static int16_t r16(const uint8_t *o, int off)
{
    int16_t v;
    memcpy(&v, o + off, 2);
    return v;
}
static uint32_t r32(const uint8_t *o, int off)
{
    uint32_t v;
    memcpy(&v, o + off, 4);
    return v;
}
static void w16(uint8_t *o, int off, int16_t v)
{
    memcpy(o + off, &v, 2);
}
static void w32(uint8_t *o, int off, uint32_t v)
{
    memcpy(o + off, &v, 4);
}
static uint8_t blk[1];
static void *rs(uint32_t h)
{
    return h == 2 ? NULL : blk;
}
static int calls;
static void cl(void *t, uint32_t b, uint32_t c)
{
    (void)t;
    calls += (int)(b + c);
}
static int la, lb, lc;
static void fa(uint32_t h)
{
    la += (int)h;
}
static void fb(uint32_t h)
{
    lb += (int)h;
}
static void fc(uint32_t h)
{
    lc += (int)h;
}
static int cth;
static void ct(uint8_t *o, int z)
{
    (void)o;
    cth += z + 1;
}
static int rfr;
static void rf(uint32_t h, int a, int b, int c)
{
    rfr = (int)h + a + b + c;
}
static uint8_t pool[0x40];
static uint8_t *alloc(void)
{
    return pool;
}
static uint8_t *alloc_n(size_t n)
{
    (void)n;
    return pool;
}
static int cn;
static void ctor(uint8_t *d, const uint8_t *s)
{
    (void)d;
    cn += s[0];
}
static int gr;
static void grow(RVecStride *v, const uint8_t *i)
{
    (void)v;
    (void)i;
    gr++;
}
static void con(uint8_t *a, const uint8_t *i)
{
    (void)a;
    cn += i[0];
}
static int prep;
static void pr(RWordVec *v, size_t n)
{
    (void)n;
    static uint32_t buf[8];
    v->begin = buf;
    prep++;
}
static int sn;
static void *gt(void)
{
    return blk;
}
static void sts(void *it, uint32_t w, int16_t v)
{
    (void)it;
    sn = (int)w * 100 + v;
}
static int tl, ini;
static void init(uint8_t *a)
{
    (void)a;
    ini++;
}
static void tail(void)
{
    tl++;
}
static int px, py, nlo, nhi;
static uint32_t nex;
static void pl(uint8_t *o, int x, int y)
{
    (void)o;
    px = x;
    py = y;
}
static void nf(uint8_t *o, int lo, int hi, uint32_t e)
{
    (void)o;
    nlo = lo;
    nhi = hi;
    nex = e;
}
static uint32_t cv(uint32_t v)
{
    return v + 1;
}
static int ap;
static void apl(uint32_t h, int one)
{
    ap += (int)h * 10 + one;
}
static int rd(const void *s, uint32_t *v, int n)
{
    (void)s;
    *v = 0x11223344;
    return n == 4 ? 0 : 0;
}
static char ck(const int32_t *k)
{
    return *k == 7 ? 0 : 1;
}
static char ck2(uint32_t k)
{
    return k == 7 ? 0 : 1;
}
static uint32_t zr[4];
static void zc(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t rec[4])
{
    (void)a;
    (void)b;
    (void)c;
    (void)d;
    memcpy(zr, rec, 16);
}
static int hn;
static void hf(uint32_t ctx, uint32_t o, uint32_t k, uint32_t a, uint32_t b)
{
    hn += (int)(ctx + o + k + a + b);
}
static int rst;
static void rs0(void)
{
    rst++;
}
static int rn;
static void rn0(uint8_t *o, int z)
{
    (void)o;
    rn += z + 1;
}
static uint32_t mk(void)
{
    return 77;
}
static int sa, sb_;
static void sa0(void)
{
    sa++;
}
static void sb0(void)
{
    sb_++;
}
int main(void)
{
    uint8_t o[0x400] = {0};
    RSetShortAt(o, 3, 9);
    CHECK(r16(o, 0x8e + 6) == 9);
    uint8_t ents[3 * 0xb8] = {0};
    w16(o, 0x90, 3);
    w32(ents, 0x98, 1);
    w32(ents + 0xb8, 0x98, 2);
    w32(ents + 2 * 0xb8, 0x98, 1);
    CHECK(RForEachEntryCall2(o, ents, 2, 3, rs, cl) == 1 && calls == 10 &&
          RForEachEntryCall2(o, NULL, 2, 3, rs, cl) == 1);
    memset(o, 0, sizeof o);
    RToggleHandleAndStore(o, 0, fa, fb, fc);
    CHECK(la == 0 && r16(o, 0x7a) == 0);
    w32(o, 0x58, 5);
    RToggleHandleAndStore(o, 0, fa, fb, fc);
    CHECK(la == 5 && lb == 5 && lc == 0);
    RToggleHandleAndStore(o, 2, fa, fb, fc);
    CHECK(lc == 5 && r16(o, 0x7a) == 2);
    w32(o, 0x64, 4);
    RCallThenRefresh(o, ct, rf);
    CHECK(cth == 1 && rfr == 4);
    uint8_t src8[16], src12[24];
    for (int i = 0; i < 16; i++)
        src8[i] = (uint8_t)(i + 1);
    for (int i = 0; i < 24; i++)
        src12[i] = (uint8_t)(i + 1);
    CHECK(RAllocCopy8(src8, src8 + 16, alloc) == pool && pool[0] == 1 && pool[15] == 16);
    cn = 0;
    CHECK(RAllocConstruct12(src12, src12 + 24, alloc, ctor) == pool && cn == 1 + 13);
    uint8_t vb[0x40];
    RVecStride v = {vb, vb, vb + 0x20};
    uint8_t it[16] = {3};
    cn = 0;
    RPushBackStride(&v, 0x10, it, grow, con);
    CHECK(v.end == vb + 0x10 && cn == 3);
    RPushBackStride(&v, 0x10, it, grow, con);
    RPushBackStride(&v, 0x10, it, grow, con);
    CHECK(gr == 1);
    RVecStride z;
    RInitVectorN(&z, 0, 8, alloc_n);
    CHECK(z.begin == NULL);
    RInitVectorN(&z, 4, 8, alloc_n);
    CHECK(z.begin == pool && z.end == pool && z.cap == pool + 32);
    RWordVec wv = {0};
    uint32_t val = 5;
    RResizeFillWords(&wv, 3, &val, pr);
    CHECK(wv.begin[0] == 5 && wv.begin[2] == 5 && wv.end == wv.begin + 3 && prep == 1);
    memset(o, 0, sizeof o);
    RSetShortNotify(o, 0, gt, sts);
    CHECK(sn == 0);
    w32(o, 0x40, 3);
    RSetShortNotify(o, 4, gt, sts);
    CHECK(sn == 304);
    sn = 0;
    RSetShortNotify(o, 4, gt, sts);
    CHECK(sn == 0);
    RResetPairThenTail(o, init, tail);
    CHECK(ini == 1 && tl == 1 && r16(o, 0x122) == 1 && r16(o, 0x120) == 0);
    memset(o, 0, sizeof o);
    w16(o, 0x20, 10);
    w16(o, 0x22, 20);
    w16(o, 0x64, 100);
    w16(o, 0x68, 200);
    w16(o, 0x66, 50);
    w16(o, 0x6a, 80);
    RMoveRectByPoint(o, (25u << 16) | 13, 9, pl, nf);
    CHECK(px == 103 && py == 55 && r16(o, 0x68) == 203 && r16(o, 0x6a) == 85 && nlo == 13 && nhi == 25 && nex == 9);
    memset(o, 0xaa, sizeof o);
    RInitControlRecord(o);
    CHECK(r32(o, 0) == 0 && r32(o, 4) == 0 && r32(o, 0x74) == 0 && r32(o, 0x8c) == 0 && o[0x70] == 0 && o[0x7c] == 0 &&
          r16(o, 0x90) == 1 && r16(o, 0x92) == 1 && r32(o, 0x94) == 0x1e && o[0x71] == 0xaa);
    RListNode s = {0}, n1 = {0}, n2 = {0};
    s.next = &n1;
    n1.next = &n2;
    n2.next = &s;
    n1.value = 4;
    n2.value = 5;
    RForEachListValue(&s, cv, apl);
    CHECK(ap == 51 + 61);
    uint8_t be[8] = {0};
    RStoreBE32At(be, 0x01020304);
    CHECK(be[2] == 1 && be[5] == 4 && be[0] == 0);
    uint8_t px4[4];
    CHECK(RReadRgba(NULL, px4, 1, rd) == 0 && px4[0] == 0x44 && px4[3] == 0x11);
    RReadRgba(NULL, px4, 0, rd);
    CHECK(px4[3] == 0xff);
    w32(o, 4, 7);
    int32_t key = 7;
    CHECK(RKeyMatchesAndClear(o, &key, ck) == 1);
    key = 8;
    CHECK(RKeyMatchesAndClear(o, &key, ck) == 0);
    memset(zr, 1, sizeof zr);
    RCallWithZeroRecord(1, 2, 3, 4, zc);
    CHECK(zr[0] == 0 && zr[3] == 0);
    RHandlerEntry tab[3] = {{1, hf, 10}, {2, hf, 20}, {1, hf, 30}};
    RDispatchHandlers(tab, tab + 3, 5, 1, 6, 7);
    CHECK(hn == (10 + 5 + 1 + 6 + 7) + (30 + 5 + 1 + 6 + 7));
    memset(o, 0, sizeof o);
    RSetPendingRequest(o, 0, 0, rs0, rn0);
    CHECK(rst == 1 && r32(o, 0x78) == 0);
    RSetPendingRequest(o, 4, 5, rs0, rn0);
    CHECK(r32(o, 0x78) == 2 && r32(o, 0x80) == 4 && r32(o, 0x84) == 5 && o[0x7c] == 0 && rn == 1);
    tl = 0;
    RLazyWordThenTail(o, mk, tail);
    CHECK(r32(o, 0x11c) == 77 && tl == 1);
    w32(o, 0x11c, 5);
    RLazyWordThenTail(o, mk, tail);
    CHECK(r32(o, 0x11c) == 5);
    w32(o, 0x1c0, 3);
    uint32_t kk = 7;
    CHECK(RBelowLimitAndClear(o, &kk, 5, ck2) == 1 && RBelowLimitAndClear(o, &kk, 3, ck2) == 0);
    kk = 8;
    CHECK(RBelowLimitAndClear(o, &kk, 5, ck2) == 0);
    RUnlessByteThenTail(o, sa0, sb0);
    CHECK(sa == 1 && sb_ == 1);
    o[0x308] = 1;
    RUnlessByteThenTail(o, sa0, sb0);
    CHECK(sa == 1 && sb_ == 2);
    if (!fails) printf("rleaf29 ok\n");
    return fails != 0;
}
