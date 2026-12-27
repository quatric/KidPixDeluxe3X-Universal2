#include "../src/Engine/RLeaf167.h"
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
static uint32_t bump = 0x1000;
static uint32_t allocf(A8)
{
    uint32_t r = bump;
    bump += 0x20;
    return r;
}
static int nins, napp;
static uint32_t insNode, appB;
static uint32_t insf(A8)
{
    nins++;
    insNode = b;
    return 0;
}
static uint32_t appf(A8)
{
    napp++;
    appB = a;
    return 0;
}
static uint32_t framef(A8)
{
    float w = 100;
    memcpy(M + a + 8, &w, 4);
    return 0;
}
static double wf(uint32_t s)
{
    return 30;
}
static double hf(uint32_t s)
{
    return 20;
}
static uint32_t cntf(A8)
{
    return 7;
}
static uint32_t itemf(A8)
{
    return 0x3000 + b * 4;
}
static float sets[8][4];
static int nset;
static uint32_t setf(A8)
{
    float v[4];
    memcpy(&v[0], &b, 4);
    memcpy(&v[1], &c, 4);
    memcpy(&v[2], &d, 4);
    memcpy(&v[3], &e, 4);
    memcpy(sets[nset++], v, 16);
    return 0;
}

int main(void)
{
    /* points: (10, 5) and (4, 9) */
    w16(0x100, 10);
    w16(0x102, 5);
    w16(0x110, 4);
    w16(0x112, 9);
    w32(0x204, 0x204); /* empty list: sentinel next = itself */
    RAddScanEdge(&G, 0x200, 0x100, 0x110, 0xabc, 0x300, allocf, insf, appf);
    uint32_t e = 0x1000, b = 0x1020;
    CHECK(r32(e) == 9 && r32(e + 4) == 10);
    /* p1.y < p2.y -> first = p2.y, x = p1.x */
    CHECK((int32_t)r32(e + 8) == -6 && r32(e + 12) == 4 && r32(e + 16) == 4);
    CHECK(nins == 1 && insNode == 0x204 && r32(b) == 0xabc && r32(b + 12) == 5 && r32(b + 4) == b + 4);
    CHECK(napp == 1 && appB == b + 4);
    /* equal y: nothing */
    w16(0x112, 5);
    nins = 0;
    RAddScanEdge(&G, 0x200, 0x100, 0x110, 0xabc, 0x300, allocf, insf, appf);
    CHECK(nins == 0 && bump == 0x1040);
    /* existing bucket at y=5 reused */
    w16(0x112, 8);
    w32(0x204, 0x400);
    w32(0x400, 0x204);
    w32(0x408, b);
    w32(0x400 + 0xc, 0);
    napp = 0;
    RAddScanEdge(&G, 0x200, 0x100, 0x110, 0xabc, 0x300, allocf, insf, appf);
    CHECK(nins == 0 && napp == 1 && appB == b + 4);
    /* grid: width 100 / 30 = 3 columns, 7 items */
    RFrameGridLayout(&G, 0x500, 0x600, framef, wf, hf, cntf, itemf, setf);
    CHECK(nset == 7);
    CHECK(sets[0][0] == 0 && sets[0][1] == 0 && sets[0][2] == 30 && sets[0][3] == 20);
    CHECK(sets[4][0] == 30 && sets[4][1] == 20 && sets[6][0] == 0 && sets[6][1] == 40);
    return fails != 0 ? 1 : (printf("rleaf167 OK\n"), 0);
}
