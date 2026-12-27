#include "../src/Engine/RLeaf20.h"
#include <stdio.h>
#include <string.h>
static int fails, n1, n2, n3, order[8], no;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
static uint32_t g1, g2;
static void rec(const uint8_t r[12], int a, uint32_t b, uint32_t c)
{
    memcpy(&g1, r + 4, 4);
    memcpy(&g2, r + 8, 4);
    n1 = r[0] + r[1] + r[2] + r[3] + a + (int)b + (int)c;
}
static int fcalls;
static void f1(uint8_t *at, uint32_t a, uint32_t b, uint32_t c)
{
    (void)at;
    (void)a;
    (void)b;
    (void)c;
    order[no++] = 1;
    fcalls++;
}
static void f2(uint8_t *at, uint32_t a, int z, uint32_t b, uint32_t c)
{
    (void)at;
    (void)a;
    (void)b;
    (void)c;
    order[no++] = 2;
    n2 += z;
}
static uint32_t nodeNext[2];
static int fnd(void *o, void *k, uint32_t **n)
{
    (void)o;
    (void)k;
    *n = (uint32_t *)nodeNext;
    return k != NULL;
}
static uint32_t *ins;
static void in(void *o, uint32_t *n, void *i)
{
    (void)o;
    (void)i;
    ins = n;
}
static void *gt(void *a)
{
    return a;
}
static int q(void *h, uint8_t *buf, uint32_t sz, uint8_t *so, int fl)
{
    (void)h;
    (void)fl;
    n3++;
    if (!buf) {
        uint32_t s = 20;
        memcpy(so, &s, 4);
        return 0;
    }
    return sz == 20 ? 0 : 1;
}
static uint32_t mk3(uint32_t t, uint32_t a, uint32_t c)
{
    return t ^ a ^ c;
}
static short ck(uint32_t k)
{
    return k != 0;
}
static int nx(void)
{
    return 77;
}
static uint32_t mk2(uint32_t a, uint32_t b, uint32_t z)
{
    return a + b + z;
}
static void pre(uint32_t k, int z)
{
    (void)k;
    (void)z;
    n1++;
}
static int post(uint32_t k, int z)
{
    (void)z;
    return (int)k;
}
static int dcount;
static void ds(void *c, uint8_t *i)
{
    (void)c;
    (void)i;
    dcount++;
}
static uint32_t slot[2] = {0x55, 0x66};
static uint32_t *fk(const uint32_t k[2])
{
    slot[0] = k[0] + k[1];
    return slot;
}
static void bd(void)
{
    n1 += 10;
}
static void cs(void)
{
    n1 += 1;
}
static void ta(uint32_t v)
{
    n1 += (int)v;
}
static void tb(void)
{
    n2 += 1;
}
static short cz(uint8_t r[8], uint32_t *o)
{
    return (short)(r[0] + *o + 0xfffe);
}
static char nxt(uint32_t **f, uint32_t **l)
{
    return *f != *l;
}
static void *gp(void)
{
    return (void *)1;
}
static void pp(uint32_t a)
{
    n1 = (int)a;
}
static short ts(void)
{
    return 1;
}
static void ac(void)
{
    n2 = 9;
}
static uint32_t cv(uint32_t v)
{
    return v * 2;
}
static uint32_t ca[6];
static void cl(void *o, uint32_t b, uint32_t c, uint32_t d, uint32_t lo, uint32_t hi)
{
    (void)o;
    ca[0] = b;
    ca[1] = c;
    ca[2] = d;
    ca[3] = lo;
    ca[4] = hi;
}
int main(void)
{
    RCallWithPairRecord(7, 9, 1, 2, 3, rec);
    CHECK(g1 == 7 && g2 == 9 && n1 == 6);
    uint8_t o[0x80] = {0};
    RCountedPair(o, 1, 2, 3, f1, f2);
    CHECK(fcalls == 1 && no == 1);
    int cnt = 2;
    memcpy(o + 0x4c, &cnt, 4);
    RCountedPair(o, 1, 2, 3, f1, f2);
    CHECK(order[1] == 1 && order[2] == 2);
    nodeNext[0] = 0;
    uint32_t inner[2] = {0};
    *(uint32_t **)nodeNext = inner;
    (void)inner;
    CHECK(RFindThenInsertNext(o, o, o, fnd, in) == 1 && ins == inner);
    CHECK(RFindThenInsertNext(o, o, NULL, fnd, in) == 0);
    RTwoPassQuery(o, o, gt, q);
    CHECK(n3 == 2);
    uint32_t sz;
    memcpy(&sz, o + 0x5c, 4);
    CHECK(sz == 20);
    CHECK(RCheckedStore(o, 1, 5, mk3, ck, nx) == 77);
    uint32_t st;
    memcpy(&st, o + 0x3c, 4);
    CHECK(st == 5);
    CHECK(RCheckedStore(o, 0x74574156 ^ 4, 4, mk3, ck, nx) == 0x28a3);
    n1 = 0;
    CHECK(RCheckedChain(3, 4, mk2, ck, pre, post) == 7 && n1 == 1);
    CHECK(RCheckedChain(0, 0, mk2, ck, pre, post) == 0);
    uint8_t items[24];
    uint8_t *b = items, *e = items + 24;
    uint8_t sl[8];
    RTrimToLast(&b, &e, NULL, sl, ds);
    CHECK(dcount == 2 && e == b);
    e = items + 8;
    dcount = 0;
    RTrimToLast(&b, &e, NULL, sl, ds);
    CHECK(dcount == 1);
    CHECK(RLookupKeyed(NULL, fk) == 0);
    uint8_t p[0x10] = {0};
    uint32_t w = 5;
    memcpy(p + 8, &w, 4);
    p[0xc] = 3;
    CHECK(RLookupKeyed(p, fk) == 8);
    uint8_t ctx[8] = {0};
    uint32_t one = 1;
    memcpy(ctx + 4, &one, 4);
    n1 = 0;
    CHECK(RWithModeTwo(ctx, bd, cs) == 0 && n1 == 11);
    memcpy(&one, ctx + 4, 4);
    CHECK(one == 1);
    n1 = 0;
    n2 = 0;
    RTwoFlagCalls(1, 0, 4, ta, tb);
    CHECK(n1 == 4 && n2 == 0);
    RTwoFlagCalls(0, 1, 4, ta, tb);
    CHECK(n2 == 1);
    CHECK(RCallWithZeroed(cz) == (short)0xfffe);
    uint32_t arr[4] = {0};
    uint32_t v = 0xabcd;
    RFillRangeValue(arr, arr + 3, &v, nxt);
    CHECK(arr[0] == 0xabcd && arr[1] == 0xabcd && arr[2] == 0xabcd && arr[3] == 0);
    RPrepThenAct(6, gp, pp, ts, ac);
    CHECK(n1 == 6 && n2 == 9);
    void *vt[2] = {(void *)0x11, 0};
    void *src[2] = {(void *)0x22, (void *)0x33};
    void *dst[4] = {0};
    (void)vt;
    RVtableAdopt(dst, src, 2 * (long)sizeof(void *));
    CHECK(dst[0] == (void *)0x22 && dst[2] == (void *)0x33);
    RClampedConvCall(o, 1, 2, 3, cv, cl);
    CHECK(ca[0] == 2 && ca[1] == 4 && ca[2] == 3 && ca[3] == 0x80000000u && ca[4] == 0x7fffffffu);
    if (!fails) printf("rleaf20 ok\n");
    return fails != 0;
}
