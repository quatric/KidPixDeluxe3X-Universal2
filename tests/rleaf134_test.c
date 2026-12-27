#include "../src/Engine/RLeaf134.h"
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
static uint32_t L[64], B[64], nL;
static uint32_t cb(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    if (nL < 64) {
        L[nL] = a;
        B[nL] = b;
    }
    nL++;
    return 0x77;
}
static uint64_t mk64(uint32_t a)
{
    return 0x1122334455667788ull + a;
}

int main(void)
{
    memset(M, 0, sizeof M);
    w32(0x700, 0x1000); /* global -> table object at 0x1000 */
    uint32_t t = 0x1000;
    w16(t + 0x1ac, 2);
    w16(t + 0x158, 10);
    w16(t + 0x158 + 2, 20);
    w16(t + 400, 5);
    w16(t + 400 + 2, 5); /* ranges [10,14] and [20,24] */
    w16(t + 0x174, 0);
    w16(t + 0x174 + 2, 1);
    w32(t + 0x104, 0x2000);
    w32(t + 0x104 + 4, 0x3000);
    w32(t + 0x1790 + 7 * 4, 0xcafe); /* index of 22: 5 + 2 */
    /* record table of the second row: count 2; offsets at +8 and +12 */
    w16(0x3000, 2);
    w32(0x3000 + 8, 0x40);
    w32(0x3000 + 12, 0x50);
    M[0x3040] = 0x00;
    M[0x3041] = 0x05;
    M[0x3042] = 0x00;
    M[0x3043] = 0x09; /* swapped: 5 and 9 */
    M[0x3050] = 0x00;
    M[0x3051] = 0x20;
    M[0x3052] = 0x00;
    M[0x3053] = 0x03; /* 0x20 and 3 */
    w16(0x500 + 6, 22);
    CHECK(RRowLookupMax(&G, 0x500, 0x600, 0x700) == 0xcafe && r16(0x600) == 0x20);
    w16(0x500 + 6, 99);
    CHECK(RRowLookupMax(&G, 0x500, 0x600, 0x700) == 0);
    w16(0x500 + 6, 22);
    w32(t + 0x104 + 4, 0);
    CHECK(RRowLookupMax(&G, 0x500, 0x600, 0x700) == 0);
    /* resource list */
    memset(M, 0, sizeof M);
    w32(0x700, 0x1000);
    w16(0x800 + 4, 20000 + 1);
    w32(0x800 + 0xc, 3);
    w32(0x1000 + 0x1790, 0x4000);
    w32(0x1000 + 0x1790 + 4, 0x5000);
    w16(0x4000 + 2, 0x204e);
    uint32_t rec = 0x5000;
    uint32_t items = rec + 0x1a;
    wb(items, 0x10);
    wb(items + 1, 2); /* list with two six-byte entries */
    wb(items + 2 + 12, 3);
    wb(items + 2 + 12 + 1, 4); /* item type 3, step 4 */
    wb(items + 2 + 12 + 4, 0); /* end */
    nL = 0;
    uint32_t r = RParseResourceList(&G, 0x800, 0x700, 0x900, mk64, cb, cb, cb, cb);
    CHECK(r == 0x77 && r32(0x900) == 0x55667788 + 3 && r32(0x904) == 0x11223344);
    CHECK(nL == 4 && L[0] == 0x900 && B[0] == rec + 0x10 && L[1] == 0x800 && B[1] == items + 2 && L[2] == 0x800 &&
          B[2] == items + 2 + 12 && L[3] == 0x800);
    w16(0x800 + 4, 100);
    CHECK(RParseResourceList(&G, 0x800, 0x700, 0x900, mk64, cb, cb, cb, cb) == 0);
    w16(0x800 + 4, 20000 + 3);
    CHECK(RParseResourceList(&G, 0x800, 0x700, 0x900, mk64, cb, cb, cb, cb) == 0);
    printf(fails ? "FAILED %d\n" : "OK\n", fails);
    return fails != 0;
}
