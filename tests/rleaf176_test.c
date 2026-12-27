#include "../src/Engine/RLeaf176.h"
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
static uint32_t ver = 2, rep[4];
static uint32_t verf(A8)
{
    return ver;
}
static uint32_t devf(A8)
{
    return 0x100;
}
static uint32_t boundsf(A8)
{
    float v[4] = {0, 0, 1440.5f, 900.4f};
    memcpy(M + a, v, 16);
    return 0;
}
static uint32_t bppf(A8)
{
    return 32;
}
static uint32_t repf(A8)
{
    rep[0] = a;
    rep[1] = b;
    rep[2] = c;
    rep[3] = d;
    return 0;
}

int main(void)
{
    /* handle at 0x100 -> rec 0x200; rec + 0x16 -> pixmap handle 0x300 -> pixmap 0x400, pixel size at +0x20 */
    w32(0x100, 0x200);
    w32(0x200 + 0x16, 0x300);
    w32(0x300, 0x400);
    w16(0x400 + 0x20, 16);
    w16(0x200 + 0x22, 10);
    w16(0x200 + 0x24, 20);
    w16(0x200 + 0x26, 610);
    w16(0x200 + 0x28, 820);
    RReportMainDisplay(&G, 0x50, 0x600, verf, devf, boundsf, bppf, repf);
    CHECK(rep[0] == 0x50 && rep[1] == 16 && rep[2] == 800 && rep[3] == 600);
    ver = 5;
    RReportMainDisplay(&G, 0x50, 0x600, verf, devf, boundsf, bppf, repf);
    CHECK(rep[1] == 32 && rep[2] == 1440 && rep[3] == 900);
    return fails != 0 ? 1 : (printf("rleaf176 OK\n"), 0);
}
