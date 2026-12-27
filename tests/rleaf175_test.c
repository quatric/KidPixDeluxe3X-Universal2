#include "../src/Engine/RLeaf175.h"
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
static uint32_t emits[16][3], ne, packs[16][3], np, failEmit = 99, failPack = 99;
static uint32_t emitf(A8)
{
    emits[ne][0] = b;
    emits[ne][1] = (b == 1) ? M[c] : (b == 2 ? (uint16_t)r16(c) : r32(c));
    emits[ne][2] = r32(a + 8);
    ne++;
    return ne == failEmit;
}
static uint32_t packf(A8)
{
    packs[np][0] = b;
    packs[np][1] = c;
    packs[np][2] = d;
    np++;
    w32(a + 8, r32(a + 8) + 3);
    return np == failPack;
}

static uint32_t okValid = 1, loadR, parserR = 0x66, nrel;
static uint32_t msgf(uint32_t r, const char *s, uint32_t a, uint32_t b)
{
    if (!strcmp(s, "super init")) return r;
    if (!strcmp(s, "validateReadingURL:")) return okValid;
    if (!strcmp(s, "alloc")) return r + 10;
    if (!strcmp(s, "initWithReadingURL:")) return 0x50;
    if (!strcmp(s, "new")) return 0x55;
    if (!strcmp(s, "loadFromContainer:chunksProcessor:")) return loadR;
    if (!strcmp(s, "initWithData:")) return parserR;
    if (!strcmp(s, "copy")) return 0x99;
    if (!strcmp(s, "release")) nrel++;
    return 0x11;
}

int main(void)
{
    /* table at 0x100: 2 items, offsets 12 and 16 (relative to table) */
    w16(0x100, 2);
    w32(0x104, 12);
    w32(0x108, 16);
    M[0x100 + 12] = 0x32;
    M[0x100 + 16] = 0x41;
    w32(0x200 + 8, 0x1000);
    CHECK(RWritePackedTable(&G, 0x200, 0x100, 0, 0x300, emitf, packf) == 0);
    CHECK(ne == 4 && emits[0][0] == 1 && emits[0][1] == 0x32 && np == 2 && packs[0][1] == 3 && packs[0][2] == 2 &&
          packs[1][1] == 4 && packs[1][2] == 1);
    /* first item: end was 0x1000 + 2 * 2 = 0x1004; offset short = 4; position restored after rounding */
    CHECK(emits[1][0] == 2 && emits[1][1] == 4 && emits[1][2] == 0x1000);
    CHECK(r32(0x200 + 4) == 0 && r32(0x200 + 12) == 0);
    ne = 0;
    np = 0;
    failEmit = 3;
    w32(0x200 + 4, 0x4242);
    w32(0x200 + 8, 0x1000);
    CHECK(RWritePackedTable(&G, 0x200, 0x100, 1, 0x300, emitf, packf) == 0x4242 && ne == 3);
    ne = 0;
    np = 0;
    failEmit = 99;
    failPack = 1;
    w32(0x200 + 8, 0x1000);
    CHECK(RWritePackedTable(&G, 0x200, 0x100, 1, 0x300, emitf, packf) == 0x4242);
    /* registry parser */
    uint32_t me = 0x800;
    CHECK(RInitRegistryParser(&G, me, 0x30, 0x77, msgf) == me && r32(me + 0x18) == 0x50 && r32(me + 0x1c) == 0x55 &&
          r32(me + 0x20) == 0x66 && r32(me + 0x14) == 0x99 && r32(me + 0x34) == 0x77);
    parserR = 0;
    CHECK(RInitRegistryParser(&G, me, 0x30, 0x77, msgf) == 0 && nrel == 1);
    parserR = 1;
    loadR = 1;
    CHECK(RInitRegistryParser(&G, me, 0x30, 0x77, msgf) == 0 && nrel == 2);
    loadR = 0;
    okValid = 0;
    CHECK(RInitRegistryParser(&G, me, 0x30, 0x77, msgf) == 0 && nrel == 3);
    return fails != 0 ? 1 : (printf("rleaf175 OK\n"), 0);
}
