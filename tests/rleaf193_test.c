#include "../src/Engine/RLeaf193.h"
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
static uint32_t ops[32], nops, hitV, testV = 1, posted, postedPtr, relV, relP;
static uint32_t opf(uint32_t o, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g)
{
    ops[nops++] = o;
    if (o == 1) return hitV;
    if (o == 3) return testV;
    if (o == 4) return a * 100 + b;
    if (o == 5) return r32(a) + 1;
    if (o == 6) {
        posted++;
        postedPtr = r32(b + 0x1c);
        if (r32(b + 8) != 0x44ee || r16(b + 4) != -1) posted += 100;
    }
    if (o == 7) {
        relV = b;
        relP = a;
    }
    return 0;
}
static uint32_t nrel, lastSize, nfree, nrefresh, nalloc;
static uint32_t relf(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    nrel++;
    return 0;
}
static uint32_t mkf(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    lastSize = a;
    return 0x77;
}
static uint32_t gfmt(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    strcpy((char *)M + 0x3000, "%u/%u");
    return 0x3000;
}
static uint32_t fmtf(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    snprintf((char *)M + a, b, (char *)M + c, d, e);
    return 0;
}
static uint32_t delf(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    nfree++;
    return 0;
}
static uint32_t allocf(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    nalloc++;
    lastSize = a;
    return 0x3400;
}
static uint32_t reff(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    nrefresh++;
    return 0;
}

int main(void)
{
    uint32_t p = 0x100;
    w16(p + 0x6c, 10);
    w16(p + 0x6e, 10);
    w16(p + 0x70, 50);
    w16(p + 0x72, 50);
    w32(p + 0x80, 0);
    w16(p + 0x82, 0);
    uint32_t outside = (5u << 16) | 5u, inside = (20u << 16) | 20u;
    /* move outside, not captured: hit test 0 -> reset */
    hitV = 0;
    CHECK(RScrollMouseMove(&G, p, outside, 0x800, opf) == 1 && ops[0] == 1 && ops[1] == 2);
    nops = 0;
    hitV = 1;
    RScrollMouseMove(&G, p, outside, 0x800, opf);
    CHECK(nops == 1);
    /* move inside with the active word and a test failure -> nothing posted */
    nops = 0;
    w32(p + 0x80, 1);
    testV = 0;
    RScrollMouseMove(&G, p, inside, 0x800, opf);
    CHECK(posted == 0);
    testV = 1;
    w32(0x900, 41);
    /* value(addr) reads the point made; the made value is 2020 = 20 * 100 + 20 */
    RScrollMouseMove(&G, p, inside, 0x800, opf);
    CHECK(r32(p + 0x74) == 2021 && posted == 1 && postedPtr == p + 0x74);
    /* mouse up: inactive -> posts the constant */
    w16(p + 0x80, 0);
    posted = 0;
    RScrollMouseUp(&G, p, inside, 0x800, 0xc0de, opf);
    CHECK(posted == 1 && postedPtr == 0xc0de && r16(p + 0x80) == 0);
    w16(p + 0x80, 1);
    w16(p + 0x82, 1);
    posted = 0;
    RScrollMouseUp(&G, p, outside, 0x800, 0xc0de, opf);
    CHECK(posted == 0 && relP == p && relV == 506);
    CHECK(r16(p + 0x80) == 0);
    w16(p + 0x80, 1);
    w16(p + 0x82, 0);
    testV = 0;
    posted = 0;
    RScrollMouseUp(&G, p, inside, 0x800, 0xc0de, opf);
    CHECK(posted == 1 && r16(p + 0x80) == 0);
    /* label */
    w32(0x1000 + 0xa0, 0x66);
    w16(0x1000 + 0xa4, 0);
    w32(0x1000 + 0x94, 0x3500);
    RSetPageCountLabel(&G, 0x1000, 3, 120, 0x2000, relf, mkf, gfmt, fmtf, delf, allocf, reff);
    CHECK(nrel == 1 && lastSize != 0 && r32(0x1000 + 0xa0) == 0x77 && r16(0x1000 + 0xa4) == 1 && nfree == 1 &&
          nalloc == 1 && lastSize == 6 && strcmp((char *)M + 0x3400, "3/120") == 0 && nrefresh == 1 &&
          r32(0x1000 + 0x94) == 0x3400);
    RSetPageCountLabel(&G, 0x1000, 3, 4, 0x2000, relf, mkf, gfmt, fmtf, delf, allocf, reff);
    CHECK(nrel == 2 && strcmp((char *)M + 0x3400, "3/4") == 0 && r16(0x1000 + 0xa4) == 0);
    RSetPageCountLabel(&G, 0x1000, 3, 5, 0x2000, relf, mkf, gfmt, fmtf, delf, allocf, reff);
    CHECK(nrel == 2);
    return fails != 0 ? 1 : (printf("rleaf193 OK\n"), 0);
}
