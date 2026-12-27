#include "../src/Engine/RLeaf64.h"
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
static uint8_t feed[8];
static int fp, fneed, ffail;
static int rd(void *b, int n)
{
    if (ffail && fp >= ffail - 1 && 0) return 1;
    if (fp + n > fneed) return 1;
    memcpy(b, feed + fp, n);
    fp += n;
    return 0;
}
static int nm(uint8_t *d)
{
    d[0] = 'x';
    return 0;
}
static int nmbad(uint8_t *d)
{
    (void)d;
    return 1;
}
static int cl(uint8_t *o, int32_t *n)
{
    (void)o;
    *n = *n + 1;
    return -0x27;
}
static uint8_t recbuf[0x20];
static const uint8_t *rdp(uint32_t a)
{
    (void)a;
    return recbuf;
}
static int mk;
static uint32_t make(uint8_t *o, float a, float b)
{
    (void)o;
    (void)a;
    (void)b;
    mk++;
    return 99;
}
static int cr;
static int call(uint8_t *o, uint32_t at, uint32_t a, uint32_t b)
{
    (void)o;
    (void)a;
    (void)b;
    cr = (int)at;
    return 0;
}
static int cnt(void)
{
    return 3;
}
static int sn;
static void st(const uint8_t *o, int i)
{
    (void)o;
    sn += i + 1;
}
static int tz(const int32_t *p)
{
    (void)p;
    return 0;
}
static int ra, rb;
static void rA(uint8_t *f)
{
    (void)f;
    ra++;
}
static void rB(uint32_t a, uint32_t b)
{
    rb = (int)(a + b);
}
int main(void)
{
    uint16_t out = 0;
    feed[0] = 7;
    fneed = 1;
    fp = 0;
    CHECK(RReadVarCount64(&out, rd) == 0 && out == 7);
    feed[0] = 0xff;
    feed[1] = 0x34;
    feed[2] = 0x12;
    fneed = 3;
    fp = 0;
    CHECK(RReadVarCount64(&out, rd) == 0 && out == 0x1234);
    fneed = 1;
    fp = 0;
    CHECK(RReadVarCount64(&out, rd) == 5);
    fneed = 0;
    fp = 0;
    CHECK(RReadVarCount64(&out, rd) == 2);
    uint8_t rec[16] = {0};
    uint32_t ctr = 4;
    feed[0] = 0x55;
    feed[1] = 0;
    fneed = 2;
    fp = 0;
    CHECK(RReadIdAndName(rec, &ctr, rd, nm) == 0 && ctr == 5 && rec[6] == 'x' && rec[4] == 0x55);
    uint32_t id;
    memcpy(&id, rec, 4);
    CHECK(id == 5);
    fp = 0;
    CHECK(RReadIdAndName(rec, &ctr, rd, nmbad) == 2 && ctr == 5);
    uint8_t o[0x300] = {0};
    int32_t len = 4;
    CHECK(RAccumulateLen(o, &len, cl) == 0 && len == 5);
    uint32_t w;
    memcpy(&w, o + 0x108, 4);
    CHECK(w == 5 && o[0x10c] == 1);
    o[0x10c] = 0;
    int32_t l2 = 1;
    RAccumulateLen(o, &l2, cl);
    CHECK(o[0x10c] == 1);
    uint32_t h = 1;
    memset(o, 0, 0x60);
    memcpy(o + 0x20, &h, 4);
    float f = 1.5f, g = 2.5f;
    memcpy(recbuf + 0x10, &f, 4);
    memcpy(recbuf + 0x14, &g, 4);
    RCachedFloatPair(o, 1.5f, 2.5f, rdp, make);
    CHECK(mk == 0);
    RCachedFloatPair(o, 1.5f, 3.f, rdp, make);
    CHECK(mk == 1);
    memcpy(&w, o + 0x20, 4);
    CHECK(w == 99);
    recbuf[0x18] = 1;
    memcpy(o + 0x20, &h, 4);
    RCachedFloatPair(o, 1.5f, 2.5f, rdp, make);
    CHECK(mk == 2);
    uint32_t lim = 10, at = 4, sz = 3;
    memset(o, 0, 0x60);
    memcpy(o + 8, &lim, 4);
    memcpy(o + 0x4c, &at, 4);
    memcpy(o + 0x10, &sz, 4);
    CHECK(RStepWhenInRange(o, 0, 0, call) == 0 && cr == 4);
    memcpy(&w, o + 0x4c, 4);
    CHECK(w == 7);
    at = 11;
    memcpy(o + 0x4c, &at, 4);
    CHECK(RStepWhenInRange(o, 0, 0, call) == 1 && cr == 4);
    memset(o, 0, 0x80);
    CHECK(RStepEach(o, cnt, st) == 0 && sn == 6);
    w = 1;
    memcpy(o + 0x78, &w, 4);
    CHECK(RStepEach(o, cnt, st) == 1);
    int32_t p = 5;
    w = 5;
    memcpy(o + 4, &w, 4);
    CHECK(REndAndNotTest(o, &p, tz) == 1);
    p = 6;
    CHECK(REndAndNotTest(o, &p, tz) == 0);
    memset(o, 0, 0x90);
    w = 1;
    memcpy(o + 0x7c, &w, 4);
    memcpy(o + 0x80, &w, 4);
    w = 6;
    memcpy(o + 0x84, &w, 4);
    RClearTwoFields(o, rA, rB);
    memcpy(&w, o + 0x7c, 4);
    CHECK(w == 0 && ra == 1 && rb == 7);
    memcpy(&w, o + 0x80, 4);
    CHECK(w == 0);
    if (!fails) printf("rleaf64 ok\n");
    return fails != 0;
}
