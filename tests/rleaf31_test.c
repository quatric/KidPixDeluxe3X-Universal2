#include "../src/Engine/RLeaf31.h"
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
static uint32_t rh;
static int fin;
static void rf(uint32_t h, int z)
{
    rh = h + (uint32_t)z;
}
static void fn(void)
{
    fin++;
}
static uint8_t blk[1];
static void *gt(int id)
{
    return id == 9 ? blk : NULL;
}
static int act;
static void ac(void)
{
    act++;
}
static int gr;
static void grw(RVecCopy *v, const uint8_t *i)
{
    (void)v;
    (void)i;
    gr++;
}
static int ini;
static void in(RVecCopy *d, size_t n, const RVecCopy *s)
{
    static uint8_t buf[64];
    (void)s;
    d->begin = buf;
    d->end = buf;
    d->cap = buf + n * 8;
    ini = (int)n;
}
static int cp;
static void cpf(void *d, const void *s)
{
    (void)d;
    (void)s;
    cp++;
}
static int dsr;
static void dsf(uint32_t *o)
{
    (void)o;
    dsr++;
}
static short ff(const char *p, void *q)
{
    (void)p;
    (void)q;
    return 7;
}
static short rr(const char *p, void *q)
{
    (void)p;
    (void)q;
    return 8;
}
static char ls(uint32_t k, uint32_t w)
{
    return k < w;
}
static uint32_t cw(uint32_t h)
{
    return h + 1;
}
static int rfr;
static void rfs(uint8_t *b, int a, int c, int d)
{
    (void)b;
    rfr = a + c + d + 1;
}
static int bsn, vtn;
static void bs(uint8_t *o)
{
    (void)o;
    bsn++;
}
static void vt(uint8_t *o)
{
    (void)o;
    vtn++;
}
int main(void)
{
    uint8_t o[0x400] = {0};
    w32(o, 200, 5);
    w32(o, 204, 6);
    RSwapSlotWordsAt(o, 0, 1, 200, 4, rf, fn);
    CHECK(r32(o, 200) == 6 && r32(o, 204) == 5 && rh == 6 && fin == 1);
    RSwapSlotWordsAt(o, 0, 4, 200, 4, rf, fn);
    RSwapSlotWordsAt(o, 0, 2, 200, 4, rf, fn);
    CHECK(fin == 1);
    RStoreThreeThenAct(o, 1, 2, 3, gt, ac);
    CHECK(r32(o, 0x188) == 1 && r32(o, 0x190) == 3 && act == 0);
    w16(o, 0x180, 9);
    RStoreThreeThenAct(o, 1, 2, 3, gt, ac);
    CHECK(act == 1);
    w16(o, 0x180, 4);
    RStoreThreeThenAct(o, 1, 2, 3, gt, ac);
    CHECK(act == 1);
    uint8_t buf[0x20] = {0};
    RVecCopy v = {buf, buf, buf + 0x10};
    uint8_t it[8] = {1, 2, 3, 4, 5, 6, 7, 8};
    RPushBackCopy(&v, 8, it, grw);
    CHECK(v.end == buf + 8 && buf[7] == 8);
    RPushBackCopy(&v, 8, it, grw);
    RPushBackCopy(&v, 8, it, grw);
    CHECK(gr == 1);
    uint8_t sb[24];
    for (int i = 0; i < 24; i++)
        sb[i] = (uint8_t)i;
    RVecCopy src = {sb, sb + 24, sb + 24}, dst = {0};
    RCopyVector8(&dst, &src, in);
    CHECK(ini == 3 && dst.end == dst.begin + 24 && dst.begin[23] == 23);
    int a = 0, b = 0;
    CHECK(RCopyReturnDst(&a, &b, cpf) == &a && cp == 1);
    uint32_t rc[2] = {0, 1};
    CHECK(RReleaseRef(rc, dsf) == 0 && dsr == 1);
    rc[1] = 3;
    CHECK(RReleaseRef(rc, dsf) == 2 && rc[1] == 2 && dsr == 1);
    CHECK(RTaggedDispatch("Fx", NULL, ff, rr) == 7 && RTaggedDispatch("Rx", NULL, ff, rr) == 8 &&
          RTaggedDispatch("Zx", NULL, ff, rr) == 1);
    memset(o, 0, sizeof o);
    w16(o, 0xde, 5);
    w16(o, 0xe0, 10);
    w16(o, 0xe2, 11);
    w16(o, 0xe4, 6);
    w16(o, 0xe6, 20);
    w16(o, 0xe8, 21);
    w16(o, 0xea, 0);
    int16_t dd[8] = {0};
    RCopyPairTable(o, dd);
    CHECK(dd[0] == 10 && dd[1] == 11 && dd[2] == 20 && dd[3] == 21 && dd[4] == 0);
    memset(dd, 0, sizeof dd);
    w16(o, 0xde, 0);
    RCopyPairTable(o, dd);
    CHECK(dd[0] == 0);
    uint8_t ent[4 * 0x18] = {0};
    for (int i = 0; i < 4; i++)
        w32(ent + i * 0x18, 4, (uint32_t)(i * 10));
    uint32_t key = 15;
    CHECK(RUpperBound24(ent, ent + 4 * 0x18, &key, ls) == ent + 2 * 0x18);
    key = 100;
    CHECK(RUpperBound24(ent, ent + 4 * 0x18, &key, ls) == ent + 4 * 0x18);
    key = 0;
    CHECK(RUpperBound24(ent, ent + 4 * 0x18, &key, ls) == ent + 0x18);
    memset(o, 0, sizeof o);
    w32(o, 0x1c, 4);
    CHECK(RWordIfByte(o, cw) == 0);
    o[0xfa] = 1;
    CHECK(RWordIfByte(o, cw) == 5);
    uint8_t blk2[0x100] = {0};
    RStoreTwoDigits(blk2, 5678, rfs);
    CHECK(r32(blk2, 200) == 56 && rfr == 1);
    RStoreTwoDigits(blk2, 7, rfs);
    CHECK(r32(blk2, 200) == 7);
    o[0x10c] = 1;
    w32(o, 0x108, 3);
    RResetAfterBase(o, bs, vt);
    CHECK(bsn == 1 && vtn == 1 && o[0x10c] == 0 && r32(o, 0x108) == 0);
    if (!fails) printf("rleaf31 ok\n");
    return fails != 0;
}
