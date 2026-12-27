#include "../src/Engine/RLeaf17.h"
#include <stdio.h>
#include <string.h>
static int fails, nmk, ncmp, ndes, ncall, nc2, nvis, nset, ncopy;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
static void cp(void *d, const void *s)
{
    memcpy(d, s, 4);
    ncopy++;
}
static void mk(void *t, const void *k)
{
    memcpy(t, k, 4);
    nmk++;
}
static char cm(void *t, const void *p)
{
    ncmp++;
    return *(const int *)t == *(const int *)p;
}
static void ds(void *t)
{
    (void)t;
    ndes++;
}
static uint8_t pool[0x40];
static void *al(void *o, int c, int h)
{
    (void)o;
    (void)c;
    (void)h;
    return pool;
}
static void cl(uint8_t *at, int n, intptr_t a)
{
    (void)at;
    (void)a;
    ncall = n;
}
static void c2(void)
{
    nc2++;
}
static int gt(int a, int b, int c, uint16_t *out)
{
    (void)a;
    (void)b;
    (void)c;
    *out = 9;
    return a;
}
static int32_t fb(void)
{
    return 5;
}
static void sn(void *d, int f)
{
    (void)d;
    (void)f;
    nset++;
}
static void cc(void *d, const uint8_t *f, int v)
{
    (void)d;
    (void)f;
    (void)v;
    ncopy++;
}
static void bs(void)
{
    nc2++;
}
static uint32_t bsr(void)
{
    return 77;
}
static void vs(uint8_t *o)
{
    (void)o;
    nvis++;
}
int main(void)
{
    uint8_t src[12], dst[12] = {0};
    for (int i = 0; i < 12; i++)
        src[i] = (uint8_t)(i + 1);
    CHECK(RUninitCopyGuarded(src, src + 12, dst, 4, cp) == dst + 12 && ncopy == 3 && dst[8] == 9);
    CHECK(RUninitCopyGuarded(src, src + 4, NULL, 4, cp) == (uint8_t *)NULL + 4 && ncopy == 3);
    ncopy = 0;
    uint32_t v = 7;
    uint8_t fill[12] = {0};
    RFillConstruct(fill, 3, &v, 4, cp);
    CHECK(ncopy == 3 && fill[8] == 7);
    RScanNode a, b, h;
    a.next = &b;
    b.next = &h;
    h.next = &a;
    int payload[4] = {0};
    (void)payload;
    struct {
        RScanNode n;
        int val;
        int pad;
    } na, nb;
    memset(&na, 0, sizeof na);
    memset(&nb, 0, sizeof nb);
    na.n.next = &nb.n;
    nb.n.next = &h;
    na.val = 1;
    nb.val = 2;
    na.n.prev = &h;
    nb.n.prev = &na.n;
    h.next = &na.n;
    h.prev = &nb.n;
    int key = 2;
    CHECK(RFindByTemp(&na.n, &h, &key, mk, cm, ds) == &nb.n && nmk == 1 && ndes == 1 && ncmp == 2);
    key = 9;
    CHECK(RFindByTemp(&na.n, &h, &key, mk, cm, ds) == &h);
    uint32_t w[3] = {1, 2, 3};
    memset(pool, 0, sizeof pool);
    CHECK(RAllocNodeCopyWords(NULL, al, w, 3) == pool && pool[0x10] == 1 && pool[0x18] == 3);
    uint8_t o[0x100] = {0};
    RClampedCall(o, 0x9c - 0x9c, 0x60, 0x200, 0, cl, c2);
    CHECK(ncall == 0x60 && nc2 == 1);
    RClampedCall(o, 0, 0x60, 5, 0, cl, c2);
    CHECK(ncall == 5);
    CHECK(RGetOrFFFF(gt, 0, 1, 2) == 9 && RGetOrFFFF(gt, 1, 1, 2) == 0xffff);
    uint32_t out = 0;
    uint8_t po[0x400] = {0};
    po[0x1a4] = 5;
    CHECK(RPropertyFA01(po, 0xfa01, 1, &out, fb) == 0 && out == 5 && RPropertyFA01(po, 1, 1, &out, fb) == 5);
    po[0x1a4] = 0;
    CHECK(RPropertyFA01(po, 0xfa01, 1, &out, fb) == (int32_t)0xffffd58b);
    po[300] = 8;
    CHECK(RProperty1A(po, 0x1a, &out, fb) == 0 && out == 8 && RProperty1A(po, 2, &out, fb) == 5);
    int d;
    nset = 0;
    ncopy = 0;
    CHECK(RNamedOrCopy(&d, po, 0x104, 0, sn, cc) == &d && nset == 1);
    RNamedOrCopy(&d, po, 0x104, 3, sn, cc);
    CHECK(ncopy == 1);
    uint32_t rec[4] = {0}, pr[2] = {5, 6};
    nc2 = 0;
    RStoreFlagPair(rec, 1, pr, bs);
    CHECK(rec[1] == 1 && rec[3] == 6 && nc2 == 1);
    uint32_t r5[6] = {0}, s5[5] = {1, 2, 3, 4, 5};
    RCopyFiveWords(r5, s5);
    CHECK(r5[5] == 5 && r5[0] == 0);
    CHECK(RSetShortAndVisit(po, 0, bsr, vs) == 77 && nvis == 1 && RSetShortAndVisit(po, 4, bsr, vs) == 77 &&
          nvis == 1 && po[0x2a2] == 4);
    if (!fails) printf("rleaf17 ok\n");
    return fails != 0;
}
