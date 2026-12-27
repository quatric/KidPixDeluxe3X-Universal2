#include "../src/Engine/RLeaf159.h"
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
    w16(b + 2, r16(c + 2) + 200);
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
static uint32_t cp[8][6], nc;
static uint32_t cpf(A8)
{
    cp[nc][0] = a;
    cp[nc][1] = b;
    cp[nc][2] = c;
    cp[nc][3] = d;
    cp[nc][4] = e;
    cp[nc][5] = f;
    nc++;
    return 0;
}

int main(void)
{
    /* p1 = 0x100: window rects: +0x24.. = (0,0), +0x28 = 0, +0x2a = 0 ...; make clip = whole 0..100 */
    w16(0x100 + 0x24, 0);
    w16(0x100 + 0x26, 0);
    w16(0x100 + 0x28, 0);
    w16(0x100 + 0x2a, 0);
    w16(0x100 + 0x2c, 0);
    w16(0x100 + 0x2e, 0);
    w16(0x100 + 0x30, 50);
    w16(0x100 + 0x32, 60);
    w32(0x100 + 0x10, 0x400);
    w32(0x100 + 4, 0x300);
    w32(0x600, 0x700);
    w16(0x700 + 4, (int16_t)0x8020); /* depth 32 */
    /* region: two rects, each (top, left, bottom, right) as shorts: count at +0xe */
    w16(0x500 + 0xe, 2);
    int16_t rects[2][4] = {{0, 0, 10, 10}, {20, 20, 40, 30}};
    memcpy(M + 0x510, rects, 16);
    /* dest rect: p7 = 5, p8 = 5, p2 = 30, p3 = 30 -> (5,5,35,35) clipped by clip C = (0+0-0, 0+0-0, 60?, 50?) */
    RBlitClipped(&G, 0x100, 30, 30, 8, 1000, 5, 5, 0x800, getf, mapf, ppm, pbf, cpf);
    /* walked from the last: rect1 (20,20,40,30) clipped to dest -> (20,20,35,30); then rect0 (0,0,10,10) -> (5,5,10,10)
     */
    CHECK(nc == 2);
    CHECK(cp[0][4] == 15 && cp[0][5] == 10 && cp[0][2] == 32 && cp[0][3] == 8);
    CHECK(cp[1][4] == 5 && cp[1][5] == 5);
    CHECK(cp[0][0] == 0x10000 + 120 * 32 + 220 && cp[0][1] == (uint32_t)((20 - 5) * 8 + 1000 + (20 - 5)));
    nc = 0;
    w16(0x500 + 0xe, 0);
    RBlitClipped(&G, 0x100, 30, 30, 8, 1000, 5, 5, 0x800, getf, mapf, ppm, pbf, cpf);
    CHECK(nc == 0);
    return fails != 0 ? 1 : (printf("rleaf159 OK\n"), 0);
}
