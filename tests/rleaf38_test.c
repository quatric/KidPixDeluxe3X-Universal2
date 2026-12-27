#include "../src/Engine/RLeaf38.h"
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
static int cb;
static void cbf(void)
{
    cb++;
}
static int tr;
static void trf(RSNode *a, RSNode *b)
{
    (void)a;
    (void)b;
    tr++;
}
static uint32_t fnd(uint32_t prev, const uint32_t rec[5])
{
    return prev < 3 && rec[0] == 7 ? prev + 1 : 0;
}
static uint32_t ids[4];
static int ni;
static void un(uint32_t id)
{
    ids[ni++] = id;
}
static int clr;
static void cl(uint32_t a, uint32_t b, uint32_t c)
{
    (void)b;
    (void)c;
    clr = (int)a;
}
static uint32_t rg(const uint32_t rec[5], int one, int z1, int z2, int z3)
{
    (void)z1;
    (void)z2;
    (void)z3;
    return rec[1] == 8 && one == 1 ? 42 : 0;
}
static uint32_t df, dm;
static void sd(uint32_t id, int m)
{
    df = id;
    dm = (uint32_t)m;
}
static int ret, app, rel;
static void rt(uint32_t h)
{
    ret = (int)h;
}
static void ap(uint32_t o, uint32_t h)
{
    app = (int)(o * 100 + h);
}
static void rl(uint32_t h)
{
    rel = (int)h;
}
static int ga(uint32_t s, int tag, int size, uint8_t *buf, uint32_t *len)
{
    (void)size;
    buf[0] = (uint8_t)(s + (uint32_t)tag);
    *len = 1;
    return 0;
}
static int cc;
static void ccf(uint32_t h)
{
    cc = (int)h;
}
static int ca, cbn;
static void fa(void)
{
    ca++;
}
static void fb(void)
{
    cbn++;
}
static int usedFirst;
static void ak(uint32_t p, int16_t *second, int16_t *first, int v)
{
    (void)p;
    *first = (int16_t)(v + 1);
    *second = 9;
}
static void us(uint32_t p, int first)
{
    (void)p;
    usedFirst = first;
}
int main(void)
{
    RCallIfSet(NULL);
    CHECK(cb == 0);
    RCallIfSet(cbf);
    CHECK(cb == 1);
    RSNode a = {0}, b = {0}, c = {0};
    b.next = &c;
    RSpliceGuard(&a, &b, trf);
    CHECK(tr == 1);
    RSpliceGuard(&a, &a, trf);
    b.next = &a;
    RSpliceGuard(&a, &b, trf);
    CHECK(tr == 1);
    RUnregisterAll(7, 0, 0, fnd, un);
    CHECK(ni == 3 && ids[2] == 3);
    CHECK(RRegisterDefault(5, 8, 0, cl, rg, sd) == 42 && clr == 5 && df == 42 && dm == 7);
    df = 0;
    CHECK(RRegisterDefault(5, 9, 0, cl, rg, sd) == 0 && df == 0);
    uint8_t obj[0x100] = {0}, own[0x100] = {0};
    uint32_t w = 9;
    memcpy(own + 0x50, &w, 4);
    w = 3;
    memcpy(obj + 0x1c, &w, 4);
    w = 77;
    memcpy(obj + 0x14, &w, 4);
    RSwapRetained(obj, own, 0x50, 0x1c, rt, ap, rl);
    CHECK(ret == 9 && app == 7703 && rel == 3);
    uint32_t st;
    memcpy(&st, obj + 0x1c, 4);
    CHECK(st == 9);
    ret = 0;
    RSwapRetained(obj, own, 0x50, 0x1c, rt, ap, rl);
    CHECK(ret == 0);
    CHECK(RGetByteAttr(0, 0x102, ga) == 0 && RGetByteAttr(5, 0x100, ga) == (uint8_t)(5 + 0x100));
    memset(obj, 0, sizeof obj);
    w = 4;
    memcpy(obj + 0x34, &w, 4);
    int16_t one = 1;
    memcpy(obj + 0x38, &one, 2);
    memcpy(obj + 0xc, &one, 2);
    RClearPairIf(obj, 0xc, 0, 1, ccf);
    CHECK(cc == 4 && obj[0xc] == 0 && obj[0xe] == 1);
    cc = 0;
    memcpy(obj + 0xc, &one, 2);
    memset(obj + 0xe, 0, 2);
    RClearPairIf(obj, 0xe, 0, 0, ccf);
    CHECK(cc == 0);
    RChooseByShort(1, fa, fb);
    RChooseByShort(0, fa, fb);
    CHECK(ca == 1 && cbn == 1);
    RTwoOutThenUse(1, 4, ak, us);
    CHECK(usedFirst == 5);
    if (!fails) printf("rleaf38 ok\n");
    return fails != 0;
}
