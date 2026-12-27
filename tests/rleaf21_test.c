#include "../src/Engine/RLeaf21.h"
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
static int H, S, V;
static int lastH, lastS, lastV;
static void t2h(uint8_t r, uint8_t g, uint8_t b, int16_t *h, int16_t *s, int16_t *v)
{
    (void)r;
    (void)g;
    (void)b;
    *h = (int16_t)H;
    *s = (int16_t)S;
    *v = (int16_t)V;
}
static void h2r(int h, int s, int v, uint8_t *r, uint8_t *g, uint8_t *b)
{
    lastH = h;
    lastS = s;
    lastV = v;
    *r = 1;
    *g = 2;
    *b = 3;
}
static int16_t rd(uint8_t *o, int off)
{
    int16_t v;
    memcpy(&v, o + off, 2);
    return v;
}
static int nrel;
static uint32_t rels[4];
static void rel(uint32_t h)
{
    rels[nrel++] = h;
}
static int tr(void *cb, void *a, void *b)
{
    (void)cb;
    return a == b;
}
static short tst(uint32_t h)
{
    return h == 9;
}
static int refills;
static void rf(RDequeCursor *c)
{
    refills++;
    c->cur++;
}
static int released;
static void rl(void *p)
{
    (void)p;
    released++;
}
static int made;
static void *mk(void)
{
    static int x;
    made++;
    return &x;
}
static void ca(uint32_t h)
{
    (void)h;
    nrel += 100;
}
static void cb(uint32_t h)
{
    (void)h;
    nrel += 10;
}
static short bs(uint8_t *o)
{
    (void)o;
    return 5;
}
static uint32_t rt(uint32_t s)
{
    return s + 1;
}
static int ttl;
static void tt(void)
{
    ttl++;
}
static uint32_t ts;
static void st(uint8_t *o, uint32_t s)
{
    (void)o;
    ts = s;
}
int main(void)
{
    _Alignas(8) uint8_t o[0x300];
    memset(o, 0, sizeof o);
    H = 10;
    S = 20;
    V = 30;
    o[0x110] = 1;
    RPickerHueShiftA(o, t2h, h2r);
    CHECK(lastH == (int16_t)(0xfed4 + 0x14a + 10) % 0x168 && o[0x113] == 1 && o[0x115] == 3);
    uint8_t one = 1;
    (void)one;
    int16_t nz = 1;
    memcpy(o + 0x17c, &nz, 2);
    RPickerHueShiftA(o, t2h, h2r);
    CHECK(lastH == (0x14a + 10) % 0x168 && rd(o, 0x25c) == 0x14a + 10);
    H = 300;
    RPickerHueShiftB(o, t2h, h2r);
    CHECK(lastH == (300 + 0xb4) % 0x168 && lastS == 20 && lastV == 30);
    H = 200;
    RPickerComplement(o, t2h, h2r);
    CHECK(lastH == 200 - 0xb4 && rd(o, 0x1fc) == 200 + 0xb4 && o[0x1f4] == 1);
    H = 10;
    RPickerComplement(o, t2h, h2r);
    CHECK(lastH == 10 + 0xb4);
    memcpy(o + 0x1ca, &nz, 2);
    RPickerComplement(o, t2h, h2r);
    CHECK(o[0x1f4] == 0xfe && o[0x1f6] == 0xfc);
    memset(o + 0x1ca, 0, 2);
    V = 100;
    RPickerQuantiseValue(o, t2h, h2r);
    CHECK(lastV == ((100 + 0x40) & 0xffc0));
    V = 250;
    RPickerQuantiseValue(o, t2h, h2r);
    CHECK(lastV == 0xff);
    memcpy(o + 0x1ca, &nz, 2);
    V = 33;
    RPickerQuantiseValue(o, t2h, h2r);
    CHECK(lastV == ((33 + 0x10) & 0xfff0));
    V = 5;
    RPickerSkinTone(o, t2h, h2r);
    CHECK(lastH == 0x1b && lastS == 0x7f && lastV == 0x15);
    V = 0xf0;
    RPickerSkinTone(o, t2h, h2r);
    CHECK(lastV == 0xf0);
    V = 40;
    RPickerFoldValue(o, t2h, h2r);
    CHECK(lastV == 80);
    V = 0xe0;
    RPickerFoldValue(o, t2h, h2r);
    CHECK(lastV == 62);
    V = 40;
    RPickerFoldValueB(o, t2h, h2r);
    CHECK(lastV == 80 && rd(o, 0x260) == 80);
    o[0x1f4] = 0;
    o[0x1f5] = 0xff;
    o[0x1f6] = 0x0f;
    memset(o + 0x1ca, 0, 2);
    RPickerInvertOpposite(o, t2h, h2r);
    CHECK(o[0x1f4] == 0xff && o[0x1f5] == 0 && o[0x1f6] == 0xf0);
    uint32_t hs[3] = {5, 0, 7};
    memcpy(o + 0x14, &hs[0], 4);
    memcpy(o + 0x24, &hs[2], 4);
    nrel = 0;
    RReleaseThreeHandles(o, rel);
    CHECK(nrel == 2 && rels[0] == 5 && rels[1] == 7);
    RTrampoline t = {0, tr};
    RRunTrampoline(&t, NULL);
    CHECK(t.result == -1);
    uint32_t hh = 9;
    memcpy(o + 0x154, &hh, 4);
    CHECK(RHandleTest(o, tst) == 1);
    hh = 3;
    memcpy(o + 0x154, &hh, 4);
    CHECK(RHandleTest(o, tst) == 0);
    hh = 0;
    memcpy(o + 0x154, &hh, 4);
    CHECK(RHandleTest(o, tst) == 0);
    uint32_t arr[4] = {1, 2, 3, 4};
    RDequeCursor c = {arr, arr};
    CHECK(RPrevItem(&c, rf) == 1 && refills == 1);
    c.cur = arr + 2;
    CHECK(RPrevItem(&c, rf) == 2 && refills == 1);
    int a1, a2;
    void *sl = &a1;
    RReplaceOwned(&sl, &a2, rl);
    CHECK(released == 1 && sl == &a2);
    RReplaceOwned(&sl, &a2, rl);
    CHECK(released == 1);
    void *lz = NULL;
    RLazyCreate(&lz, mk);
    RLazyCreate(&lz, mk);
    CHECK(made == 1);
    hh = 9;
    memcpy(o + 0x154, &hh, 4);
    nrel = 0;
    CHECK(RReleaseHandleThenBase(o, tst, ca, cb, bs) == 5 && nrel == 110);
    memcpy(&hh, o + 0x154, 4);
    CHECK(hh == 0);
    uint32_t cur = 4;
    memcpy(o + 0x1c, &cur, 4);
    nrel = 0;
    RSetRetainedTitle(o, 20, rel, rt, tt);
    memcpy(&cur, o + 0x1c, 4);
    CHECK(cur == 21 && ttl == 1 && rels[0] == 4);
    RSetRetainedTitle(o, 0, rel, rt, tt);
    memcpy(&cur, o + 0x1c, 4);
    CHECK(cur == 0 && ttl == 1);
    uint32_t d = 77;
    CHECK(RSetTitleFromTag(o, 0x63667374, &d, st) == 0 && ts == 77);
    CHECK(RSetTitleFromTag(o, 1, &d, st) == -50 && RSetTitleFromTag(o, 0x63667374, NULL, st) == -50);
    if (!fails) printf("rleaf21 ok\n");
    return fails != 0;
}
