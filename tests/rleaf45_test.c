#include "../src/Engine/RLeaf45.h"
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
static void w32(uint8_t *o, int off, uint32_t v)
{
    memcpy(o + off, &v, 4);
}
static uint32_t r32(const uint8_t *o, int off)
{
    uint32_t v;
    memcpy(&v, o + off, 4);
    return v;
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
static void gt(uint32_t i, uint32_t *a, uint32_t *b, uint32_t *c, uint32_t *d)
{
    *a = i;
    *b = i * 2;
    *c = i + 10;
    *d = 7;
}
static uint32_t cl(uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    return a + b + c + d;
}
static uint8_t objw[0x60];
static int steps;
static char pr(void)
{
    return 1;
}
static void st(void)
{
    steps++;
    w32(objw, 0x54, r32(objw, 0x54) + 1);
}
static uint32_t sw[5];
static void sf(uint32_t s, uint32_t b, uint32_t c, uint32_t f, uint32_t d)
{
    sw[0] = s;
    sw[1] = b;
    sw[2] = c;
    sw[3] = f;
    sw[4] = d;
}
static int act;
static void ac(void)
{
    act++;
}
static char no(void)
{
    return 0;
}
static uint32_t cc(const void *o)
{
    (void)o;
    return 5;
}
static uint32_t sec(void)
{
    return 4;
}
static uint32_t got;
static void fst(uint32_t h)
{
    got = h;
}
static uint32_t pp[2];
static void pf(void *o, uint32_t *p)
{
    (void)o;
    pp[0] = p[0];
    pp[1] = p[1];
}
int main(void)
{
    CHECK(RLockedNotEqual(1, 2, lk, unl) == 1 && RLockedNotEqual(2, 2, lk, unl) == 0 && ul == 2);
    uint32_t a = 0, b = 0;
    RFindByPairIndex(5, gt, 13, 7, &a, &b);
    CHECK(a == 3 && b == 6);
    a = 99;
    RFindByPairIndex(5, gt, 99, 7, &a, &b);
    CHECK(a == 99);
    CHECK(RCallOrZero(NULL, cl, 1, 2, 3, 4) == 0 && RCallOrZero(objw, cl, 1, 2, 3, 4) == 10);
    CHECK(RStepUntilWord(objw, 3, pr, st) == 1 && steps == 3);
    uint32_t x = 0, y = 12;
    RPopWordPtr(&x, &y);
    CHECK(x == 12 && y == 8);
    uint8_t o[0x70] = {0};
    w32(o, 0x18, 4);
    CHECK(RWordOrFallback(o) == 4);
    w32(o, 0x1c, 9);
    CHECK(RWordOrFallback(o) == 9);
    CHECK(RNotBothThree(3, 3) == 0 && RNotBothThree(3, 2) == 1);
    uint32_t pr2[2] = {1, 2};
    RCallPairSwapped(pr2, 3, 4, 5, sf);
    CHECK(sw[0] == 2 && sw[3] == 1 && sw[4] == 5);
    w32(o, 0x5c, 0xffffffff);
    RMarkFlag2(o, no, ac);
    CHECK(r32(o, 0x60) == 2 && act == 0);
    memset(o, 0, sizeof o);
    RMarkFlag2(o, no, ac);
    CHECK(r32(o, 0x60) == 0);
    RMarkFlag2(o, pr, ac);
    CHECK(act == 1 && r32(o, 0x60) == 2);
    CHECK(RFoundCallOrZero(NULL, cc) == 0 && RFoundCallOrZero(o, cc) == 5);
    RComposeOffset12(sec, fst);
    CHECK(got == 16);
    RCallWithPairObj(NULL, 8, 9, pf);
    CHECK(pp[0] == 8 && pp[1] == 9);
    if (!fails) printf("rleaf45 ok\n");
    return fails != 0;
}
