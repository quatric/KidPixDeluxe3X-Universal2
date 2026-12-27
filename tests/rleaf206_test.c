#include "../src/Engine/RLeaf206.h"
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
static uint32_t asked, ret = 0x2000;
static uint32_t allocf(A8)
{
    asked = a;
    return ret;
}
int main(void)
{
    uint32_t s = 0x100;
    w16(s + 2, 2);
    w16(s + 4, 6);
    M[s + 6] = 0x37;
    M[s + 0] = 0x11;
    M[s + 1] = 0x22;
    M[s + 7] = 0xff;
    uint8_t body[] = {
        /* row 0: count 5: literal (c=1: 2 bytes 7 8), run (c=0x82: 3 x 9) */
        5,
        0,
        0x01,
        7,
        8,
        0x82,
        9,
        /* row 1: count 3: run (c=0x85: 6 x 4) */
        2,
        0,
        0x85,
        4,
    };
    memcpy(M + s + 8, body, sizeof body);
    CHECK(RUnpackPackedPixmap(&G, s, allocf) == 0x2000 && asked == 8 + 12);
    CHECK(M[0x2000] == 0x11 && M[0x2001] == 0x22 && M[0x2006] == 0x30 && M[0x2007] == 0);
    CHECK(M[0x2008] == 7 && M[0x2009] == 8 && M[0x200a] == 9 && M[0x200b] == 9 && M[0x200c] == 9 && M[0x200d] == 0);
    for (int i = 0; i < 6; i++)
        CHECK(M[0x2008 + 6 + i] == 4);
    /* header extension: flag bit 3 and a ushort length 4 at +8 */
    memset(M, 0, sizeof M);
    w16(s + 2, 1);
    w16(s + 4, 2);
    M[s + 6] = 0x08;
    w16(s + 8, 4);
    uint8_t b2[] = {0, 0, 0, 0, 3, 0, 0x00, 5, 0x81, 1};
    /* extension 4 bytes + header 8; row data begins at +12: count 3, literal(1) 5, then run? use count 3 -> c=0 lit 1
     * byte, then 0x81? only 1 left */
    memcpy(M + s + 12, (uint8_t[]){4, 0, 0x00, 5, 0x81, 1}, 6);
    (void)b2;
    ret = 0x2800;
    CHECK(RUnpackPackedPixmap(&G, s, allocf) == 0x2800 && asked == 12 + 2);
    CHECK(M[0x2800 + 12] == 5 && M[0x2800 + 13] == 1);
    ret = 0;
    CHECK(RUnpackPackedPixmap(&G, s, allocf) == 0);
    return fails != 0 ? 1 : (printf("rleaf206 OK\n"), 0);
}
