#include "../src/Engine/RLeaf14.h"
#include <stdio.h>
#include <string.h>
static int fails, acted, inited, fell, reacted, moved;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
static uint8_t pool[0x40];
static void act(const uint8_t *o)
{
    (void)o;
    acted++;
}
static void *al(void *o, int c, int h)
{
    (void)o;
    (void)c;
    (void)h;
    return pool;
}
static void in(void *p, void *a)
{
    (void)p;
    (void)a;
    inited++;
}
static void mv(uint8_t *f, uint8_t *t, uint8_t *d)
{
    (void)f;
    (void)t;
    (void)d;
    moved++;
}
static int base(uint8_t *o)
{
    return o[0x72] + 100;
}
static int16_t pr(void *a, void *b)
{
    (void)b;
    return *(int16_t *)a;
}
static void rc(void)
{
    reacted++;
}
static int fnd(void *o, int k)
{
    (void)o;
    return k;
}
static void fb(void *o, int a)
{
    (void)o;
    (void)a;
    fell++;
}
static void *gt(int one)
{
    return (void *)(intptr_t)one;
}
static int setn;
static uint32_t setv;
static int setf;
static void st(void *h, uint32_t v, int f)
{
    (void)h;
    setn++;
    setv = v;
    setf = f;
}
static int fbk(void)
{
    return 9;
}
static int zero(void)
{
    return 0;
}
int main(void)
{
    uint8_t o[0x80] = {0};
    CHECK(RActIfSet70(o, act) == 0 && acted == 0);
    o[0x70] = 1;
    CHECK(RActIfSet70(o, act) == 1 && acted == 1);
    CHECK(RAllocAndInit(NULL, al, in, NULL) == pool && inited == 1);
    uint32_t v = 0x11223344u;
    RAllocAndStore(NULL, al, &v);
    CHECK(pool[0x10] == 0x44);
    uint8_t *end = pool + 16, *p = pool + 4;
    CHECK(RVectorErase4(&end, p, mv) == p && moved == 1 && end == pool + 12);
    end = pool + 8;
    RVectorErase4(&end, p, mv);
    CHECK(moved == 1 && end == pool + 4);
    o[0x70] = 7;
    CHECK(RMirrorShortThen(o, base) == 107);
    int16_t z = 0, nz = 3;
    CHECK(RProbeThenReact(pr, &z, NULL, rc) == 0 && reacted == 0 && RProbeThenReact(pr, &nz, NULL, rc) == 3 &&
          reacted == 1);
    CHECK(RFindOrFallback(o, 0, fnd, fb) == 0 && fell == 1 && RFindOrFallback(o, 4, fnd, fb) == 4 && fell == 1);
    o[0x3c] = 5;
    RSetModeFlag(o, 1, gt, st);
    CHECK(setn == 1 && setv == 5 && setf == 1 && o[0x34] == 1);
    CHECK(RUnlessNot(0x6e6f7421u, fbk) == 0 && RUnlessNot(1, fbk) == 9);
    CHECK(RLookupOr(zero, 3) == 3 && RLookupOr(fbk, 3) == 9);
    uint32_t r1[2] = {1, 1}, r2[2] = {1, 2};
    CHECK(RActIfNonEmpty(r1, 1, fbk) == 0 && RActIfNonEmpty(r2, 0, fbk) == 0 && RActIfNonEmpty(r2, 1, fbk) == 9);
    if (!fails) printf("rleaf14 ok\n");
    return fails != 0;
}
