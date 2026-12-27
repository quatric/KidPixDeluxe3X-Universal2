#include "../src/Engine/RLeaf191.h"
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
static uint32_t hasV = 1, depthAsked;
static uint32_t gmd(A8)
{
    return 0x100;
}
static uint32_t hdf(A8)
{
    depthAsked = b;
    return hasV;
}
static uint32_t crs(A8)
{
    return 0x55;
}
static uint64_t measV;
static uint64_t meas(uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    return measV;
}
static uint32_t nplain, nstyled, nrel, styArgs[8];
static uint32_t plainf(A8)
{
    nplain++;
    return 0;
}
static uint32_t styf(A8)
{
    nstyled++;
    styArgs[4] = e;
    styArgs[5] = h;
    return 0;
}
static uint32_t relf(A8)
{
    nrel++;
    return 0;
}
static uint32_t ncl, probeV, enterN, leaveN, closeArgs[3], nfin, closeR;
static uint32_t clf(A8)
{
    ncl++;
    return 0;
}
static uint32_t prf(A8)
{
    return probeV;
}
static uint32_t enf(A8)
{
    enterN++;
    return 0x44;
}
static uint32_t clof(A8)
{
    closeArgs[0] = a;
    closeArgs[1] = b;
    closeArgs[2] = c;
    return closeR;
}
static uint32_t lvf(A8)
{
    leaveN = a;
    return 0;
}
static uint32_t finf(A8)
{
    nfin++;
    return 0;
}

int main(void)
{
    /* device 0x100 -> rec 0x200; 1024x768, depth 32 via pixmap handle */
    w32(0x100, 0x200);
    w16(0x200 + 0x22, 0);
    w16(0x200 + 0x24, 0);
    w16(0x200 + 0x26, 768);
    w16(0x200 + 0x28, 1024);
    w32(0x200 + 0x16, 0x300);
    w32(0x300, 0x400);
    w16(0x400 + 0x20, 32);
    w32(0x500 + 4, 0xffffffffu);
    w16(0x500 + 8, -1);
    CHECK(RDisplayMeets(&G, 0x500, 0x600, gmd, hdf) == 1 && r16(0x604) == 1024 && r16(0x606) == 768 &&
          r16(0x608) == 32 && r32(0x600) == 0x100);
    w16(0x500 + 4, 800);
    w16(0x500 + 6, 600);
    w16(0x500 + 8, 12);
    CHECK(RDisplayMeets(&G, 0x500, 0x600, gmd, hdf) == 1 && depthAsked == 16 && r16(0x608) == 16);
    w16(0x500 + 4, 2000);
    CHECK(RDisplayMeets(&G, 0x500, 0x600, gmd, hdf) == 0);
    w16(0x500 + 4, 800);
    w16(0x500 + 8, 24);
    hasV = 0;
    w16(0x400 + 0x20, 16);
    CHECK(RDisplayMeets(&G, 0x500, 0x600, gmd, hdf) == 0 && depthAsked == 32 && r16(0x608) == 16);
    /* measured text */
    w32(0x700 + 0x1c, 0x9);
    wb(0x704, 1);
    measV = 0;
    RDrawMeasuredText(&G, 0x700, 0x10, 5, 0x20, 0x21, -1, 2, 0x22, -3, 0x99, 0x77, crs, meas, plainf, styf, relf);
    CHECK(nplain == 1 && nrel == 1 && r32(0x710) == 0x99);
    measV = 5ull << 32;
    RDrawMeasuredText(&G, 0x700, 0x10, 5, 0x20, 0x21, -1, 2, 0x22, -3, 0x99, 0x77, crs, meas, plainf, styf, relf);
    CHECK(nstyled == 1 && styArgs[4] == 0xffffffffu && styArgs[5] == 0xfffffffdu);
    RDrawMeasuredText(&G, 0x700, 0x10, 1, 0x20, 0x21, -1, 2, 0x22, -3, 0x55, 0x77, crs, meas, plainf, styf, relf);
    CHECK(nstyled == 1 && r32(0x710) == 0x55);
    /* release record: list with two nodes at p + 0x34 */
    uint32_t p = 0x800;
    w32(p + 0x34, 0x900);
    w32(0x900, 0x910);
    w32(0x910, p + 0x34);
    w32(p + 0x28, 0x1234);
    w16(p + 0x2e, 0);
    w16(p + 0x30, 1);
    closeR = 7;
    probeV = 0;
    CHECK(RReleaseWindowRecord(&G, p, 0, clf, prf, enf, clof, lvf, finf) == 1 && ncl == 1 && closeArgs[1] == 1 &&
          closeArgs[2] == 0 && nfin == 0 && r32(p + 0x28) == 0 && r16(p + 0x30) == 0);
    w32(p + 0x28, 0x1234);
    w32(p + 0x34, p + 0x34);
    closeR = 0;
    w16(p + 0x2e, 2);
    w16(p + 0x30, 1);
    CHECK(RReleaseWindowRecord(&G, p, 0, clf, prf, enf, clof, lvf, finf) == 0 && enterN == 1 && leaveN == 0x44 &&
          closeArgs[1] == 0 && nfin == 1);
    w32(p + 0x28, 0);
    CHECK(RReleaseWindowRecord(&G, p, 0, clf, prf, enf, clof, lvf, finf) == 0);
    return fails != 0 ? 1 : (printf("rleaf191 OK\n"), 0);
}
