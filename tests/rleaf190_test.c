#include "../src/Engine/RLeaf190.h"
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
static void wb(uint32_t a, uint8_t v)
{
    M[a] = v;
}
static const RGuest70 G = {r32, r16, w32, w16, wb};
#define A8 uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h
static uint32_t fmtArgs[5], m3[3];
static uint32_t msgf(uint32_t r, const char *s, uint32_t a, uint32_t b)
{
    return 0x77;
}
static uint32_t msg3f(uint32_t r, const char *s, uint32_t a, uint32_t b, uint32_t c)
{
    m3[0] = a;
    m3[1] = b;
    m3[2] = c;
    return 0x55;
}
static uint32_t fmtf(A8)
{
    fmtArgs[0] = a;
    fmtArgs[1] = b;
    fmtArgs[4] = e;
    return 0x66;
}
static uint32_t fillOk = 1;
static uint32_t findf(A8)
{
    if (fillOk) {
        w32(a, 0x10);
        w32(a + 4, 0x20);
        w32(a + 8, 0x30);
        w32(a + 12, 1);
    } else {
        w32(a, 0);
    }
    return 0;
}
static uint32_t vc(uint32_t s, uint32_t sl, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    if (sl == 0xb8) return 0x00500010;
    if (sl == 0xd4) return 5;
    if (sl == 0xd8) return 2;
    return 0;
}
static uint32_t applied[6], ptsA[6], na;
static uint32_t applyf(A8)
{
    applied[na] = a;
    ptsA[na] = r32(b);
    na++;
    return 0;
}
static uint64_t vpair(uint32_t s, uint32_t sl)
{
    return (uint64_t)0x0004000000000000ull | (0ull << 32) | 0x0000;
}

int main(void)
{
    w32(0x100 + 4, 0x300);
    wb(0x108, 1);
    CHECK(RArchiveChunkLookup(&G, 0x100, 0x41424344, 9, 0x400, msgf, msg3f, fmtf, findf) == 0x55 && m3[0] == 0x10 &&
          m3[1] == 0x30 && m3[2] == 0x20 && fmtArgs[1] == 0x41 && fmtArgs[4] == 0x44);
    fillOk = 0;
    CHECK(RArchiveChunkLookup(&G, 0x100, 0x41424344, 9, 0x400, msgf, msg3f, fmtf, findf) == 0);
    wb(0x108, 0);
    CHECK(RArchiveChunkLookup(&G, 0x100, 0x41424344, 9, 0x400, msgf, msg3f, fmtf, findf) == 0);
    /* six slots */
    for (int k = 0; k < 6; k++)
        w32(0x600 + 0x98 + k * 4, 0x70 + k);
    RPlaceSixSlots(&G, 0x600, 0x700, vc, applyf);
    CHECK(na == 6 && ptsA[0] == 0x00500010 && ptsA[3] == 0x00500010);
    w16(0x600 + 0x124, 1);
    na = 0;
    RPlaceSixSlots(&G, 0x600, 0x700, vc, applyf);
    /* q = (80 - 16) / 10 = 6; first = 6 + 16 + 2 = 24; second = 6 + 16 - 2 = 20 */
    CHECK((ptsA[0] & 0xffff) == 24 && (ptsA[3] & 0xffff) == 20 && (ptsA[5] & 0xffff) == 24 && (ptsA[4] & 0xffff) == 20);
    /* measure: step 5 -> 6 slots counted n = 5: slots n-1..0; none set in a fresh object */
    uint64_t r = RMeasureSlotBox(&G, 0x900, vc, vpair);
    CHECK(((uint32_t)r & 0xffff) == 0);
    w32(0x900 + (0x26 + 4) * 4, 0xa00);
    w16(0xa00 + 0xa8, 0);
    w16(0xa00 + 0xac, 30);
    w16(0xa00 + 0xaa, 0);
    w16(0xa00 + 0xae, 12);
    r = RMeasureSlotBox(&G, 0x900, vc, vpair);
    CHECK((uint32_t)r == (17u << 16) && (uint32_t)(r >> 32) == ((29u << 16) | 30u));
    /* triples */
    uint32_t table = 0x2000;
    w16(0x1000 + 0x40, 1);
    w16(0x1000 + 0x3e, 0);
    w32(table + 0x104 + 4, 0x2800);
    w16(0x2800, 4);
    w32(table + 0x1000 + 4, 0x2900);
    w32(table + 0x1100 + 4, 0x2a00);
    M[0x2900 + 2] = 0x00;
    M[0x2900 + 3] = 0x01; /* idx 1 -> 1 */
    M[0x2a00 + 2] = 0x00;
    M[0x2a00 + 3] = 0x02; /* idx 1 -> 2 */
    w16(0x1000 + 0xde, 1);
    w16(0x1000 + 0xe0, 100);
    w16(0x1000 + 0xe2, 200);
    w16(0x1000 + 0xe4, 0);
    RAdjustGlyphTriples(&G, 0x1000, table, 0x1000, 0x1100);
    CHECK(r16(0x1000 + 0xe0) == 99 && r16(0x1000 + 0xe2) == 198);
    w16(0x1000 + 0xde, 9);
    w16(0x1000 + 0xe0, 100);
    RAdjustGlyphTriples(&G, 0x1000, table, 0x1000, 0x1100);
    CHECK(r16(0x1000 + 0xe0) == 100);
    return fails != 0 ? 1 : (printf("rleaf190 OK\n"), 0);
}
