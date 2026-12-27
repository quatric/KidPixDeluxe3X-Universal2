#include "../src/Engine/RLeaf171.h"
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
static uint32_t openv = 1, readv = 8, regs[4], nreg, errn[4], nerr, rep = 99, lerr = 0x55;
static uint32_t vc(uint32_t s, uint32_t sl, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    return openv;
}
static uint32_t readf(A8)
{
    return readv;
}
static uint32_t regf(A8)
{
    return regs[nreg++];
}
static uint32_t errnof(A8)
{
    return errn[nerr++];
}
static uint32_t lastf(A8)
{
    return lerr;
}
static uint32_t repf(A8)
{
    rep = a;
    return 0;
}
static uint32_t composite, ival = 4, nclose, resNew = 0x77, writeR, nrel, closedRes;
static uint32_t msgf(uint32_t r, const char *s, uint32_t a, uint32_t b)
{
    if (!strcmp(s, "isComposite")) return composite;
    if (!strcmp(s, "integerValue")) return ival;
    if (!strcmp(s, "data")) return 0x40;
    if (!strcmp(s, "length")) return 12;
    if (!strcmp(s, "bytes")) return 0x900;
    if (!strcmp(s, "release")) nrel++;
    return 0;
}
static uint32_t closef(A8)
{
    nclose++;
    closedRes = a;
    return 0;
}
static uint32_t newf(A8)
{
    return resNew;
}
static uint32_t mkf(A8)
{
    return 0x60;
}
static uint32_t idf(A8)
{
    return 0xabc;
}
static uint32_t wargs[8];
static uint32_t wrf(A8)
{
    wargs[0] = a;
    wargs[1] = b;
    wargs[2] = c;
    wargs[3] = e;
    wargs[4] = f;
    wargs[5] = h;
    return writeR;
}
static uint32_t errf(A8)
{
    return 0x1000 + a;
}

int main(void)
{
    w32(0x100 + 4, 5);
    w32(0x300, 0x10);
    RFileReadBytes(&G, 0x100, 0x500, 0x300, vc, readf, regf, errnof, lastf, repf);

    readv = 8;
    RFileReadBytes(&G, 0x100, 0x500, 0x300, vc, readf, regf, errnof, lastf, repf);
    CHECK(rep == 0 && r32(0x300) == 8);
    openv = 0;
    RFileReadBytes(&G, 0x100, 0x500, 0x300, vc, readf, regf, errnof, lastf, repf);
    CHECK(rep == 0x286f);
    openv = 1;
    RFileReadBytes(&G, 0x100, 0, 0x300, vc, readf, regf, errnof, lastf, repf);
    CHECK(rep == 0x286e);
    readv = 0xffffffffu;
    w32(0x300, 5);
    RFileReadBytes(&G, 0x100, 0x500, 0x300, vc, readf, regf, errnof, lastf, repf);
    CHECK(rep == 0x55 && r32(0x300) == 0xffffffffu && nreg == 0);
    w32(0x300, 0);
    regs[0] = 2;
    regs[1] = 2;
    regs[2] = 1;
    errn[0] = 4;
    errn[1] = 4;
    nreg = 0;
    nerr = 0;
    RFileReadBytes(&G, 0x100, 0x500, 0x300, vc, readf, regf, errnof, lastf, repf);
    CHECK(rep == 0 && r32(0x300) == 0 && nreg == 3 && nerr == 2);
    w32(0x300, 0);
    regs[0] = 2;
    errn[0] = 9;
    nreg = 0;
    nerr = 0;
    RFileReadBytes(&G, 0x100, 0x500, 0x300, vc, readf, regf, errnof, lastf, repf);
    CHECK(rep == 0x55 && r32(0x300) == 0xffffffffu);
    /* chunk append */
    w32(0x200 + 4, 0x66);
    wb(0x200 + 8, 0);
    writeR = 0;
    CHECK(RAppendResourceChunk(&G, 0x200, 0x10, 3, 0x20, 0x777, msgf, closef, newf, mkf, idf, wrf, errf) == 0);
    CHECK(nclose == 1 && closedRes == 0x66 && r32(0x204) == 0x77 && M[0x208] == 1);
    CHECK(wargs[0] == 0x77 && wargs[1] == 0xabc && wargs[2] == 4 && wargs[3] == 0x900 && wargs[4] == 12 &&
          wargs[5] == 0x60);
    writeR = 1;
    CHECK(RAppendResourceChunk(&G, 0x200, 0x10, 3, 0x20, 0x777, msgf, closef, newf, mkf, idf, wrf, errf) == 0x1003 &&
          nrel == 1 && nclose == 1);
    composite = 1;
    CHECK(RAppendResourceChunk(&G, 0x200, 0x10, 3, 0x20, 0x777, msgf, closef, newf, mkf, idf, wrf, errf) == 0x1000);
    composite = 0;
    ival = 0;
    CHECK(RAppendResourceChunk(&G, 0x200, 0x10, 3, 0x20, 0x777, msgf, closef, newf, mkf, idf, wrf, errf) == 0x1000);
    ival = 4;
    wb(0x208, 0);
    resNew = 0;
    CHECK(RAppendResourceChunk(&G, 0x200, 0x10, 3, 0x20, 0x777, msgf, closef, newf, mkf, idf, wrf, errf) == 0x1000);
    return fails != 0 ? 1 : (printf("rleaf171 OK\n"), 0);
}
