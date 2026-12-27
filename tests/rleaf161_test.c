#include "../src/Engine/RLeaf161.h"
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
static void wd(uint32_t a, double d)
{
    memcpy(M + a, &d, 8);
}
static double gd(uint32_t a)
{
    double d;
    memcpy(&d, M + a, 8);
    return d;
}
#define A8 uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h
static uint32_t chunkv = 0x700, readRet, rdy = 1, chk = 1;
static uint32_t openf(A8)
{
    return chunkv;
}
static uint32_t rdyf(A8)
{
    return rdy;
}
static uint32_t readf(A8)
{
    return readRet;
}
static uint32_t chkf(A8)
{
    return chk;
}
static double posSet;
static uint32_t pl;
static double updPos;
static uint32_t applyRet;
static int nreset, nseek;
static uint32_t setPosf(uint32_t a, double d)
{
    pl = a;
    posSet = d;
    return 0;
}
static uint32_t resetf(A8)
{
    nreset++;
    return 0;
}
static uint32_t seekf(A8)
{
    nseek++;
    return 0;
}
static uint32_t loadRet, ldKind, ldFlag;
static uint32_t loadf(A8)
{
    ldKind = c;
    ldFlag = d;
    w32(f, 0x1234);
    return loadRet;
}
static uint32_t applyf(A8)
{
    return applyRet;
}
static uint32_t updf(uint32_t a, double d)
{
    updPos = d;
    return 7;
}

int main(void)
{
    w32(0x100 + 4, 0x200);
    w32(0x200 + 0x1e8, 5);
    w32(0x100 + 0x1c, 100);
    w32(0x100 + 8, 0x11);
    w32(0x100 + 0xc, 0x22);
    w32(0x100 + 0x18, 0x33);
    wd(0x100 + 0x3c, 10.5);
    w32(0x700 + 8, 0x66);
    w32(0x700 + 0xc, 0x77);
    w32(0x300 + 0xc, 0x44);
    readRet = 0;
    CHECK(RAudioChunkStep(&G, 0x100, 0x300, 0x800, openf, rdyf, readf, chkf) == 0);
    CHECK(gd(0x100 + 0x3c) == 110.5 && r32(0x300 + 0x10) == 0x44 && r32(0x300 + 0x14) == 0x77 &&
          r32(0x300 + 0x18) == 0x66 && r32(0x300 + 0x2c) == 100 && r32(0x300 + 4) == 0x22 &&
          r32(0x300 + 0x20) == 0x736f756e && r32(0x300 + 0x24) == 1 && r32(0x300 + 0x1c) == 0x33 &&
          r32(0x300 + 0x34) == 0);
    readRet = 5;
    w32(0x300 + 4, 9);
    M[0x100 + 0x14] = 0;
    CHECK(RAudioChunkStep(&G, 0x100, 0x300, 0x800, openf, rdyf, readf, chkf) == 5 && r32(0x300 + 4) == 0);
    M[0x100 + 0x14] = 1;
    chk = 0;
    CHECK(RAudioChunkStep(&G, 0x100, 0x300, 0x800, openf, rdyf, readf, chkf) == -0x72 && M[0x200 + 0x298] == 1 &&
          r32(0x300) == 0);
    rdy = 0;
    chk = 1;
    M[0x100 + 0x14] = 1;
    w32(0x300 + 8, 0xff);
    CHECK(RAudioChunkStep(&G, 0x100, 0x300, 0x800, openf, rdyf, readf, chkf) == -0x27 && M[0x100 + 0x14] == 0 &&
          r32(0x300 + 8) == 0);
    /* track advance */
    w32(0x100 + 4, 0x400);
    w32(0x400, 0x500);
    w32(0x500 + 0x24, 0x600);
    w32(0x400 + 0x18, 0x88);
    wd(0x400 + 8, 2.0);
    wd(0x400 + 0x10, 1.0);
    w32(0x100 + 8, 0);
    loadRet = 0;
    applyRet = 0;
    CHECK(RTrackAdvance(&G, 0x100, 0x99, 0x900, setPosf, resetf, seekf, loadf, applyf, updf) == 7);
    CHECK(pl == 0x600 && posSet == 1.96 && nreset == 1 && nseek == 1 && ldKind == 1 && ldFlag == 1 &&
          r32(0x400 + 0x18) == 0x99 && r32(0x400 + 0x1c) == 0x1234 && gd(0x400 + 0x10) == 3.0 && updPos == 3.0);
    w16(0xa00, 2);
    w16(0xa06, 1);
    w32(0x100 + 8, 0xa00);
    RTrackAdvance(&G, 0x100, 0x99, 0x900, setPosf, resetf, seekf, loadf, applyf, updf);
    CHECK(ldKind == 0 && ldFlag == 1);
    w16(0xa00, 3);
    w16(0xa06, 2);
    RTrackAdvance(&G, 0x100, 0x99, 0x900, setPosf, resetf, seekf, loadf, applyf, updf);
    CHECK(ldKind == 1 && ldFlag == 0);
    applyRet = 9;
    wd(0x400 + 0x10, 1.0);
    CHECK(RTrackAdvance(&G, 0x100, 0x99, 0x900, setPosf, resetf, seekf, loadf, applyf, updf) == 9 &&
          gd(0x400 + 0x10) == 1.0);
    applyRet = 0;
    loadRet = 4;
    CHECK(RTrackAdvance(&G, 0x100, 0x99, 0x900, setPosf, resetf, seekf, loadf, applyf, updf) == 4);
    return fails != 0 ? 1 : (printf("rleaf161 OK\n"), 0);
}
