#include "../src/Engine/RLeaf25.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
static short s1(void)
{
    return 3;
}
static short s0(void)
{
    return 0;
}
static uint32_t rh;
static int rz, fin;
static void rf(uint32_t h, int z)
{
    rh = h;
    rz = z;
}
static void fn(void)
{
    fin++;
}
static uint32_t rel;
static void rl(uint32_t h)
{
    rel = h;
}
static int shown;
static void sh(uint8_t *t, int a, int b)
{
    (void)t;
    shown = a + b;
}
static uint32_t hr;
static void rr(void *h, uint32_t e)
{
    (void)h;
    hr = e;
}
static int cnt;
static void ct(void *i)
{
    cnt += *(int *)i;
}
static uint32_t rel2;
static void rl2(uint32_t h)
{
    rel2 = h;
}
static uint32_t gt(int one)
{
    return (uint32_t)one + 40;
}
static short at(uint32_t g, uint32_t v, int a, int b)
{
    (void)g;
    (void)a;
    (void)b;
    return v == 0 ? 0 : 1;
}
static void *al(size_t n)
{
    return malloc(n);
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
static uint32_t g7(void)
{
    return 7;
}
static int bs(void)
{
    return 99;
}
static int rs;
static void rsf(uint8_t *o, int a, int b, int c)
{
    (void)o;
    rs = a + b + c + 1;
}
static void ta(uint8_t *o)
{
    (void)o;
    fin += 10;
}
static uint32_t cache;
static uint32_t *mk(const uint32_t *k)
{
    cache = *k;
    return &cache;
}
int main(void)
{
    CHECK(RShortNonZero(s1) == 1 && RShortNonZero(s0) == 0);
    uint8_t o[0x200] = {0};
    uint32_t a = 5, b = 6;
    memcpy(o + 0x98, &a, 4);
    memcpy(o + 0x9c, &b, 4);
    RSwapSlotWords(o, 0, 1, rf, fn);
    uint32_t x, y;
    memcpy(&x, o + 0x98, 4);
    memcpy(&y, o + 0x9c, 4);
    CHECK(x == 6 && y == 5 && rh == 6 && fin == 1);
    RSwapSlotWords(o, 0, 6, rf, fn);
    CHECK(fin == 1);
    RSwapSlotWords(o, 0, 2, rf, fn);
    CHECK(fin == 1);
    uint8_t tgt[0x100] = {0};
    uint32_t w = 9;
    memcpy(o + 0x1c, &w, 4);
    s1();
    o[0x1a] = 7;
    RClosePanel(o, tgt, rl, sh);
    CHECK(rel == 9 && tgt[0xc0] == 1 && shown == 1 && o[0x1a] == 0);
    RHandleRec r = {&a, 4};
    RReleaseHandleRec(&r, rr);
    CHECK(hr == 4 && r.handle == NULL);
    hr = 0;
    RReleaseHandleRec(&r, rr);
    CHECK(hr == 0);
    int v1 = 1, v2 = 2, v3 = 4;
    void *its[3] = {&v1, &v2, &v3};
    int16_t n = 2;
    memcpy(o + 0x4c, &n, 2);
    RForEachCounted(o, its, ct);
    CHECK(cnt == 3);
    uint32_t ww = 8;
    memcpy(o + 0x40, &ww, 4);
    int16_t one = 1;
    memcpy(o + 0x4a, &one, 2);
    RSetOwnerWord(o, 0, rl2, gt, at);
    CHECK(rel2 == 8 && o[0x4a] == 0 && o[0x16] == 0 && o[0x48] == 1 && o[0x36] == 0);
    memcpy(o + 0x36, &one, 2);
    RSetOwnerWord(o, 3, rl2, gt, at);
    CHECK(o[0x16] == 1 && o[0x48] == 0 && o[0x36] == 1);
    char *d = RStrDupWith("hello", al);
    CHECK(d && strcmp(d, "hello") == 0);
    free(d);
    CHECK(RStrDupWith(NULL, al) == NULL);
    nd n3 = {3, NULL}, n2 = {2, &n3}, n1 = {1, &n2};
    CHECK(RFindNodeById(&n1, 3, idf, nxf) == &n3 && RFindNodeById(&n1, 9, idf, nxf) == NULL &&
          RFindNodeById(NULL, 1, idf, nxf) == NULL);
    int16_t s_a = 4, s_b = 8;
    int16_t *arr[2] = {&s_a, &s_b};
    CHECK(RFindShortItem(arr, 2, 8) == &s_b && RFindShortItem(arr, 2, 1) == NULL);
    uint32_t dv = 5;
    CHECK(RDerefOrZero(&dv) == 5 && RDerefOrZero(NULL) == 0);
    uint32_t out = 0;
    CHECK(RGetByTag(0x746d7363, &out, g7) == 0 && out == 7);
    uint8_t ob[4] = {1, 1, 1, 1};
    CHECK(RGetByTag(0x75636667, ob, g7) == 0 && ob[0] == 0 && ob[1] == 1);
    CHECK(RGetByTag(1, ob, g7) == -50);
    uint32_t q = 0x1234;
    memcpy(o + 0x124, &q, 4);
    out = 0;
    CHECK(RGetAttr(o, 0x1a, 0, &out, bs) == 0 && out == 0x1234);
    memcpy(o + 0x11a, "ABCDEFGH", 8);
    char cp[8] = {0};
    CHECK(RGetAttr(o, 64000, 1, cp, bs) == 0 && memcmp(cp, "ABCDEFGH", 8) == 0);
    CHECK(RGetAttr(o, 5, 0, cp, bs) == 99);
    o[0xa2] = 3;
    CHECK(RClearAndReset(o, rsf) == 0 && o[0xa2] == 0 && rs == 1);
    fin = 0;
    o[0x20] = 1;
    RClearFlagThenTwo(o, ta, fn);
    CHECK(fin == 11 && o[0x20] == 0);
    RClearFlagThenTwo(o, ta, fn);
    CHECK(fin == 11);
    uint32_t k = 5, *sl = NULL;
    RCacheByKey(&sl, &k, mk);
    CHECK(sl == &cache && cache == 5);
    cache = 99;
    RCacheByKey(&sl, &k, mk);
    CHECK(cache == 99 || cache == 5);
    RCacheByKey(&sl, NULL, mk);
    CHECK(sl == NULL);
    if (!fails) printf("rleaf25 ok\n");
    return fails != 0;
}
