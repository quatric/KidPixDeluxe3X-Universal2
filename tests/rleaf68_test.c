#include "../src/Engine/RLeaf68.h"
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
static uint32_t mem[0x100];
static uint32_t rdm(uint32_t a)
{
    return mem[a / 4];
}
static uint32_t alt(void)
{
    return 42;
}
static int rv;
static int cl(void)
{
    return rv;
}
static int nn, nk;
static void nf(uint8_t *o, int k, int x, int y)
{
    (void)o;
    (void)x;
    (void)y;
    nn++;
    nk = k;
}
static uint8_t *cobj;
static uint32_t citem;
static void cs(uint8_t *o, uint32_t i)
{
    cobj = o;
    citem = i;
}
static char tA, tB;
static char fa(void)
{
    return tA;
}
static char fb(void)
{
    return tB;
}
static int rs, as, av;
static void rst(uint8_t *f, int v)
{
    (void)f;
    rs = v + 1;
}
static void app(uint8_t *f, uint8_t *o, int v)
{
    (void)f;
    (void)o;
    as++;
    av = v;
}
static int o1, o2;
static void f1(uint8_t *f, const uint8_t *i, int z)
{
    (void)f;
    (void)i;
    (void)z;
    o1++;
}
static void f2(uint8_t *f, const uint8_t *i, int z)
{
    (void)f;
    (void)i;
    (void)z;
    o2++;
}
int main(void)
{
    uint32_t a[4] = {0x120, 0x100, 0x200, 0x1010}, b[4] = {0x110, 0x100, 0x180, 0x1000};
    CHECK(RDequeDistance(a, b) == (0x10 >> 2) * 0x20 - 0x20 + (0x70 >> 4) + (0x20 >> 4));
    uint8_t o[0x200] = {0};
    uint32_t w = 0x40;
    memcpy(o + 8, &w, 4);
    mem[(0x40 + 0x20) / 4] = 0;
    w = 3;
    memcpy(o + 0x10, &w, 4);
    w = 1;
    memcpy(o + 0xc, &w, 4);
    CHECK(RStepCounter(o, rdm) == 0);
    memcpy(&w, o + 0xc, 4);
    CHECK(w == 2);
    CHECK(RStepCounter(o, rdm) == 1);
    memcpy(&w, o + 0xc, 4);
    CHECK(w == 3);
    mem[(0x40 + 0x20) / 4] = 1;
    CHECK(RStepCounter(o, rdm) == 0);
    memcpy(&w, o + 0xc, 4);
    CHECK(w == 0);
    RCallStoreShort(o, 7, 5, cs);
    int16_t s;
    memcpy(&s, o + 0xc, 2);
    CHECK(s == 5 && cobj == o && citem == 7);
    int32_t x = 1, y = 2;
    o[0xf9] = 1;
    rv = 0;
    CHECK(RCallThenNotifyOnDiff(o, &x, &y, cl, nf) == 0 && nn == 1 && nk == 3);
    y = 1;
    RCallThenNotifyOnDiff(o, &x, &y, cl, nf);
    y = 2;
    rv = 4;
    CHECK(RCallThenNotifyOnDiff(o, &x, &y, cl, nf) == 4 && nn == 1);
    rv = 0;
    o[0xf9] = 0;
    RCallThenNotifyOnDiff(o, &x, &y, cl, nf);
    CHECK(nn == 1);
    memset(o + 0x58, 0, 4);
    CHECK(RWordOrAlt(o, rdm, alt) == 42);
    w = 0x80;
    memcpy(o + 0x58, &w, 4);
    mem[(0x80 + 0xc4) / 4] = 99;
    CHECK(RWordOrAlt(o, rdm, alt) == 99);
    o[0xb5] = 1;
    RResetAndApply(o, rst, app);
    CHECK(rs == 1 && o[0xb6] == 1 && as == 1 && av == 0);
    o[0xb5] = 0;
    RResetAndApply(o, rst, app);
    CHECK(av == 1);
    double lim = 5.0;
    memcpy(o + 0x164, &lim, 8);
    tA = 0;
    tB = 0;
    CHECK(RDoubleGate(o, 1.0, fa, fb) == 0);
    tB = 1;
    CHECK(RDoubleGate(o, 1.0, fa, fb) == 0 && RDoubleGate(o, 6.0, fa, fb) == 1);
    tA = 1;
    CHECK(RDoubleGate(o, 1.0, fa, fb) == 1);
    uint8_t it[0x20] = {0};
    w = 77;
    memcpy(it + 0x18, &w, 4);
    RInitPairThenCopy(o, it, f1, f2);
    memcpy(&w, o + 0x24, 4);
    CHECK(o1 == 1 && o2 == 1 && w == 77);
    if (!fails) printf("rleaf68 ok\n");
    return fails != 0;
}
