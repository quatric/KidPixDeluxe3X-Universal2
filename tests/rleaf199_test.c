#include "../src/Engine/RLeaf199.h"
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
static char log_[256];
static uint32_t sf[5];
static uint32_t msgf(uint32_t r, const char *s, uint32_t a, uint32_t b)
{
    strcat(log_, s);
    strcat(log_, ",");
    return 0x77;
}
static void ssf(uint32_t s, uint32_t x, uint32_t y, uint32_t w, uint32_t h)
{
    sf[0] = s;
    sf[1] = x;
    sf[2] = y;
    sf[3] = w;
    sf[4] = h;
}
static uint32_t clipf(A8)
{
    /* B (second call) shrinks its short +4 to 0 and sets its +6 to 9; A adds 1 to its first word */
    if (b == 0x500 + 0xa0)
        w32(a, r32(a) + 1);
    else {
        uint32_t v = r32(a + 4);
        w16(a + 6, 9);
        w16(a + 4, 0);
        (void)v;
    }
    return 0;
}
int main(void)
{
    w32(0x20, 5);
    w32(0x24, 6);
    w32(0x28, 7);
    w32(0x2c, 8);
    w32(0x30, 100);
    w32(0x34, 200);
    RFrameCollectionRelayout(&G, 1, 0x20, 0x30, msgf, ssf);
    CHECK(
        strcmp(
            log_,
            "layout,superview,convertSize:fromView:,adjustSizeToFit:,superview,convertSize:toView:,setNeedsDisplay:,") ==
        0);
    CHECK(sf[0] == 1 && sf[1] == 5 && sf[2] == 6 && sf[3] == 100 && sf[4] == 200);
    /* clipped bounds: self words +0x84 = 0x500 (A), +0x80 = 0x600 (B) */
    w32(0x1000 + 0x84, 0x500);
    w32(0x1000 + 0x80, 0x600);
    w32(0x40, 0x11223344);
    w16(0x44, 21);
    w16(0x46, 31);
    uint64_t r = RClippedBounds(&G, 0x1000, 0x40, 0x100, 0x110, clipf);
    /* A word +1; B short +4 = 0 -> A's original 21; short +6 = 9 */
    CHECK((uint32_t)r == 0x11223345 && (uint16_t)(r >> 32) == 21 && (uint16_t)(r >> 48) == 9);
    return fails != 0 ? 1 : (printf("rleaf199 OK\n"), 0);
}
