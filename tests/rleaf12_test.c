#include "../src/Engine/RLeaf12.h"
#include <stdio.h>
#include <string.h>
static int fails, tmpMade, tmpUsed, tmpKilled, notified, gen;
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
static void fn3(void *self, void *s4, const void *item)
{
    (void)self;
    (void)s4;
    tmpUsed += *(const uint8_t *)item;
}
static void mk(void *t, uintptr_t v)
{
    *(uintptr_t *)t = v;
    tmpMade++;
}
static void us(void *self, void *t, uintptr_t c)
{
    (void)self;
    tmpUsed += (int)(*(uintptr_t *)t + c);
}
static void kill_(void *t)
{
    (void)t;
    tmpKilled++;
}
static uint32_t nx(void *c)
{
    (void)c;
    return (uint32_t)++gen;
}
static int fb(void)
{
    return 9;
}
static void nt(void *o, int w)
{
    (void)o;
    notified += w;
}
int main(void)
{
    uint8_t src[12] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12}, dst[12] = {0};
    CHECK(RUninitCopyStride(src, src + 12, dst, 4, cp) == dst + 12 && dst[8] == 9);
    uint8_t items[3] = {1, 2, 3}, self[8];
    RForEachWithSelf(self, items, items + 3, 1, fn3);
    CHECK(tmpUsed == 6);
    tmpUsed = 0;
    RWithTemp(self, 5, 7, mk, us, kill_);
    CHECK(tmpMade == 1 && tmpUsed == 12 && tmpKilled == 1);
    uint32_t f[3];
    RFillFromGenerator(f, f + 3, nx, NULL);
    CHECK(f[0] == 1 && f[2] == 3);
    CHECK(RCharClassOr4('/', fb) == 4 && RCharClassOr4('a', fb) == 9);
    CHECK(RMidPackedPoint(0x00020004u, 0x00040008u) == 0x00030006u);
    uint16_t t[2] = {0x0100, 0x0200}, a, b;
    const uint16_t *to;
    RLoadBEPair(t, &to, &a, &b);
    CHECK(to == t && a == 1 && b == 2);
    int obj;
    CHECK(RNotifyIfSet(&obj, nt) == 1 && notified == 3 && RNotifyIfSet(NULL, nt) == 0);
    uint8_t fo[0x80] = {0};
    CHECK(!RHasNonzero78(NULL) && !RHasNonzero78(fo));
    fo[0x78] = 1;
    CHECK(RHasNonzero78(fo));
    CHECK(!RByteNotZeroOrFour(0) && !RByteNotZeroOrFour(4) && RByteNotZeroOrFour(2));
    uint8_t o[0x110] = {0};
    RSetDefaults131eb4(o);
    CHECK(o[0xf0] == 0x28 && o[0xff] == 0x3f);
    o[0x10c] = 5;
    RClearTail1e7736(o);
    CHECK(o[0x10c] == 0);
    uint32_t in[2] = {1, 2}, out[2];
    RSwapPair(in, out);
    CHECK(out[0] == 2 && out[1] == 1);
    if (!fails) printf("rleaf12 ok\n");
    return fails != 0;
}
