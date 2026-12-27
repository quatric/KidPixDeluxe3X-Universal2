#include "../src/Engine/RLeaf189.h"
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
static uint8_t M[0x20000];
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
static uint32_t c1 = 1, c2 = 1, adj[4], npre, rcall[4], nrect;
static uint32_t chk1(A8)
{
    return c1;
}
static uint32_t chk2(A8)
{
    return c2;
}
static uint32_t adjf(A8)
{
    adj[0] = a;
    adj[1] = b;
    adj[2] = c;
    adj[3] = d;
    return 0;
}
static uint32_t pref(A8)
{
    npre++;
    return 0;
}
static uint32_t self5(A8)
{
    return 2;
}
static uint32_t rectf(A8)
{
    rcall[0] = a;
    rcall[1] = b;
    rcall[2] = c;
    rcall[3] = d;
    nrect++;
    return 0;
}
static uint32_t msgState, nlock, nunlock, nrel, nset, nassert, appendR = 1;
static uint32_t msgf(uint32_t r, const char *s, uint32_t a, uint32_t b)
{
    if (!strcmp(s, "isComposite")) return msgState;
    if (!strcmp(s, "lock")) nlock++;
    if (!strcmp(s, "unlock")) nunlock++;
    if (!strcmp(s, "alloc")) return 0x70;
    if (!strcmp(s, "release")) nrel++;
    if (!strcmp(s, "appendChunk:")) return appendR;
    return 0;
}
static uint32_t msg3f(uint32_t r, const char *s, uint32_t a, uint32_t b, uint32_t c)
{
    return 0x71;
}
static uint32_t grpGet = 0;
static void af(uint32_t s, uint32_t l)
{
    nassert = l;
}
static uint32_t dgf(A8)
{
    return grpGet;
}
static uint32_t dsf(A8)
{
    nset++;
    return 0;
}
static uint32_t fmtf(A8)
{
    return 0xf0f0;
}

int main(void)
{
    /* table at 0x100; offA = 0x1000, offB = 0x1100 hold word arrays per index i; i = 2 */
    uint32_t t = 0x100;
    w32(t + 0x94 + 16, 1);
    w32(t + 0x98 + 16, 2);
    uint32_t list = 0x2000;
    w32(t + 0x104 + 8, list);
    w16(list, 5);
    w32(list + 4 + 3 * 4, 0x100); /* record of idx 3 at list + 0x100 */
    M[list + 0x100] = 0x00;
    M[list + 0x101] = 0x0a; /* width 10 (big endian) */
    M[list + 0x102] = 0x00;
    M[list + 0x103] = 0x14; /* height 20 */
    w32(t + 0x1000 + 8, 0x3000);
    w32(t + 0x1100 + 8, 0x3100);
    /* idx 3 reads the big-endian shorts at +6: 1 and 2 */
    M[0x3000 + 6] = 0x00;
    M[0x3000 + 7] = 0x01;
    M[0x3100 + 6] = 0x00;
    M[0x3100 + 7] = 0x02;
    RGlyphRect(&G, t, 0x1000, 0x1100, 2, 3, 100, 200, 0x500, chk1, chk2, adjf);
    CHECK(r16(0x500) == 99 && r16(0x502) == 198 && r16(0x504) == 109 && r16(0x506) == 218 && adj[1] == 99 &&
          adj[2] == 198 && adj[3] == 8);
    c2 = 0;
    RGlyphRect(&G, t, 0x1000, 0x1100, 2, 3, 100, 200, 0x500, chk1, chk2, adjf);
    CHECK(r16(0x500) == 100 && r16(0x504) == 110);
    c1 = 0;
    RGlyphRect(&G, t, 0x1000, 0x1100, 2, 3, 100, 200, 0x500, chk1, chk2, adjf);
    CHECK(r16(0x500) == 0 && r16(0x506) == 0);
    c1 = 1;
    RGlyphRect(&G, t, 0x1000, 0x1100, 2, 6, 100, 200, 0x500, chk1, chk2, adjf);
    CHECK(r16(0x504) == 0);
    RGlyphRect(&G, t, 0x1000, 0x1100, 20, 3, 100, 200, 0x500, chk1, chk2, adjf);
    CHECK(r16(0x504) == 0);
    /* place small: p + 200 -> base (a, b) */
    w32(0x4000 + 200, 0x4100);
    w32(0x4100, 0x4200);
    w32(0x4104, 0x4300);
    w16(0x4300 + 0xb4e, 1);
    w16(0x4200 + 0x15c, 1);
    w16(0x4300 + 0x68, 9);
    w16(0x4300 + 0x6c, 2);
    w16(0x4300 + 0x232, 3);
    w32(0x4300 + 0xb58, 0);
    w16(0x4300 + 0x74 + 8, 7);
    w16(0x4300 + 0x76 + 8, 9);
    w32(t + 0x1000 + 8, 0x3000);
    w32(t + 0x1100 + 8, 0x3100);
    M[0x3000 + 6] = 0x00;
    M[0x3000 + 7] = 0x00;
    M[0x3100 + 6] = 0;
    M[0x3100 + 7] = 0;
    RGlyphPlaceSmall(&G, 0x4000, t, 0x1000, 0x1100, 0x4400, pref, self5, rectf);
    CHECK(npre == 1 && nrect == 1 && rcall[0] == 2 && rcall[1] == 3 && rcall[2] == 7 && rcall[3] == 9);
    w16(0x4300 + 0xb4e, 0);
    nrect = 0;
    RGlyphPlaceSmall(&G, 0x4000, t, 0x1000, 0x1100, 0x4400, pref, self5, rectf);
    CHECK(nrect == 0 && npre == 2);
    /* place large */
    w16(0x4300 + 0xb4e, 1);
    w16(0x4300 + 0xb94, 0x47b7);
    w16(0x4300 + 0x6ec + 8, 4);
    w16(0x4300 + 0x6ee + 8, 5);
    npre = 0;
    RGlyphPlaceLarge(&G, 0x4000, t, 0x1000, 0x1100, 0x4400, pref, self5, rectf);
    CHECK(nrect == 1 && rcall[1] == 0x87 && rcall[2] == 4 && rcall[3] == 5 && npre == 1);
    w16(0x4300 + 0xb94, 0);
    nrect = 0;
    npre = 0;
    RGlyphPlaceLarge(&G, 0x4000, t, 0x1000, 0x1100, 0x4400, pref, self5, rectf);
    CHECK(nrect == 0 && npre == 1);
    /* append chunk */
    w32(0x5000 + 20, 0x5100);
    w32(0x5000 + 24, 0x5200);
    CHECK(RAppendResourceChunkTo(&G, 0x5000, 0, 5, 1, msgf, msg3f, af, dgf, dsf, fmtf) == 0);
    CHECK(RAppendResourceChunkTo(&G, 0x5000, 9, 0, 1, msgf, msg3f, af, dgf, dsf, fmtf) == 0 && nlock == 0);
    CHECK(RAppendResourceChunkTo(&G, 0x5000, 9, 5, 1, msgf, msg3f, af, dgf, dsf, fmtf) == 0xf0f0 && nset == 1 &&
          nrel == 1 && nlock == 1 && nunlock == 1);
    grpGet = 0x99;
    nset = 0;
    appendR = 0x10000;
    CHECK(RAppendResourceChunkTo(&G, 0x5000, 9, 5, 1, msgf, msg3f, af, dgf, dsf, fmtf) == 0 && nset == 0);
    msgState = 1;
    CHECK(RAppendResourceChunkTo(&G, 0x5000, 9, 5, 1, msgf, msg3f, af, dgf, dsf, fmtf) == 0);
    w32(0x5000 + 20, 0);
    msgState = 0;
    RAppendResourceChunkTo(&G, 0x5000, 9, 5, 1, msgf, msg3f, af, dgf, dsf, fmtf);
    CHECK(nassert == 0x11c);
    return fails != 0 ? 1 : (printf("rleaf189 OK\n"), 0);
}
