#include "../src/Engine/RLeaf163.h"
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
static int kind;
static uint32_t vc(uint32_t self, uint32_t slot, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    if (slot == 0x30) {
        w16(a, 10);
        w16(a + 2, 20);
        w16(a + 4, 30);
        w16(a + 6, 40);
        return 0;
    }
    return (uint32_t)kind;
}
static int16_t unionR[4], applyR[4], oldR[4];
static uint32_t pairV[2], fin[2];
static uint32_t unf(A8)
{
    memcpy(unionR, M + a, 8);
    memcpy(oldR, M + b, 8);
    return 0;
}
static uint32_t apf(A8)
{
    memcpy(applyR, M + b, 8);
    return 0;
}
static uint32_t spf(A8)
{
    pairV[0] = r32(b);
    pairV[1] = r32(b + 4);
    return 0;
}
static uint32_t fnf(A8)
{
    fin[0] = a;
    fin[1] = b;
    return 0;
}

int main(void)
{
    w32(0x100 + 200, 0x500);
    w16(0x100 + 0x60, 111);
    w16(0x100 + 0x62, 222);
    w16(0x500 + 0x100, 1);
    w16(0x500 + 0x102, 2);
    w16(0x500 + 0x104, 3);
    w16(0x500 + 0x106, 4);
    w32(0x40, 0xaaaa);
    w32(0x44, 0xbbbb);
    int16_t want[4][4] = {{111, 222, 30, 40}, {111, 20, 30, 222}, {10, 222, 111, 40}, {10, 20, 111, 222}};
    for (kind = 0; kind < 4; kind++) {
        RMoveBoundsEdge(&G, 0x100, 0x77, 0x40, 0x800, vc, unf, apf, spf, fnf);
        CHECK(memcmp(unionR, want[kind], 8) == 0);
        CHECK(oldR[0] == 0 && oldR[1] == 1 && oldR[2] == 4 && oldR[3] == 5);
        CHECK(r16(0x500 + 0x100) == want[kind][0] && r16(0x500 + 0x106) == want[kind][3]);
        w16(0x500 + 0x100, 1);
        w16(0x500 + 0x102, 2);
        w16(0x500 + 0x104, 3);
        w16(0x500 + 0x106, 4);
    }
    kind = 9;
    RMoveBoundsEdge(&G, 0x100, 0x77, 0x40, 0x800, vc, unf, apf, spf, fnf);
    CHECK(unionR[0] == 10 && unionR[1] == 20 && unionR[2] == 30 && unionR[3] == 40);
    CHECK(pairV[0] == 0xaaaa && pairV[1] == 0xbbbb && M[0x100 + 0x70] == 1 && fin[0] == 0x100 && fin[1] == 0x77);
    return fails != 0 ? 1 : (printf("rleaf163 OK\n"), 0);
}
