#include "../src/Engine/RLeaf119.h"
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
static void w8(uint32_t a, uint8_t v)
{
    M[a] = v;
}
static const RGuest70 G = {r32, r16, w32, w16, w8};
static uint32_t L[64], B[64], V[64], nL;
static uint32_t cb(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    if (nL < 64) {
        L[nL] = a;
        B[nL] = b;
    }
    nL++;
    return a + 1;
}
static uint32_t lt(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return a < b;
}
static uint32_t build(uint32_t s, uint32_t a, uint32_t b, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    for (int i = 0; i < 256; i++) {
        M[s + i * 3] = i;
        M[s + i * 3 + 1] = i ^ 0x55;
        M[s + i * 3 + 2] = 7;
    }
    return 0;
}
static uint32_t setc(uint32_t t, uint32_t s, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    if (nL < 64) {
        L[nL] = t;
        V[nL] = r32(s);
    }
    nL++;
    return 0;
}
static uint32_t allocn(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return 0x3000;
}
static uint32_t fnd(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return b;
}
static uint32_t fnd_hit(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return 0x2800;
}
static uint64_t vq(uint32_t self, uint32_t slot)
{
    return slot == 0x30 ? 0x1111222233334444ull : 0xabcd;
}

int main(void)
{
    uint32_t out[2];
    memset(M, 0, sizeof M);
    uint32_t v[] = {1, 3, 3, 7};
    for (int i = 0; i < 4; i++)
        w32(0x400 + i * 4, v[i]);
    w32(0x500, 3);
    REqualRangeCmp(&G, 0x400, 0x410, 0x500, lt, cb, cb, out);
    /* len 4 -> half 2: mid = 0x408 (3): not 3<3, not 3<3: lo = cb(0x400, 0x408) = 0x401; hi = cb(0x40c, 0x410) = 0x40d
     */
    CHECK(out[0] == 0x401 && out[1] == 0x40d);
    w32(0x500, 9);
    REqualRangeCmp(&G, 0x400, 0x410, 0x500, lt, cb, cb, out);
    CHECK(out[0] == 0x410 && out[1] == 0x410);
    w32(0x500, 0);
    REqualRangeCmp(&G, 0x400, 0x410, 0x500, lt, cb, cb, out);
    CHECK(out[0] == 0x400 && out[1] == 0x400);
    /* radial fill */
    memset(M, 0, sizeof M);
    RRadialPaletteFill(&G, 0x1000, 1, 2, 0x100, build);
    /* pixel (x=0,y=0) is entry 0; row 64 col 64 */
    uint32_t c = 0x1000 + (64 * 128 + 64) * 3;
    CHECK(M[c] == 0 && M[c + 1] == 0x55 && M[c + 2] == 7);
    /* pixel (x=-64, y=-64): sqrt(8192) = 90.5 * 0.5 = 45 */
    CHECK(M[0x1000] == 45 && M[0x1001] == (45 ^ 0x55));
    /* find or add */
    memset(M, 0, sizeof M);
    w32(0x600 + 0x10, 99);
    w32(0x600 + 0x14, 0x700);
    w32(0x600 + 0x18, 0x710);
    nL = 0;
    uint32_t n = RFindOrAddNode(&G, 0x600, 5, 6, 0x900, fnd, allocn, cb);
    CHECK(n == 0x3000 && r32(0x3000) == 99 && r32(0x3008) == 5 && r32(0x300c) == 6 && r32(0x3010) == 5 &&
          r32(0x3014) == 6 && M[0x3018] == 0 && r32(0x904) == 0x3000);
    CHECK(nL == 1 && L[0] == 0x600 + 0x14 && B[0] == 0x904 && r32(0x900) == 5);
    w32(0x2800, 0x4444);
    CHECK(RFindOrAddNode(&G, 0x600, 5, 6, 0x900, fnd_hit, allocn, cb) == 0x4444);
    /* fan out */
    memset(M, 0, sizeof M);
    nL = 0;
    RFanOutQuadword(&G, 0xa00, 0x900, vq, setc);
    CHECK(nL == 0);
    w32(0xa00 + 0x80, 0x81);
    w32(0xa00 + 0x84, 0x85);
    w32(0xa00 + 0x88, 0x89);
    w32(0xa00 + 0x8c, 0x8d);
    w32(0xa00 + 0xc8, 0xc1);
    w32(0xa00 + 0xd4, 0xc4);
    RFanOutQuadword(&G, 0xa00, 0x900, vq, setc);
    CHECK(nL == 6 && L[0] == 0x85 && V[0] == 0x33334444 && L[1] == 0x89 && V[1] == 0x11114444 && L[2] == 0x8d &&
          V[2] == 0x33332222 && L[3] == 0x81 && V[3] == 0x11112222);
    CHECK(L[4] == 0xc1 && V[4] == 0xabcd && L[5] == 0xc4 && V[5] == 0xabcd);
    /* remove entry */
    memset(M, 0, sizeof M);
    w32(0xb00 + 8, 0xe00);
    nL = 0;
    CHECK(RRemoveEntry(&G, 0xb00, 1, 2, fnd, fnd, cb, cb, cb, cb) == 1 && nL == 0);
    w32(0xb00 + 4, 0xd00);
    w32(0xb00 + 0x1c, 0xc00);
    uint32_t ent = 0xd10;
    w32(ent, 0x5555);
    uint32_t holder = 0xd20;
    w32(holder + 0x14, 0xd30);
    w16(0xd30 + 10, 1);
    uint32_t f_ent(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    uint32_t f_holder(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    CHECK(RRemoveEntry(&G, 0xb00, 1, 2, f_ent, f_holder, cb, cb, cb, cb) == 0);
    /* ref hits zero: fin, del of 0xd30; erase(0xb10, holder); del(0x5555); erase2(0xb04, ent) */
    CHECK(r16(0xd30 + 10) == 0 && nL == 5 && L[0] == 0xd30 && L[1] == 0xd30 && L[2] == 0xb10 && L[3] == 0x5555 &&
          L[4] == 0xb04);
    printf(fails ? "FAILED %d\n" : "OK\n", fails);
    return fails != 0;
}
uint32_t f_ent(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return 0xd10;
}
uint32_t f_holder(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return 0xd20;
}
