#include "../src/Engine/RLeaf41.h"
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
static uint8_t slotf(const uint8_t *b)
{
    return b[0];
}
static int refr;
static void rf(void *o, int a, int b, int c)
{
    (void)o;
    refr = a + b + c + 1;
}
static void rn(uint8_t *d)
{
    *d = 1;
}
static int nt;
static void nf(void)
{
    nt++;
}
static uint8_t lk(void)
{
    return 1;
}
static int ul;
static void unl(void)
{
    ul++;
}
static uint32_t mk(uint32_t p)
{
    return p + 1;
}
static uint32_t vs;
static void via(uint32_t t)
{
    vs = t;
}
static uint32_t ds;
static void dr(void *i, uint32_t p)
{
    (void)i;
    ds = p;
}
static uint32_t sw(uint32_t h)
{
    static uint32_t cur = 5;
    uint32_t o = cur;
    cur = h;
    return o;
}
static int cl;
static void cf(void)
{
    cl++;
}
static int32_t fnn(void *i, uint32_t p)
{
    (void)i;
    return (int32_t)p;
}
int main(void)
{
    uint8_t a[0x10] = {0}, o[0x10] = {0};
    uint32_t v = 7;
    memcpy(a + 4, &v, 4);
    memcpy(o + 8, &v, 4);
    CHECK(RWordEqualsOther(a, 4, o));
    v = 8;
    memcpy(o + 8, &v, 4);
    CHECK(!RWordEqualsOther(a, 4, o));
    uint8_t in[8] = {9, 9, 3};
    CHECK(RBaseSlotByte(in, 2, slotf) == 3);
    uint32_t w = 0;
    RDigitReduceRefresh(&w, 12345, rf, NULL);
    CHECK(w == 12 && refr == 1);
    RDigitReduceRefresh(&w, 99, rf, NULL);
    CHECK(w == 99);
    RFlaggedRun(0, rn, nf);
    CHECK(nt == 0);
    RFlaggedRun(1, rn, nf);
    CHECK(nt == 1);
    CHECK(RSpanWordsLocked(4, 20, lk, unl) == 4 && ul == 1);
    RSlotOrDirect(NULL, 4, mk, via, dr);
    CHECK(vs == 5);
    RSlotOrDirect(&vs, 4, mk, via, dr);
    CHECK(ds == 4);
    uint32_t word = 9;
    RSwapCallRestore(&word, sw, cf);
    CHECK(cl == 1 && sw(0) == 5);
    void *items[2] = {&v, NULL};
    struct {
        int16_t n;
        void **p;
    } t0 = {2, items};
    uint8_t tb[16];
    memset(tb, 0, sizeof tb);
    memcpy(tb, &t0.n, 2);
    memcpy(tb + sizeof(void *), &t0.p, sizeof(void *));
    int32_t err = 0;
    CHECK(RIndexedCallErr(1, (int16_t *)tb, fnn, 11, &err) == 11 && err == 11);
    CHECK(RIndexedCallErr(2, (int16_t *)tb, fnn, 11, &err) == 0x2a73 && err == 0x2a73);
    CHECK(RIndexedCallErr(3, (int16_t *)tb, fnn, 11, &err) == 0x2a73);
    if (!fails) printf("rleaf41 ok\n");
    return fails != 0;
}
