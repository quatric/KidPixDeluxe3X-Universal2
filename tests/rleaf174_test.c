#include "../src/Engine/RLeaf174.h"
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
static uint32_t visible, nimg[2], nopaque, lvl;
static uint32_t msgf(uint32_t r, const char *s, uint32_t a, uint32_t b)
{
    if (!strcmp(s, "window")) return 0x70;
    if (!strcmp(s, "isVisible")) return visible;
    if (!strcmp(s, "setOpaque:")) nopaque++;
    if (!strcmp(s, "cell")) return r + 1;
    if (!strcmp(s, "imageNamed:")) return 0x1000 + a;
    if (!strcmp(s, "setLevel:")) lvl = a;
    if (!strcmp(s, "setDisabledImage:")) nimg[r - 0x51 == 0 ? 0 : 1] = a;
    return 0;
}
static uint32_t levelf(A8)
{
    return 100 + a;
}
static float fr[4] = {10, 20, 100, 60};
static uint32_t framef(A8)
{
    memcpy(M + a, fr, 16);
    return 0;
}
static float org[2];
static uint32_t orgf(A8)
{
    memcpy(&org[0], &b, 4);
    memcpy(&org[1], &c, 4);
    return 0;
}

static uint32_t stv, errnov = 4, nstat, lasterr = 0x77, modev = 0x8000, resv, getv, setv, rep = 99, seterr;
static uint32_t statf(A8)
{
    return nstat++ < stv ? 1 : 0;
}
static uint32_t errf(A8)
{
    return errnov;
}
static uint32_t sef(A8)
{
    seterr = a;
    return 0;
}
static uint32_t lef(A8)
{
    return lasterr;
}
static uint32_t modef(A8)
{
    return modev;
}
static uint32_t reff(A8)
{
    return 0x3333;
}
static uint32_t resf(A8)
{
    return resv;
}
static uint32_t getf(A8)
{
    return getv;
}
static uint32_t setf(A8)
{
    return setv;
}
static uint32_t repf(A8)
{
    rep = a;
    return 0;
}

int main(void)
{
    w32(0x100 + 80, 0x50);
    w32(0x100 + 88, 0x60);
    float c0[4] = {0, 0, 0, 0};
    memcpy(M + 0x100 + 56, c0, 16);
    RSlideShowWindowDidLoad(&G, 0x100, 0x400, msgf, levelf, framef, orgf);
    CHECK(lvl == 105 && nopaque == 1 && nimg[0] == 0x1000 && nimg[1] == 0x1001);
    /* empty canvas takes the frame: origin = 10 + (100 - 100) * .5, 20 + (60 - 60) * .125 */
    CHECK(org[0] == 10 && org[1] == 20 && r32(0x100 + 76) == 0);
    float c1[4] = {0, 0, 300, 200};
    memcpy(M + 0x100 + 56, c1, 16);
    nopaque = 0;
    visible = 1;
    w32(0x100 + 76, 5);
    RSlideShowWindowDidLoad(&G, 0x100, 0x400, msgf, levelf, framef, orgf);
    CHECK(org[0] == (300 - 100) * 0.5f && org[1] == (200 - 60) * 0.125f && nopaque == 0 && r32(0x100 + 76) == 0);
    fr[2] = 0;
    w32(0x100 + 76, 5);
    RSlideShowWindowDidLoad(&G, 0x100, 0x400, msgf, levelf, framef, orgf);
    CHECK(r32(0x100 + 76) == 5);
    /* catalog words */
    w32(0x200, 0x210);
    w32(0x214, 0x555);
    RSetFileCatalogWords(&G, 0x200, 1, 2, 0x600, 0x800, statf, errf, sef, lef, modef, reff, resf, getf, setf, repf);
    CHECK(rep == 0 && r32(0x648) == 1 && r32(0x64c) == 2);
    stv = 1;
    nstat = 0;
    rep = 99;
    RSetFileCatalogWords(&G, 0x200, 1, 2, 0x600, 0x800, statf, errf, sef, lef, modef, reff, resf, getf, setf, repf);
    CHECK(rep == 0 && nstat == 2);
    stv = 9;
    nstat = 0;
    errnov = 2;
    RSetFileCatalogWords(&G, 0x200, 1, 2, 0x600, 0x800, statf, errf, sef, lef, modef, reff, resf, getf, setf, repf);
    CHECK(rep == 0x77);
    stv = 0;
    modev = 0x4000;
    seterr = 0;
    RSetFileCatalogWords(&G, 0x200, 1, 2, 0x600, 0x800, statf, errf, sef, lef, modef, reff, resf, getf, setf, repf);
    CHECK(rep == 0x77 && seterr == 0x15);
    modev = 0x8000;
    setv = 1;
    RSetFileCatalogWords(&G, 0x200, 1, 2, 0x600, 0x800, statf, errf, sef, lef, modef, reff, resf, getf, setf, repf);
    CHECK(rep == 0x2846);
    setv = 0;
    getv = 1;
    RSetFileCatalogWords(&G, 0x200, 1, 2, 0x600, 0x800, statf, errf, sef, lef, modef, reff, resf, getf, setf, repf);
    CHECK(rep == 0x2846);
    getv = 0;
    resv = 1;
    rep = 99;
    RSetFileCatalogWords(&G, 0x200, 1, 2, 0x600, 0x800, statf, errf, sef, lef, modef, reff, resf, getf, setf, repf);
    CHECK(rep == 99);
    w32(0x214, 0);
    RSetFileCatalogWords(&G, 0x200, 1, 2, 0x600, 0x800, statf, errf, sef, lef, modef, reff, resf, getf, setf, repf);
    CHECK(rep == 0x2843);
    return fails != 0 ? 1 : (printf("rleaf174 OK\n"), 0);
}
