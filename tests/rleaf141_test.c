#include "../src/Engine/RLeaf141.h"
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
#define A8 uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h
static int hitv;
static uint32_t hitf(A8)
{
    return (uint32_t)hitv;
}
static uint32_t less(A8)
{
    return r32(a) < r32(b);
}
static uint32_t loopArgs[3], tailN, tailArgs[2];
static uint32_t loopf(A8)
{
    loopArgs[0] = a;
    loopArgs[1] = b;
    loopArgs[2] = c;
    return 0;
}
static uint32_t tailf(A8)
{
    tailN++;
    tailArgs[0] = a;
    tailArgs[1] = b;
    return 0;
}
static uint32_t mcount(A8)
{
    return 3;
}
static uint32_t cp(A8)
{
    w32(c, b == 2 ? 0 : 0x100 + b);
    return 0;
}
static uint32_t mb(A8)
{
    return 0xb0;
}
static uint32_t lz(A8)
{
    return 0x200 + b;
}
static uint32_t rels[16], nr;
static uint32_t rl(A8)
{
    rels[nr++] = a;
    return 0;
}
static uint32_t sets[8][2], ns;
static uint32_t st(A8)
{
    sets[ns][0] = b;
    sets[ns][1] = c;
    ns++;
    return 0;
}
static uint32_t ctit(A8)
{
    w32(b, 0x300);
    return 0;
}
static uint32_t stit;
static uint32_t stf(A8)
{
    stit = b;
    return 0;
}

int main(void)
{
    /* hit test: table base word at 0x40 -> 0x1000, entry at 0x1104 + 4 * 2 = res */
    w32(0x40, 0x1000);
    w16(0x500 + 0x3e, 1);
    w16(0x500 + 0x40, 2);
    w32(0x1000 + 0x104 + 8, 0x2000);
    w16(0x500 + 0xde, 3);
    w16(0x500 + 0xe0, 10);
    w16(0x500 + 0xe2, 20);
    w16(0x500 + 0xe4, 0);
    w32(0x2000 + 4 + 12, 0x80);
    w16(0x2080, 0x0800);
    w16(0x2082, 0x0800); /* swapped 8 x 8 */
    hitv = 1;
    CHECK(RShapeHitTest(&G, 0x500, (25u << 16) | 12, 0x40, hitf) == 1);
    CHECK(RShapeHitTest(&G, 0x500, (25u << 16) | 9, 0x40, hitf) == 0);  /* x negative */
    CHECK(RShapeHitTest(&G, 0x500, (25u << 16) | 18, 0x40, hitf) == 0); /* x outside the width */
    hitv = 0;
    CHECK(RShapeHitTest(&G, 0x500, (25u << 16) | 12, 0x40, hitf) == 0);
    w16(0x500 + 0x3e, -1);
    w16(0x500 + 0x40, -1);
    CHECK(RShapeHitTest(&G, 0x500, 0, 0x40, hitf) == 0);
    /* introsort finish: 20 words descending */
    for (int i = 0; i < 16; i++)
        w32(0x3000 + 4 * i, 10 + i);
    {
        static const uint32_t v[4] = {40, 5, 30, 50};
        for (int i = 0; i < 4; i++)
            w32(0x3040 + 4 * i, v[i]);
    }
    RIntroSortFinish(&G, 0x3000, 0x3000 + 80, less, 0x3200, loopf, tailf);
    CHECK(loopArgs[2] == 8 && tailN == 1 && tailArgs[1] == 0x3040);
    uint32_t sorted = 1;
    for (int i = 0; i < 19; i++)
        if (r32(0x3000 + 4 * i) > r32(0x3004 + 4 * i)) sorted = 0;
    CHECK(sorted);
    tailN = 0;
    RIntroSortFinish(&G, 0x3000, 0x3000 + 8, less, 0x3200, loopf, tailf);
    CHECK(loopArgs[2] == 2 && tailN == 1 && tailArgs[1] == 0x3008);
    RIntroSortFinish(&G, 0x3000, 0x3000, less, 0x3200, loopf, tailf);
    CHECK(tailN == 1);
    /* menu: all items (3, the second has no text) + title */
    RLocalizeMenu(&G, 7, 0xffff, 0, 0x3400, mcount, cp, mb, lz, rl, st, ctit, stf);
    CHECK(ns == 2 && sets[0][0] == 1 && sets[0][1] == 0x301 && sets[1][0] == 3 && nr == 4 && stit == 0);
    ns = 0;
    nr = 0;
    RLocalizeMenu(&G, 7, 1, 1, 0x3400, mcount, cp, mb, lz, rl, st, ctit, stf);
    CHECK(ns == 1 && stit == 0x500);
    stit = 0;
    RLocalizeMenu(&G, 7, 0, 0, 0x3400, mcount, cp, mb, lz, rl, st, ctit, stf);
    CHECK(stit != 0);
    if (!fails) printf("rleaf141 OK\n");
    return fails != 0;
}
