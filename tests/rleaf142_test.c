#include "../src/Engine/RLeaf142.h"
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
static const char *text = "hello world";
static uint32_t szf(A8)
{
    w32(d, c == 0x74657874 ? 11 : 4);
    return 0;
}
static uint32_t nal;
static uint32_t alf(A8)
{
    w32(a + 4, 0x6000 + 0x100 * nal++);
    return 0;
}
static uint32_t gdf(A8)
{
    if (c == 0x73656c65) {
        w16(e, 3);
        w16(e + 2, 8);
    } else {
        memcpy(M + e, text, 11);
        w32(f, 11);
    }
    return 0;
}
static uint32_t setLen;
static uint32_t seta[2];
static uint32_t sdf(A8)
{
    if (c == 0x74657874) {
        setLen = d;
        memcpy(M + 0x9000, M + e, d);
    } else
        seta[0] = r32(e);
    return 0;
}
static uint32_t relc, rels[2];
static uint32_t rlf(A8)
{
    rels[relc++] = a;
    return 0;
}
static uint32_t calls[12], nc;
static uint32_t disp(A8)
{
    calls[nc++] = 1;
    return 0;
}
static uint32_t mk(A8)
{
    return 5;
}
static uint32_t lk(A8)
{
    return 0x7000;
}
static uint32_t snm(A8)
{
    calls[nc++] = b;
    return 0;
}
static uint32_t vc(uint32_t self, uint32_t slot, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    return 100;
}
static uint32_t cur(A8)
{
    return 0x42;
}
static uint32_t hid(A8)
{
    calls[nc++] = a;
    return 0;
}
static uint32_t shw(A8)
{
    calls[nc++] = 0x5000 + a;
    calls[nc++] = r32(b);
    calls[nc++] = d;
    return 0;
}
static uint32_t af(A8)
{
    calls[nc++] = 0xaf;
    return 0;
}

int main(void)
{
    RInsertReturn(&G, 1, 0x200, szf, alf, gdf, sdf, rlf);
    CHECK(M[0x9000 + 3] == 0x0d && memcmp(M + 0x9000, "hel", 3) == 0 && memcmp(M + 0x9004, "rld", 3) == 0);
    CHECK(setLen == 7);
    CHECK(seta[0] == 0x00040004 && relc == 2);
    /* window */
    w32(0x40, 0x1000);
    w32(0x1060, 0xabc);
    w32(0x107c, 0x1200);
    w16(0x1200, 9);
    w32(0x300 + 0xb58, 0x7000);
    w32(0x7000 + 0x5c, 0xffffffff);
    w32(0x300 + 0xb60, 0x7500);
    w32(0x300 + 4 * 0x21, 11);
    w32(0x300 + 4 * 0x22, 22); /* idx 2 -> words 0x21 / 0x22 */
    w16(0x60, 4);
    RCreateIndicatorWindow(&G, 0x300, 2, 0x40, 0x60, 0xaa, 0xbb, 0x400, disp, mk, lk, snm, vc, cur, hid, shw, af, af);
    CHECK(calls[0] == 1 && r32(0x300 + 0xb58) == 0x7000 && r32(0x7000 + 0x1c) == 0xaa && r32(0x7000 + 0x28) == 0xbb &&
          r32(0x7000 + 0xcc) == 0x300);
    CHECK(calls[1] == 0xabc && (r32(0x7000 + 0x5c) & 0x2000) && r32(0x7000 + 200) == 102);
    CHECK(r32(0x7000 + 0xa0) == 11 && r32(0x7000 + 0xa4) == 22 && r16(0x60) == 5);
    CHECK(calls[2] == 0x7500 && calls[3] == 0x7000 + 0x5000 && calls[4] == 0x42 && calls[5] == 9 && calls[6] == 0xaf);
    if (!fails) printf("rleaf142 OK\n");
    return fails != 0;
}
