#include "../src/Engine/RLeaf207.h"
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
static int s34, s38, nb, ne;
static int16_t lh, lv, mh, mv;
static int nMove;
static uint32_t penPos;
static uint32_t vcf(uint32_t s, uint32_t slot, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    if (slot == 0x34) s34++;
    if (slot == 0x38) s38++;
    return 0;
}
static uint32_t beginf(A8)
{
    nb++;
    return 0;
}
static uint32_t endf(A8)
{
    ne++;
    return 0;
}
static int16_t scalef(int32_t v, uint32_t r)
{
    return (int16_t)(v * (int32_t)r);
}
static uint32_t penf(void)
{
    return penPos;
}
static void movf(int16_t h, int16_t v)
{
    mh = h;
    mv = v;
    nMove++;
}
static void linf(int16_t h, int16_t v)
{
    lh = h;
    lv = v;
}
int main(void)
{
    uint32_t s = 0x100;
    w32(s + 0x24, 70u | (50u << 16));
    w32(s + 0x28, 30u | (10u << 16));
    /* unscaled: y = 5 + 50 - 10 = 45; x = 7 + 70 - 30 = 47 */
    w16(s + 0x3e, 1);
    CHECK(RScaledLineTo(&G, s, 7, 5, vcf, beginf, endf, scalef, penf, movf, linf) == 0);
    CHECK(lh == 47 && lv == 45 && s34 == 1 && s38 == 1 && nb == 1 && ne == 1 && nMove == 0);
    /* scaled: y: (5 - 10) * 3 + 50 = 35; x: (7 - 30) * 2 + 70 = 24 */
    w16(s + 0x58, 1);
    w32(s + 0x60, 3);
    w16(s + 0x56, 1);
    w32(s + 0x5c, 2);
    RScaledLineTo(&G, s, 7, 5, vcf, beginf, endf, scalef, penf, movf, linf);
    CHECK(lh == 24 && lv == 35);
    /* thick pen (4 -> half 2), pen at v 0, h 0 (target x 7, y 5): not aligned */
    w16(s + 0x3e, 4);
    w16(s + 0x58, 0);
    w16(s + 0x56, 0);
    penPos = 0;
    RScaledLineTo(&G, s, 7, 5, vcf, beginf, endf, scalef, penf, movf, linf);
    CHECK(nMove == 1 && mh == -2 && mv == -2 && lh == 47 - 2 && lv == 45 - 2);
    /* the pen on the target row (v == y): half doubles to 4 */
    penPos = 5;
    RScaledLineTo(&G, s, 7, 5, vcf, beginf, endf, scalef, penf, movf, linf);
    CHECK(mh == -4 && mv == 1 && lh == 43 && lv == 41);
    return fails != 0 ? 1 : (printf("rleaf207 OK\n"), 0);
}
