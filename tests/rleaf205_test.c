#include "../src/Engine/RLeaf205.h"
#include <stdio.h>
#include <string.h>
#include <strings.h>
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
static int nfree, nerase, nrefresh, ninv, nvc7, nEs;
static int cmpf(uint32_t a, uint32_t b)
{
    return strcasecmp((const char *)M + a, (const char *)M + b);
}
static uint32_t freef(A8)
{
    nfree++;
    return 0;
}
static uint32_t erasef(A8)
{
    nerase++;
    uint32_t end = r32(a + 4);
    memmove(M + b, M + b + 4, end - b - 4);
    w32(a + 4, end - 4);
    return 0;
}
static uint32_t eshort(A8)
{
    nEs++;
    uint32_t end = r32(a + 4);
    memmove(M + b, M + b + 2, end - b - 2);
    w32(a + 4, end - 2);
    return 0;
}
static uint32_t refreshf(A8)
{
    nrefresh++;
    return 0;
}
static uint32_t invf(A8)
{
    ninv++;
    return 0;
}
static uint32_t vcf(uint32_t s, uint32_t slot, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    if (slot == 0x6c && a == 7) nvc7++;
    return 0;
}
static uint32_t createf(A8)
{
    return a == 0x800000 ? 5 : 0;
}
static uint32_t fetchf(A8)
{
    return a == 5 ? 0x3000 : 0;
}
static uint32_t setupArgs[6];
static uint32_t setupf(A8)
{
    setupArgs[0] = a;
    setupArgs[1] = b;
    setupArgs[2] = c;
    setupArgs[3] = d;
    setupArgs[4] = e;
    return 0;
}
int main(void)
{
    uint32_t self = 0x1000;
    /* vector of 3 names at 0x1800 (words begin +0, end +4) */
    strcpy((char *)M + 0x2000, "alpha");
    strcpy((char *)M + 0x2010, "Beta");
    strcpy((char *)M + 0x2020, "gamma");
    w32(0x1800, 0x1900);
    w32(0x1804, 0x190c);
    w32(0x1900, 0x2000);
    w32(0x1904, 0x2010);
    w32(0x1908, 0x2020);
    w32(self + 0x248, 0x1800);
    /* short flags vector: begin +0x24c end +0x250 */
    w32(self + 0x24c, 0x1a00);
    w32(self + 0x250, 0x1a06);
    w16(0x1a00, 1);
    w16(0x1a02, 2);
    w16(0x1a04, 3);
    w32(self + 0x64, 9);
    w16(self + 0x6a, 2);
    strcpy((char *)M + 0x2100, "BETA");
    CHECK(RRemoveNamedEntry(&G, self, 0x2100, cmpf, freef, erasef, eshort, refreshf, invf, vcf) == 1);
    CHECK(nfree == 1 && nerase == 1 && nEs == 1 && nrefresh == 1 && ninv == 2 && nvc7 == 1);
    CHECK(r16(self + 0x68) == 2 && r32(0x1900 + 4) == 0x2020 && r16(self + 0x232) == (int16_t)0xffff);
    CHECK(r16(0x1a00) == 0 && r16(0x1a02) == 0);
    strcpy((char *)M + 0x2100, "none");
    CHECK(RRemoveNamedEntry(&G, self, 0x2100, cmpf, freef, erasef, eshort, refreshf, invf, vcf) == 0 && nfree == 1);
    /* overlay setup: bounds words 0x64 = (x 10 | y 20 <<16)? pairs: +0x64 lo short 20, +0x66 10, +0x68 lo 60, +0x6a 50
     */
    uint32_t s2 = 0x1200;
    w16(s2 + 0x64, 20);
    w16(s2 + 0x66, 10);
    w16(s2 + 0x68, 60);
    w16(s2 + 0x6a, 50);
    w32(0x1b00, (uint32_t)100 | (200u << 16));
    w32(0x1b04, (uint32_t)150 | (260u << 16));
    w32(0x1b10, 0x1c00);
    w16(0x1c00 + 0x7c, 33);
    ROverlayControlSetup(&G, s2, 0, 0x1b00, 0x1b10, 0xaa, 0xbb, 0x1d00, 0x1d10, createf, fetchf, setupf, vcf);
    CHECK(r16(s2 + 0xec) == 5 && r32(0x3000 + 0xcc) == s2 && r32(0x3000 + 0x5c) == 0x80200b &&
          r32(0x3000 + 0x4c) == 100);
    CHECK(r32(0x3000 + 0x28) == 0xaa && r32(0x3000 + 0x1c) == 0xbb && M[0x3000 + 0xc0] == 1);
    CHECK(r32(s2 + 0x108) == r32(s2 + 0x64) && r32(0x3000 + 0xa0) == r32(s2 + 0x64));
    /* centre: x (10 + 50) / 2 = 30, y (20 + 60) / 2 = 40 */
    CHECK(r32(0x1d00) == (40u | (30u << 16)));
    /* half sizes: width (50 - 10) / 2 = 20, height (60 - 20) / 2 = 20 */
    CHECK(r32(0x1d10) == ((uint32_t)(100 - 20) | ((uint32_t)(200 - 20) << 16)) &&
          r32(0x1d14) == ((uint32_t)(150 + 20) | ((uint32_t)(260 + 20) << 16)));
    CHECK(setupArgs[0] == 0x3000 && setupArgs[2] == 4 && setupArgs[3] == 33 && setupArgs[4] == 0x1d10);
    /* an app with a busy document skips the setup */
    w32(0x1e00 + 0x80, 0x1f00);
    w16(0x1f00 + 0xb4, 1);
    w16(s2 + 0xec, 0);
    w32(0x3000 + 0x5c, 0);
    ROverlayControlSetup(&G, s2, 0x1e00, 0x1b00, 0x1b10, 0xaa, 0xbb, 0x1d00, 0x1d10, createf, fetchf, setupf, vcf);
    CHECK(r16(s2 + 0xec) == 0 && r32(0x3000 + 0x5c) == 0);
    return fails != 0 ? 1 : (printf("rleaf205 OK\n"), 0);
}
