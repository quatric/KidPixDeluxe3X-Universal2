#include "../src/Engine/RLeaf156.h"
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
static uint32_t inits, initBase;
static void initf(uint32_t base)
{
    inits++;
    initBase = base;
}
static double lof(uint32_t p)
{
    return 10.0;
}
static double hif(uint32_t p)
{
    return 20.0;
}
static int ns;
static int32_t segs[4][2];
static double sv[4][2];
static uint32_t sbase;
static void segf(uint32_t base, int32_t s, int32_t e, double v0, double v1)
{
    sbase = base;
    segs[ns][0] = s;
    segs[ns][1] = e;
    sv[ns][0] = v0;
    sv[ns][1] = v1;
    ns++;
}

int main(void)
{
    wd(0x100 + 0x10c, 0.0);
    wd(0x100 + 0x114, 1.0);
    RBuildEnvelopeOnce(&G, 0x100, initf, lof, hif, segf);
    CHECK(M[0x100 + 0x13c] == 1 && M[0x100 + 0x13d] == 0 && inits == 0 && ns == 0);
    RBuildEnvelopeOnce(&G, 0x100, initf, lof, hif, segf);
    CHECK(ns == 0);
    M[0x100 + 0x13c] = 0;
    wd(0x100 + 0x10c, 0.25);
    wd(0x100 + 0x114, 0.75);
    RBuildEnvelopeOnce(&G, 0x100, initf, lof, hif, segf);
    CHECK(M[0x100 + 0x13d] == 1 && inits == 1 && initBase == 0x100 + 0x11c && sbase == initBase);
    /* span 10 -> 20, c = 10: i1 = 10 + 2.5 = 12, i2 = 10 + 7.5 = 17 */
    CHECK(ns == 3 && segs[0][0] == 10 && segs[0][1] == 12 && sv[0][0] == 0 && sv[0][1] == 1);
    CHECK(segs[1][0] == 12 && segs[1][1] == 17 && sv[1][0] == 1 && sv[1][1] == 1 && segs[2][0] == 17 &&
          segs[2][1] == 20 && sv[2][0] == 1 && sv[2][1] == 0);
    /* d1 = 0, d2 = 0.5: i1 = 10 (no first segment), i2 = 15 */
    ns = 0;
    M[0x100 + 0x13c] = 0;
    wd(0x100 + 0x10c, 0.0);
    wd(0x100 + 0x114, 0.5);
    RBuildEnvelopeOnce(&G, 0x100, initf, lof, hif, segf);
    CHECK(ns == 2 && segs[0][0] == 10 && segs[0][1] == 15 && segs[1][0] == 15 && segs[1][1] == 20 && sv[1][1] == 0);
    /* guarded */
    ns = 0;
    inits = 0;
    wd(0x200 + 0x11c, 0.5);
    wd(0x200 + 0x124, 1.0);
    RBuildEnvelopeGuarded(&G, 0x200, initf, lof, hif, segf);
    CHECK(M[0x200 + 0x14c] == 1 && initBase == 0x200 + 300 && ns == 2 && segs[0][1] == 15 && segs[1][0] == 15 &&
          segs[1][1] == 20 && sv[1][1] == 1);
    ns = 0;
    RBuildEnvelopeGuarded(&G, 0x200, initf, lof, hif, segf);
    CHECK(ns == 0 && inits == 1);
    return fails != 0 ? 1 : (printf("rleaf156 OK\n"), 0);
}
