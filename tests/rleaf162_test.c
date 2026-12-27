#include "../src/Engine/RLeaf162.h"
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
static uint32_t emptyRet;
static int nb;
static uint32_t emptyf(A8)
{
    return emptyRet;
}
static void boundsf(uint32_t path, double out[4])
{
    nb++;
    out[0] = 3;
    out[1] = 4;
    out[2] = 10;
    out[3] = 20;
}
static uint32_t lg[40], nl;
static uint32_t L(uint32_t v)
{
    lg[nl++] = v;
    return v;
}
static uint32_t nmf(A8)
{
    return L(0x100 + a);
}
static uint32_t cvf(A8)
{
    return L(0x200 + b);
}
static uint32_t rlf(A8)
{
    return L(0x300);
}
static uint32_t drf(A8)
{
    return L(0x400);
}
static uint32_t curf(A8)
{
    return 0x9000;
}
static uint32_t vc(uint32_t self, uint32_t slot, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    L(0x1000 + slot);
    lg[nl++] = self;
    return 0;
}
static uint32_t dsf(A8)
{
    return L(0x500 + a);
}
static uint32_t fof(A8)
{
    return L(0x600 + a);
}
static uint32_t bsf(A8)
{
    return L(0x700);
}
static uint32_t fhf(A8)
{
    return L(0x800 + a);
}
static uint32_t dlf(A8)
{
    return L(0x900 + a);
}

int main(void)
{
    w32(0x100 + 4, 0);
    w16(0x100 + 0xc, 5);
    uint64_t r = RPathBoundsCached(&G, 0x100, emptyf, boundsf);
    CHECK(r == 0 && r16(0x100 + 0x14) == 1);
    w16(0x100 + 0x14, 0);
    w32(0x100 + 4, 0x55);
    emptyRet = 1;
    CHECK(RPathBoundsCached(&G, 0x100, emptyf, boundsf) == 0 && nb == 0);
    w16(0x100 + 0x14, 0);
    emptyRet = 0;
    w16(0x100 + 8, 100);
    w16(0x100 + 10, 200);
    w16(0x100 + 0x16, 1);
    w16(0x100 + 0x18, 2);
    r = RPathBoundsCached(&G, 0x100, emptyf, boundsf);
    /* maxY = 24, maxX = 13, minY = 4, minX = 3; margin = 5: +0xc = 3 + 100 - 5 = 98; +0xe = 4 + 200 - 5 = 199; +0x10 =
     * 13 + 100 + 5 = 118; +0x12 = 24 + 200 + 5 = 229 */
    CHECK(r16(0x100 + 0xc) == 98 && r16(0x100 + 0xe) == 199 && r16(0x100 + 0x10) == 118 && r16(0x100 + 0x12) == 229 &&
          nb == 1);
    CHECK((uint32_t)r == r32(0x100 + 0xc) && (uint32_t)(r >> 32) == r32(0x100 + 0x10));
    CHECK(RPathBoundsCached(&G, 0x100, emptyf, boundsf) == r && nb == 1);
    /* destructor */
    memset(M + 0x400, 0, 0x300);
    w16(0x400 + 0xc, 1);
    w32(0x400 + 8, 7);
    w32(0x400 + 0x14, 1);
    w32(0x400 + 0x10, 0x11);
    w32(0x400 + 0x18, 0x21);
    w32(0x400 + 0x1c, 0x22);
    w32(0x400 + 0x29 * 4, 0x2000);
    w16(0x2000 + 0xc, 1);
    w32(0x400 + 0x2a * 4, 0x2100);
    w32(0x400 + 0x7c, 0x31);
    RDestroyOwner(&G, 0x400, 0xab, 0x800, nmf, cvf, rlf, drf, curf, vc, dsf, fof, bsf, fhf, dlf);
    CHECK(r32(0x400) == 0xab && r32(0x400 + 0x14) == 0 && r32(0x400 + 0x10) == 0 && r32(0x400 + 0x18) == 0 &&
          r32(0x400 + 0x1c) == 0);
    CHECK(lg[0] == 0x107 && lg[1] == 0x307 && lg[2] == 0x300 && lg[3] == 0x400 && lg[4] == 0x1010 && lg[5] == 0x9000 &&
          lg[6] == 0x511);
    /* the children: 0x2000 (flag set: slot 0x18 then 4), 0x2100 (slot 4 only); then base, free, delete */
    uint32_t tail[12];
    memcpy(tail, lg + 7, sizeof tail);
    CHECK(tail[0] == 0x621 && tail[1] == 0x622 && tail[2] == 0x1018 && tail[3] == 0x2000 && tail[4] == 0x1004 &&
          tail[5] == 0x2000 && tail[6] == 0x1004 && tail[7] == 0x2100 && tail[8] == 0x700 && tail[9] == 0x831 &&
          tail[10] == 0x900 + 0x400);
    return fails != 0 ? 1 : (printf("rleaf162 OK\n"), 0);
}
