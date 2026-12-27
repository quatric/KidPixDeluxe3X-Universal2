#include "../src/Engine/RLeaf202.h"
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
static char lg[300];
static uint32_t eqTarget;
static uint32_t topEq;
#define S_TOP 1
static uint32_t msgf(uint32_t r, const char *s, uint32_t a, uint32_t b)
{
    strcat(lg, s);
    strcat(lg, ",");
    if (!strcmp(s, "topElementName")) return 0x50;
    if (!strcmp(s, "isEqualToString:")) {
        if (r == 0x50) return topEq;
        return a == eqTarget;
    }
    if (!strcmp(s, "boolValue")) return 1;
    return 0x60;
}
static uint32_t cs, ca;
static int ncall;
static void callf(uint32_t slot, uint32_t self, uint32_t arg)
{
    cs = slot;
    ca = arg;
    ncall++;
}
static uint32_t ptf(uint32_t base, int32_t i)
{
    return (uint32_t)(10 + i * 10) | ((uint32_t)(100 + i) << 16);
}
static float mx, my, lx[8], ly[8];
static int nl, nfix;
static void movf(uint32_t c, float x, float y)
{
    mx = x;
    my = y;
}
static void linf(uint32_t c, float x, float y)
{
    lx[nl] = x;
    ly[nl] = y;
    nl++;
}
static void fixf(void)
{
    nfix++;
}
int main(void)
{
    /* element 7 equals sA (word 20): slot 0x14 with boolValue 1 */
    topEq = 0;
    eqTarget = 7;
    RPathAnimEndElement(1, 7, 10, 7, 30, 40, msgf, callf);
    CHECK(cs == 0x14 && ca == 1 && ncall == 1);
    /* element 7 matches only sB */
    lg[0] = 0;
    RPathAnimEndElement(1, 7, 10, 20, 7, 40, msgf, callf);
    CHECK(cs == 0x15 && ncall == 2);
    RPathAnimEndElement(1, 8, 10, 20, 30, 40, msgf, callf);
    CHECK(ncall == 2);
    /* top matches: element equals sC -> slot 0xd */
    topEq = 1;
    eqTarget = 8;
    RPathAnimEndElement(1, 8, 10, 20, 30, 8, msgf, callf);
    CHECK(cs == 0xd && ncall == 3);
    lg[0] = 0;
    eqTarget = 99;
    RPathAnimEndElement(1, 8, 10, 20, 30, 40, msgf, callf);
    CHECK(strstr(lg, "parseMilestoneWithElementName:") && ncall == 3);
    /* polyline: origin x = 4, y = 200; count 3 */
    uint32_t self = 0x100;
    w32(self + 0x6c, 4);
    w32(self + 0x70, (uint32_t)200 << 16);
    w16(self + 0x28, 3);
    w16(self + 0x30, 0);
    w32(self + 0x40, 0x11111111);
    w32(self + 0x44, 0x22222222);
    RDrawStrokePolyline(&G, self, 9, 0x30, 0x28, 0x40, ptf, movf, linf, fixf);
    CHECK(mx == 6.0f && my == 100.0f && nl == 2 && lx[0] == 16.0f && ly[0] == 99.0f && lx[1] == 26.0f &&
          ly[1] == 98.0f);
    CHECK(r32(self + 0x108) == 0x11111111 && r32(self + 0x10c) == 0x22222222 && nfix == 0);
    nl = 0;
    w16(self + 0x30, 1);
    RDrawStrokePolyline(&G, self, 9, 0x30, 0x28, 0x40, ptf, movf, linf, fixf);
    CHECK(mx == 16.0f && nl == 1 && lx[0] == 26.0f && r16(self + 0x108) == 20 && r16(self + 0x10a) == 101 &&
          r16(self + 0x10c) == 20 && r16(self + 0x10e) == 101 && nfix == 1);
    return fails != 0 ? 1 : (printf("rleaf202 OK\n"), 0);
}
