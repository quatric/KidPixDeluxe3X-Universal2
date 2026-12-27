#include "../src/Engine/RLeaf198.h"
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
static uint8_t M[0x2000];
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
static uint32_t castRet, bad, sends, freed;
static uint32_t castf(A8)
{
    return castRet;
}
static uint32_t badf(A8)
{
    bad++;
    return 1;
}
static uint32_t sendf(A8)
{
    sends++;
    return 0;
}
static uint32_t vcf(uint32_t s, uint32_t slot, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    if (slot == 4) freed++;
    return 0;
}
static uint64_t qf(uint32_t errSlot)
{
    w32(errSlot, 0);
    return 0x0000000500000003ull;
}
static uint64_t qerr(uint32_t errSlot)
{
    w32(errSlot, 7);
    return 0x9ull;
}

int main(void)
{
    /* object 0x100: kind +8, index +12; tables at 0x200 user, 0x240 common, 0x280 nonlocal */
    w32(0x80, 0x1000);
    castRet = 0x100;
    for (int i = 0; i < 4; i++) {
        w32(0x200 + i * 4, 10 + i);
        w32(0x240 + i * 4, 20 + i);
        w32(0x280 + i * 4, 30 + i);
    }
    w32(0x100 + 12, 2);
    w32(0x100 + 8, 1);
    CHECK(RBackgroundFileName(&G, 0x80, 0x200, 0x240, castf, badf) == 12);
    w32(0x100 + 8, 5);
    CHECK(RBackgroundFileName(&G, 0x80, 0x200, 0x240, castf, badf) == 22);
    w32(0x100 + 8, 1);
    CHECK(RBackgroundDirName(&G, 0x80, 0x200, 0x240, 0x280, castf, badf) == 12);
    w32(0x100 + 8, (uint32_t)-3);
    CHECK(RBackgroundDirName(&G, 0x80, 0x200, 0x240, 0x280, castf, badf) == 32);
    w32(0x100 + 8, (uint32_t)-1);
    CHECK(RBackgroundDirName(&G, 0x80, 0x200, 0x240, 0x280, castf, badf) == 32);
    w32(0x100 + 8, 2);
    CHECK(RBackgroundDirName(&G, 0x80, 0x200, 0x240, 0x280, castf, badf) == 22);
    /* bad cast uses the returned index (1) with the user table */
    castRet = 0;
    CHECK(RBackgroundFileName(&G, 0x80, 0x200, 0x240, castf, badf) == 11 && bad == 1);
    /* counted dispatch */
    castRet = 0x100;
    w32(0x100 + 8, 3);
    CHECK(RDispatchCounted(&G, 1, 0x80, 2, 0x90, castf, badf, sendf, vcf) == 0 && sends == 0);
    w32(0x100 + 8, 4);
    w32(0x100 + 4, 0);
    CHECK(RDispatchCounted(&G, 1, 0x80, 2, 0x90, castf, badf, sendf, vcf) == 1 && sends == 1 && freed == 1 &&
          r32(0x100 + 4) == 0);
    w32(0x100 + 4, 5);
    CHECK(RDispatchCounted(&G, 1, 0x80, 2, 0x90, castf, badf, sendf, vcf) == 1 && freed == 1 && r32(0x100 + 4) == 5);
    /* range query */
    w32(0x300, 0xaa);
    w32(0x304, 0xbb);
    CHECK(RQueryRange(&G, 0x400, 0x500, 0x300, 0x600, qf) == 0);
    CHECK(r32(0x404) == 3 && r32(0x408) == 5 && r32(0x500) == 3 && r32(0x504) == 5);
    CHECK(RQueryRange(&G, 0x400, 0x520, 0x300, 0x600, qerr) == 7);
    CHECK(r32(0x520) == 0xaa && r32(0x524) == 0xbb && r32(0x404) == 9);
    return fails != 0 ? 1 : (printf("rleaf198 OK\n"), 0);
}
