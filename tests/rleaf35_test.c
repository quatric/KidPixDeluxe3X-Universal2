#include "../src/Engine/RLeaf35.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
static int vt;
static int bs;
static void bse(void)
{
    bs++;
}
static const void *seenTag;
static int erased;
static void er(uint8_t **e, uint8_t **b, const void *t)
{
    erased = (int)(*e - *b);
    seenTag = t;
}
static uint8_t rec[12];
static void *postObj;
static int16_t gv(void *o)
{
    (void)o;
    return 9;
}
static void ps(void *o, const uint8_t r[12])
{
    postObj = o;
    memcpy(rec, r, 12);
}
static int nleft;
static char nx(uint8_t **f, uint8_t **l)
{
    (void)l;
    (void)f;
    return nleft-- > 0;
}
static int ins;
static void ig(RVec3 *v, uint8_t *p, const uint32_t *i)
{
    (void)v;
    (void)p;
    (void)i;
    ins++;
}
static int sa, sb, sc;
static void fa(uint8_t *s, RVecSE *v)
{
    (void)s;
    (void)v;
    sa++;
}
static void fb(uint8_t *s)
{
    (void)s;
    sb++;
}
static void fc(RVecSE *v)
{
    (void)v;
    sc++;
}
static uint8_t pool[256];
static int freed;
static uint8_t *rel(RVec3 *v, size_t n, uint8_t *b, uint8_t *e)
{
    (void)v;
    (void)n;
    memcpy(pool, b, (size_t)(e - b));
    return pool;
}
static void fr(uint8_t *b)
{
    (void)b;
    freed++;
}
static int rm, df, ff;
static void rmf(void *m)
{
    (void)m;
    rm++;
}
static void dfb(void *o)
{
    (void)o;
    df++;
}
static void ffo(void *o)
{
    (void)o;
    ff++;
}
int main(void)
{
    void *slot = NULL;
    RSetVtableThunk(&slot, &vt);
    CHECK(slot == &vt);
    slot = NULL;
    RSetVtableThen(&slot, &vt, bse);
    CHECK(slot == &vt && bs == 1);
    uint8_t buf[32] = {0};
    RVecSE v = {buf, buf + 12};
    int tg = 0;
    RVecEraseAll(&v, er, &tg);
    CHECK(erased == 12 && seenTag == &tg && v.end == v.begin);
    int o;
    RPostCommandRec(&o, 0x22, gv, ps);
    uint32_t c;
    int16_t s;
    memcpy(&c, rec, 4);
    memcpy(&s, rec + 4, 2);
    CHECK(postObj == &o && c == 0x22 && s == 9 && rec[8] == 0 && rec[11] == 0);
    nleft = 3;
    CHECK(RSkipRangeBy(buf, buf + 24, 8, nx) == buf + 24);
    nleft = 0;
    CHECK(RSkipRangeBy(buf, buf + 24, 8, nx) == buf);
    uint8_t vb[16] = {0};
    RVec3 v3 = {vb, vb + 4, vb + 8};
    uint32_t it = 0x01020304;
    CHECK(RInsertAt4(&v3, vb + 4, &it, ig) == vb + 4 && v3.end == vb + 8 && vb[4] == 4 && ins == 0);
    CHECK(RInsertAt4(&v3, vb + 4, &it, ig) == vb + 4 && ins == 1);
    v3.end = vb + 4;
    v3.cap = vb + 4;
    RInsertAt4(&v3, vb + 4, &it, ig);
    CHECK(ins == 2);
    RVecSE w = {buf, buf + 16};
    RWalkAndFinish(&w, 8, fa, fb, fc);
    CHECK(sa == 1 && sb == 1 && sc == 1);
    uint8_t *own = malloc(8);
    memset(own, 7, 8);
    RVec3 r = {own, own + 8, own + 8};
    CHECK(RVectorReserveWith(&r, 4, 4, 0x3fffffff, rel, fr) == 0 && freed == 1 && r.begin == pool &&
          r.end == pool + 8 && r.cap == pool + 16 && pool[0] == 7);
    CHECK(RVectorReserveWith(&r, 3, 4, 0x3fffffff, rel, fr) == 0 && freed == 1);
    CHECK(RVectorReserveWith(&r, 0x40000000, 4, 0x3fffffff, rel, fr) == -1);
    free(own);
    void *mem = &o;
    RDestroyOwned(&o, &mem, rmf, dfb, ffo);
    CHECK(rm == 1 && df == 1 && ff == 1);
    mem = NULL;
    RDestroyOwned(&o, &mem, rmf, dfb, ffo);
    CHECK(rm == 1 && ff == 2);
    if (!fails) printf("rleaf35 ok\n");
    return fails != 0;
}
