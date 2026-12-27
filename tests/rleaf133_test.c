#include "../src/Engine/RLeaf133.h"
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
static float rf(uint32_t a)
{
    float f;
    memcpy(&f, M + a, 4);
    return f;
}
static uint32_t L[64], B[64], C[64], D[64], nL, failAt;
static uint32_t cb(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    if (nL < 64) {
        L[nL] = a;
        B[nL] = b;
        C[nL] = c;
        D[nL] = d;
    }
    return nL++ == failAt ? 1 : 0;
}

int main(void)
{
    /* paired record: first record at +8 with first short 0x0100 (bit 8 -> length 9? loop: 0x80000000 shifts until the
     * bit hits) */
    memset(M, 0, sizeof M);
    w16(0x100, 8);
    w16(0x102, 12);
    w16(0x104, 20); /* a at 0x108, b at 0x10c, c offset 20 */
    w16(0x108, 0x0100);
    w16(0x10c, 0);
    nL = 0;
    failAt = 99;
    w32(0x500 + 4, 5);
    CHECK(RPutPairedRecord(&G, 0x500, 0x100, 7, 0x800, cb, cb, cb, cb) == 0 && r32(0x500 + 4) == 0);
    CHECK(nL == 5 && L[0] == 0x500 && B[0] == 0x108 && C[0] == 7 && B[1] == 0x10c);
    /* 0x0100: n starts 0x20; bit starts 0x80000000; loop to bit 0x100 means 23 shifts -> n = 9... then 1<n; check
     * recorded lengths */
    CHECK(B[2] == 4 && C[2] == 9 && B[3] == 4 && C[3] == 0 && M[0x800] == 9 && M[0x801] == 0);
    CHECK(B[4] == 0x100 + 20 && C[4] == 9 && D[4] == 0);
    nL = 0;
    failAt = 3;
    w32(0x500 + 4, 5);
    CHECK(RPutPairedRecord(&G, 0x500, 0x100, 7, 0x800, cb, cb, cb, cb) == 5 && nL == 4);
    /* accumulate: two entries of twelve bytes */
    memset(M, 0, sizeof M);
    w32(0x100 + 4, 0x600);
    w32(0x100 + 8, 0x600 + 24);
    w16(0x600, 1);
    w16(0x602, 2);
    wf(0x604, 2.0f);
    wf(0x608, 0.5f);
    w16(0x60c, 3);
    w16(0x60e, 4);
    wf(0x610, 3.0f);
    wf(0x614, 1.5f);
    /* k = 10: n = 2, count 25 -> limit = 20, used = 2, from the start */
    RAccumulateEntries(&G, 0x100, 25, 0, 0x700, 0x720, 10);
    CHECK(r16(0x700) == 4 && r16(0x702) == 6 && rf(0x704) == 6.0f && rf(0x708) == 2.0f && r16(0x720) == 1);
    memset(M + 0x720, 0, 4);
    RAccumulateEntries(&G, 0x100, 5, 0, 0x700, 0x720, 10); /* limit 5, used 0 -> one entry */
    CHECK(r16(0x700) == 1 && r16(0x702) == 2 && rf(0x704) == 2.0f && rf(0x708) == 0.5f && r16(0x720) == 1);
    memset(M + 0x720, 0, 4);
    RAccumulateEntries(&G, 0x100, 5, 1, 0x700, 0x720,
                       10); /* from the end: used = 2 - 0, two entries and not the first only */
    CHECK(r16(0x700) == 4 && r16(0x720) == 0);
    RAccumulateEntries(&G, 0x100, 25, 1, 0x700, 0x720, 10); /* used = 2 - 2 = 0 -> one entry, i == 1 -> flag */
    CHECK(r16(0x700) == 1 && r16(0x720) == 1);
    /* paged record: all callbacks succeed */
    memset(M, 0, sizeof M);
    w32(0x900 + 0x18, 0x40);
    w32(0x900 + 4, 9);
    w32(0x800, 0x100); /* position word local_10 set by eff8 below */
    nL = 0;
    failAt = 99;
    uint32_t eff8(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    CHECK(RPutPagedRecord(&G, 0x900, 0x77, 0xa00, 0x88, 0x800, eff8, cb, cb, cb, cb, cb, cb) == 0);
    CHECK(r32(0xa00) == 0x100 + 0x40 && r32(0x900 + 4) == 0);
    printf(fails ? "FAILED %d\n" : "OK\n", fails);
    return fails != 0;
}
uint32_t eff8(uint32_t p, uint32_t out, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    w32(out, 0x100);
    return 0;
}
