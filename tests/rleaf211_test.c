#include "../src/Engine/RLeaf211.h"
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
static uint32_t fb(float f)
{
    uint32_t v;
    memcpy(&v, &f, 4);
    return v;
}
static double scalef(uint32_t at)
{
    return 2.5;
}
static void fm(const RGuest70 *g, uint32_t buf, double d)
{
    for (int i = 0; i < 16; i++)
        g->wr32(buf + i * 4, 100 + i + (uint32_t)d);
}
static void fr(const RGuest70 *g, uint32_t buf, uint32_t at)
{
    for (int i = 0; i < 4; i++)
        g->wr32(buf + i * 4, at + i);
}
static uint32_t basef(A8)
{
    return 0x55 + b;
}
static void keyframe(uint32_t at, int16_t dx, int16_t dy, float sc, float rot)
{
    w16(at, dx);
    w16(at + 2, dy);
    w32(at + 4, fb(sc));
    w32(at + 8, fb(rot));
}
int main(void)
{
    uint32_t self = 0x100, out = 0x400, buf = 0x500;
    CHECK(RGetLayerProperty(&G, self, 0xfa01, 0, 0, out, buf, scalef, fm, fr, basef) == 0 && r32(out) == 102 &&
          r32(out + 60) == 117);
    w32(self + 0xf8, 0x1234);
    RGetLayerProperty(&G, self, 64000, 0, 0, out, buf, scalef, fm, fr, basef);
    CHECK(r32(out) == 0x1234);
    RGetLayerProperty(&G, self, 0xfa02, 0, 0, out, buf, scalef, fm, fr, basef);
    CHECK(r32(out) == self + 0xec && r32(out + 12) == self + 0xec + 3);
    M[self + 0x308] = 0x9c;
    RGetLayerProperty(&G, self, 0xfa03, 0, 0, out, buf, scalef, fm, fr, basef);
    CHECK(M[out] == 0x9c);
    CHECK(RGetLayerProperty(&G, self, 7, 0, 0, out, buf, scalef, fm, fr, basef) == 0x55 + 7);
    /* motion path: 3 keyframes at 0x1000 (12 bytes each) */
    uint32_t o = 0x200;
    w32(o + 4, 0x1000);
    w32(o + 8, 0x1000 + 36);
    keyframe(0x1000, 1, 2, 2.0f, 0.5f);
    keyframe(0x100c, 3, 4, 4.0f, 0.25f);
    keyframe(0x1018, 5, 6, 8.0f, 0.125f);
    w32(o + 0x10, 1);
    w16(o + 0x14, 10);
    w16(o + 0x16, 20);
    uint16_t endv = 99;
    RMotionPathStep(&G, out, o, 0x700);
    CHECK(r16(out) == 3 && r16(out + 2) == 4 && r32(out + 4) == fb(4.0f) && r32(out + 8) == fb(0.25f));
    CHECK(r16(o + 0x14) == 7 && r16(o + 0x16) == 16 && r32(o + 0x10) == 2 + 0 && r16(0x700) == 0);
    (void)endv;
    /* reversed: negated, scale inverted, rotation sign flipped; steps backwards */
    w16(o + 0x34, 1);
    w32(o + 0x10, 2);
    RMotionPathStep(&G, out, o, 0);
    CHECK(r16(out) == -5 && r16(out + 2) == -6 && r32(out + 4) == fb(0.125f) &&
          r32(out + 8) == (fb(0.125f) ^ 0x80000000u));
    CHECK(r32(o + 0x10) == 2 - 1 + 0);
    /* past the end: only the defaults */
    w32(o + 0x10, 3);
    RMotionPathStep(&G, out, o, 0);
    CHECK(r16(out) == 0 && r32(out + 4) == fb(1.0f));
    /* end flag with the loop flag set: flips the direction */
    w16(o + 0x34, 0);
    w16(o + 0x32, 1);
    w16(o + 0x36, 0);
    w16(o + 0x30, 0);
    w32(o + 0x10, 2);
    RMotionPathStep(&G, out, o, 0x700);
    CHECK(r16(0x700) == 1 && r16(o + 0x34) == 1);
    /* the saved start state at the first key */
    w16(o + 0x30, 1);
    w16(o + 0x32, 0);
    w16(o + 0x34, 0);
    w32(o + 0x10, 0);
    w16(o + 0x14, 9);
    w32(o + 0x18, fb(3.0f));
    w32(o + 0x1c, fb(0.5f));
    RMotionPathStep(&G, out, o, 0x700);
    CHECK(r16(out) == 9 && r32(out + 4) == fb(3.0f) && r32(o + 0x14) == 0 && r16(0x700) == 0);
    return fails != 0 ? 1 : (printf("rleaf211 OK\n"), 0);
}
