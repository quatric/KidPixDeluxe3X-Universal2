#include "../src/Engine/RLeaf54.h"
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
static uint32_t seen[4];
static int ns;
static void fn(uint32_t h, int v)
{
    seen[ns++] = h + (uint32_t)v;
}
static int order;
static void ini(void *t)
{
    (void)t;
    order = order * 10 + 1;
}
static int use(void *t)
{
    (void)t;
    order = order * 10 + 2;
    return 7;
}
static void fin(void *t)
{
    (void)t;
    order = order * 10 + 3;
}
static int calls;
static void c0(void)
{
    calls++;
}
static void co(void *o)
{
    (void)o;
    calls++;
}
static uint32_t fa, fb;
static void f1(uint32_t a)
{
    fa = a;
}
static void f2(uint32_t b)
{
    fb = b;
}
static uint32_t rel;
static void rl(uint32_t h)
{
    rel = h;
}
static void fo(uint8_t *o)
{
    (void)o;
    calls++;
}
static uint32_t fk(uint32_t p, uint32_t q)
{
    return p + q;
}
static uint32_t gotv;
static void sk(uint32_t p, uint32_t v)
{
    gotv = p * 100 + v;
}
static void z(int v)
{
    (void)v;
    calls++;
}
static int nz(void)
{
    return 1;
}
static uint32_t g1(void)
{
    return 5;
}
static uint32_t s3(uint32_t v, uint32_t a, uint32_t b)
{
    return v + a + b;
}
static uint32_t oa, ob;
static int oz;
static void s4(uint32_t g, uint32_t a, uint32_t b, int zz)
{
    oa = g;
    ob = a + b;
    oz = zz;
}
static uint32_t mk(int v)
{
    return (uint32_t)v + 1;
}
int main(void)
{
    uint8_t o[0x300];
    memset(o, 0, sizeof o);
    w32(o, 0x1f8, 100);
    o[0x22e] = 1;
    RClearTwoAt1f8(o, fn);
    CHECK(seen[0] == 100 + 0xb8 && seen[1] == 100 && o[0x22e] == 0);
    int t;
    CHECK(RWithTemp54(&t, ini, use, fin) == 7 && order == 123);
    CHECK(RTwoCallsReturnOne(c0, c0) == 1 && calls == 2);
    CHECK(RTwoCallsReturnObj(&t, co, co) == &t && calls == 4);
    RFirstThenSecond(1, 2, f1, f2);
    CHECK(fa == 1 && fb == 2);
    w32(o, 0x128, 9);
    RReleaseClearAt128(o, fo, rl);
    CHECK(rel == 9 && r32(o, 0x128) == 0);
    uint32_t src[10], dst[10] = {0};
    for (int i = 0; i < 10; i++)
        src[i] = (uint32_t)i;
    RCopyTenAfter(src, dst, c0, c0);
    CHECK(dst[9] == 9);
    RComposeKeepFirst(3, 4, fk, sk);
    CHECK(gotv == 307);
    calls = 0;
    CHECK(RErrIfSecond(z, nz) == 0x2a37 && calls == 1);
    CHECK(RComposeTwoArgs(1, 2, g1, s3) == 8);
    float fl[4];
    RColorBytesToFloats(0xff000080u, fl);
    CHECK(fl[0] > 0.50f && fl[0] < 0.51f && fl[1] == 0.0f && fl[3] == 1.0f);
    RCallOnGot(1, 2, g1, s4);
    CHECK(oa == 5 && ob == 3 && oz == 0);
    o[0xee] = 4;
    RStoreMadeAt110(o, c0, mk);
    CHECK(r32(o, 0x110) == 5);
    if (!fails) printf("rleaf54 ok\n");
    return fails != 0;
}
