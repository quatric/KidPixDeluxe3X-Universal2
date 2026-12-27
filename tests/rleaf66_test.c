#include "../src/Engine/RLeaf66.h"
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
static int16_t tres;
static int16_t tst(uint32_t i, int16_t id)
{
    (void)i;
    (void)id;
    return tres;
}
static uint32_t dold, anew;
static int dn, an;
static void det(uint32_t o, uint8_t *b)
{
    (void)b;
    dold = o;
    dn++;
}
static void att(uint32_t n, uint8_t *b, int a)
{
    (void)b;
    anew = n;
    an += a;
}
static int tv;
static int tsf(const char *s)
{
    (void)s;
    return tv;
}
static int16_t pr[2];
static int pi;
static int16_t probe(const uint8_t *f)
{
    (void)f;
    return pr[pi++ & 1];
}
static int cn;
static void c0(void)
{
    cn++;
}
static uint32_t ga, gb, gc, gd;
static void c4(uint32_t a, int b, int c, int d)
{
    ga = a;
    gb = (uint32_t)b;
    gc = (uint32_t)c;
    gd = (uint32_t)d;
}
static void c3(uint32_t a, uint32_t b, uint32_t c)
{
    ga = a;
    gb = b;
    gc = c;
}
static int16_t cs(uint32_t i, uint8_t *f)
{
    (void)f;
    return (int16_t)(i + 1);
}
static void cl(uint32_t a, int b, uint32_t *p)
{
    ga = a;
    gb = (uint32_t)b;
    gc = *p;
    *p = 0;
}
static uint32_t cr(uint32_t a, uint32_t b, int c, int d, int e)
{
    return a + b + (uint32_t)c + (uint32_t)d + (uint32_t)e;
}
static void bs(uint8_t *o)
{
    (void)o;
    cn += 10;
}
int main(void)
{
    uint8_t o[0x1000] = {0};
    int16_t s;
    tres = 0;
    CHECK(RSetIdChecked(o, 3, 0, tst) == 0);
    CHECK(RSetIdChecked(o, 3, 1, tst) == 0);
    memcpy(&s, o + 0x5a, 2);
    CHECK(s == 3);
    CHECK(RSetIdChecked(o, 3, 1, tst) == 0);
    tres = 5;
    CHECK(RSetIdChecked(o, 4, 1, tst) == 5);
    memcpy(&s, o + 0x5a, 2);
    CHECK(s == 0);
    uint32_t w = 9;
    memcpy(o + 0x1b0, &w, 4);
    RSwapOwner(o, 12, det, att);
    CHECK(dold == 9 && anew == 12 && an == 1);
    memcpy(&w, o + 0x1b0, 4);
    CHECK(w == 12);
    RSwapOwner(o, 0, det, att);
    CHECK(dn == 2 && an == 1);
    memcpy(&w, o + 0x1b0, 4);
    CHECK(w == 0);
    char nm[] = "a.b.txt";
    tv = 0;
    CHECK(RStripExtUnless(nm, tsf) == 1 && strcmp(nm, "a.b") == 0);
    char nm2[] = "abc";
    CHECK(RStripExtUnless(nm2, tsf) == 1 && strcmp(nm2, "abc") == 0);
    char nm3[] = "x.y";
    tv = 1;
    CHECK(RStripExtUnless(nm3, tsf) == 0 && strcmp(nm3, "x.y") == 0);
    pr[0] = pr[1] = 0;
    pi = 0;
    CHECK(RAnyActive(o, probe) == 0);
    s = 1;
    memcpy(o + 0x7e, &s, 2);
    pi = 0;
    CHECK(RAnyActive(o, probe) == 1);
    pr[1] = 1;
    pi = 0;
    memset(o + 0x7e, 0, 2);
    CHECK(RAnyActive(o, probe) == 1);
    int16_t k = 1;
    uint8_t item[0xc1] = {0};
    item[0xc0] = 1;
    RCallIfFlagBit(&k, item, c0);
    CHECK(cn == 1);
    k = 2;
    RCallIfFlagBit(&k, item, c0);
    RCallIfFlagBit(&k, NULL, c0);
    CHECK(cn == 1);
    k = 1;
    item[0xc0] = 2;
    RCallIfFlagBit(&k, item, c0);
    CHECK(cn == 1);
    uint32_t v = 77;
    s = 5;
    memcpy(o + 500, &v, 4);
    memcpy(o + 0x554, &s, 2);
    s = 1;
    memcpy(o + 0x230, &s, 2);
    RClearShortAndCall(o, c4);
    memcpy(&s, o + 0x230, 2);
    CHECK(s == 0 && ga == 77 && gb == 5 && gc == 0 && gd == 3);
    uint32_t x = 1, y = 2, z = 3;
    memcpy(o + 0x248, &x, 4);
    memcpy(o + 0x24c, &y, 4);
    memcpy(o + 0x564, &z, 4);
    CHECK(RCallThreeWords(o, c3) == 1 && ga == 1 && gb == 2 && gc == 3);
    RStoreShortResult(o, 9, cs);
    memcpy(&s, o + 0x9ec, 2);
    CHECK(s == 10);
    uint32_t a8 = 4;
    s = 6;
    memcpy(o + 0x8c, &a8, 4);
    memcpy(o + 0x90, &s, 2);
    uint32_t src = 31;
    RCallWithLocalCopy(o, &src, cl);
    CHECK(ga == 4 && gb == 6 && gc == 31 && src == 31);
    RStoreCallResult(o, 1, 2, cr);
    memcpy(&w, o + 0x1a0, 4);
    CHECK(w == 35);
    w = 8;
    memcpy(o + 100, &w, 4);
    RCallWordZeros(o, c4);
    CHECK(ga == 8 && gb == 0 && gd == 0);
    cn = 0;
    w = 55;
    memcpy(o + 0x60, &w, 4);
    RRunThenCopyWord(o, bs);
    memcpy(&w, o + 100, 4);
    CHECK(cn == 10 && w == 55);
    if (!fails) printf("rleaf66 ok\n");
    return fails != 0;
}
