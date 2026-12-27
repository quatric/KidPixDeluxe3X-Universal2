#include "../src/Engine/RLeaf166.h"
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
static void sf(uint32_t a, float f)
{
    memcpy(M + a, &f, 4);
}
static float gf(uint32_t a)
{
    float f;
    memcpy(&f, M + a, 4);
    return f;
}
static int npush;
static float pushed[8][2];
static uint32_t pushf(A8)
{
    pushed[npush][0] = gf(b);
    pushed[npush][1] = gf(b + 4);
    npush++;
    return 0;
}
static uint32_t vslots[16], nv;
static uint32_t vc(uint32_t self, uint32_t slot, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    vslots[nv++] = self * 16 + slot;
    return slot == 8 ? 1 : 0;
}
static uint32_t initf(A8)
{
    return 0;
}
static uint32_t posV;
static uint32_t posf(A8)
{
    return posV;
}
static uint32_t busyN, busyAt = 99;
static uint32_t busyf(A8)
{
    return ++busyN == busyAt;
}
static uint32_t rnd;
static uint32_t rdr[8];
static uint32_t rf_(A8)
{
    rdr[rnd++] = r32(c);
    return 0;
}

int main(void)
{
    /* vector with 2 points (0, 0) and (0, 5): new (0, 9) shares x -> overwrite last; then (3, 9) with the last two
     * (0,5)->(0,9)... compare after */
    w32(0x100, 0x200);
    w32(0x104, 0x210);
    sf(0x200, 0);
    sf(0x204, 0);
    sf(0x208, 0);
    sf(0x20c, 5);
    RAppendPolylinePoints(&G, 0x100, 0, 9, 3, 9, 0x400, pushf);
    /* first: x equal (0 == 0 == 0) -> last becomes (0, 9); second (3, 9): x differs (0 vs 3), y: 0 vs 9 differs -> push
     */
    CHECK(gf(0x208) == 0 && gf(0x20c) == 9 && npush == 1 && pushed[0][0] == 3 && pushed[0][1] == 9);
    /* a single point is always pushed */
    w32(0x104, 0x208);
    npush = 0;
    RAppendPolylinePoints(&G, 0x100, 1, 1, 2, 2, 0x400, pushf);
    CHECK(npush == 2);
    /* style lookup: entries (8 bytes): key at +4 */
    for (int i = 0; i < 4; i++) {
        w32(0x600 + i * 8, 0x1000 + i);
        w32(0x604 + i * 8, 0x2000 + i);
    }
    w32(0x700 + 4, 0x1);
    w32(0x700, 0);
    uint64_t r = RStyleEntryLookup(&G, 0x600, 4, 1, 0, 0x700, 0x800);
    CHECK(r32(0x700 + 4) == 0 && r32(0x700) == 0x2001 && (uint32_t)r == 0x1001);
    w16(0x900 + 0x28, 3);
    M[0x900 + 0x33] = 1;
    M[0x900 + 0x34] = 0;
    M[0x900 + 0x35] = 1;
    w32(0x700 + 4, 0xf1);
    r = RStyleEntryLookup(&G, 0x600, 4, 0, 0x900, 0x700, 0x800);
    CHECK((uint32_t)r == 0x1002 && r32(0x700 + 4) == (0xf0 | 1 | 8) && r32(0x700) == 0x2002);
    w16(0x900 + 0x28, 9);
    w32(0x700 + 4, 0x5);
    r = RStyleEntryLookup(&G, 0x600, 4, 2, 0x900, 0x700, 0x800);
    CHECK((uint32_t)r == 0x1002 && (r32(0x700 + 4) & 0xf) == 0);
    w32(0x700 + 4, 2);
    w32(0x700, 0x2003);
    r = RStyleEntryLookup(&G, 0x600, 4, 0, 0, 0x700, 0x800);
    CHECK((uint32_t)r == 0x1003);
    w32(0x700, 0x9999);
    w32(0x800, 0xdead);
    w32(0x804, 0xbeef);
    r = RStyleEntryLookup(&G, 0x600, 4, 0, 0, 0x700, 0x800);
    CHECK((uint32_t)r == 0xdead && (uint32_t)(r >> 32) == 0xbeef);
    /* render loop: span 100 / step 25 = 4 steps; the second step is cut by a busy call */
    w32(0xa00 + 0x10, 25);
    w32(0xa00 + 0x1c, 0x77);
    wb(0xa00 + 0x218, 1);
    wb(0xa00 + 0x219, 0);
    posV = 0;
    nv = 0;
    rnd = 0;
    RRenderSampleSteps(&G, 0xa00, 100, 0xb00, vc, initf, posf, busyf, rf_);
    CHECK(rnd == 4 && rdr[0] == 0x77);
    busyN = 0;
    busyAt = 2;
    rnd = 0;
    RRenderSampleSteps(&G, 0xa00, 100, 0xb00, vc, initf, posf, busyf, rf_);
    CHECK(rnd == 1);
    posV = 200;
    nv = 0;
    rnd = 0;
    RRenderSampleSteps(&G, 0xa00, 100, 0xb00, vc, initf, posf, busyf, rf_);
    CHECK(rnd == 0 && nv == 2 && vslots[1] == (0xa00 + 0x1c4) * 16 + 0xc);
    return fails != 0 ? 1 : (printf("rleaf166 OK\n"), 0);
}
