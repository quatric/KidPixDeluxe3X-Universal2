#include "../src/Engine/RLeaf23.h"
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
static int sifts, sidx[8];
static void sf(uint32_t *f, int i, int n, uint32_t v, void *c)
{
    (void)f;
    (void)n;
    (void)c;
    sidx[sifts++] = i;
    (void)v;
}
static int hs, parts;
static void hsort(void)
{
    hs++;
}
static uint32_t *med(uint32_t *a, uint32_t *b, uint32_t *c, void *cm)
{
    (void)a;
    (void)c;
    (void)cm;
    return b;
}
static uint32_t *par(uint32_t *f, uint32_t *l, uint32_t p, void *cm)
{
    (void)l;
    (void)p;
    (void)cm;
    parts++;
    return f + 20;
}
static uint8_t blk[0x400];
static const uint8_t *res(const uint8_t *i)
{
    (void)i;
    return blk;
}
static char mt(uint32_t k, uint32_t w)
{
    return k == w;
}
static int sets;
static void st(uint8_t *i, int w, int v)
{
    (void)i;
    sets += w + v;
}
static int hits[4], nh;
static void act(unsigned i)
{
    hits[nh++] = (int)i;
}
static const char *nm(const uint8_t *i)
{
    return (const char *)i;
}
static int nid[4], nn;
static void nt(int id, int a, int b, int c, int d, int e)
{
    (void)a;
    (void)b;
    (void)c;
    (void)d;
    (void)e;
    nid[nn++] = id;
}
static int bs;
static void base(void)
{
    bs++;
}
static short cs(void)
{
    return 4;
}
static short neg(void)
{
    return -1;
}
static int16_t lk(uint32_t k, int id, int z)
{
    (void)k;
    (void)z;
    return (int16_t)(id * 10);
}
static uint32_t cp;
static void cc(uint32_t *c)
{
    cp = c[0];
}
static short sd(uint32_t h, uint32_t v)
{
    (void)h;
    return v == 5 ? 0 : 1;
}
static int drw;
static void dr(uint32_t h)
{
    (void)h;
    drw++;
}
static uint32_t pc;
static int pid;
static void pst(uint32_t t, int id, const uint32_t *c)
{
    (void)t;
    pid = id;
    pc = *c;
}
static int fw;
static void fwd(uint32_t h, uint16_t k)
{
    (void)h;
    fw = k;
}
static int grows;
static void gr(uint32_t **t, int i)
{
    (void)t;
    (void)i;
    grows++;
}
int main(void)
{
    uint32_t arr[64] = {0};
    RMakeHeapWords(arr, arr + 6, 0, sf);
    CHECK(sifts == 3 && sidx[0] == 2 && sidx[2] == 0);
    sifts = 0;
    RMakeHeapWords(arr, arr + 1, 0, sf);
    CHECK(sifts == 0);
    RIntroLoopWords(arr, arr + 10, 3, 0, med, par, hsort);
    CHECK(parts == 0 && hs == 0);
    RIntroLoopWords(arr, arr + 40, 1, 0, med, par, hsort);
    CHECK(parts == 1 && hs == 2);
    RIntroLoopWords(arr, arr + 40, 0, 0, med, par, hsort);
    CHECK(hs == 3);
    uint32_t f = 0x77;
    memcpy(blk + 0x200, &f, 4);
    uint8_t a1[1], a2[1];
    uint8_t *items[3] = {a1, NULL, a2};
    uint8_t *cache = NULL;
    CHECK(RItemFieldAt(items, items + 3, 0, &cache, res) == 0x77 && cache == a1);
    CHECK(RItemFieldAt(items, items + 3, 1, &cache, res) == 0 && cache == NULL);
    CHECK(RItemFieldAt(items, items + 3, 3, &cache, res) == 0 && RItemFieldAt(items, items + 3, -1, &cache, res) == 0);
    CHECK(RFindItemIndex(items, items + 3, 0x77, &cache, res, mt) == 0 &&
          RFindItemIndex(items, items + 3, 5, &cache, res, mt) == -1 &&
          RFindItemIndex(items, items + 3, 0, &cache, res, mt) == -1);
    uint8_t own[0x700] = {0};
    RSelectItem(own, items, items + 3, 2, st);
    CHECK(sets == 0x2000 + 1 + 0x2002 + 1 && own[0x6f2] == 2);
    sets = 0;
    RSelectItem(own, items, items + 3, 1, st);
    CHECK(sets == 0);
    uint8_t *const nitems[3] = {(uint8_t *)"Abc", NULL, (uint8_t *)"abc"};
    uint8_t *const *bg = nitems, *const *en = nitems + 3;
    RForEachNameMatch(&bg, &en, "ABC", nm, act);
    CHECK(nh == 2 && hits[0] == 0 && hits[1] == 2);
    uint32_t tbl[4] = {0};
    uint32_t *tp = tbl;
    CHECK(RStoreTableWord(&tp, 1, 9, gr) == 1 && tbl[1] == 9 && grows == 1);
    CHECK(RStoreTableWord(&tp, 1, 9, gr) == 0 && RStoreTableWord(&tp, 1, 0, gr) == 0);
    uint8_t o[0x300] = {0};
    RNotifyThenBase(o, nt, base);
    CHECK(nn == 0 && bs == 1);
    int16_t s = 3;
    memcpy(o + 0x22a, &s, 2);
    RNotifyThenBase(o, nt, base);
    CHECK(nid[0] == 5 && bs == 2);
    CHECK(RStoreShortThenCall(o, 8, cs) == 4 && o[0x22a] == 8);
    int16_t b5 = 20;
    memcpy(o + 0x5e, &b5, 2);
    memset(o + 0x22a, 0, 2);
    RSetPaneIds(o, base, lk);
    int16_t r1, r2;
    memcpy(&r1, o + 0x224, 2);
    memcpy(&r2, o + 0x226, 2);
    CHECK(r1 == 23 && r2 == 20);
    s = 4;
    memcpy(o + 0x22a, &s, 2);
    RSetPaneIds(o, base, lk);
    memcpy(&r1, o + 0x224, 2);
    memcpy(&r2, o + 0x226, 2);
    int16_t r3;
    memcpy(&r3, o + 0x228, 2);
    CHECK(r1 == 4 && r2 == 5 && r3 == 60);
    CHECK(RPositiveShort(cs) == 1 && RPositiveShort(neg) == 0);
    uint32_t src = 33;
    RCallWithCopy(&src, cc);
    CHECK(cp == 33);
    uint32_t h = 2;
    memcpy(o + 0x3c, &h, 4);
    RSetDataThenDraw(o, 5, sd, dr);
    CHECK(drw == 1);
    RSetDataThenDraw(o, 6, sd, dr);
    RSetDataThenDraw(o, 0, sd, dr);
    CHECK(drw == 1);
    uint32_t t = 8;
    memcpy(o + 0xb0, &t, 4);
    int16_t id = 6;
    memcpy(o + 0xb4, &id, 2);
    CHECK(RKeyDispatch(o, '\r', pst, fwd) == 1 && pc == 0x574 && pid == 6);
    RKeyDispatch(o, 0x1b, pst, fwd);
    CHECK(pc == 0x573);
    RKeyDispatch(o, 'a', pst, fwd);
    CHECK(fw == 0);
    h = 1;
    memcpy(o + 0xa4, &h, 4);
    RKeyDispatch(o, 'a', pst, fwd);
    CHECK(fw == 'a');
    if (!fails) printf("rleaf23 ok\n");
    return fails != 0;
}
