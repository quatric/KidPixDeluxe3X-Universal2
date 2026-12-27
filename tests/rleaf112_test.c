#include "../src/Engine/RLeaf112.h"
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
static uint8_t M[0x10000];
static uint32_t r32(uint32_t a)
{
    uint32_t v;
    memcpy(&v, M + a, 4);
    return v;
}
static int16_t r16(uint32_t a)
{
    int16_t v;
    memcpy(&v, M + a, 2);
    return v;
}
static void w32(uint32_t a, uint32_t v)
{
    memcpy(M + a, &v, 4);
}
static void w16(uint32_t a, int16_t v)
{
    memcpy(M + a, &v, 2);
}
static void w8(uint32_t a, uint8_t v)
{
    M[a] = v;
}
static const RGuest70 G = {r32, r16, w32, w16, w8};
static void wd(uint32_t a, double d)
{
    memcpy(M + a, &d, 8);
}
static double rdd(uint32_t a)
{
    double d;
    memcpy(&d, M + a, 8);
    return d;
}
static void wf(uint32_t a, float f)
{
    memcpy(M + a, &f, 4);
}
static float rf(uint32_t a)
{
    float f;
    memcpy(&f, M + a, 4);
    return f;
}
static float gf(uint32_t a)
{
    return 2.0f;
}
static float vf(uint32_t s, uint32_t sl)
{
    return sl == 0x98 ? 1.0f : 2.0f;
}
static float g1(uint32_t a)
{
    return 1.0f;
}
static float g2(uint32_t a)
{
    return 2.0f;
}
static float g3(uint32_t a)
{
    return 3.0f;
}
static float g4(uint32_t a)
{
    return 4.0f;
}
static float g5(uint32_t a)
{
    return 5.0f;
}
static uint32_t S[5][2], sn;
static uint32_t st(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    S[sn][0] = a;
    S[sn][1] = b;
    sn++;
    return 0;
}
static uint32_t chk(uint32_t a, uint32_t b)
{
    return 0;
}
static uint32_t same(uint32_t a, uint32_t b)
{
    return 1;
}
int main(void)
{
    CHECK(RCountdownStep(&G, 0x100, 0x00, 1, gf, vf) == 0 && M[0x200] == 1);
    CHECK(RCountdownStep(&G, 0x100, 0x10, 1, gf, vf) == 0 && r32(0x1fc) == 5 && M[0x200] == 0);
    CHECK(RCountdownStep(&G, 0x100, 0x10, 10, gf, vf) == 0 && (int32_t)r32(0x1fc) == -5);
    CHECK(RCountdownStep(&G, 0x100, 0x10, 1, gf, vf) == 1);
    w32(0x300 + 0x3c, 0x400);
    w32(0x400, 0x500);
    w32(0x500 - 0xc, 0x20);
    wd(0x400 + 0x20 + 100, 4.0);
    wd(0x400 + 0x20 + 0x3c, 2.0);
    wf(0x300 + 0x48, 0.0f);
    wf(0x300 + 0x4c, 0.5f);
    RFloatCall111 get[5] = {g1, g2, g3, g4, g5};
    RCall8 set[5] = {st, st, st, st, st};
    sn = 0;
    RResyncRatios(&G, 0x300, get, set);
    CHECK(sn == 5 && rf(0x348) == 2.0f && rf(0x34c) == 0.5f);
    float f;
    memcpy(&f, &S[0][1], 4);
    CHECK(f == 1.0f * 0.5f * 2.0f);
    memcpy(&f, &S[4][1], 4);
    CHECK(f == 5.0f * 0.5f * 2.0f);
    sn = 0;
    RResyncRatios(&G, 0x300, get, set);
    CHECK(sn == 0);
    for (int i = 0; i < 10; i++) {
        w32(0x800 + 4 * i, i + 1);
        w32(0x900 + 4 * i, 100 + i);
    }
    wd(0x800, 8.0);
    wd(0x900, 2.0);
    RInitRateRecord(&G, 0xa00, 0xbeef, 0x800, 0x900, chk, same);
    CHECK(r32(0xa00) == 0xbeef && r32(0xa44 + 16) == 5 && r32(0xa6c + 36) == 109 && M[0xa94] == 1 &&
          rdd(0xa98) == 4.0 && rdd(0xaa0) == 0.25 && M[0xabc] == 1 && r32(0xac4) == 0x7f && M[0xad0] == 1);
    int32_t pts[6] = {0, 0, 100, 200, 200, 0};
    for (int i = 0; i < 6; i++)
        w32(0xc00 + 4 * i, (uint32_t)pts[i]);
    RSampleBezier(&G, 0xc00, 0xd00, 3);
    CHECK((int32_t)r32(0xd00) == 0 && (int32_t)r32(0xd04) == 0 && (int32_t)r32(0xd08) == 100 &&
          (int32_t)r32(0xd0c) == 100 && (int32_t)r32(0xd10) == 200 && (int32_t)r32(0xd14) == 0);
    printf(fails ? "FAILED %d\n" : "OK\n", fails);
    return fails != 0;
}
