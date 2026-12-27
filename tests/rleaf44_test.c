#include "../src/Engine/RLeaf44.h"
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
static void w32(uint8_t *o, int off, uint32_t v)
{
    memcpy(o + off, &v, 4);
}
static uint32_t r32(const uint8_t *o, int off)
{
    uint32_t v;
    memcpy(&v, o + off, 4);
    return v;
}
static uint8_t pool[64];
static void ini(RVec44 *v, size_t n)
{
    (void)n;
    v->begin = pool;
}
static void fx(uint32_t *t, uint32_t w7, int one)
{
    t[0] = w7 + (uint32_t)one;
}
static int er;
static void ers(RVec44 *v, uint8_t *it)
{
    (void)v;
    (void)it;
    er++;
}
static int16_t f4(int a, int b, int c, int d)
{
    return (int16_t)(a + b + c + d);
}
static uint32_t qa, qb;
static void ap(const uint8_t *o, uint32_t *q8, uint32_t *q18)
{
    (void)o;
    qa = q8[0];
    qb = q18[0];
}
static int fin;
static void fi(const uint8_t *o)
{
    (void)o;
    fin++;
}
static char ck(void)
{
    return 1;
}
static int yes, no;
static void y(void)
{
    yes++;
}
static void n(void)
{
    no++;
}
static uint32_t h1, h2;
static void s1(uint32_t h)
{
    h1 = h;
}
static void s2(uint32_t h)
{
    h2 = h;
}
static int t3;
static void s3(void)
{
    t3++;
}
int main(void)
{
    RVec44 v = {0};
    uint32_t it[3] = {1, 2, 3};
    RVecFill12(&v, 3, it, ini);
    CHECK(v.end == pool + 36 && r32(pool, 24) == 1 && r32(pool, 32) == 3);
    uint8_t e0[0x14] = {0}, e1[0x14] = {0};
    w32(e0, 0, 5);
    e0[4] = 1;
    w32(e1, 0, 5);
    e1[4] = 2;
    w32(e1, 6, 70);
    w32(e1, 10, 71);
    w32(e1, 0x10, 72);
    const uint8_t *arr[2] = {e0, e1};
    uint32_t o2[2], o3;
    CHECK(RFindEntryByIdSub(arr, arr + 2, 2, 5, o2, &o3) == 0 && o2[0] == 70 && o2[1] == 71 && o3 == 72);
    CHECK(RFindEntryByIdSub(arr, arr + 2, 9, 5, o2, &o3) == -1);
    CHECK(RFindEntryByIdSub(arr, arr + 2, -1, 5, o2, &o3) == 0);
    uint8_t src[0x80] = {0};
    w32(src, 0x44 + 28, 40);
    uint32_t d[10];
    RCopyTenWordsFixed(d, src, fx);
    CHECK(d[0] == 41 && d[7] == 40);
    uint8_t items[36] = {0};
    w32(items, 0, 1);
    w32(items, 4, 2);
    w32(items, 24, 1);
    w32(items, 28, 2);
    RVec44 v2 = {items, items + 36, items + 36};
    CHECK(RRemoveMatching12(&v2, 1, 2, ers) == 0 && er == 2);
    RLNode44 ns[4];
    for (int i = 0; i < 4; i++) {
        ns[i].next = &ns[i + 1];
        ns[i].prev = i ? &ns[i - 1] : NULL;
        ns[i].val = (uint16_t)(i * 10);
    }
    ns[3].next = NULL;
    RLNode44 end = {NULL, &ns[3], 0, 0};
    ns[3].next = &end;
    CHECK(RListLowerBound(&ns[0], &end, 15) == &ns[2]);
    CHECK(RListLowerBound(&ns[0], &end, 100) == &end);
    CHECK(RShortResultVirt(f4, 0x7fff, 1, 0, 0) == -32768);
    uint8_t q[0x40] = {0};
    w32(q, 8, 3);
    w32(q, 0x18, 4);
    RCopyQuadsApply(q, ap, fi);
    CHECK(qa == 3 && qb == 4 && fin == 1);
    uint8_t fl[0x1d0] = {0};
    fl[0x1c8] = 1;
    CHECK(RSetFlagsChoose(fl, ck, y, n) == 0 && yes == 1 && fl[0x1c9] == 1 && fl[0x1c8] == 0);
    uint8_t rt[0x10] = {0};
    RReleaseTriple(rt, s1, s2, s3);
    CHECK(t3 == 0);
    rt[0xc] = 1;
    w32(rt, 8, 7);
    w32(rt, 4, 6);
    RReleaseTriple(rt, s1, s2, s3);
    CHECK(h1 == 7 && h2 == 6 && t3 == 1 && rt[0xc] == 0);
    if (!fails) printf("rleaf44 ok\n");
    return fails != 0;
}
