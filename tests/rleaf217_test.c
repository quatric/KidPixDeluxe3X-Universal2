#include "../src/Engine/RLeaf217.h"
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
static uint8_t M[0x2000];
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
static float fv(uint32_t a)
{
    float f;
    memcpy(&f, M + a, 4);
    return f;
}
static uint32_t keyf(A8)
{
    w32(c, r32(c) | 0x1000);
    return 8;
}
int main(void)
{
    memcpy(M + 0x100, "+!A", 3);
    CHECK(RParseKeySpec(&G, 0x100, 3, 0x200, 0x210, keyf) == (0x600 | 'A') - 0 + 0 && r16(0x200) == 3);
    memcpy(M + 0x100, "^?x", 3);
    CHECK(RParseKeySpec(&G, 0x100, 3, 0x200, 0x210, keyf) == (0x900 | 'x'));
    memcpy(M + 0x100, "!keyEnter", 9);
    CHECK(RParseKeySpec(&G, 0x100, 9, 0x200, 0x210, keyf) == (0x200 | 0x1000) && r16(0x200) == 10);
    /* fit transform: reference rect (0, 0, 100, 50), rect (10, 20, 200, 100): scale (0.5, 0.5), translate (-110, -70)
     */
    uint32_t self = 0x300, m = 0x400, id = 0x500, rect = 0x600, ref = 0x620;
    w32(self + 4, m);
    uint32_t ident[6] = {fb(1), 0, 0, fb(1), 0, 0};
    for (int i = 0; i < 6; i++)
        w32(id + i * 4, ident[i]);
    w32(rect, fb(10));
    w32(rect + 4, fb(20));
    w32(rect + 8, fb(200));
    w32(rect + 12, fb(100));
    w32(ref, fb(0));
    w32(ref + 4, fb(0));
    w32(ref + 8, fb(100));
    w32(ref + 12, fb(50));
    RBuildFitTransform(&G, self, rect, ref, id, 0);
    CHECK(fv(m) == 0.5f && fv(m + 12) == 0.5f && fv(m + 16) == -55.0f && fv(m + 20) == -35.0f);
    RBuildFitTransform(&G, self, rect, ref, id, 1);
    /* flip: d = -0.5, ty = -35 + d * -100 ... = -35 + (-0.5 * 0) + 0.5 * ... */
    CHECK(fv(m + 12) == -0.5f && fv(m + 20) == -35.0f + (-0.5f) * (-100.0f));
    return fails != 0 ? 1 : (printf("rleaf217 OK\n"), 0);
}
