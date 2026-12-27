#include "../src/Engine/RLeaf220.h"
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
static double res[6][2];
static uint32_t nres, getFail, setCalled;
static double setH, setV;
static void put(uint32_t at, double x, double y)
{
    memcpy(M + at, &x, 8);
    memcpy(M + at + 8, &y, 8);
}
static uint32_t getp(A8)
{
    if (getFail) return 1;
    w32(b, 0xabc);
    return 0;
}
static uint32_t cnt(A8)
{
    w32(b, nres);
    return 0;
}
static uint32_t idx(A8)
{
    put(c, res[b - 1][0], res[b - 1][1]);
    return 0;
}
static uint32_t setres(A8)
{
    setCalled = 1;
    memcpy(&setH, M + b, 8);
    memcpy(&setV, M + b + 8, 8);
    return 0;
}
static char lg[100];
static uint32_t mkname(A8)
{
    strcat(lg, "name,");
    return 0;
}
static uint32_t build(A8)
{
    strcat(lg, "build,");
    return 0;
}
static uint32_t push(A8)
{
    strcat(lg, "push,");
    w32(a + 4, r32(a + 4) + 12);
    return 0;
}
static uint32_t destroy(A8)
{
    strcat(lg, "destroy,");
    return 0;
}
static uint32_t disp(A8)
{
    strcat(lg, "dispose,");
    return 0;
}
static uint32_t esize(A8)
{
    return 40;
}
int main(void)
{
    RPrintResolutionOps po = {getp, cnt, idx, setres};
    res[0][0] = 72;
    res[0][1] = 72;
    res[1][0] = 300;
    res[1][1] = 150;
    res[2][0] = 600;
    res[2][1] = 600;
    res[3][0] = 300;
    res[3][1] = 300;
    nres = 4;
    RChoosePrintResolution(&G, 5, 0x100, &po);
    CHECK(!setCalled);
    nres = 1;
    RChoosePrintResolution(&G, 5, 0x100, &po);
    CHECK(!setCalled);
    getFail = 1;
    nres = 4;
    RChoosePrintResolution(&G, 5, 0x100, &po);
    CHECK(!setCalled);
    getFail = 0;
    /* no square resolution: the original still calls PMSetResolution with 0 x 0 */
    res[0][1] = 1;
    res[2][1] = 1;
    res[3][1] = 1;
    RChoosePrintResolution(&G, 5, 0x100, &po);
    CHECK(setCalled && setH == 0.0 && setV == 0.0);
    /* directory append */
    RDirAppendOps o = {mkname, build, push, destroy, disp, esize};
    uint32_t dir = 0x800, maxE = 0x900, maxB = 0x904;
    w32(dir, 0x1000);
    w32(dir + 4, 0x1000);
    w32(dir + 0xc, 100);
    w32(dir + 0x10, 7);
    w32(maxE, 3);
    w32(maxB, 1000);
    strcpy((char *)M + 0xa00, "good.name");
    strcpy((char *)M + 0xa20, "bad/name");
    RDirAppendEntry(&G, dir, 0xa00, 1, 0x2000, 50, 2, 3, maxE, maxB, 0xb00, 0xb40, &o);
    CHECK(!strcmp(lg, "name,build,push,destroy,dispose,") && r32(dir + 0xc) == 150 && r32(dir + 0x10) == 47 &&
          r32(dir + 4) == 0x100c);
    lg[0] = 0;
    RDirAppendEntry(&G, dir, 0xa20, 1, 0x2000, 50, 2, 3, maxE, maxB, 0xb00, 0xb40, &o);
    RDirAppendEntry(&G, dir, 0, 1, 0x2000, 50, 2, 3, maxE, maxB, 0xb00, 0xb40, &o);
    RDirAppendEntry(&G, dir, 0xa00, 1, 0, 50, 2, 3, maxE, maxB, 0xb00, 0xb40, &o);
    RDirAppendEntry(&G, dir, 0xa00, 1, 0x2000, 0, 2, 3, maxE, maxB, 0xb00, 0xb40, &o);
    RDirAppendEntry(&G, dir, 0xa00, 1, 0x2000, 900, 2, 3, maxE, maxB, 0xb00, 0xb40, &o);
    CHECK(lg[0] == 0);
    w32(dir + 4, 0x1000 + 36);
    RDirAppendEntry(&G, dir, 0xa00, 1, 0x2000, 10, 2, 3, maxE, maxB, 0xb00, 0xb40, &o);
    CHECK(lg[0] == 0);
    return fails != 0 ? 1 : (printf("rleaf220 OK\n"), 0);
}
