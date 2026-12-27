#include "../src/Engine/RLeaf107.h"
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
static uint8_t M[0x8000];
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
static uint32_t A[8], calls, vcalls, V[8][6], ret = 0x1234;
static uint32_t call(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    if (calls < 8) {
        A[0] = a;
        A[1] = b;
        A[2] = c;
        A[3] = d;
    }
    calls++;
    return ret;
}
static uint32_t vc(uint32_t s, uint32_t sl, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    if (vcalls < 8) {
        V[vcalls][0] = s;
        V[vcalls][1] = sl;
        V[vcalls][2] = a;
        V[vcalls][3] = b;
    }
    vcalls++;
    return 0x77;
}
static uint32_t ufn(uint32_t p, uint32_t a, uint32_t b, uint32_t c)
{
    return 1;
}
static uint64_t gr(uint32_t a, uint32_t b)
{
    return 0x0000000200000001ull;
}
#define RESET                                                                                                          \
    do {                                                                                                               \
        calls = vcalls = 0;                                                                                            \
    } while (0)
int main(void)
{
    w32(0x100, 0x200);
    w32(0x104, 0x210);
    w32(0x200, 5);
    w32(0x204, 55);
    w32(0x210, 6);
    w32(0x214, 66);
    for (int i = 2; i < 8; i++) {
        w32(0x100 + 4 * i, 0x300 + 8 * i);
        w32(0x300 + 8 * i, 100 + i);
    }
    uint32_t k, v;
    RFindKeyedPair(&G, 0x100, 6, &k, &v);
    CHECK(k == 6 && v == 66);
    RFindKeyedPair(&G, 0x100, 9999, &k, &v);
    CHECK(k == 0 && v == 0);
    wf(0x400 + 8, 1.5f);
    wf(0x400 + 0x10, 1.5f);
    wf(0x400 + 0xc, 2.0f);
    wf(0x400 + 0x14, 2.0f);
    w32(0x400 + 4, 0x9);
    RESET;
    RSyncFlagFromFloats(&G, 0x400, 0x500, vc);
    CHECK(M[0x418] == 1 && vcalls == 1 && V[0][0] == 0x500 && V[0][1] == 0xc && V[0][2] == 9);
    wf(0x400 + 0x14, 3.0f);
    RESET;
    RSyncFlagFromFloats(&G, 0x400, 0x500, vc);
    CHECK(M[0x418] == 0 && vcalls == 0);
    wf(0x400 + 0x10, 7.0f);
    RESET;
    RSyncFlagFromFloats(&G, 0x400, 0x500, vc);
    CHECK(M[0x418] == 0 && vcalls == 0);
    w32(0x600 + 0xc, 0x640);
    wf(0x640, 1.0f);
    wf(0x644, 2.0f);
    wf(0x680, 1.0f);
    wf(0x684, 2.0f);
    RESET;
    RStorePointIfChanged(&G, 0x600, 0x680, call);
    CHECK(calls == 0);
    wf(0x684, 3.0f);
    RStorePointIfChanged(&G, 0x600, 0x680, call);
    CHECK(calls == 1 && rf(0x644) == 3.0f && A[0] == 0x600);
    w32(0x700 + 0xc, 1);
    wf(0x700 + 8, 2.0f);
    w32(0x800 + 0xc + 0xc, 0x1000);
    w32(0x900 + 0xc + 0xc, 0x1100);
    for (int i = 0; i < 6; i++)
        wf(0x1000 + 4 * i, 1.0f + i);
    RScaleFloatRun(&G, 0x700, 0x800, 0x900, 5, 2);
    CHECK(rf(0x1100 + 8) == 6.0f && rf(0x1100 + 16) == 10.0f && rf(0x1100) == 0.0f);
    w32(0x700 + 0xc, 3);
    wf(0x1100 + 8, 0);
    RScaleFloatRun(&G, 0x700, 0x800, 0x900, 5, 2);
    CHECK(rf(0x1100 + 8) == 0.0f);
    w32(0x700 + 0xc, 0);
    w32(0x800 + 0xc, 0x1200);
    w32(0x900 + 0xc, 0x1300);
    for (int i = 0; i < 8; i++)
        wf(0x1200 + 4 * i, 1.0f + i);
    RScaleFloatPairs(&G, 0x700, 0x800, 0x900, 3, ufn);
    CHECK(rf(0x1300 + 8) == 6.0f && rf(0x1300 + 16) == 10.0f && rf(0x1300) == 0.0f);
    w32(0x1400 + 8, 0x1500);
    w32(0x1400 + 0xc, 0x1510);
    wf(0x1400 + 0x14, 1.0f);
    wf(0x1508, 5.0f);
    RESET;
    RPushSample(&G, 0x1400, 10.0f, 0x1600, 0x42, call);
    CHECK(calls == 2 && A[1] == 0x1600);
    CHECK(rf(0x1600) == 10.0f && r32(0x140c) == 0x1500);
    CHECK(RSubtractBase(1, 5, 0, 3, vc) == 0x77 && V[vcalls - 1][2] == 2);
    CHECK(RSubtractBase(1, 5, 0, 9, vc) == 0);
    w32(0x1700 + 0x3c, 0);
    w32(0x1700 + 0x30, 0x1780);
    w32(0x1780 + 0x28, 0xabc);
    w16(0x1700 + 0xc, 7);
    ret = 0x1800;
    RESET;
    RLazyMember107(&G, 0x1700, vc, call, call);
    CHECK(calls == 2 && r32(0x173c) == 0x1800 && r16(0x1716) == 1 && A[3] == 0xabc);
    RLazyMember107(&G, 0x1700, vc, call, call);
    CHECK(calls == 2);
    ret = 0x1234;
    w32(0x1900 + 0x1f8, 0x1a00);
    w16(0x1900 + 0x6a, 1);
    w16(0x1900 + 0x68, 5);
    w16(0x1900 + 0x6c, 2);
    w16(0x1900 + 0x20e, 1);
    RESET;
    RRecomputeScrollFlags(&G, 0x1900, call);
    CHECK(calls == 2 && r16(0x1900 + 0x22e) == 1);
    w32(0x1b00 + 0x48, 0x1c00);
    w16(0x1c00 + 0x46, 3);
    w16(0x1b00 + 0x12, 1);
    w16(0x1b00 + 0x3a, 0);
    w16(0x1b00 + 0x38, 9);
    RESET;
    CHECK(RToggleActive107(&G, 0x1b00, 0, 0, call) == 1 && calls == 1 && r16(0x1b00 + 0x12) == 0 &&
          r16(0x1b00 + 0x38) == 0);
    RToggleActive107(&G, 0x1b00, 1, 1, call);
    CHECK(r16(0x1b00 + 0x12) == 1 && r16(0x1b00 + 0x38) == 1);
    w32(0x1d00 + 4, 0x1e00);
    RESET;
    RSetCorners(&G, 0x1d00, 0x00030004, 0x00010002, 0x1f00, gr, vc);
    CHECK(r16(0x1d00 + 0x1e) == 1 && r16(0x1d00 + 0x1c) == 2 && r16(0x1d00 + 0x1a) == 3 && r16(0x1d00 + 0x18) == 4 &&
          r32(0x1f00) == 1 && r32(0x1f04) == 2 && vcalls == 2 && V[1][1] == 0x70 && V[1][2] == 0x00040003);
    w8(0x2000, 0);
    w32(0x2004, 1);
    RESET;
    CHECK(RGuardedHook0(&G, 0x2000, 0x2004, 5, call, call) == 0x1234 && calls == 2 && M[0x2000] == 0x34);
    CHECK(RGuardedHook0(&G, 0x2000, 0x2004, 0, call, call) == 0);
    RESET;
    RGuardedHook1(&G, 0x2000, 0x2004, 5, 9, call, call, call);
    CHECK(calls == 2);
    printf(fails ? "FAILED %d\n" : "OK\n", fails);
    return fails != 0;
}
