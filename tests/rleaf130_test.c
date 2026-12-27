#include "../src/Engine/RLeaf130.h"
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
static void wf(uint32_t a, float f)
{
    memcpy(M + a, &f, 4);
}
static uint32_t L[64], B[64], C[64], nL;
static uint32_t cb(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    if (nL < 64) {
        L[nL] = a;
        B[nL] = b;
        C[nL] = c;
    }
    nL++;
    return a + 1;
}
static uint32_t conv(uint32_t in, uint32_t out, uint32_t n, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    for (uint32_t i = 0; i < n; i++) {
        w32(out + i * 8, r32(in) + i);
        w32(out + i * 8 + 4, 100 + i);
    }
    return 0;
}
static uint32_t cmpf(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return a < b;
}
static float pts[32][2];
static int np;
static float lw;
static int drawn, strokes, fills;
static void gs(uint32_t c, float g, float a)
{
    strokes++;
}
static void gf(uint32_t c, float g, float a)
{
    fills++;
}
static void gw(uint32_t c, float w)
{
    lw = w;
}
static void mt(uint32_t c, float x, float y)
{
    pts[np][0] = x;
    pts[np][1] = y;
    np++;
}
static void lt_(uint32_t c, float x, float y)
{
    pts[np][0] = x;
    pts[np][1] = y;
    np++;
}
static void dp(void)
{
    drawn++;
}
static uint32_t fetchn;
static uint32_t chunkList[3];
static uint32_t fetch(uint32_t p, uint32_t s, uint32_t out, uint32_t tag, uint32_t e, uint32_t f, uint32_t g,
                      uint32_t h)
{
    w32(out, fetchn < 3 ? chunkList[fetchn] : 0);
    return fetchn++ < 3;
}
static uint32_t vcn, vret;
static uint32_t vc(uint32_t self, uint32_t slot, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    vcn++;
    return self == 0xc3 ? 1 : 0;
}
static uint32_t gp(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return (uint32_t)(5 & 0xffff) | (7u << 16);
}
static uint32_t id(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return a;
}
static uint32_t win(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return 0x9000;
}

int main(void)
{
    memset(M, 0, sizeof M);
    nL = 0;
    REmitPairs(&G, 0x11, 1, 2, 3, 4, 5, 6, 3, 0x800, conv, cb);
    CHECK(nL == 3 && L[0] == 0x11 && B[0] == 1 && C[0] == 100 && B[2] == 3 && r32(0x800 + 0x40 + 20) == 6);
    nL = 0;
    REmitPairs(&G, 0x11, 1, 2, 3, 4, 5, 6, 0, 0x800, conv, cb);
    CHECK(nL == 8);
    nL = 0;
    REmitPairs(&G, 0x11, 1, 2, 3, 4, 5, 6, 99, 0x800, conv, cb);
    CHECK(nL == 8);
    /* stride 0x18 range: keys 1 3 3 3 7 at +4 of each element */
    memset(M, 0, sizeof M);
    uint32_t keys[] = {1, 3, 3, 3, 7};
    for (int i = 0; i < 5; i++)
        w32(0x400 + i * 0x18 + 4, keys[i]);
    w32(0x500, 3);
    uint32_t out[2];
    REqualRangeStride18(&G, 0x400, 0x400 + 5 * 0x18, 0x500, cmpf, cb, cb, out);
    /* mid = element 2 (0x430): lo = cb(local=0x400,...) = 0x401; hi = cb(0x448, ..) = 0x449 */
    CHECK(out[0] == 0x401 && out[1] == 0x448 + 1);
    w32(0x500, 100);
    REqualRangeStride18(&G, 0x400, 0x400 + 5 * 0x18, 0x500, cmpf, cb, cb, out);
    CHECK(out[0] == 0x400 + 5 * 0x18 && out[1] == out[0]);
    /* polylines */
    memset(M, 0, sizeof M);
    w32(0x100 + 0x1c, 0x600);
    w32(0x100 + 0x20, 0x600 + 12); /* one entry */
    w32(0x600, 0x700);
    w32(0x604, 0x700 + 24);
    w32(0x608, 0);
    for (int i = 0; i < 3; i++) {
        wf(0x700 + i * 8, 10.0f + i);
        wf(0x700 + i * 8 + 4, 20.0f + i);
    }
    RCgOps130 cg = {gs, gf, gw, mt, lt_, dp};
    np = 0;
    RStrokePolylines(&G, 0x100, 0x77, 2, 100, &cg);
    CHECK(np == 3 && pts[0][0] == 8.0f && pts[0][1] == 80.0f && pts[2][0] == 10.0f && pts[2][1] == 78.0f &&
          drawn == 1 && lw == 1.0f && strokes == 1 && fills == 1);
    /* find chunk */
    memset(M, 0, sizeof M);
    fetchn = 0;
    vcn = 0;
    chunkList[0] = 0xa0;
    chunkList[1] = 0xb0;
    chunkList[2] = 0xc3;
    w16(0xa0 + 0x34, 1);       /* skipped */
    w32(0xb0 + 8, 0x74545854); /* text, skipText set -> skipped */
    w32(0xc3 + 8, 0x74574156); /* wave, skipWave set but short +0x44 set -> not skipped */
    w16(0xc3 + 0x44, 1);
    CHECK(RFindChunk(&G, 0x1, 1, 1, 0x800, fetch, vc) == 1 && vcn == 1);
    fetchn = 0;
    vcn = 0;
    w16(0xc3 + 0x44, 0);
    CHECK(RFindChunk(&G, 0x1, 1, 1, 0x800, fetch, vc) == 0 && vcn == 0);
    /* window at point */
    memset(M, 0, sizeof M);
    w16(0x200 + 100, 0);
    w16(0x200 + 0x68, 10);
    w16(0x200 + 0x66, 0);
    w16(0x200 + 0x6a, 10);
    w16(0x200 + 0x102, 3);
    w16(0x200 + 0x104, 4);
    w32(0x200 + 0x10c, 0xe00);
    w16(0xe00 + 2, 5);
    RCreateWindowAtPoint(&G, 0x200, 1, 0x800, gp, id, id, win);
    CHECK(r32(0x9000 + 0x2c) == 0x13a53e && r32(0x9000 + 200) == 0xe00 && r16(0xe00 + 2) == 6 &&
          M[0x9000 + 0xc0] == 1 && r32(0x9000 + 0xbc) == r32(0x200 + 0x68) && r32(0x9000 + 0xb8) == r32(0x200 + 100));
    w16(0x200 + 0x68, 4);
    RCreateWindowAtPoint(&G, 0x200, 1, 0x800, gp, id, id, win);
    CHECK(r16(0xe00 + 2) == 6);
    printf(fails ? "FAILED %d\n" : "OK\n", fails);
    return fails != 0;
}
