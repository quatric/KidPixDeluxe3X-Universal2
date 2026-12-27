#include "../src/Engine/RLeaf210.h"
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
static int curItem = 2, nPrep, nFwd, nSend;
static uint32_t fwdKey, sentVal;
static uint32_t vcf(uint32_t s, uint32_t slot, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    if (slot == 0x38 && a == 0x426a) return (uint32_t)curItem;
    if (slot == 0x20) {
        nSend++;
        sentVal = r32(a);
    }
    return 0;
}
static uint32_t prepf(A8)
{
    nPrep++;
    return 0;
}
static uint32_t fwdf(A8)
{
    nFwd++;
    fwdKey = b;
    return 0;
}
int main(void)
{
    uint32_t self = 0x100;
    w32(self + 0x870, 0x1800);
    w16(self + 0x90, 5);
    w32(self + 0x8c, 0x1000);
    w16(0x1000 + 2 * 0xb8 + 0x84, 3);
    CHECK(RListKeyDown(&G, self, 0x3f25, 0x200, vcf, prepf, fwdf) == 1 && nPrep == 1 && nFwd == 1 && fwdKey == 0x3f25);
    w16(0x1000 + 2 * 0xb8 + 0x84, 2);
    RListKeyDown(&G, self, 0x08, 0x200, vcf, prepf, fwdf);
    CHECK(nFwd == 1);
    w16(0x1000 + 2 * 0xb8 + 0x84, 1);
    RListKeyDown(&G, self, 0x69, 0x200, vcf, prepf, fwdf);
    CHECK(nFwd == 2);
    curItem = 0;
    RListKeyDown(&G, self, 0x08, 0x200, vcf, prepf, fwdf);
    curItem = 5;
    RListKeyDown(&G, self, 0x08, 0x200, vcf, prepf, fwdf);
    CHECK(nFwd == 2);
    curItem = 2;
    w32(self + 0x870, 0);
    RListKeyDown(&G, self, 0x08, 0x200, vcf, prepf, fwdf);
    CHECK(nFwd == 2);
    RListKeyDown(&G, self, 0x0d, 0x200, vcf, prepf, fwdf);
    CHECK(nSend == 1 && sentVal == 0x574);
    RListKeyDown(&G, self, 0x1b, 0x200, vcf, prepf, fwdf);
    CHECK(nSend == 2 && sentVal == 0x573);
    CHECK(RListKeyDown(&G, self, 0x41, 0x200, vcf, prepf, fwdf) == 1 && nSend == 2);
    return fails != 0 ? 1 : (printf("rleaf210 OK\n"), 0);
}
