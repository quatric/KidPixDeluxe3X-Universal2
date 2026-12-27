#include "../src/Engine/RLeaf165.h"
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
static void sf(uint32_t a, float f)
{
    memcpy(M + a, &f, 4);
}
static double lof(uint32_t o)
{
    return 1024.0;
}
static double hif(uint32_t o)
{
    return 3000.0;
}
static uint32_t sv[2];
static uint32_t lastN;
static uint32_t setf2(A8)
{
    lastN = c;
    sv[0] = a;
    sv[1] = b;
    return 0;
}
static uint32_t cmpf(A8)
{
    return (uint32_t)(int32_t)(r32(a) - r32(b));
}
static uint32_t copyf(A8)
{
    w32(a, r32(b));
    return 0;
}
static uint32_t insHint;
static uint32_t insf(A8)
{
    insHint = b;
    return 0x5000;
}
static uint32_t dispN;
static uint32_t dispf(A8)
{
    dispN++;
    return 0;
}
static uint32_t ensN, ensArg;
static uint32_t ensf(A8)
{
    ensN++;
    ensArg = b;
    return 0;
}
static uint32_t allocf(A8)
{
    return 0x3000;
}
static uint32_t iN;
static uint32_t i1(A8)
{
    iN |= 1;
    return 0;
}
static uint32_t i2(A8)
{
    iN |= 2;
    return 0;
}
static uint32_t hdf(A8)
{
    return 0x6000 + a;
}
static uint32_t okRet = 1;
static uint32_t okf(A8)
{
    return okRet;
}
static uint32_t bindv[2];
static uint32_t bnf(A8)
{
    bindv[0] = a;
    bindv[1] = b;
    return 0;
}
static uint32_t pushv;
static uint32_t pushf(A8)
{
    pushv = r32(b);
    return 0;
}
static uint32_t failv;
static uint32_t flf(A8)
{
    failv = a;
    return 0;
}

int main(void)
{
    /* sample range: kind 2, scale 2.0: lo = (1024 - 512) * 2 = 1024; hi = 6000; n = min(4976, 0x600) = 0x600; unit = 3
     */
    w32(0x100 + 0x54, 2);
    w32(0x100 + 0x40, 0x77);
    w32(0x100 + 0x3c, 0x200);
    sf(0x100 + 0x4c, 2.0f);
    w32(0x200, 0x400);
    w32(0x400 - 12, 0x10);
    w32(0x200 + 0x10 + 0x54, 3);
    RClampSampleRange(&G, 0x100, lof, hif, setf2);
    CHECK(sv[0] == 0x77 && sv[1] == 1024 * 3 && lastN == 0x600 * 3);
    w32(0x100 + 0x54, 1);
    sv[0] = 0;
    RClampSampleRange(&G, 0x100, lof, hif, setf2);
    CHECK(sv[0] == 0);
    /* tree: nodes 0x700 (key 5), left 0x720 (key 3), right 0x740 (key 8); header at 0x604 */
    w32(0x600 + 8, 0x700);
    w32(0x700 + 8, 0x720);
    w32(0x700 + 12, 0x740);
    w32(0x700 + 0x10, 5);
    w32(0x720 + 8, 0);
    w32(0x720 + 12, 0);
    w32(0x720 + 0x10, 3);
    w32(0x740 + 8, 0);
    w32(0x740 + 12, 0);
    w32(0x740 + 0x10, 8);
    w32(0x800, 5);
    CHECK(RStringTreeFind(&G, 0x600, 0x800, 0x900, cmpf, copyf, insf, dispf) == 0x700 + 0x14 && dispN == 0);
    w32(0x800, 4);
    CHECK(RStringTreeFind(&G, 0x600, 0x800, 0x900, cmpf, copyf, insf, dispf) == 0x5000 + 0x14 && insHint == 0x700 &&
          dispN == 1 && r32(0x900) == 4 && r32(0x904) == 0);
    w32(0x800, 100);
    insHint = 0;
    CHECK(RStringTreeFind(&G, 0x600, 0x800, 0x900, cmpf, copyf, insf, dispf) == 0x5000 + 0x14 && insHint == 0x604);
    /* chunk append */
    w32(0xa00 + 0x18, 4);
    w32(0xa00 + 0x28, 10);
    w32(0xa00 + 0x2c, 8);
    w32(0xb00 + 8, 12);
    memset(M + 0x3000, 0xff, 0x1c);
    RAppendSampleChunk(&G, 0xa00, 0xb00, 0xc00, ensf, allocf, i1, i2, hdf, okf, bnf, pushf, flf);
    CHECK(ensN == 1 && ensArg == 3 && iN == 3 && r32(0x3000) == 0 && M[0x3004] == 0 && r32(0x3018) == 0 &&
          bindv[0] == 0x6000 + 0x3000 && bindv[1] == 0xb00 && pushv == 0x3000 && r32(0xa00 + 0x2c) == 11);
    okRet = 0;
    pushv = 0;
    RAppendSampleChunk(&G, 0xa00, 0xb00, 0xc00, ensf, allocf, i1, i2, hdf, okf, bnf, pushf, flf);
    CHECK(failv == 0xffffd591 && pushv == 0 && r32(0xa00 + 0x2c) == 11 && ensN == 2);
    return fails != 0 ? 1 : (printf("rleaf165 OK\n"), 0);
}
