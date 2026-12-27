#include "../src/Engine/RLeaf173.h"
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
static uint32_t lessf(A8)
{
    return r32(a) < r32(b);
}
static uint32_t asserted, fmt[5], isDir = 1, existsV = 1;
static void af(uint32_t s, uint32_t l)
{
    asserted = l;
}
static uint32_t msgf(uint32_t r, const char *s, uint32_t a, uint32_t b)
{
    if (!strcmp(s, "URLByAppendingPathComponent:isDirectory:")) return 0x70 + a;
    if (!strcmp(s, "alloc")) return 0x20;
    if (!strcmp(s, "absoluteURL")) return 0x30;
    if (!strcmp(s, "initWithURL:isDirectory:")) return r + a;
    if (!strcmp(s, "autorelease")) return r + 1;
    return 0;
}
static uint32_t fmtf(A8)
{
    fmt[0] = a;
    fmt[1] = b;
    fmt[2] = c;
    fmt[3] = d;
    fmt[4] = e;
    return a ? 5 : 0;
}
static uint32_t exf(A8)
{
    M[b] = (uint8_t)isDir;
    return existsV;
}

int main(void)
{
    uint32_t vals[] = {5, 3, 9, 1, 3, 7};
    for (int i = 0; i < 6; i++) {
        w32(0x100 + i * 32, vals[i]);
        w32(0x100 + i * 32 + 28, 100 + i);
    }
    RInsertionSort32(&G, 0x100, 0x100 + 6 * 32, 0x400, lessf);
    uint32_t want[] = {1, 3, 3, 5, 7, 9};
    int ok = 1;
    for (int i = 0; i < 6; i++)
        ok &= r32(0x100 + i * 32) == want[i];
    CHECK(ok);
    CHECK(r32(0x100 + 28) == 103 && r32(0x100 + 32 + 28) == 101 && r32(0x100 + 64 + 28) == 104);
    RInsertionSort32(&G, 0x100, 0x100, 0x400, lessf);
    w32(0x600, 4);
    w32(0x604, 4);
    w32(0x608, 5);
    CHECK(RIterEqual(&G, 0x600, 0x604) && !RIterNotEqual(&G, 0x600, 0x604) && RIterNotEqual(&G, 0x600, 0x608));
    /* directory chunk */
    wb(0x800 + 8, 1);
    w32(0x800 + 4, 0x55);
    CHECK(RDirectoryChunkLookup(&G, 0x800, 0x41424344, 9, 0x900, af, msgf, fmtf, exf) == 0x20 + 0x30 + 1 &&
          fmt[1] == 0x41 && fmt[4] == 0x44 && asserted == 0);
    isDir = 0;
    CHECK(RDirectoryChunkLookup(&G, 0x800, 0x41424344, 9, 0x900, af, msgf, fmtf, exf) == 0);
    isDir = 1;
    existsV = 0;
    CHECK(RDirectoryChunkLookup(&G, 0x800, 0x41424344, 9, 0x900, af, msgf, fmtf, exf) == 0);
    existsV = 1;
    wb(0x800 + 8, 0);
    CHECK(RDirectoryChunkLookup(&G, 0x800, 0x80424344, 0, 0x900, af, msgf, fmtf, exf) == 0 && asserted == 0x77 &&
          (int32_t)fmt[1] < 0);
    return fails != 0 ? 1 : (printf("rleaf173 OK\n"), 0);
}
