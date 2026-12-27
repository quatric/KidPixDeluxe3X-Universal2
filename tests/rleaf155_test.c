#include "../src/Engine/RLeaf155.h"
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
static uint8_t M[0x4000];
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
static void wb(uint32_t a, uint8_t v)
{
    M[a] = v;
}
static const RGuest70 G = {r32, r16, w32, w16, wb};
#define A8 uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h
static double cur = 10.0;
static float appliedF;
static uint32_t applyRet;
static float setF;
static int nset;
static double getf(uint32_t p, uint32_t i)
{
    return cur;
}
static uint32_t applyf(uint32_t p1, uint32_t kind, uint32_t p3, uint32_t p4, float f, uint32_t p6)
{
    appliedF = f;
    return applyRet;
}
static void setfn(uint32_t p, uint32_t i, float f)
{
    setF = f;
    nset++;
}
static uint32_t prepn, relv;
static uint32_t prepf(A8)
{
    prepn++;
    return 0;
}
static uint32_t defv = 0;
static uint32_t gdf(A8)
{
    return defv;
}
static uint32_t matchName;
static uint64_t findf(uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    return r32(c) == matchName ? ((uint64_t)(a + 24) | ((uint64_t)(a + 48) << 32))
                               : ((uint64_t)a | ((uint64_t)a << 32));
}
static uint32_t buildIdx;
static uint32_t buildf(A8)
{
    buildIdx = b;
    return 0x9000 + b;
}
static uint32_t relf(A8)
{
    relv = a;
    return 0;
}
static uint32_t arrf(A8)
{
    return r32(b) + 1;
}

int main(void)
{
    /* kind 0 rounds: 70000 -> u & 0xfff0 = 0x1170 0 ... compute */
    uint32_t u = 70000;
    float want = (float)(u & 0xfff0) + (float)(u >> 16) * 65536.0f;
    applyRet = 0;
    w32(0x100 + 0x154, 0);
    CHECK(RSetRoundedFloat(&G, 0x100, 0, 0, 0, 70000.0f, 0, getf, applyf, setfn) == 0 && appliedF == want &&
          nset == 1 && setF == want);
    nset = 0;
    cur = 1e9;
    CHECK(RSetRoundedFloat(&G, 0x100, 0, 0, 0, 70000.0f, 0, getf, applyf, setfn) == 0 && nset == 0);
    /* kind 1 lowers: stores when current is above */
    CHECK(RSetRoundedFloat(&G, 0x100, 1, 0, 0, 70000.0f, 0, getf, applyf, setfn) == 0 && nset == 1);
    /* kind 2: flag set when different, rounding applied, never stored */
    nset = 0;
    cur = 5.0;
    RSetRoundedFloat(&G, 0x100, 2, 0, 0, 70000.0f, 0, getf, applyf, setfn);
    CHECK(r32(0x100 + 0x154) == 2 && appliedF == want && nset == 0);
    w32(0x100 + 0x154, 0);
    cur = 70000.0;
    RSetRoundedFloat(&G, 0x100, 2, 0, 0, 70000.0f, 0, getf, applyf, setfn);
    CHECK(r32(0x100 + 0x154) == 0);
    /* kind 3 and 7 unrounded */
    RSetRoundedFloat(&G, 0x100, 3, 0, 0, 70001.5f, 0, getf, applyf, setfn);
    CHECK(appliedF == 70001.5f);
    RSetRoundedFloat(&G, 0x100, 7, 0, 0, 70001.5f, 0, getf, applyf, setfn);
    CHECK(appliedF == 70001.5f);
    RSetRoundedFloat(&G, 0x100, 4, 0, 0, -3.0f, 0, getf, applyf, setfn);
    CHECK(appliedF == 0.0f);
    applyRet = 5;
    nset = 0;
    CHECK(RSetRoundedFloat(&G, 0x100, 0, 0, 0, 3.0f, 0, getf, applyf, setfn) == 5 && nset == 0);
    /* font list */
    w32(0x200 + 0x48, 0x1000);
    w32(0x200 + 0x4c, 0x1100);
    defv = 0;
    matchName = 0xbbb;
    RDefaultFontList(&G, 0x200, 0x300, 0xd0, 0xbbb, 0xccc, 7, 0x77, 0x400, prepf, gdf, findf, buildf, relf, arrf);
    CHECK(prepn == 1 && buildIdx == 1 && r32(0x30c + 0x100 - 0x100) == r32(0x30c) && r32(0x300) == 0x9001 + 1 &&
          relv == 0);
    defv = 0xaaa;
    matchName = 0xaaa;
    relv = 0;
    RDefaultFontList(&G, 0x200, 0x300, 0xd0, 0xbbb, 0xccc, 7, 0x77, 0x400, prepf, gdf, findf, buildf, relf, arrf);
    CHECK(relv == 0xaaa && buildIdx == 1);
    matchName = 0x123;
    w32(0x300, 0xff);
    RDefaultFontList(&G, 0x200, 0x300, 0xd0, 0xbbb, 0xccc, 7, 0x77, 0x400, prepf, gdf, findf, buildf, relf, arrf);
    CHECK(r32(0x300) == 0);
    prepn = 0;
    RDefaultFontList(&G, 0x200, 0, 0xd0, 0xbbb, 0xccc, 7, 0x77, 0x400, prepf, gdf, findf, buildf, relf, arrf);
    CHECK(prepn == 0);
    return fails != 0 ? 1 : (printf("rleaf155 OK\n"), 0);
}
