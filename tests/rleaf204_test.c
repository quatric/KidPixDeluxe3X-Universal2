#include "../src/Engine/RLeaf204.h"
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
static uint32_t asked, freed, allocRet = 0x2000;
static uint32_t allocf(A8)
{
    asked = a;
    return allocRet;
}
static uint32_t freef(A8)
{
    freed = a;
    return 0;
}
int main(void)
{
    uint32_t p = 0x100, rec = 0x180, pal = 0x300;
    w32(p + 0x28, rec);
    w32(p + 0x34, pal);
    w32(p + 0x30, 1);
    M[p + 0x2c] = 8;
    w16(rec + 8, 3);
    w16(rec + 10, 2);
    /* palette: entries 0..3 (RGB); the source index data begins at 1 * 3 + pal, i.e. the bytes of entry 1 onwards */
    for (int i = 0; i < 8; i++) {
        M[pal + i * 3] = 10 * i + 1;
        M[pal + i * 3 + 1] = 10 * i + 2;
        M[pal + i * 3 + 2] = 10 * i + 3;
    }
    /* pixel data at pal + 3 .. : overwrite entries 1 and 2 with indices 0..5 (6 bytes) */
    uint8_t idx[6] = {2, 0, 1, 3, 3, 0};
    for (int i = 0; i < 6; i++)
        M[pal + 3 + i] = idx[i];
    /* copy of the palette colours for the expected values (taken before the overwrite is relevant: entries 0, 3 are
     * untouched; 1, 2 now hold the index bytes) */
    uint8_t c2[3] = {M[pal + 6], M[pal + 7], M[pal + 8]}; /* entry 2: bytes 3,3,0 -> indices 0.. */
    (void)c2;
    RExpandIndexedPixels(&G, p, allocf, freef);
    CHECK(asked == 2 * 16 && r16(rec + 0x10) == 0x2005 && r32(rec + 0xc) == 16 && r32(rec + 0x1c) == 0x2000 &&
          r32(p + 0x34) == 0 && freed == pal);
    /* pixel 0: index 2 -> entry 2 of the (overwritten) palette; check alpha and the row stride instead */
    CHECK(M[0x2000 + 3] == 0xff && M[0x2000 + 7] == 0xff && M[0x2000 + 11] == 0xff && M[0x2000 + 16 + 3] == 0xff);
    /* entry 0 colours are the untouched 1,2,3: pixel 1 and the last pixel use index 0 */
    CHECK(M[0x2000 + 4] == 1 && M[0x2000 + 5] == 2 && M[0x2000 + 6] == 3);
    CHECK(M[0x2000 + 16 + 8] == 1 && M[0x2000 + 16 + 9] == 2 && M[0x2000 + 16 + 10] == 3);
    /* an existing pixel buffer or a missing palette does nothing */
    w32(p + 0x34, 0x300);
    w32(rec + 0x1c, 0x5);
    asked = 0;
    RExpandIndexedPixels(&G, p, allocf, freef);
    CHECK(asked == 0);
    w32(rec + 0x1c, 0);
    allocRet = 0;
    RExpandIndexedPixels(&G, p, allocf, freef);
    CHECK(r32(rec + 0x1c) == 0 && r32(p + 0x34) == 0x300 && r16(rec + 0x10) == 0x2005);
    return fails != 0 ? 1 : (printf("rleaf204 OK\n"), 0);
}
