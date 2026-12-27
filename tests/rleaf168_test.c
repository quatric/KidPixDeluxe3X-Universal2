#include "../src/Engine/RLeaf168.h"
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
static uint32_t allocf(A8)
{
    return 0x1000;
}
static uint32_t ctorf(A8)
{
    return 0;
}
static uint32_t vc(uint32_t s, uint32_t sl, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    return 0x11;
}
static uint32_t szf(A8)
{
    return 0x22;
}
static uint64_t pairf(uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    return ((uint64_t)a << 32) | b;
}
static uint64_t gotSize;
static uint32_t gotFlag, nsel, selArg, appended;
static uint32_t setsz(A8)
{
    memcpy(&gotSize, M + b, 8);
    gotFlag = c;
    return 0;
}
static uint32_t appf(A8)
{
    appended = r32(b);
    return 0;
}
static uint32_t self(A8)
{
    nsel++;
    selArg = b;
    return 0;
}
static uint32_t cnt, bufn, freed, errc, wrote[8], nw, stopAt = 99;
static uint32_t cntf(A8)
{
    return cnt;
}
static uint32_t mallocf(A8)
{
    return bufn ? 0 : 0x2000;
}
static uint32_t keysf(A8)
{
    w32(b, 30);
    w32(b + 4, 10);
    w32(b + 8, 0xfffffff0u);
    w32(b + 12, 20);
    return 0;
}
static uint32_t freef(A8)
{
    freed = a;
    return 0;
}
static uint32_t errf(A8)
{
    errc++;
    return 0x99;
}
static uint32_t writef(A8)
{
    wrote[nw++] = r32(b);
    return nw == stopAt;
}
static uint32_t asserts;
static void af(uint32_t s, uint32_t l)
{
    asserts = l;
}

int main(void)
{
    w32(0x500 + 8, 0x744d4f56);
    w32(0x500 + 0x20, 640);
    w32(0x500 + 0x24, 480);
    w32(0x600 + 0x74, 0x700);
    w32(0x600 + 0x78, 0x710);
    RCreateMediaItem(&G, 0x600, 0x500, 1, 0x800, allocf, ctorf, vc, szf, pairf, setsz, appf, self);
    CHECK(gotSize == ((480ull << 32) | 640) && gotFlag == 0 && appended == 0x1000 && nsel == 1 && selArg == 3);
    w32(0x500 + 8, 0x74535746);
    RCreateMediaItem(&G, 0x600, 0x500, 0, 0x800, allocf, ctorf, vc, szf, pairf, setsz, appf, self);
    CHECK(gotSize == ((0x22ull << 32) | 0x11) && gotFlag == 1 && nsel == 1);
    w32(0x500 + 8, 0x74545854);
    w32(0x500 + 0x48, 0x900);
    w32(0x900 + 0xfa68, 7);
    w32(0x900 + 0xfa6c, 8);
    RCreateMediaItem(&G, 0x600, 0x500, 0, 0x800, allocf, ctorf, vc, szf, pairf, setsz, appf, self);
    CHECK(gotSize == ((8ull << 32) | 7));
    w32(0x500 + 8, 0x1234);
    RCreateMediaItem(&G, 0x600, 0x500, 0, 0x800, allocf, ctorf, vc, szf, pairf, setsz, appf, self);
    CHECK(gotSize == 0);
    /* chunk group */
    w32(0xa00 + 4, 0xaa);
    w32(0xa00 + 8, 0xbb);
    w32(0xa00 + 12, 0xcc);
    cnt = 0;
    CHECK(RSaveChunkGroup(&G, 0xa00, 0, 0xb00, af, cntf, mallocf, keysf, freef, errf, writef) == 0 && asserts == 0x100);
    cnt = 4;
    bufn = 1;
    CHECK(RSaveChunkGroup(&G, 0xa00, 1, 0xb00, af, cntf, mallocf, keysf, freef, errf, writef) == 0x99);
    bufn = 0;
    nw = 0;
    CHECK(RSaveChunkGroup(&G, 0xa00, 1, 0xb00, af, cntf, mallocf, keysf, freef, errf, writef) == 0);
    CHECK(nw == 4 && wrote[0] == 10 && wrote[1] == 20 && wrote[2] == 30 && wrote[3] == 0xfffffff0u && freed == 0x2000);
    CHECK(r32(0xb00) == 0xaa && r32(0xb04) == 0xbb && r32(0xb08) == 0xcc && r32(0xb0c) == 1);
    nw = 0;
    stopAt = 2;
    RSaveChunkGroup(&G, 0xa00, 1, 0xb00, af, cntf, mallocf, keysf, freef, errf, writef);
    CHECK(nw == 2);
    return fails != 0 ? 1 : (printf("rleaf168 OK\n"), 0);
}
