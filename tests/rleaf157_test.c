#include "../src/Engine/RLeaf157.h"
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
static uint8_t M[0x5000];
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
static uint32_t foundRet = 1, entryV, menuV;
static uint32_t findf(A8)
{
    w32(c, entryV);
    w32(d, menuV);
    return foundRet;
}
static uint32_t menuObjf(A8)
{
    return 0x7000;
}
static uint32_t gmid(A8)
{
    return 0xffff8001;
}
static uint32_t logv[10], nlog;
static uint32_t delm(A8)
{
    logv[nlog++] = 0x100 + (a & 0xffff);
    return 0;
}
static uint32_t deli(A8)
{
    logv[nlog++] = 0x200 + b;
    return 0;
}
static uint32_t dest(A8)
{
    logv[nlog++] = 0x300;
    return 0;
}
static uint32_t frf(A8)
{
    logv[nlog++] = 0x400;
    return 0;
}
static uint32_t drw(A8)
{
    logv[nlog++] = 0x500;
    return 0;
}
static uint32_t vcalls[8][3], nv;
static uint32_t vc(uint32_t self, uint32_t slot, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    vcalls[nv][0] = self;
    vcalls[nv][1] = slot;
    vcalls[nv][2] = a;
    nv++;
    return slot == 0x7c ? 0x6000 : slot == 0x14 ? 0x1ff : 0;
}
static uint32_t allocf(A8)
{
    return 0x2000;
}
static uint32_t convf(A8)
{
    w32(a, b);
    return 0;
}
static uint32_t regd;
static uint32_t regf(A8)
{
    regd = a;
    return 0;
}
static uint32_t dropN, cleanN;
static uint32_t dropf(A8)
{
    dropN++;
    return 0;
}
static uint32_t clf(A8)
{
    cleanN++;
    return 0;
}
static uint32_t ctorv[3];
static uint32_t ctf(A8)
{
    ctorv[0] = a;
    ctorv[1] = r32(b);
    ctorv[2] = c;
    return 0;
}
static uint32_t chk = 1, sendv[4];
static uint32_t chkf(A8)
{
    return chk;
}
static uint32_t sndf(A8)
{
    sendv[0] = b;
    sendv[1] = c;
    sendv[2] = d;
    return 0x99;
}

int main(void)
{
    /* menu entry removal: whole menu */
    w32(0x100 + 0, 0);
    entryV = 0x300;
    menuV = 0x400;
    w32(0x400 + 8, 0x55);
    w16(0x300 + 0x12, 4);
    RDeleteMenuEntry(&G, 1, 0x20000, 0x800, findf, menuObjf, vc, gmid, delm, deli, dest, frf, drw);
    CHECK(nlog == 2 && logv[0] == 0x100 + 0x8001 && logv[1] == 0x500 && vcalls[0][0] == 0x7000 && vcalls[0][1] == 4);
    nlog = 0;
    nv = 0;
    RDeleteMenuEntry(&G, 1, 0x21, 0x800, findf, menuObjf, vc, gmid, delm, deli, dest, frf, drw);
    CHECK(nlog == 4 && logv[0] == 0x200 + 5 && logv[1] == 0x300 && logv[2] == 0x400 && logv[3] == 0x500 &&
          vcalls[0][1] == 0x7c && vcalls[0][2] == 0x21);
    nlog = 0;
    entryV = 0;
    RDeleteMenuEntry(&G, 1, 0x21, 0x800, findf, menuObjf, vc, gmid, delm, deli, dest, frf, drw);
    CHECK(logv[0] == 0x200);
    nlog = 0;
    foundRet = 0;
    RDeleteMenuEntry(&G, 1, 0x21, 0x800, findf, menuObjf, vc, gmid, delm, deli, dest, frf, drw);
    CHECK(nlog == 0);
    /* string invocation */
    w32(0x40, 0);
    w32(0x500 + 0xc, 0x600);
    w32(0x604, 0x700);
    nv = 0;
    CHECK(RInvokeWithStr(&G, 0x500, 0x22, 0x33, 0xa1, 0xa2, 0x40, 0x1000, convf, allocf, regf, vc, dropf, clf) == 0xff);
    CHECK(vcalls[0][0] == 0x700 && vcalls[0][1] == 0x14 && r32(0x1000 + 24) == 0x33 && r32(0x2008) == 0x22 &&
          regd == 0x1000 && dropN == 1 && cleanN == 1 && r32(0x40) == 0x1000);
    /* new-object invocation */
    w32(0x40, 0);
    w32(0x500 + 0xc, 0x600);
    w32(0x610, 0x710);
    nv = 0;
    w32(0x2004, 0);
    CHECK(RInvokeWithNew(&G, 0x11, 0x500, 0x66, 0x77, 0xb1, 0x40, 0x1000, allocf, ctf, vc, clf) == 0x11);
    CHECK(ctorv[0] == 0x2000 && ctorv[1] == 0x77 && ctorv[2] == 1 && r32(0x2000) == 0xb1 && r32(0x200c) == 0x66 &&
          vcalls[0][0] == 0x710 && vcalls[0][1] == 0x10);
    /* local record */
    w16(0x900, 0x12);
    w32(0x904, 0x33);
    w32(0x908, 0x44);
    w32(0x33, 0);
    nv = 0;
    CHECK(RInvokeLocalRecord(&G, 0x500, 0xc1, 0xc2, 0x40, 0x900, 0x904, 0x908, 0x1200, allocf, regf, vc, chkf, sndf,
                             dropf) == 0x99);
    CHECK(vcalls[0][0] == 0x500 && vcalls[0][1] == 0x10 && vcalls[0][2] == 0x1200 && r32(0x200c) == 0x66 &&
          sendv[0] == 0x12);
    chk = 0;
    CHECK(RInvokeLocalRecord(&G, 0x500, 0xc1, 0xc2, 0x40, 0x900, 0x904, 0x908, 0x1200, allocf, regf, vc, chkf, sndf,
                             dropf) == 0);
    return fails != 0 ? 1 : (printf("rleaf157 OK\n"), 0);
}
