#include "../src/Engine/RLeaf164.h"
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
static uint32_t lg[20], nl;
static uint32_t L(uint32_t v)
{
    lg[nl++] = v;
    return 0;
}
static uint32_t rnf(A8)
{
    L(0x100 + a);
    return L(r32(b + 4));
}
static uint32_t fof(A8)
{
    return L(0x200 + a);
}
static uint32_t rtf(A8)
{
    return L(0x300 + a);
}
static uint32_t drf(A8)
{
    return L(0x400 + a);
}
static uint32_t bsf(A8)
{
    return L(0x500);
}
static uint32_t dlf(A8)
{
    return L(0x600);
}
static uint32_t svf(A8)
{
    return L(0x700);
}
static uint32_t rsf(A8)
{
    return L(0x800);
}
static uint32_t bdf(A8)
{
    w16(b + 2, 10);
    w16(b + 6, 90);
    return 0;
}
static uint32_t lyf(A8)
{
    return L(0x900);
}
static uint32_t thRet;
static uint32_t thf(A8)
{
    w16(e + 2, 120);
    return thRet;
}
static uint32_t chk, chkN;
static uint32_t ckf(A8)
{
    chkN++;
    return chkN == 2 ? chk : 0;
}
static uint32_t vslot, vargs[3];
static uint32_t vc(uint32_t self, uint32_t slot, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    vslot = slot;
    w32(b, 100);
    vargs[0] = a;
    return 0;
}
static uint32_t failv;
static uint32_t flf(A8)
{
    failv = a;
    return 0;
}

int main(void)
{
    w32(0x100 + 0x34, 5);
    w32(0x100 + 0x28, 6);
    w32(0x100 + 0x2c, 7);
    w32(0x100 + 0x30, 8);
    w32(0x100 + 0x20, 9);
    RDestroyCustomWindow(&G, 0x100, 0xa0, 0xa4, 0x800, rnf, fof, rtf, drf, bsf, dlf);
    CHECK(r32(0x100) == 0xa0 && r32(0x104) == 0xa4 && r32(0x100 + 0x34) == 0 && r32(0x100 + 0x28) == 0 &&
          r32(0x100 + 0x2c) == 0 && r32(0x100 + 0x30) == 0 && r32(0x100 + 0x20) == 0);
    CHECK(lg[0] == 0x105 && lg[1] == 2 && lg[2] == 0x206 && lg[3] == 0x307 && lg[4] == 0x409 && lg[5] == 0x500 &&
          lg[6] == 0x600);
    nl = 0;
    RDestroyCustomWindow(&G, 0x100, 0xa0, 0xa4, 0x800, rnf, fof, rtf, drf, bsf, dlf);
    CHECK(nl == 2);
    /* label width */
    w32(0x200 + 0x1c, 0);
    CHECK(RLabelExtraWidth(&G, 0x200, 0x900, svf, rsf, bdf, lyf, thf) == 0);
    w32(0x200 + 0x1c, 0x55);
    w32(0x200 + 0x10, 0x66);
    thRet = 0;
    nl = 0;
    CHECK(RLabelExtraWidth(&G, 0x200, 0x900, svf, rsf, bdf, lyf, thf) == 120 - 90 + 32 + 10);
    CHECK(lg[0] == 0x700 && lg[1] == 0x900 && lg[2] == 0x800);
    thRet = 5;
    CHECK(RLabelExtraWidth(&G, 0x200, 0x900, svf, rsf, bdf, lyf, thf) == 0);
    /* counted stream read */
    w32(0x300 + 0xa8, 0);
    chkN = 0;
    CHECK(RCountedStreamRead(&G, 0x300, 0x400, 1, 2, ckf, vc, flf) == 0 && failv == 0xffffff8e && chkN == 0);
    w32(0x300 + 0xa8, 0x700);
    w32(0x300 + 4, 0);
    w32(0x300 + 8, 0x40590000 >> 0); /* double at +4 = bits */
    {
        double d = 10.0;
        memcpy(M + 0x300 + 4, &d, 8);
    }
    M[0x300 + 0xbc] = 1;
    chkN = 0;
    chk = 0;
    CHECK(RCountedStreamRead(&G, 0x300, 0x400, 1, 2, ckf, vc, flf) == 0 && vslot == 0x10 && vargs[0] == 0x304 &&
          M[0x300 + 0xbc] == 0);
    {
        double d;
        memcpy(&d, M + 0x300 + 4, 8);
        CHECK(d == 110.0);
    }
    chkN = 0;
    chk = 1;
    CHECK(RCountedStreamRead(&G, 0x300, 0x400, 1, 2, ckf, vc, flf) == 0xffffffd9u);
    return fails != 0 ? 1 : (printf("rleaf164 OK\n"), 0);
}
