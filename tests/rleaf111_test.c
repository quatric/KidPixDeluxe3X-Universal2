#include "../src/Engine/RLeaf111.h"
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
static uint32_t A[16][6], calls, V[8][6], vcalls;
static uint32_t call(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    if (calls < 16) {
        A[calls][0] = a;
        A[calls][1] = b;
    }
    calls++;
    return 0x900;
}
static uint32_t vc(uint32_t s, uint32_t sl, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    if (vcalls < 8) {
        V[vcalls][0] = s;
        V[vcalls][1] = sl;
        V[vcalls][4] = d;
    }
    vcalls++;
    return 0x900;
}
static float vf(uint32_t s, uint32_t sl)
{
    return 4.0f;
}
static float gf(uint32_t a)
{
    return 2.0f;
}
static double gd(uint32_t a)
{
    return 70000.0;
}
static int16_t hook(uint32_t one, double r, uint32_t ctx)
{
    return r > 1.5;
}
static uint32_t lk(uint32_t h, uint32_t c)
{
    return h == 5 ? 0x77 : 0;
}
static double tod(uint32_t s)
{
    return 3.25;
}
static char shown[16];
static void put(uint32_t h, const char *t, unsigned len)
{
    strcpy(shown, t);
}
static float fb(uint32_t w)
{
    float f;
    memcpy(&f, &w, 4);
    return f;
}
int main(void)
{
    wd(0x104, 6.0);
    wd(0x900, 2.0);
    RScaleByRatio(&G, 0x50, 0x100, vc, vf);
    CHECK(vcalls == 2 && V[1][1] == 0x44 && fb(V[1][4]) == 12.0f);
    vcalls = 0;
    RScaleByRatio(&G, 0x50, 0, vc, vf);
    CHECK(vcalls == 0);
    w32(0x200 + 0x3c, 0x300);
    w32(0x300, 0x400);
    w32(0x400 - 0xc, 0x20);
    wd(0x300 + 0x20 + 100, 2.0);
    calls = 0;
    CHECK(RSeekSeconds(&G, 0x200, 4000, gf, call) == 0 && fb(A[0][1]) == 8.0f);
    RSeekSeconds(&G, 0x200, -1, gf, call);
    CHECK(fb(A[1][1]) == 2.0f);
    CHECK(RScaledMillis(&G, 0x200, gf) == 1000);
    wd(0x1000, 1.0);
    wd(0x1008, 0.5);
    w32(0x500 + 0xc, 0);
    w32(0x500, 0x600);
    M[0x600 + 0x54] = 1;
    wd(0x500 + 0x34, 0.0);
    calls = 0;
    uint32_t r = RAdvanceClock(&G, 0x500, 4.0, call, call);
    CHECK(r == 0xffffff80u && rdd(0x53c) == 4.0 * rdd(0x908) + rdd(0x900));
    M[0x600 + 0x54] = 0;
    wd(0x900, 0);
    wd(0x908, 0);
    r = RAdvanceClock(&G, 0x500, 4.0, call, call);
    CHECK(r == 0);
    wd(0x700, 44100.0);
    w32(0x708, 0x6c70636d);
    wd(0x720, 22050.0);
    w32(0x728, 0x6c70636d);
    CHECK(RRatesCompatible(&G, 0x700, 0x720) == 1);
    wd(0x720, 32000.0);
    CHECK(RRatesCompatible(&G, 0x700, 0x720) == 0);
    wd(0x700, 48000.0);
    CHECK(RRatesCompatible(&G, 0x700, 0x720) == 1);
    w32(0x708, 0x1234);
    wd(0x700, 8000.0);
    CHECK(RRatesCompatible(&G, 0x700, 0x720) == 0);
    wd(0x800 + 0x10, 1.0);
    wd(0x800 + 8, 2.0);
    CHECK(RClampedFromPair(&G, 0x800, 0x900, gd) == 70000 && rdd(0x900) == 1.0 && rdd(0x908) == 2.0);
    w32(0x800 + 0x18, 10);
    calls = 0;
    RSetAndCheckLimit(&G, 0x800, 5.0, gd, call);
    CHECK(rdd(0x808) == 5.0 && calls == 1);
    w32(0x800 + 0x18, 80000);
    calls = 0;
    RSetAndCheckLimit(&G, 0x800, 5.0, gd, call);
    CHECK(calls == 0);
    float one = 1.0f;
    memcpy(M + 0xa00, &one, 4);
    w32(0x800 + 0x18, 70000);
    CHECK(RBelowLimit111(&G, 0x800, 0x900, 0xa00, gd) == 0);
    w32(0x800 + 0x18, 70001);
    CHECK(RBelowLimit111(&G, 0x800, 0x900, 0xa00, gd) == 1);
    w32(0xb00 + 0x110, 1);
    w32(0xb00 + 0x114, 9);
    wd(0xb40, 6.0);
    CHECK(RRateHook(&G, 0xb00, 0xb40, 0, gf, hook) == 0xffffdd48 && M[0xc19] == 1);
    wd(0xb40, 1.0);
    CHECK(RRateHook(&G, 0xb00, 0xb40, 4, gf, hook) == 0xffffffd9);
    CHECK(RRateHook(&G, 0xb00, 0xb40, 0, gf, hook) == 0);
    w32(0xc00 + 0x870, 5);
    CHECK(RReadDefaultLevel(&G, 0xc00, lk, tod, call) == 3.25f);
    w32(0xc00 + 0x870, 6);
    CHECK(RReadDefaultLevel(&G, 0xc00, lk, tod, call) == 7.0f);
    w32(0xc00 + 0x870, 0);
    CHECK(RReadDefaultLevel(&G, 0xc00, lk, tod, call) == 7.0f);
    w32(0xd00 + 0x870, 5);
    CHECK(RShowLevel(&G, 0xd00, 2.5f, put) == 2.5f && strcmp(shown, "2.5") == 0);
    RShowLevel(&G, 0xd00, 0.0f, put);
    CHECK(shown[0] == 0);
    printf(fails ? "FAILED %d\n" : "OK\n", fails);
    return fails != 0;
}
