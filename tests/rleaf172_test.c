#include "../src/Engine/RLeaf172.h"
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
static uint32_t match = 99, lastSlot, lastA, lastB, nrel;
static uint32_t msgf(uint32_t r, const char *s, uint32_t a, uint32_t b)
{
    if (!strcmp(s, "isEqualToString:")) return a == match;
    if (!strcmp(s, "currentStringValue")) return 0x77;
    if (!strcmp(s, "alloc")) return 0x88;
    if (!strcmp(s, "initWithString:")) return 0x99;
    if (!strcmp(s, "release")) nrel++;
    return 0;
}
static uint32_t vc(uint32_t s, uint32_t slot, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    lastSlot = slot;
    lastA = a;
    lastB = b;
    return 0;
}
static uint64_t ptf(uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    return 0x0000000500000003ull;
}
static double flf(uint32_t a)
{
    return 1.5;
}

static uint32_t log_[32][3], nlog;
static uint32_t opf(uint32_t o, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g)
{
    log_[nlog][0] = o;
    log_[nlog][1] = a;
    log_[nlog][2] = b;
    nlog++;
    if (o == 1) return 0x400;
    if (o == 2) return 3;
    if (o == 3) return 0x1000 + b;
    if (o == 8) return 0x55;
    if (o == 10) return 0x20;
    if (o == 11) return 0x21;
    return 0;
}
static uint32_t crv;
static uint32_t crf(double t, uint32_t out)
{
    w32(out, 0xe1);
    return crv;
}

int main(void)
{
    w32(0x100 + 8, 0x300);
    match = 0;
    RParseMilestone(&G, 0x100, 8, 0x50, msgf, vc, ptf, flf);
    CHECK(lastSlot == 0x38 && lastA == 0 && nrel == 1);
    match = 1;
    RParseMilestone(&G, 0x100, 8, 0x50, msgf, vc, ptf, flf);
    CHECK(lastSlot == 0x3c && lastA == 3 && lastB == 5);
    match = 2;
    RParseMilestone(&G, 0x100, 8, 0x50, msgf, vc, ptf, flf);
    CHECK(lastSlot == 0x40 && lastA == 0x3fc00000);
    match = 3;
    RParseMilestone(&G, 0x100, 8, 0x50, msgf, vc, ptf, flf);
    CHECK(lastSlot == 0x44);
    lastSlot = 0;
    match = 9;
    RParseMilestone(&G, 0x100, 8, 0x50, msgf, vc, ptf, flf);
    CHECK(lastSlot == 0);
    /* font control: ref at 0x400: word +0 window, +0x14 control, +0x28 array */
    w32(0x400, 0x31);
    w32(0x414, 0x32);
    w32(0x428, 0x33);
    nlog = 0;
    RFontControlHit(&G, 0x9, 2, 5, 0x600, opf, flf, crf);
    CHECK(r32(0x600) == 0x1001 && nlog == 5 && log_[3][0] == 4 && log_[3][1] == 0x32 && log_[4][0] == 5 &&
          log_[4][1] == 0x31);
    nlog = 0;
    RFontControlHit(&G, 0x9, 4, 5, 0x600, opf, flf, crf);
    CHECK(nlog == 2);
    nlog = 0;
    RFontControlHit(&G, 0x9, 0, 5, 0x600, opf, flf, crf);
    CHECK(nlog == 2);
    nlog = 0;
    crv = 0;
    RFontControlHit(&G, 0x9, 0, 7, 0x600, opf, flf, crf);
    CHECK(r32(0x608) == 2 && r32(0x60c) == 0x43686e67 && r32(0x620) == 0x55);
    CHECK(log_[nlog - 1][0] == 13 && log_[nlog - 1][1] == 0xe1 && log_[nlog - 2][0] == 12 && log_[nlog - 2][2] == 0x21);
    nlog = 0;
    crv = 1;
    RFontControlHit(&G, 0x9, 0, 7, 0x600, opf, flf, crf);
    CHECK(nlog == 2);
    return fails != 0 ? 1 : (printf("rleaf172 OK\n"), 0);
}
