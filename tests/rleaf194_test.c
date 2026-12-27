#include "../src/Engine/RLeaf194.h"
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
static uint32_t nsave, nrest, nsup, ndraw;
static float srcR[4];
static uint32_t msgf(uint32_t r, const char *s, uint32_t a, uint32_t b)
{
    if (!strcmp(s, "currentContext")) return 0x44;
    if (!strcmp(s, "saveGraphicsState")) nsave++;
    if (!strcmp(s, "restoreGraphicsState")) nrest++;
    return 0;
}
static uint32_t supf(A8)
{
    nsup++;
    return 0;
}
static uint32_t stf(A8)
{
    float v[4] = {0, 0, 10, 10};
    memcpy(M + a, v, 16);
    return 0;
}
static uint32_t drf(A8)
{
    ndraw++;
    memcpy(srcR, M + c, 16);
    return 0;
}

static uint32_t slot44;
static uint32_t vc(uint32_t s, uint32_t sl, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    if (sl == 0x44) slot44++;
    return 0;
}
static uint32_t infof(A8)
{
    return 0x500;
}
static uint32_t rst, sa, sb, sup[4];
static uint32_t resetf(A8)
{
    rst++;
    return 0;
}
static double gA(uint32_t m)
{
    return 8.0;
}
static double gB(uint32_t m)
{
    return 5.0;
}
static uint32_t setAf(A8)
{
    sa = b;
    return 0;
}
static uint32_t setBf(A8)
{
    sb = b;
    return 0;
}
static uint32_t setupf(A8)
{
    sup[0] = b;
    sup[1] = c;
    sup[2] = d;
    return 0;
}

int main(void)
{
    uint32_t f[4] = {1, 2, 3, 4};
    w32(0x100 + 80, 0);
    RProgressIndicatorDraw(&G, 0x100, f, 0x200, msgf, supf, stf, drf);
    CHECK(nsup == 1 && ndraw == 0);
    w32(0x100 + 80, 1);
    w32(0x100 + 84, 0x66);
    float h = 16.0f;
    memcpy(M + 0x100 + 92, &h, 4);
    w32(0x100 + 96, 2);
    w32(0x100 + 100, 4);
    RProgressIndicatorDraw(&G, 0x100, f, 0x200, msgf, supf, stf, drf);
    CHECK(ndraw == 1 && srcR[0] == 32 && srcR[1] == 0 && srcR[2] == 16 && r32(0x100 + 96) == 3 && nsave == 1 &&
          nrest == 1);
    w32(0x100 + 96, 4);
    RProgressIndicatorDraw(&G, 0x100, f, 0x200, msgf, supf, stf, drf);
    CHECK(srcR[0] == 0 && r32(0x100 + 96) == 0);
    /* track record: default */
    w32(0x600 + 0x3c, 0x700);
    w32(0x700, 0x710);
    w32(0x710 - 12, 0);
    w16(0x500 + 6, 42);
    double rate = 2.0;
    memcpy(M + 0x700 + 0x64, &rate, 8);
    RInitTrackRecord(&G, 0x600, 0, vc, infof, resetf, gA, gB, setAf, setBf, setupf);
    float f8 = 8.0f, f5 = 5.0f;
    uint32_t b8, b5;
    memcpy(&b8, &f8, 4);
    memcpy(&b5, &f5, 4);
    CHECK(r32(0x604) == 0x414f424a && r32(0x608) == 1 && r16(0x620) == 42 && rst == 1 && sa == b8 && sb == b5 &&
          slot44 == 1 && r32(0x61c) == 2500);
    /* copy */
    w32(0x800 + 4, 11);
    w32(0x800 + 8, 12);
    w32(0x800 + 0x14, 13);
    w32(0x800 + 0x18, 14);
    w32(0x800 + 0x1c, 15);
    w16(0x800 + 0x20, 1);
    w16(0x800 + 0x22, 2);
    w16(0x800 + 0x24, 3);
    w16(0x800 + 0x26, 4);
    w16(0x800 + 0x28, 5);
    w16(0x800 + 0x2a, 6);
    w16(0x800 + 0x2c, 7);
    w32(0x800 + 0x30, 16);
    w32(0x800 + 0x34, 17);
    w16(0x800 + 0xd4, 9);
    w32(0x800 + 0xd8, 21);
    w32(0x800 + 0xdc, 22);
    RInitTrackRecord(&G, 0x900, 0x800, vc, infof, resetf, gA, gB, setAf, setBf, setupf);
    CHECK(r32(0x940) == 0x800 && r32(0x904) == 11 && r32(0x908) == 12 && r32(0x914) == 13 && r32(0x918) == 14 &&
          r32(0x91c) == 15 && r16(0x920) == 1 && r16(0x922) == 2 && r16(0x92a) == 6 && r16(0x92c) == 7 &&
          r32(0x930) == 16 && r32(0x934) == 17);
    CHECK(sup[0] == 9 && sup[1] == 21 && sup[2] == 22 && slot44 == 2);
    return fails != 0 ? 1 : (printf("rleaf194 OK\n"), 0);
}
