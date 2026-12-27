#include "../src/Engine/RLeaf43.h"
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
static uint32_t r32(const uint8_t *o, int off)
{
    uint32_t v;
    memcpy(&v, o + off, 4);
    return v;
}
static void w32(uint8_t *o, int off, uint32_t v)
{
    memcpy(o + off, &v, 4);
}
static int calls;
static void c0(void)
{
    calls++;
}
static int16_t f4(int a, int b, int c, int d)
{
    return (int16_t)(a + b + c + d);
}
static int sv;
static void c1(int v)
{
    sv = v;
}
static uint32_t one(void)
{
    return 1;
}
static uint32_t two(void)
{
    return 2;
}
static uint32_t hh;
static void ap(uint32_t h)
{
    hh = h;
}
static int rel;
static void rl(uint8_t *o, uint32_t h)
{
    (void)o;
    rel += (int)h;
}
static uint32_t pr[2];
static void pa(uint32_t *p)
{
    pr[0] = p[0];
    pr[1] = p[1];
}
static int16_t tmp0, tmp1;
static void sa(uint8_t *r, int16_t *t)
{
    (void)r;
    tmp0 = t[0];
    tmp1 = t[1];
}
static uint32_t g(int v)
{
    return (uint32_t)v + 100;
}
static uint32_t gh(uint32_t h)
{
    return h + 1;
}
static uint32_t fv, sv2;
static void v1(uint32_t v)
{
    fv = v;
}
static void v2(uint32_t v)
{
    sv2 = v;
}
static char lt(uint32_t a, uint32_t k)
{
    return a < k;
}
int main(void)
{
    uint8_t o[0x200];
    memset(o, 0, sizeof o);
    CHECK(RCallIfShort84(o, c0) == 0 && calls == 0);
    o[0x84] = 1;
    RCallIfShort84(o, c0);
    CHECK(calls == 1);
    CHECK(RShortResult4(f4, 0x7fff, 1, 0, 0) == -32768);
    RSetU16At94(o, 0x12345);
    CHECK(o[0x94] == 0x45 && o[0x95] == 0x23);
    RCallWithSeven(c1);
    CHECK(sv == 7);
    uint32_t out[2];
    RFillTwoWords(out, one, two);
    CHECK(out[0] == 1 && out[1] == 2);
    int16_t rect[4] = {0, 0, 4, 5};
    w32(o, 0x14c, 9);
    RSetRectIfNonEmpty(o, rect, ap, c0);
    CHECK(hh == 9 && calls == 2 && memcmp(o + 0x150, rect, 4) == 0 && memcmp(o + 0x154, rect + 2, 4) == 0);
    rect[2] = 0;
    hh = 0;
    RSetRectIfNonEmpty(o, rect, ap, c0);
    CHECK(hh == 0);
    w32(o, 0xe0, 3);
    w32(o, 0xe8, 4);
    RResetPaneState(o, rl);
    CHECK(rel == 7 && r32(o, 0xe0) == 0 && o[0xa8] == 0xff && o[0xa9] == 0xff);
    RCallWithPair(1, 2, pa);
    CHECK(pr[0] == 1 && pr[1] == 2);
    uint32_t sp[2] = {5, 6};
    RCopyPairCall(sp, pa);
    CHECK(pr[0] == 5 && pr[1] == 6);
    uint8_t rec[0x30] = {0};
    int16_t s2[2] = {1, 2};
    RSwapShortsCall(rec, s2, sa);
    CHECK(tmp0 == 2 && tmp1 == 1 && rec[0x1e] == 1);
    calls = 0;
    hh = 0;
    w32(o, 0x34, 6);
    RTwoCallsIf34(o, ap, c0);
    CHECK(hh == 6 && calls == 1);
    hh = 0;
    w32(o, 8, 0x3e83);
    o[0x20] = 5;
    RIfMessage3e83(o, g, ap);
    CHECK(hh == 105);
    w32(o, 0x11c, 8);
    RReleaseWord11c(o, gh, v1, v2);
    CHECK(fv == 9 && sv2 == 9 && r32(o, 0x11c) == 0);
    hh = 0;
    w32(o, 0xcc, 3);
    RNotifyOwnerCc(o, ap);
    CHECK(hh == 3);
    uint8_t arr[0x18 * 4] = {0};
    for (int i = 0; i < 4; i++)
        w32(arr, i * 0x18 + 4, (uint32_t)(i * 10));
    CHECK(RLowerBound24(arr, arr + sizeof arr, 15, lt) == arr + 0x30);
    CHECK(RLowerBound24(arr, arr + sizeof arr, 100, lt) == arr + sizeof arr);
    uint32_t pt[2] = {7, 8};
    w32(o, 0x44, 11);
    sv = 0;
    hh = 0;
    RSetPointRun(o, pt, c1, ap);
    CHECK(r32(o, 0x4a) == 7 && r32(o, 0x4e) == 8 && sv == -1 && hh == 11);
    for (int i = 0; i < 4; i++)
        w32(arr, i * 0x18, 50 + (uint32_t)i);
    calls = 0;
    CHECK(RStride24WordAt(arr, arr + sizeof arr, 2, c0) == 52 && RStride24WordAt(arr, arr + sizeof arr, 4, c0) == 0 &&
          calls == 2);
    if (!fails) printf("rleaf43 ok\n");
    return fails != 0;
}
