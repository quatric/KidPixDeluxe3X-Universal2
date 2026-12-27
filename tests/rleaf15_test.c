#include "../src/Engine/RLeaf15.h"
#include <stdio.h>
#include <string.h>
static int fails, adds, destroyed, released, base_, reg_, partial_, chain;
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
}
static void ad(RListNode *h, RListNode *w, const void *p)
{
    (void)h;
    (void)w;
    (void)p;
    adds++;
}
static void de(void *p)
{
    (void)p;
    destroyed++;
}
static void rl(void)
{
    released++;
}
static void cc(void *s, void *d)
{
    memcpy(d, s, 1);
}
static void bs(void)
{
    base_++;
}
static int32_t rn(void)
{
    return 7;
}
static void rr(uint8_t *a)
{
    (void)a;
    reg_++;
}
static int fbk(void)
{
    return 4;
}
static void pt(void)
{
    partial_++;
}
static void ca(void *o, void *x)
{
    (void)o;
    (void)x;
    chain++;
}
static void *cb(void *o)
{
    chain++;
    return o;
}
static void ccc(void *r)
{
    (void)r;
    chain++;
}
static void rg(void)
{
    reg_++;
}
int main(void)
{
    uint8_t src[12], dst[12] = {0};
    for (int i = 0; i < 12; i++)
        src[i] = (uint8_t)(i + 1);
    CHECK(RCopyBackwardWith(src, src + 12, dst + 12, 4, cp) == dst && dst[11] == 12);
    memset(dst, 0, 12);
    CHECK(RCopyForwardWith(src, src + 12, dst, 4, cp) == dst + 12 && dst[8] == 9);
    RListNode h, a, b, nh;
    h.next = &a;
    a.next = &b;
    b.next = &h;
    a.prev = &h;
    b.prev = &a;
    h.prev = &b;
    RListCopyCircular(&nh, &h, ad);
    CHECK(adds == 2 && nh.next == &nh);
    RListCopyRange(&nh, &a, &b, ad);
    CHECK(adds == 3);
    void *items[2] = {&a, &b};
    RVectorDestroyItems(items, items + 2, de, rl);
    CHECK(destroyed == 2 && released == 1);
    char s = 'x', d = 0;
    CHECK(RCopyChecked(NULL, &s, cc) == 1 && RCopyChecked(&d, NULL, cc) == 0 && d == 0 &&
          RCopyChecked(&d, &s, cc) == 0 && d == 'x');
    uint8_t o[0x100] = {0};
    uint32_t p2[2] = {1, 2};
    RStoreAndBase76506(o, p2, 3, bs);
    CHECK(o[0x1a] == 3 && o[0x12] == 1 && o[0x16] == 2 && base_ == 1);
    RStoreAndBase120560(o, 9, p2, bs);
    CHECK(o[8] == 9 && o[0xc] == 1 && base_ == 2);
    CHECK(RRunOrError(0, -2048, rn) == -2048 && RRunOrError(1, -2048, rn) == 7);
    uint8_t rec[0x80] = {0}, *rp = rec;
    memcpy(o + 200, &rp, sizeof rp);
    rec[0x74] = 5;
    RResetOnMinus2(o, 1, rr);
    CHECK(reg_ == 0);
    RResetOnMinus2(o, -2, rr);
    CHECK(reg_ == 1 && rec[0x74] == 0);
    CHECK(RCompareResult(0, 0) == 5 && RCompareResult(1, 0) == 0 && RCompareResult(1, 3) == 2);
    CHECK(RBaseThenRegister(2, 0, rg) == 0 && reg_ == 2 && RBaseThenRegister(2, 1, rg) == 1 && reg_ == 2);
    CHECK(RUnlessNotSetFlag(o, 0x6e6f7421u, fbk) == 0 && o[0x54] == 1 && RUnlessNotSetFlag(o, 1, fbk) == 4);
    memset(o, 0, sizeof o);
    RPartialThenBase(o, pt, bs);
    CHECK(partial_ == 0);
    o[0x4c] = 1;
    RPartialThenBase(o, pt, bs);
    CHECK(partial_ == 1);
    RChainIfSet(NULL, NULL, ca, cb, ccc);
    CHECK(chain == 0);
    RChainIfSet(o, o, ca, cb, ccc);
    CHECK(chain == 3);
    if (!fails) printf("rleaf15 ok\n");
    return fails != 0;
}
