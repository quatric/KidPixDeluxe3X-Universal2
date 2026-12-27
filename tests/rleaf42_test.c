#include "../src/Engine/RLeaf42.h"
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
static int objs[3];
static void *nx(void *w)
{
    return w == &objs[0] ? (void *)&objs[1] : w == &objs[1] ? (void *)&objs[2] : NULL;
}
static void *lk(void *w)
{
    return w == &objs[1] ? NULL : w;
}
static int16_t hf(void *o, int f)
{
    (void)o;
    return f == 0x10;
}
static int16_t ac(void *o)
{
    return o == &objs[2] ? 0 : 1;
}
static uint32_t rc(uint32_t h, uint32_t one, const int32_t *r)
{
    (void)r;
    return h + one;
}
static uint32_t added;
static void ad(uint32_t at, uint32_t *i)
{
    added = at + *i;
}
static int sf, cf;
static void s1(void)
{
    sf++;
}
static void c1(void)
{
    cf++;
}
static uint32_t f1(void)
{
    return 4;
}
static uint32_t got;
static void g1(uint32_t v)
{
    got = v;
}
static int fnd;
static void *fi(void)
{
    return fnd ? &fnd : NULL;
}
static int called;
static void ca(void *o)
{
    (void)o;
    called++;
}
static int ev;
static void bf(void *i)
{
    (void)i;
    ev = ev * 10 + 1;
}
static void mf(void *i, uint32_t a, uint32_t b)
{
    (void)i;
    ev = ev * 10 + (int)(a + b);
}
static void af(void *i)
{
    (void)i;
    ev = ev * 10 + 3;
}
int main(void)
{
    CHECK(RLastMatchingWindow(&objs[0], nx, lk, hf, ac, 0x10) == &objs[0]);
    CHECK(RLastMatchingWindow(&objs[0], nx, lk, hf, ac, 0x20) == NULL);
    int32_t r[4] = {0, 0, 2, 2};
    uint32_t err = 9;
    CHECK(RNonEmptyRectCall(5, r, rc, &err) == 6 && err == 9);
    r[2] = 0;
    CHECK(RNonEmptyRectCall(5, r, rc, &err) == 0 && err == 0);
    RAddToListIf(3, 0, ad);
    CHECK(added == 0);
    RAddToListIf(3, 10, ad);
    CHECK(added == 17);
    RRunByFlag(1, s1, c1);
    RRunByFlag(0, s1, c1);
    CHECK(sf == 1 && cf == 1);
    CHECK(RComposeReturnZero(f1, g1) == 0 && got == 4);
    RCallIfFound(fi, ca);
    CHECK(called == 0);
    fnd = 1;
    RCallIfFound(fi, ca);
    CHECK(called == 1);
    void *items[1] = {&fnd};
    uint8_t tb[16];
    memset(tb, 0, sizeof tb);
    int16_t n = 1;
    memcpy(tb, &n, 2);
    void **pp = items;
    memcpy(tb + sizeof(void *), &pp, sizeof pp);
    int32_t e = 1;
    CHECK(RIndexedBracketCall(1, (int16_t *)tb, bf, mf, af, 1, 1, &e) == 0 && ev == 123 && e == 0);
    CHECK(RIndexedBracketCall(2, (int16_t *)tb, bf, mf, af, 1, 1, &e) == 0x2a73 && e == 0x2a73);
    CHECK(RStateIsTwo(2) && !RStateIsTwo(1));
    if (!fails) printf("rleaf42 ok\n");
    return fails != 0;
}
