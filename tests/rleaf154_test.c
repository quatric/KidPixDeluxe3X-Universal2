#include "../src/Engine/RLeaf154.h"
#include <stdio.h>
#include <string.h>
#include <math.h>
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
static void sf(uint32_t a, float f)
{
    memcpy(M + a, &f, 4);
}
static char lg[16][64];
static int nl;
static uint32_t haveWin = 1;
static uint32_t msg(uint32_t recv, const char *sel, uint32_t a, uint32_t b)
{
    snprintf(lg[nl++], 64, "%x %s %x", recv, sel, a);
    if (!strcmp(sel, "window")) return haveWin ? 0x900 : 0;
    if (!strcmp(sel, "getComponents:")) {
        sf(a, 1.0f);
        sf(a + 4, 0.5f);
        sf(a + 8, 0.0f);
        sf(a + 12, 0.5f);
    }
    if (!strcmp(sel, "stringWithCString:encoding:")) return 0x777;
    if (!strcmp(sel, "runModalForWindow:")) return 1;
    return 0;
}
static uint32_t fm[5];
static uint32_t msgFmt(uint32_t recv, const char *sel, uint32_t fmt, uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    fm[0] = recv;
    fm[1] = a;
    fm[2] = b;
    fm[3] = c;
    fm[4] = d;
    return 0x4444;
}
static uint32_t curObj, fbObj, fillRet;
static uint32_t curf(A8)
{
    return curObj;
}
static uint32_t fbf(A8)
{
    return fbObj;
}
static uint32_t fillf(A8)
{
    return fillRet;
}
static uint32_t makeRet, sizes[3], ns, dropped, nclose;
static uint32_t makef(A8)
{
    return makeRet;
}
static uint32_t dropf(A8)
{
    dropped = b;
    return 0;
}
static uint32_t sizef(A8)
{
    return sizes[ns++ % 3];
}
static uint32_t fof(A8)
{
    return 0x55;
}
static uint32_t clf(A8)
{
    nclose++;
    return 0;
}
static uint32_t rel[3];
static uint32_t relf(A8)
{
    rel[0] = a;
    rel[1] = b;
    rel[2] = c;
    return 0;
}

int main(void)
{
    CHECK(RColorComponentsString(&G, 1, 0x99, 0x77, 0x100, msg, msgFmt, roundf) == 0x4444);
    CHECK(fm[0] == 0x99 && fm[1] == 255 && fm[2] == 128 && fm[3] == 0 && fm[4] == 50);
    /* publish sheet: fields at 60, 64, 68; flags at 152 */
    w32(0x200 + 60, 0xa1);
    w32(0x200 + 64, 0xa2);
    w32(0x200 + 68, 0xa3);
    w32(0x200 + 152, 0x5);
    haveWin = 0;
    CHECK(RRunPublishSheet(&G, 0x200, 0xaa, 0xee, 0xcc, 0x300, curf, fbf, fillf, msg) == -0x3e9);
    haveWin = 1;
    curObj = 0;
    fbObj = 0;
    nl = 0;
    CHECK(RRunPublishSheet(&G, 0x200, 0xaa, 0xee, 0xcc, 0x300, curf, fbf, fillf, msg) == 1);
    CHECK(strstr(lg[1], "a1 setStringValue: ee") && strstr(lg[2], "a2 setStringValue: ee") && r32(0x200 + 152) == 0x3 &&
          strstr(lg[4], "aa runModalForWindow: 900"));
    curObj = 0x400;
    w32(0x408, 0x500);
    nl = 0;
    RRunPublishSheet(&G, 0x200, 0xaa, 0xee, 0xcc, 0x300, curf, fbf, fillf, msg);
    CHECK(strstr(lg[1], "cc stringWithCString:encoding: 58a") && strstr(lg[2], "a1 setStringValue: 777"));
    curObj = 0;
    fbObj = 0x410;
    fillRet = 1;
    nl = 0;
    RRunPublishSheet(&G, 0x200, 0xaa, 0xee, 0xcc, 0x300, curf, fbf, fillf, msg);
    CHECK(strstr(lg[1], "cc stringWithCString:encoding: 300"));
    /* sized open */
    w32(0x600, 0x4d524f57);
    w32(0x604, 2);
    w32(0x608, 0x9);
    w32(0x60c, 0x31);
    sizes[0] = 100;
    sizes[1] = 100;
    makeRet = 0x7000;
    ns = 0;
    CHECK(RSizedOpen(&G, 0x600, 0x700, makef, dropf, 5, 0x800, sizef, fof, clf, relf) == 0x7000 && r32(0x700) == 100 &&
          r32(0x604) == 1 && nclose == 1);
    w32(0x604, 1);
    sizes[1] = 90;
    ns = 0;
    w32(0x700, 0);
    CHECK(RSizedOpen(&G, 0x600, 0x700, makef, dropf, 5, 0x800, sizef, fof, clf, relf) == 0 && dropped == 0x7000 &&
          rel[0] == 0x31 && rel[1] == 0x600 && rel[2] == 9);
    w32(0x604, 2);
    sizes[0] = 0x20;
    ns = 0;
    dropped = 0;
    CHECK(RSizedOpen(&G, 0x600, 0x700, makef, dropf, 5, 0x800, sizef, fof, clf, relf) == 0 && dropped == 0);
    w32(0x600, 0);
    w32(0x604, 2);
    CHECK(RSizedOpen(&G, 0x600, 0x700, makef, dropf, 5, 0x800, sizef, fof, clf, relf) == 0);
    CHECK(RSizedOpen(&G, 0, 0x700, makef, dropf, 5, 0x800, sizef, fof, clf, relf) == 0);
    return fails != 0 ? 1 : (printf("rleaf154 OK\n"), 0);
}
