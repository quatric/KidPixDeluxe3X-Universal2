#include "../src/Engine/RLeaf177.h"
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
static uint32_t slots[16], ns, ctxCode, ops[32], nops, nrgn = 0x100, drawFix, layoutRet, drawRet;
static uint32_t vc(uint32_t s, uint32_t slot, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    slots[ns++] = slot;
    if (slot == 0x68) {
        w32(a, 0xc7c7);
        return ctxCode;
    }
    return 0;
}
static uint32_t opf(uint32_t o, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g)
{
    ops[nops++] = o;
    if (o == 1) return nrgn++;
    if (o == 5) {
        w16(b, 5);
        w16(b + 2, 6);
        w16(b + 4, 100);
        w16(b + 6, 90);
    }
    if (o == 7) return layoutRet;
    if (o == 8) {
        drawFix = e;
        return drawRet;
    }
    return 0;
}
static double tox(uint32_t a)
{
    return a / 4.0;
}
static uint32_t fromx(double d)
{
    return (uint32_t)(d * 4);
}

int main(void)
{
    uint32_t code = RDrawStyledText(&G, 0x100, 0x20, 1, 2, 3, 40, 0, 0x600, vc, opf, tox, fromx);
    CHECK(code == 0 && drawFix == (uint32_t)((105 - 10.0) * 4) && slots[0] == 0x34 && slots[ns - 1] == 0x38 &&
          slots[ns - 2] == 0x6c);
    CHECK(ops[0] == 1 && ops[2] == 2 && ops[3] == 3);
    nops = 0;
    ns = 0;
    layoutRet = 1;
    CHECK(RDrawStyledText(&G, 0x100, 0x20, 1, 2, 3, 40, 0x77, 0x600, vc, opf, tox, fromx) == 0x2a37 && ops[3] == 4);
    layoutRet = 0;
    drawRet = 5;
    nops = 0;
    CHECK(RDrawStyledText(&G, 0x100, 0x20, 1, 2, 3, 40, 0, 0x600, vc, opf, tox, fromx) == 0x2a37);
    ctxCode = 9;
    nops = 0;
    ns = 0;
    CHECK(RDrawStyledText(&G, 0x100, 0x20, 1, 2, 3, 40, 0, 0x600, vc, opf, tox, fromx) == 9 && ns == 3 &&
          ops[nops - 1] == 10);
    return fails != 0 ? 1 : (printf("rleaf177 OK\n"), 0);
}
