#include "../src/Engine/RLeaf27.h"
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
static uint8_t blk[1];
static void *rs(uint32_t h)
{
    return h == 2 ? NULL : blk;
}
static int calls;
static void cl(void *t, uint32_t a, uint16_t b, uint32_t c, uint32_t d)
{
    (void)t;
    calls += (int)(a + b + c + d);
}
static int hits;
static void hit(uint8_t *i, int w)
{
    (void)i;
    hits += w;
}
static int rel;
static void rl(void *i)
{
    (void)i;
    rel++;
}
static int nt;
static void ntf(void)
{
    nt++;
}
static int16_t gs(uint32_t h)
{
    return (int16_t)(h + 1);
}
static int two(void)
{
    return 2;
}
static int alt, rn[4];
static void al(void)
{
    alt++;
}
static void ru(uint32_t h, int a, int b, int c)
{
    rn[0] = (int)h;
    rn[1] = a;
    rn[2] = b;
    rn[3] = c;
}
static const char *nums[3] = {"10", "20", "30"};
static const char *st(int i)
{
    return nums[i];
}
static uint32_t clock_ = 1000;
static uint32_t nw(void)
{
    return clock_;
}
static int act;
static void ac(uint8_t *o, uint32_t p)
{
    (void)o;
    act = (int)p;
}
static int rf;
static void rfs(uint8_t *o)
{
    (void)o;
    rf++;
}
static int gr;
static void grw(RVec12 *v, const uint8_t *i)
{
    (void)v;
    (void)i;
    gr++;
}
static int cn;
static void cs(uint8_t *a, const uint8_t *i)
{
    (void)a;
    cn += i[0];
}
static int ad;
static void *fnd(void *a, void *b)
{
    return a == b ? NULL : a;
}
static void adp(void *p)
{
    (void)p;
    ad++;
}
static int b0(void)
{
    return 99;
}
static int sub;
static void sc(uint8_t *d, const uint8_t *s)
{
    (void)d;
    sub += s[0];
}
int main(void)
{
    uint8_t o[0x4000] = {0};
    uint8_t ents[3 * 0xb8] = {0};
    int16_t cnt = 3;
    memcpy(o + 0x90, &cnt, 2);
    uint32_t h1 = 1, h2 = 2;
    memcpy(ents + 0x98, &h1, 4);
    memcpy(ents + 0xb8 + 0x98, &h2, 4);
    memcpy(ents + 2 * 0xb8 + 0x98, &h1, 4);
    CHECK(RForEachEntryCall(o, ents, 1, 2, 3, 4, rs, cl) == 1 && calls == 20);
    CHECK(RForEachEntryCall(o, NULL, 1, 2, 3, 4, rs, cl) == 1 && calls == 20);
    uint8_t i1[0x200] = {0}, i2[0x200] = {0}, i3[0x200] = {0};
    int16_t id = 5, one = 1;
    memcpy(i2 + 0x166, &id, 2);
    memcpy(i2 + 0x180, &one, 2);
    memcpy(i3 + 0x166, &id, 2);
    memcpy(i1 + 0x166, &id, 2);
    memcpy(i1 + 0x180, &one, 2);
    uint8_t *its[3] = {i1, i2, i3};
    RNotifyMatchingItems(its, its + 3, i1, 5, hit);
    CHECK(hits == 3);
    RNotifyMatchingItems(its, its + 3, i1, 0, hit);
    CHECK(hits == 3);
    int q;
    void *sl = &q;
    RReleaseVirtualSlot(&sl, rl);
    CHECK(rel == 1 && sl == NULL);
    RReleaseVirtualSlot(&sl, rl);
    CHECK(rel == 1);
    int16_t m1 = -1;
    memcpy(o + 0x10, &m1, 2);
    RSetShortUnlessLocked(o, 4, 1, ntf);
    CHECK(nt == 0 && o[0x10] == 0xff);
    memset(o + 0x10, 0, 2);
    uint32_t w = 1;
    memcpy(o + 0xc, &w, 4);
    RSetShortUnlessLocked(o, 4, 1, ntf);
    CHECK(nt == 1 && o[0x10] == 4);
    uint32_t hh = 6;
    memcpy(o + 0x40, &hh, 4);
    CHECK(RCachedShort(o, gs) == 7);
    hh = 10;
    memcpy(o + 0x40, &hh, 4);
    CHECK(RCachedShort(o, gs) == 7);
    CHECK(RResultIsTwo(two) == 1);
    uint32_t w58 = 9;
    memcpy(o + 0x58, &w58, 4);
    RModeOrRun(o, 0, al, ru);
    CHECK(rn[3] == 3 && rn[0] == 9);
    RModeOrRun(o, 1, al, ru);
    CHECK(rn[3] == 2);
    int16_t m58 = 0x58;
    memcpy(o + 0x3dc, &m58, 2);
    RModeOrRun(o, 1, al, ru);
    CHECK(alt == 1);
    CHECK(RFindIndexByNumber(3, 20, st) == 1 && RFindIndexByNumber(3, 99, st) == 3);
    uint32_t dl = 500;
    memcpy(o + 0xf4, &dl, 4);
    RThrottledAct(o, 0x00030004, nw, ac);
    uint32_t nd;
    memcpy(&nd, o + 0xf4, 4);
    CHECK(act == 0x30004 && o[0x20] == 4 && o[0x22] == 3 && nd == 1100);
    act = 0;
    RThrottledAct(o, 7, nw, ac);
    CHECK(act == 0);
    int16_t c2 = 2;
    memcpy(o + 0xfa4, &c2, 2);
    CHECK(RDecrementThenRefresh(o, rfs) == 0 && o[0xfa4] == 1 && rf == 1);
    RDecrementThenRefresh(o, rfs);
    CHECK(RDecrementThenRefresh(o, rfs) == 2 && rf == 2);
    int32_t fl = 1;
    uint8_t tg[0x20] = {0};
    RFlagToShort(&fl, tg);
    CHECK(tg[0x18] == 1);
    fl = 2;
    memset(tg, 0, sizeof tg);
    RFlagToShort(&fl, tg);
    CHECK(tg[0x18] == 0);
    uint8_t buf[0x30] = {0};
    RVec12 v = {buf, buf, buf + 0x18};
    uint8_t item[12] = {5};
    RPushBack12(&v, item, grw, cs);
    CHECK(v.end == buf + 0xc && cn == 5);
    RPushBack12(&v, item, grw, cs);
    RPushBack12(&v, item, grw, cs);
    CHECK(gr == 1 && v.end == buf + 0x18);
    void *adslot = NULL;
    int z1, z2;
    CHECK(RAdoptFound(&adslot, &z1, &z2, fnd, adp) == 1 && adslot == &z1 && ad == 1);
    CHECK(RAdoptFound(&adslot, &z1, &z1, fnd, adp) == 0);
    uint8_t in[12] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12};
    CHECK(RSetAttr(o, 64000, in, b0) == 0 && o[0x110] == 1 && o[0x11b] == 12);
    CHECK(RSetAttr(o, 0xfa03, in, b0) == 0 && o[0x150] == 1);
    CHECK(RSetAttr(o, 3, in, b0) == 99);
    uint32_t sz = 0;
    uint8_t fg = 0;
    CHECK(RAttrInfo(0xfa01, 1, &sz, &fg, b0) == 0 && sz == 4 && fg == 1);
    CHECK(RAttrInfo(0xfa01, 2, &sz, &fg, b0) == 99);
    CHECK(RGuardedTargetCall(o, 1, two) == 2 && RGuardedTargetCall(NULL, 1, two) == -50 &&
          RGuardedTargetCall(o, 0, two) == -50);
    uint32_t rec[6] = {0x4d52434b, 0, 0, 0, 0, 0x12345};
    CHECK(RRecordShort(rec) == 0x2345);
    rec[0] = 1;
    CHECK(RRecordShort(rec) == 0);
    uint8_t src[0x40], dst[0x40] = {0};
    for (int i = 0; i < 0x40; i++)
        src[i] = (uint8_t)i;
    src[0x1c] = 7;
    CHECK(RCopyStateRecord(dst, src, sc) == dst && dst[4] == 4 && dst[0x18] == 0x18 && dst[0x3c] == 0x3c &&
          dst[0x34] == 0x34 && sub == 7 && dst[0x38] == 0);
    if (!fails) printf("rleaf27 ok\n");
    return fails != 0;
}
