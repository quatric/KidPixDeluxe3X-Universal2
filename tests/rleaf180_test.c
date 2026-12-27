#include "../src/Engine/RLeaf180.h"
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
static uint32_t dupv = 0x77, wr = 5, nfree, thrown, freed;
static uint32_t msgf(uint32_t r, const char *s, uint32_t a, uint32_t b)
{
    if (!strcmp(s, "length")) return 4;
    if (!strcmp(s, "UTF8String")) return 0x40;
    if (!strcmp(s, "exceptionFromLastError")) return 0xee;
    return 0;
}
static uint32_t dupf(A8)
{
    return dupv;
}
static uint32_t writef(A8)
{
    return wr;
}
static uint32_t freef(A8)
{
    nfree++;
    freed = a;
    return 0;
}
static uint32_t throwf(A8)
{
    thrown = a;
    return 0;
}
static char log_[256];
static uint32_t nums[4], nn;
static int nend;
static void putsf(uint32_t o, const char *t)
{
    strcat(log_, t);
    strcat(log_, "|");
}
static void putn(uint32_t o, uint32_t v)
{
    nums[nn++] = v;
}
static uint32_t dumpf(A8)
{
    return 0;
}
static uint32_t endf(A8)
{
    nend++;
    return 0;
}
static uint32_t hits[8], nh, hret;
static uint32_t callf(A8)
{
    hits[nh++] = a;
    return hret;
}
static uint32_t applied[3], nap;
static uint32_t lookf(A8)
{
    return a == 0x500 ? 0x9 : 0;
}
static uint32_t applyf(A8)
{
    applied[nap++] = b;
    return 0;
}

int main(void)
{
    w32(0x100 + 8, 0x300);
    w32(0x100 + 12, 10);
    CHECK(RXmlWriteString(&G, 0x100, 0x20, msgf, dupf, writef, freef, throwf) == 1 && r32(0x10c) == 15 && nfree == 1 &&
          freed == 0x77 && thrown == 0);
    wr = 0xffffffffu;
    CHECK(RXmlWriteString(&G, 0x100, 0x20, msgf, dupf, writef, freef, throwf) == 0 && thrown == 0xee && nfree == 2 &&
          r32(0x10c) == 15);
    dupv = 0;
    nfree = 0;
    thrown = 0;
    RXmlWriteString(&G, 0x100, 0x20, msgf, dupf, writef, freef, throwf);
    CHECK(nfree == 0 && thrown == 0xee);
    /* chunk walk: two chunks of 8 bytes at 0x400 (big endian size and tag) */
    M[0x400] = 0;
    M[0x401] = 0;
    M[0x402] = 0;
    M[0x403] = 8;
    M[0x404] = 0;
    M[0x405] = 0;
    M[0x406] = 0;
    M[0x407] = 1;
    M[0x408] = 0;
    M[0x409] = 0;
    M[0x40a] = 0;
    M[0x40b] = 8;
    M[0x40c] = 0;
    M[0x40d] = 0;
    M[0x40e] = 0;
    M[0x40f] = 2;
    w32(0x600, 0xf1);
    w32(0x604, 1);
    w32(0x608, 0xf2);
    w32(0x60c, 2);
    w32(0x610, 0);
    CHECK(RWalkChunkTable(&G, 7, 0x400, 0x600, 16, callf) == 0 && nh == 2 && hits[0] == 0xf1 && hits[1] == 0xf2);
    hret = 3;
    nh = 0;
    CHECK(RWalkChunkTable(&G, 7, 0x400, 0x600, 16, callf) == 3 && nh == 1);
    hret = 0x10000;
    nh = 0;
    CHECK(RWalkChunkTable(&G, 7, 0x400, 0x600, 7, callf) == 0 && nh == 0);
    uint32_t ch[4] = {1, 2, 3, 4};
    RPrintBackgroundColor(1, 2, "t", ch, putsf, putn, dumpf, endf);
    CHECK(strcmp(log_, "t|Set Background Color Action: |, color = {|, |, |, |}|") == 0 && nn == 4 && nums[3] == 4 &&
          nend == 1);
    w32(0x700 + 0xfc, 0x500);
    w32(0x700 + 0x130, 11);
    w32(0x700 + 0x134, 12);
    w32(0x700 + 0x138, 13);
    RApplyThreeSlots(&G, 0x700, 0x800, lookf, applyf);
    CHECK(nap == 3 && applied[2] == 13 && r32(0x800) == 9);
    w32(0x700 + 0xfc, 0x501);
    nap = 0;
    RApplyThreeSlots(&G, 0x700, 0x800, lookf, applyf);
    CHECK(nap == 0);
    return fails != 0 ? 1 : (printf("rleaf180 OK\n"), 0);
}
