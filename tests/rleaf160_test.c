#include "../src/Engine/RLeaf160.h"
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
static uint32_t getf(A8)
{
    return 0x500;
}
static uint32_t mapf(A8)
{
    w16(b, r16(c) + 100);
    w16(b + 2, r16(c + 2) + 20);
    return 0;
}
static uint32_t ppm(A8)
{
    return 0x600;
}
static uint32_t pbf(A8)
{
    return 0x10000;
}
static uint32_t p16n, pon, cp[8][8], nc, which[8];
static uint32_t p16f(A8)
{
    p16n++;
    return 0;
}
static uint32_t pof(A8)
{
    pon++;
    return 0;
}
static uint32_t c16(A8)
{
    memcpy(cp[nc], (uint32_t[]){a, b, c, d, e, f, g, h}, 32);
    which[nc++] = 16;
    return 0;
}
static uint32_t cot(A8)
{
    memcpy(cp[nc], (uint32_t[]){a, b, c, d, e, f, g, h}, 32);
    which[nc++] = 1;
    return 0;
}

int main(void)
{
    w16(0x100 + 0x32, 60);
    w16(0x100 + 0x30, 50);
    w32(0x100 + 0x10, 0x400);
    w32(0x100 + 4, 0x300);
    w32(0x600, 0x700);
    w16(0x700 + 4, (int16_t)0x8020);
    w16(0x500 + 0xe, 1);
    int16_t rects[1][4] = {{10, 10, 20, 25}};
    memcpy(M + 0x510, rects, 8);
    w16(0x900, 7); /* base offset word at p6 */
    w16(0x100 + 0x4c, 0x10);
    RBlitClippedIndexed(&G, 0x100, 30, 30, 8, 0x900, 5, 5, 0x800, 0xaa, 0xbb, getf, mapf, ppm, pbf, p16f, pof, c16,
                        cot);
    CHECK(p16n == 1 && pon == 0 && nc == 1 && which[0] == 16);
    CHECK(cp[0][0] == 0x10000 + 110 * 32 + 30 * 2 && cp[0][1] == 0x900 + 5 + 5 * 8 + 7 && cp[0][2] == 32 &&
          cp[0][3] == 8 && cp[0][4] == 10 && cp[0][5] == 15 && cp[0][6] == 0xaa);
    nc = 0;
    w16(0x100 + 0x4c, 0x20);
    RBlitClippedIndexed(&G, 0x100, 30, 30, 8, 0x900, 5, 5, 0x800, 0xaa, 0xbb, getf, mapf, ppm, pbf, p16f, pof, c16,
                        cot);
    CHECK(pon == 1 && which[0] == 1 && cp[0][0] == 0x10000 + 110 * 32 + 30 * 4 && cp[0][6] == 0xbb);
    nc = 0;
    w16(0x100 + 0x4c, 8);
    RBlitClippedIndexed(&G, 0x100, 30, 30, 8, 0x900, 5, 5, 0x800, 0xaa, 0xbb, getf, mapf, ppm, pbf, p16f, pof, c16,
                        cot);
    CHECK(cp[0][0] == 0x10000 + 110 * 32 + 30);
    return fails != 0 ? 1 : (printf("rleaf160 OK\n"), 0);
}
