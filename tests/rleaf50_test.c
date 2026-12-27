#include "../src/Engine/RLeaf50.h"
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
static int32_t a1(void)
{
    return 1;
}
static int32_t b1(void)
{
    return 20;
}
static int32_t c1(void)
{
    return 300;
}
static int tn;
static uint32_t tpos[2] = {10, 14};
static int tl(uint32_t *p)
{
    *p = tpos[tn++ & 1];
    return 0;
}
static int rdok;
static int rd(void)
{
    return rdok;
}
static uint32_t sk;
static int skr;
static int sek(uint32_t p)
{
    sk = p;
    return skr;
}
static int calls;
static void c0(void)
{
    calls++;
}
static int vv = 1;
static int vf(void)
{
    return vv;
}
static char t1(void)
{
    return 1;
}
static char f1(void)
{
    return 0;
}
static uint32_t nh;
static void nt(uint32_t h)
{
    nh = h;
}
static uint32_t cnt(void)
{
    return 3;
}
static uint8_t items[3][0x40];
static const uint8_t *it(uint32_t i)
{
    return i == 0 ? NULL : items[i];
}
int main(void)
{
    CHECK(RSumOfThree(a1, b1, c1) == 321);
    CHECK(RReadAndSeekBack(4, tl, rd, sek) == 0 && sk == 14);
    tn = 0;
    skr = 1;
    CHECK(RReadAndSeekBack(4, tl, rd, sek) == 2);
    tn = 0;
    CHECK(RReadAndSeekBack(3, tl, rd, sek) == 2);
    tn = 0;
    rdok = 1;
    CHECK(RReadAndSeekBack(4, tl, rd, sek) == 2);
    uint8_t o[0x130] = {0};
    RClearFlagDAfter(o, c0);
    CHECK(calls == 0);
    o[0xd] = 1;
    RClearFlagDAfter(o, c0);
    CHECK(calls == 1 && o[0xd] == 0);
    CHECK(RGuardedDispatch(o, o, o, o, c0) == (int32_t)0xffffffd9);
    o[0x11c] = 1;
    CHECK(RGuardedDispatch(o, o, o, o, c0) == 0 && calls == 2);
    CHECK(RGuardedDispatch(o, NULL, o, o, c0) == (int32_t)0xffffffd9);
    w32(o, 0xc, 100);
    w32(o, 0x1c, 90);
    CHECK(RWrapOffset(o, 5, 20.0, vf) == 5);
    vv = 0;
    CHECK(RWrapOffset(o, 5, 20.0, vf) == 0);
    vv = 1;
    CHECK(RWrapOffset(o, 50, 20.0, vf) == 90);
    CHECK(RAllThree(t1, t1, t1) == 1 && RAllThree(t1, f1, t1) == 0);
    RSyncCallMark(o, c0, c0);
    CHECK(o[0x20] == 1 && calls == 4);
    w32(o, 0xa8, 7);
    CHECK(RFlagNotifyFinish(o, nt, c0) == 0 && nh == 7 && o[0xbc] == 1);
    CHECK(RAnyItemHasWord30(cnt, it) == 0);
    w32(items[2], 0x30, 1);
    CHECK(RAnyItemHasWord30(cnt, it) == 1);
    if (!fails) printf("rleaf50 ok\n");
    return fails != 0;
}
