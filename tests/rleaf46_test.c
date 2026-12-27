#include "../src/Engine/RLeaf46.h"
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
static uint8_t pool[32];
static void ini(RVec46 *v, size_t n)
{
    (void)n;
    v->begin = pool;
}
static int calls;
static void c0(void)
{
    calls++;
}
static int isz(int a, int b)
{
    return a + b - 3;
}
static int16_t f5(int a, int b, int c, int d, int e)
{
    return (int16_t)(a + b + c + d + e);
}
static uint32_t fb(void)
{
    return 9;
}
static uint32_t rel;
static void rl(uint32_t h)
{
    rel = h;
}
static uint32_t gs(uint32_t h)
{
    return h;
}
static int errv;
static int er(void)
{
    return errv;
}
static uint8_t tgt[0x40];
static int n;
static int stp(uint8_t **o)
{
    n++;
    *o = n < 3 ? tgt : NULL;
    return n < 5 ? 1 : 0;
}
static int stp2(uint8_t **o)
{
    n++;
    *o = tgt;
    tgt[0x34] = n < 3;
    return 1;
}
int main(void)
{
    RVec46 v = {0};
    uint16_t s = 0x1234;
    RVecFill2(&v, 3, &s, ini);
    CHECK(v.end == pool + 6 && pool[4] == 0x34 && pool[5] == 0x12);
    uint8_t o[0x60] = {0};
    w32(o, 0x54, 5);
    CHECK(RAdvanceState(o, c0) == 1 && r32(o, 0x50) == 5 && calls == 1);
    CHECK(RCallIsZero(3, isz) == 1 && RCallIsZero(4, isz) == 0);
    CHECK(RShortResultDup(f5, 1, 2, 3, 4) == 14);
    CHECK(RGuardKey2d(0, 0x2d, fb) == 0 && RGuardKey2d(1, 0x2d, fb) == 9 && RGuardKey2d(0, 1, fb) == 9);
    uint32_t sl = 4;
    RReleaseAndClear(&sl, rl);
    CHECK(rel == 4 && sl == 0);
    rel = 0;
    RReleaseAndClear(&sl, rl);
    CHECK(rel == 0);
    calls = 0;
    RSetFlagOnce(o, 0, c0, c0);
    CHECK(calls == 0 && o[0x34] == 0);
    RSetFlagOnce(o, 1, c0, c0);
    CHECK(calls == 2 && o[0x36] == 1);
    RSetFlagOnce(o, 1, c0, c0);
    CHECK(calls == 3);
    memset(o, 0, sizeof o);
    CHECK(RStatusBit4(o, gs, er) == 0);
    w32(o, 0x34, 0x10);
    CHECK(RStatusBit4(o, gs, er) == 1);
    errv = 1;
    CHECK(RStatusBit4(o, gs, er) == 0);
    uint8_t *out = NULL;
    n = 0;
    CHECK(RStepUntilNoRetry(stp, &out) == 1 && n == 1);
    n = 0;
    CHECK(RStepUntilNoRetry(stp2, &out) == 1 && n == 3);
    if (!fails) printf("rleaf46 ok\n");
    return fails != 0;
}
