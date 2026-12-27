#include "../src/Engine/RLeaf33.h"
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
static int16_t r16(const uint8_t *o, int off)
{
    int16_t v;
    memcpy(&v, o + off, 2);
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
static short cv(void *o, uint32_t it, uint32_t *out)
{
    (void)o;
    *out = it * 2;
    return it == 5;
}
static uint32_t cl(void *o, uint32_t it, uint32_t out, uint32_t arg)
{
    (void)o;
    return it + out + arg;
}
static int tl;
static void tf(void)
{
    tl++;
}
static short refs(uint32_t h)
{
    return (short)(h == 7);
}
static uint32_t rel;
static void rl(uint32_t h)
{
    rel = h;
}
static int sc;
static int scall(void)
{
    return sc;
}
static uint32_t ap[4];
static int an;
static void apf(uint32_t v)
{
    ap[an++] = v;
}
static int aa, bb;
static void fa(uint8_t *o, int one)
{
    (void)o;
    aa += one;
}
static void fb(uint8_t *o, int one)
{
    (void)o;
    bb += one;
}
static uint32_t gw(void *c)
{
    (void)c;
    return 99;
}
static int rdv;
static int rdf(const void *s, void *d, int n)
{
    (void)s;
    if (n == 1) {
        *(uint8_t *)d = 0xff;
        return rdv == 1;
    }
    *(uint16_t *)d = 0x1234;
    return rdv == 2;
}
static int rdf2(const void *s, void *d, int n)
{
    (void)s;
    (void)n;
    *(uint8_t *)d = 7;
    return 0;
}
static uint32_t rsz;
static void rz(uint8_t *a, uint32_t n)
{
    (void)a;
    rsz = n;
}
static int rfr, ntf;
static void rfs(uint8_t *o)
{
    (void)o;
    rfr++;
}
static void nf(uint8_t *o, int a, int b, int c)
{
    (void)o;
    ntf = a + b + c;
}
static uint32_t pa[4];
static int pn;
static void pf(void *o, uint32_t a, uint32_t b)
{
    (void)o;
    pa[pn++] = a * 100 + b;
}
static uint32_t c4(void)
{
    return 3;
}
typedef struct nd {
    int id;
    struct nd *nx;
} nd;
static int idf(const void *n)
{
    return ((const nd *)n)->id;
}
static void *nxf(const void *n)
{
    return ((const nd *)n)->nx;
}
static int actn;
static void actf(void)
{
    actn++;
}
static uint32_t cmd;
static void ps(void *o, const uint32_t *c)
{
    (void)o;
    cmd = *c;
}
int main(void)
{
    uint32_t its[3] = {1, 5, 6};
    CHECK(RFirstConvertible(NULL, its, 3, 1, cv, cl) == 5 + 10 + 1);
    CHECK(RFirstConvertible(NULL, its, 1, 1, cv, cl) == 1);
    uint8_t o[0x300] = {0};
    CHECK(RBumpShort(o) == 0 && RBumpShort(o) == 0 && r16(o, 0x2c) == 2);
    uint8_t tgt = 0, *p = &tgt, *np = NULL;
    RStoreByteVia(&p, 5);
    CHECK(tgt == 5);
    RStoreByteVia(&np, 6);
    uint8_t blk[0x200];
    w16(blk, 0x144, 9);
    RSetThreeClear(o, blk, tf);
    CHECK(r32(o, 4) == 3 && r16(blk, 0x144) == 0 && tl == 1);
    RSetThreeClear(o, NULL, tf);
    CHECK(tl == 1);
    w32(o, 0x50, 7);
    RSwapRefWord(o, 7, refs, rl);
    CHECK(rel == 0);
    RSwapRefWord(o, 8, refs, rl);
    CHECK(r32(o, 0x50) == 8 && rel == 0);
    RSwapRefWord(o, 9, refs, rl);
    CHECK(rel == 8 && r32(o, 0x50) == 9);
    w32(o, 0x14, 5);
    w16(o, 0x12, 3);
    sc = 0x2968;
    CHECK(RStatusMapClear(o, scall) == 0 && r32(o, 0x14) == 0 && r16(o, 0x12) == 0);
    w16(o, 0x12, 3);
    sc = 4;
    CHECK(RStatusMapClear(o, scall) == 4 && r16(o, 0x12) == 3);
    sc = 0;
    CHECK(RStatusMapClear(o, scall) == 0 && r16(o, 0x12) == 0);
    RChain c3 = {0, 0, 30}, c2 = {0, &c3, 20}, c1 = {0, &c2, 10}, c0 = {0, &c1, 0};
    RChain *cur = &c0, *end = &c3;
    RDrainChain(&cur, &end, apf);
    CHECK(an == 3 && ap[0] == 10 && ap[1] == 20 && ap[2] == 30 && cur == &c3);
    w32(o, 0x38, 77);
    o[0x35] = 1;
    w32(o, 0x44, 5);
    w32(o, 0x40, 6);
    CHECK(RClearBothReturn(o, 1, fa, fb) == 77 && aa == 1 && bb == 1 && r32(o, 0x44) == 0 && r32(o, 0x40) == 0);
    CHECK(RClearBothReturn(o, 0, fa, fb) == 77 && aa == 1);
    uint32_t rec[8] = {0x4d52434b};
    CHECK(RRecordPayload(rec) == (const uint8_t *)rec + 0x16);
    rec[0] = 1;
    CHECK(RRecordPayload(rec) == NULL);
    w32(o, 0x14, 0);
    CHECK(RCachedWord(o, NULL, gw) == 99);
    w32(o, 0x14, 5);
    CHECK(RCachedWord(o, NULL, gw) == 5);
    uint16_t out = 0;
    rdv = 0;
    CHECK(RReadVarCount(NULL, &out, rdf) == 0 && out == 0x1234);
    rdv = 1;
    CHECK(RReadVarCount(NULL, &out, rdf) == 2);
    rdv = 2;
    CHECK(RReadVarCount(NULL, &out, rdf) == 5);
    CHECK(RReadVarCount(NULL, &out, rdf2) == 0 && out == 7);
    w32(o, 0xcc, 4);
    w32(o, 0x84, 6);
    RResizeFromWords(o, rz);
    CHECK(rsz == 24 && r32(o, 0x1c4) == 6);
    RStoreThenNotify(o, 5, rfs, nf);
    CHECK(r32(o, 0xa4) == 5 && rfr == 0 && ntf == 0xe);
    o[0xe4] = 1;
    RStoreThenNotify(o, 5, rfs, nf);
    CHECK(rfr == 1);
    uint32_t be[5] = {0x02000000, 0x01000000, 0x02000000, 0x03000000, 0x04000000};
    const uint32_t *e = RWalkBigEndianPairs(NULL, be, pf);
    CHECK(pn == 2 && pa[0] == 102 && pa[1] == 304 && e == be + 5);
    CHECK(ROrFour(c4) == 7);
    nd n2 = {2, NULL}, n1 = {1, &n2};
    RFindThenAct(&n1, 2, idf, nxf, actf);
    CHECK(actn == 1);
    RFindThenAct(&n1, 9, idf, nxf, actf);
    CHECK(actn == 1);
    CHECK(REscapeCommand(NULL, 0x1b, ps) == 1 && cmd == 0x573);
    cmd = 0;
    REscapeCommand(NULL, 'a', ps);
    CHECK(cmd == 0);
    if (!fails) printf("rleaf33 ok\n");
    return fails != 0;
}
