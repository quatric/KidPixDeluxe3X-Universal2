#include "../src/Engine/RLeaf18.h"
#include <stdio.h>
#include <string.h>
static int fails, nsort, nA, nB, ncopyr, ndest, nbase, nins, nbef, na, nb;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
static int cs(int *w)
{
    *w += 5;
    return 0;
}
static int cf(int *w)
{
    (void)w;
    return 3;
}
static int cu(uint32_t *w)
{
    *w += 1;
    return 0;
}
static uint8_t pool[0x40];
static void *al(void *o, int c, int h)
{
    (void)o;
    (void)c;
    (void)h;
    return pool;
}
static void crest(void *d, const void *s)
{
    (void)d;
    (void)s;
    ncopyr++;
}
static void ie(uint8_t *l, uint8_t **i)
{
    (void)l;
    (void)i;
    nins++;
}
static void ib(uint8_t *l, void *w, uint8_t **i)
{
    (void)l;
    (void)w;
    (void)i;
    nbef++;
}
static void fa(uint8_t *o, void *i)
{
    (void)o;
    (void)i;
    na++;
}
static void fb(uint8_t *o, void *i)
{
    (void)o;
    (void)i;
    nb++;
}
static void bs(uint8_t *o)
{
    (void)o;
    nbase++;
}
static void ds(uint8_t *i)
{
    (void)i;
    ndest++;
}
static void so(uint8_t *a, uint8_t *b)
{
    (void)a;
    (void)b;
    nsort++;
}
static void ch(uint8_t *a, uint8_t *b, int c)
{
    (void)a;
    (void)b;
    (void)c;
    nsort++;
}
static void ma(uint8_t *f, uint8_t *l, uint8_t *b, int s)
{
    (void)f;
    (void)l;
    (void)b;
    (void)s;
    nA++;
}
static void mb(uint8_t *b, uint8_t *e, uint8_t *f, int s)
{
    (void)b;
    (void)e;
    (void)f;
    (void)s;
    nB++;
}
static uint64_t ap(int n, int h)
{
    (void)h;
    return ((uint64_t)0x11 << 32) | (uint64_t)n;
}
int main(void)
{
    int16_t s = 3;
    CHECK(RCallWithShortOut(cs, &s) == 0 && s == 8);
    s = 3;
    CHECK(RCallWithShortOut(cf, &s) == 3 && s == 3);
    uint16_t u = 4;
    CHECK(RCallWithUShortOut(cu, &u) == 0 && u == 5);
    uint32_t w[3] = {1, 2, 3};
    memset(pool, 0, sizeof pool);
    CHECK(RAllocNodeAt(NULL, al, w, 3, 8, 8) == pool && pool[8] == 1 && pool[16] == 3);
    uint8_t t1[8] = {0}, t2[8] = {0};
    t1[4] = 5;
    RRetained sr = {t1, NULL}, dr = {NULL, NULL};
    RCopyRetained(&dr, &sr, crest);
    CHECK(dr.target == t1 && t1[4] == 6 && ncopyr == 1);
    RRetained nr = {NULL, NULL};
    RCopyRetained(&dr, &nr, crest);
    CHECK(dr.target == NULL && ncopyr == 2);
    (void)t2;
    uint8_t own[0x100] = {0}, item[0x200] = {0};
    RInsertAndLink(own, item, 0, ie, ib, NULL);
    CHECK(nins == 1 && nbef == 0);
    void *own2;
    memcpy(&own2, item + 0x1b0, sizeof own2);
    CHECK(own2 == own);
    RInsertAndLink(own, item, 1, ie, ib, NULL);
    CHECK(nbef == 1);
    void *vec[2] = {item, own};
    RPtrVec pv = {vec, vec + 2};
    uint8_t ob[0x40] = {0};
    RDrainVector(ob, &pv, fa, fb);
    CHECK(na == 2 && nb == 2 && pv.end == pv.begin);
    uint8_t items[0x24];
    RByteVec bv = {items, items + 0x24};
    uint8_t ob2[0x40] = {0};
    RDestroyItems12(ob2, &bv, bs, ds);
    CHECK(nbase == 1 && ndest == 3 && bv.end == bv.begin);
    uint8_t arr[4 * 20] = {0};
    nsort = 0;
    RChunkInsertionSort(arr, arr + 4 * 20, 7, so);
    CHECK(nsort == 3);
    nsort = 0;
    RChunkInsertionSort(arr, arr + 4 * 14, 7, so);
    CHECK(nsort == 3);
    uint8_t buf[4 * 20];
    nsort = 0;
    RMergeSortDriver(arr, arr + 4 * 20, buf, ch, ma, mb);
    CHECK(nsort == 1 && nA == 1 && nB == 1);
    uint32_t sz[3];
    RInitSized4(sz, arr, arr + 40, ap);
    CHECK(sz[0] == 10 && sz[1] == 0x11 && sz[2] == 10);
    CHECK(RKindForMode(1) == 0x7454484du && RKindForMode(2) == 0x74415458u);
    uint8_t rec[0x60] = {0};
    rec[0x38] = 3;
    rec[0x50] = 9;
    CHECK(RSwapAndClear(rec, 8) == 3 && rec[0x38] == 8 && rec[0x50] == 0);
    if (!fails) printf("rleaf18 ok\n");
    return fails != 0;
}
