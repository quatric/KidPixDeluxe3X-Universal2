#include "../src/Engine/RLeaf213.h"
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
static uint32_t fb(float f)
{
    uint32_t v;
    memcpy(&v, &f, 4);
    return v;
}
static float fv(uint32_t a)
{
    float f;
    memcpy(&f, M + a, 4);
    return f;
}
static int32_t failCode;
static int nfail, nbad, nunlock, nunion;
static void failf(int32_t c)
{
    failCode = c;
    nfail++;
}
static void badf(void)
{
    nbad++;
}
static uint32_t isr(A8)
{
    return a != 0;
}
static uint32_t masterf(A8)
{
    return 0x1800;
}
static uint32_t lockf(A8)
{
    return 0x2000;
}
static uint32_t sizef(A8)
{
    return 0x10 + 2 * 8;
}
/* shifts the rect: x += 1 for the 4-short record (first short only) */
static uint32_t xformf(A8)
{
    memcpy(M + c, M + b, 8);
    int16_t v;
    memcpy(&v, M + c, 2);
    v++;
    memcpy(M + c, &v, 2);
    return 0;
}
static uint32_t unionf(A8)
{
    nunion++;
    return 0;
}
static uint32_t unlockf(A8)
{
    nunlock++;
    return 0;
}
int main(void)
{
    uint32_t self = 0x100;
    w32(self + 0x44, 6);
    w32(self + 0x28, 0x1000);
    w32(self + 0x34, 0x1100);
    for (int i = 0; i < 6; i++) {
        w32(0x1000 + i * 4, fb(2.0f));
        w32(0x1100 + i * 4, fb(3.0f));
    }
    /* mono: stride 2, 2 frames -> 4 elements, data at 0x1400 */
    uint32_t bufs = 0x300;
    w32(bufs, 1);
    w32(bufs + 4, 2);
    w32(bufs + 12, 0x1400);
    for (int i = 0; i < 8; i++)
        w32(0x1400 + i * 4, fb(1.0f));
    RApplyGains(&G, self, bufs, 2, 1, 0, failf);
    CHECK(fv(0x1400) == 2.0f && fv(0x140c) == 2.0f && fv(0x1410) == 1.0f && nfail == 0);
    /* offset 5: only one gain is left (avail 1) -> n = 1 (stride 2 -> 2 elements, the gain table runs on past its end,
     * reading zero) */
    for (int i = 0; i < 8; i++)
        w32(0x1400 + i * 4, fb(1.0f));
    RApplyGains(&G, self, bufs, 4, 5, 1, failf);
    CHECK(fv(0x1400) == 3.0f && fv(0x1404) == 0.0f && fv(0x1408) == 1.0f);
    /* stereo: records at +4 and +16, third word = float data */
    w32(bufs, 2);
    w32(bufs + 4 + 8, 0x1500);
    w32(bufs + 16 + 8, 0x1600);
    for (int i = 0; i < 4; i++) {
        w32(0x1500 + i * 4, fb(1.0f));
        w32(0x1600 + i * 4, fb(1.5f));
    }
    RApplyGains(&G, self, bufs, 3, 0, 1, failf);
    CHECK(fv(0x1500) == 3.0f && fv(0x1508) == 3.0f && fv(0x150c) == 1.0f && fv(0x1608) == 4.5f && fv(0x160c) == 1.5f);
    /* errors */
    w32(bufs, 0);
    RApplyGains(&G, self, bufs, 1, 0, 0, failf);
    CHECK(failCode == (int32_t)0xffffd58c);
    w32(bufs, 1);
    RApplyGains(&G, self, bufs, 1, 7, 0, failf);
    CHECK(failCode == -1 && nfail == 2);
    /* region: base 0x2000: bounds at +4, count 2 at +0xe, rect0 at +0x10, rect1 at +0x18 */
    w16(0x1800 + 0xe, 2);
    w16(0x2000 + 0xe, 2);
    w16(0x2000 + 0x10, 10);
    w16(0x2000 + 0x12, 11);
    w16(0x2000 + 0x14, 12);
    w16(0x2000 + 0x16, 13);
    w16(0x2000 + 0x18, 20);
    w16(0x2000 + 0x1a, 21);
    RTransformRegion(&G, self, 7, 0x500, 0x510, isr, masterf, lockf, sizef, xformf, unionf, unlockf, badf);
    CHECK(r16(0x2000 + 0x10) == 11 && r16(0x2000 + 0x12) == 11 && r16(0x2000 + 0x14) == 12 && r16(0x2000 + 0x4) == 11);
    CHECK(r16(0x2000 + 0x18) == 21 && nunion == 1 && nunlock == 1 && nbad == 0);
    RTransformRegion(&G, self, 0, 0x500, 0x510, isr, masterf, lockf, sizef, xformf, unionf, unlockf, badf);
    CHECK(nbad == 1);
    w16(0x1800 + 0xe, 0);
    RTransformRegion(&G, self, 7, 0x500, 0x510, isr, masterf, lockf, sizef, xformf, unionf, unlockf, badf);
    CHECK(nbad == 2);
    return fails != 0 ? 1 : (printf("rleaf213 OK\n"), 0);
}
