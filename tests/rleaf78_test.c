#include "../src/Engine/RLeaf78.h"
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
static uint8_t M[0x20000];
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
static void w8(uint32_t a, uint8_t v)
{
    M[a] = v;
}
static const RGuest70 G = {r32, r16, w32, w16, w8};
static uint32_t A[8], ret;
static uint32_t call(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    A[0] = a;
    A[1] = b;
    A[2] = c;
    A[3] = d;
    A[4] = e;
    A[5] = f;
    A[6] = g;
    A[7] = h;
    return ret;
}
#define ARGS(a, b, c, d, e, f, g, h)                                                                                   \
    (A[0] == (a) && A[1] == (b) && A[2] == (c) && A[3] == (d) && A[4] == (e) && A[5] == (f) && A[6] == (g) &&          \
     A[7] == (h))
int main(void)
{
    uint32_t o = 0x1000;
    RFwdGlobalRest(5, 6, call);
    CHECK(ARGS(5, 6, 0, 0, 0, 0, 0, 0));
    w32(0x2000, 0x11111111);
    w32(0x2004, 0x22222222);
    ret = 0x2000;
    CHECK(RFwdGlobalWide(&G, 5, call) == 0x2222222211111111ull && A[0] == 5);
    RFwdFieldRest(o, 0x210, 9, call);
    CHECK(ARGS(o + 0x210, 9, 0, 0, 0, 0, 0, 0));
    RFwdTwiceRest(4, 9, call);
    CHECK(ARGS(4, 4, 9, 0, 0, 0, 0, 0));
    RFwdRestAfterKind(4, 4, 9, call);
    CHECK(ARGS(4, 4, 9, 0, 0, 0, 0, 0));
    w32(o + 0x50, 0x100);
    w32(o + 0x54, 0x140);
    ret = 0x110;
    CHECK(RFwdIndexOf(&G, o, 7, call) == 4 && ARGS(0x100, 0x140, 7, 0, 0, 0, 0, 0));
    ret = 0xf0;
    CHECK(RFwdIndexOf(&G, o, 7, call) == -4);
    w32(o + 500, 0x33);
    RFwdSelfWord500(&G, o, 8, call);
    CHECK(ARGS(0x33, 8, o, 0, 0, 0, 0, 0));
    w32(o + 200, 1);
    w32(o + 0xa0, 2);
    w32(o + 0xa4, 3);
    RFwdOwnerPair(&G, o, call);
    CHECK(ARGS(1, 2, 3, 0, 0, 0, 0, 0));
    w32(o + 0x268, 0x77);
    RFwdPane268(&G, o, 4, 5, call);
    CHECK(ARGS(0x77, 4, 5, 1, 0, 0, 0, 0));
    RFwdPane268One(&G, o, call);
    CHECK(ARGS(0x77, 1, 0, 0, 0, 0, 0, 0));
    ret = 0x1ffff;
    CHECK(RFwdShort4(1, 2, 3, 4, call) == -1 && ARGS(1, 2, 3, 4, 0, 0, 0, 0));
    CHECK(RFwdShortField74(o, -2, call) == -1 && ARGS(0xfffffffe, o + 0x74, 0, 0, 0, 0, 0, 0));
    CHECK(RFwdShortConst(call) == -1 && ARGS(0xe10, 0xe11, 0, 0, 0, 0, 0, 0));
    w32(o + 0x3c, 0x55);
    ret = 5;
    CHECK(RFwdShortFromLink(&G, o, 1, 2, 3, 4, 5, call) == 5 && ARGS(0x55, 1, 2, 3, 4, 5, 0, 0));
    CHECK(RFwdReturnZero(1, 2, call) == 0 && ARGS(1, 2, 0, 0, 0, 0, 0, 0));
    CHECK(RFwdConstZero(call) == 0 && A[0] == 0x2a73);
    RFwdField0xe4(o, -1, call);
    CHECK(ARGS(o + 0xe4, 0xffffffff, 0, 0, 0, 0, 0, 0));
    w16(o + 0x188, 2);
    ret = 3;
    CHECK(RFwdScaled255(&G, o, call) == 765.0 && ARGS(1, 3, 0, 0, 0, 0, 0, 0));
    w32(o + 0x1c + 2 * 8, 7);
    w32(o + 0x1c + 2 * 8 + 4, 8);
    ret = 2;
    CHECK(RFwdWideAt(&G, o, call) == 0x0000000800000007ull);
    w32(o + 0x110, 0x44);
    RFwdWithGlobal(&G, o, 1, -2, 0x99, call);
    CHECK(ARGS(1, 0xfffffffe, 0x44, 0x99, 8, 0, 0, 0));
    w32(0x3000 + 0x14, 1);
    w32(0x3000 + 0x18, 2);
    w32(0x3000 + 0x10, 3);
    w16(0x3000 + 8, -4);
    RFwdRecordFields(&G, 7, 0x3000, 8, 9, call);
    CHECK(ARGS(7, 0x3000, 1, 2, 3, 0xfffffffc, 8, 9));
    w32(0x3100, 0x66);
    CHECK(RFwdDerefZero(&G, 0x3100, call) == 0 && A[0] == 0x66);
    ret = 0x3200;
    w32(0x3250, 0xabc);
    CHECK(RFwdWord50(&G, 4, call) == 0xabc && ARGS(4, 0, 0, 0, 0, 0, 0, 0));
    w32(0x3234, 1);
    w32(0x3238, 2);
    CHECK(RFwdWide34(&G, 4, call) == 0x0000000200000001ull);
    CHECK(RFwdOrFlag(1, 4) == 5 && RFwdOrFlag(0, 0x20008000) == 0x20008000);
    w32(o, 0x4000);
    w32(0x4000 - 0xc, 0x10);
    RFwdVirtualBaseArgs(&G, o, 1, 2, 3, 4, 5, call);
    CHECK(ARGS(o + 0x10, 1, 2, 3, 4, 5, 0, 0));
    w32(o + 0x10 + 100, 0x11);
    w32(o + 0x10 + 104, 0x22);
    ret = 600;
    CHECK(RFwdRoundUp512(&G, o, call) == 1024 && ARGS(0, 0x402e0000, 0x11, 0x22, 0, 0, 0, 0));
    w32(o + 0x14, 0x88);
    RFwdPaneVolume(&G, o, 0x3f000000, call);
    CHECK(ARGS(0x88, 0, 0, 0, 0x3f000000, 0, 0, 0));
    w32(o + 8, 0x500);
    w32(o + 4, 0x600);
    RFwdTailArgs(&G, o, call);
    CHECK(ARGS(o + 0xc, 0x56c, 0x600, 0, 0, 0, 0, 0));
    w32(0x3300, 5);
    w32(0x3304, 6);
    RFwdPairWords(&G, 0x3300, call);
    CHECK(ARGS(0x3300, 5, 6, 0, 0, 0, 0, 0));
    RFwdFirstWord(&G, 0x3300, call);
    CHECK(ARGS(0x3300, 5, 0, 0, 0, 0, 0, 0));
    w32(0x3400 + 4, 1);
    w32(0x3400 + 8, 2);
    w32(0x3400 + 0xc, 3);
    RFwdRecWord4(&G, 9, 0x3400, 5, 6, call);
    CHECK(ARGS(9, 1, 5, 6, 0x3400, 0, 0, 0));
    RFwdRecWords8c(&G, 9, 0x3400, call);
    CHECK(ARGS(9, 0x3400, 2, 3, 0, 0, 0, 0));
    RFwdRecWord8(&G, 9, 0x3400, 5, 6, call);
    CHECK(ARGS(9, 0x3400, 2, 5, 6, 0, 0, 0));
    w32(o + 0x58, 0x71);
    RFwdWithWord58(&G, o, 0x3400, call);
    CHECK(ARGS(o, 0x3400, 0x71, 0, 0, 0, 0, 0));
    w32(0x3500, 1);
    w32(0x3504, 2);
    w32(0x3508, 3);
    RFwdRecReorder(&G, 9, 0x3500, call);
    CHECK(ARGS(9, 3, 1, 0, 1, 2, 0, 0));
    CHECK(RFwdReturnFirst(4, 5, call) == 4 && ARGS(4, 5, 0, 0, 0, 0, 0, 0));
    w32(o + 0x14, 0x3600);
    w16(0x3600, -3);
    w32(0x3700 + 8, 0x99);
    RFwdPairFromObj(&G, o, 0x3700, call);
    CHECK(ARGS(0x99, 0x3700, 0xfffffffd, 0x3602, 0, 0, 0, 0));
    w32(o + 0x14, 0x321);
    CHECK(RFwdWordFromObj(&G, o, 0x3700, call) == 0 && ARGS(0x99, 0x3700, 0x321, 0, 0, 0, 0, 0));
    RFwdStaticDtor(0x37a700, 0x37a708, call);
    CHECK(ARGS(0x37a700, 0x37a708, 0, 0, 0, 0, 0, 0));
    if (!fails) printf("rleaf78 ok\n");
    return fails != 0;
}
