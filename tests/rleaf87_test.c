#include "../src/Engine/RLeaf87.h"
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
static uint8_t M[0x40000];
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
static uint32_t H[16][5], ret;
static int calls;
static uint32_t call(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    if (calls < 16) {
        H[calls][0] = a;
        H[calls][1] = b;
        H[calls][2] = c;
        H[calls][3] = d;
        H[calls][4] = e;
    }
    calls++;
    return ret;
}
static uint32_t V[6], vcalls;
static uint32_t vc(uint32_t s, uint32_t sl, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    V[0] = s;
    V[1] = sl;
    V[2] = a;
    V[3] = b;
    V[4] = c;
    V[5] = d;
    vcalls++;
    return ret;
}
#define RESET                                                                                                          \
    do {                                                                                                               \
        calls = 0;                                                                                                     \
        vcalls = 0;                                                                                                    \
        ret = 0;                                                                                                       \
    } while (0)
int main(void)
{
    uint32_t o = 0x1000;
    RESET;
    RCtorTwoVptrEmbedded(&G, o, 5, 6, 0x100, 0x200, call, call);
    CHECK(r32(o) == 0x208 && r32(o + 4) == 5 && H[0][0] == o + 8 && H[1][1] == 6);
    RESET;
    ret = 3;
    CHECK(RShiftPointBy(0x00100020, 2, call) == ((0x10 - 3) << 16 | (0x20 - 3)) && H[0][0] == 0xfffffffeu &&
          H[0][1] == 2);
    RESET;
    w32(o + 4, 0x44);
    RDtorTwoVptrsThen(&G, o, call, call);
    CHECK(H[0][0] == 0x44 && r32(o + 4) == 0 && r32(o) == 0x355b68 && calls == 2);
    RESET;
    w8(0x2000, 0);
    RLazyRegisterThen(&G, 0x2000, 0x77, 0x88, 0x99, call, call);
    CHECK(calls == 2 && H[0][0] == 0x77 && M[0x2000] == 1 && H[1][0] == 0x88 && H[1][1] == 0x99);
    RESET;
    RLazyRegisterThen(&G, 0x2000, 0x77, 0x88, 0x99, call, call);
    CHECK(calls == 1);
    RESET;
    w32(0x2100, 3);
    w32(o + 0x58, 0x300);
    RCallIfKindThree(&G, 0x2100, o, call);
    CHECK(H[0][0] == 0x304 && calls == 1);
    RESET;
    w32(0x2100, 2);
    RCallIfKindThree(&G, 0x2100, o, call);
    CHECK(calls == 0);
    RESET;
    w32(o + 8, 0x2200);
    w16(0x2200 + 0x46, 9);
    w16(o + 0xc, -3);
    RSwapShortAround(&G, o, call);
    CHECK(H[0][0] == 0x2200 && H[0][1] == 0xfffffffdu && r16(o + 0xc) == 9);
    RESET;
    w32(0x2300, 5);
    RSlot20WithOutWord(&G, o, 1, 2, 3, 4, 0x2300, vc);
    CHECK(r32(0x2300) == 0 && V[1] == 0x20 && V[4] == 3 && V[5] == 4);
    w32(o, 0x5010);
    w32(0x5010 - 0xc, 0x40);
    w32(o + 0xf0, 0x11);
    w32(o + 0xf4, 0x22);
    RESET;
    RBaseThenVbaseOwner(&G, o, call, call);
    CHECK(H[1][0] == 0x11 && H[1][1] == o + 0x40 + 100 && H[1][2] == 0x22);
    RESET;
    RForwardThenOnCode(1, 2, 3, 0x73666d74, 0x73666d74, call, call);
    CHECK(calls == 2);
    RESET;
    RForwardThenOnCode(1, 2, 3, 5, 0x73666d74, call, call);
    CHECK(calls == 1);
    w32(0x2400, 0x00020001);
    w32(0x2500 + 8, 0x00020001);
    w8(0x2500 + 0x60, 1);
    RESET;
    CHECK(RSetPointNotify(&G, 0x2500, 0x2400, vc) == 1 && vcalls == 0);
    w32(0x2400, 0x00020005);
    CHECK(RSetPointNotify(&G, 0x2500, 0x2400, vc) == 1 && vcalls == 1 && V[1] == 0x38 && r32(0x2508) == 0x00020005);
    w8(0x2500 + 0x60, 0);
    w32(0x2400, 0x00030005);
    RESET;
    RSetPointNotify(&G, 0x2500, 0x2400, vc);
    CHECK(vcalls == 0);
    RESET;
    w16(o + 10, 7);
    ret = 0x55;
    RFeedShortThen(&G, o, 4, call, call, call);
    CHECK(H[0][0] == 7 && H[0][1] == 2 && H[1][0] == 4 && H[1][1] == 0x55 && calls == 3);
    RESET;
    ret = 0x1234;
    CHECK(RNewRegistered(8, -1, 3, 4, call, call, call) == 0x1234 && H[1][1] == 8 && H[1][2] == 0xffff &&
          H[2][0] == 8 && H[2][1] == 0x1234);
    w16(0x2600, 0x180);
    w32(0x2700 + 0xe4, 1);
    RESET;
    ret = 0x2700;
    CHECK(RPassIfConfigured(&G, 0x2600, call) == 0x2600);
    w32(0x2700 + 0xe4, 0);
    CHECK(RPassIfConfigured(&G, 0x2600, call) == 0);
    w16(0x2600, 1);
    w32(0x2700 + 0xe4, 1);
    CHECK(RPassIfConfigured(&G, 0x2600, call) == 0);
    w32(o + 0x18, 0x2800);
    w32(0x2800, 0x2900);
    w16(0x2900 + 10, 1);
    w16(0x2900 + 8, 2);
    w16(0x2900 + 0xe, 3);
    w16(0x2900 + 0xc, 4);
    CHECK(RPackRectShorts(&G, o) == (1ull | 2ull << 16 | 3ull << 32 | 4ull << 48));
    w32(0x2a00 + 0xc, 0x99);
    RESET;
    RCtorCopyOwner(&G, o, 0x2a00, call);
    CHECK(r32(o) == 0x363420 && r32(o + 0xc) == 0x99 && r32(o + 4) == 0 && calls == 1);
    RESET;
    ret = 5;
    RChainThree(9, call, call, call);
    CHECK(H[2][0] == 9 && H[2][1] == 5 && calls == 3);
    RESET;
    w32(o + 0x28, 0);
    RForwardThenIfOwner(&G, o, 2, call, call);
    CHECK(calls == 1);
    w32(o + 0x28, 1);
    RESET;
    RForwardThenIfOwner(&G, o, 2, call, call);
    CHECK(calls == 2);
    {
        double d[2] = {3.9, -2.9};
        memcpy(M + 0x2b00, d, 16);
        RESET;
        ret = 0x42;
        RStoreFromDoubles(&G, 0x2b00, 0x2c00, 7, call);
        CHECK(r32(0x2c00) == 0x42 && H[0][0] == 7 && H[0][1] == 3 && H[0][2] == 0xfffffffeu);
    }
    w32(o + 0x38, 2);
    w32(o + 0x2c, 0x3000);
    RESET;
    RRecordKindThen(&G, o, 2, 0x2d00, 0x77, call, call);
    CHECK(r32(0x2d00) == 2 && H[0][0] == 0x3030 && H[1][0] == 0x303c && H[1][1] == 0x77);
    RESET;
    w32(o + 0x108, 0x31);
    RBaseThenSendByte(&G, o, 0x2e00, call, call);
    CHECK(H[1][0] == 0x31 && H[1][1] == 0xfa04 && H[1][4] == 0x2e00 && H[1][3] == 0);
    w32(0x2f00, 0xabc);
    w32(o + 0x128, 1);
    RESET;
    RStoreLongFlagNotify(&G, o, 0x2f00, 0x12e, 0, 0xb0, vc);
    CHECK(r32(o + 0x12e) == 0xabc && M[o + 0x12c] == 0 && vcalls == 1 && V[1] == 0xb0);
    w32(o + 0x128, 0);
    RESET;
    RStoreLongFlagNotify(&G, o, 0x2f00, 0x132, 1, 0xb4, vc);
    CHECK(r32(o + 0x132) == 0xabc && M[o + 0x12c] == 1 && vcalls == 0);
    RESET;
    ret = 9;
    RCtorFromResult(&G, o, 0x400, call, call);
    CHECK(H[1][1] == 9 && r32(o) == 0x408);
    RESET;
    RCtorGuarded(&G, o, 0x366028, 0x55, call);
    CHECK(r32(o) == 0x366028 && r32(o + 12) == 0 && H[0][0] == o + 0x10 && H[0][1] == 0x55);
    w32(o + 0x84, 6);
    w32(o + 0x6c, 7);
    RESET;
    RDtorLists(&G, o, 0x365fc8, call, call, call, call);
    CHECK(r32(o) == 0x365fc8 && H[0][0] == o + 0x94 && H[1][0] == o + 0x7c && H[1][1] == 6 && H[2][0] == o + 0x64 &&
          H[2][1] == 7 && calls == 4);
    w32(o + 0x48, 0x3100);
    RESET;
    ret = 0x3200;
    RSelectUnlessSpecial(&G, o, 5, vc);
    CHECK(vcalls == 2 && V[0] == 0x3200 && V[1] == 0x10 && V[2] == 0x50001 && V[4] == 1);
    RESET;
    RSelectUnlessSpecial(&G, o, 0xd3, vc);
    CHECK(vcalls == 0);
    RSelectUnlessSpecial(&G, o, 0xdc, vc);
    CHECK(vcalls == 0);
    w32(o + 500, 0x3300);
    RESET;
    ret = 0x10007;
    CHECK(RSlot20Member1f4(&G, o, 1, 2, -1, 4, vc) == 7 && V[0] == 0x3300 && V[1] == 0x20 && V[4] == 0xffff);
    w32(0x3400 + 4, 0x66);
    w32(o + 0xc4, 0);
    RESET;
    CHECK(RToggleMenuCommand(&G, o, 0x3400, call, call) == 1 && H[0][1] == 0x66);
    w32(o + 0xc4, 1);
    CHECK(RToggleMenuCommand(&G, o, 0x3400, call, call) == 1 && calls == 2);
    RESET;
    RReleaseIfSet87(0, vc);
    CHECK(vcalls == 0);
    RReleaseIfSet87(5, vc);
    CHECK(vcalls == 1 && V[1] == 8);
    RESET;
    RCtorThenMaybeInit(&G, o, 1, 2, 3, 1, 4, 0x500, call, call);
    CHECK(r32(o) == 0x508 && calls == 2 && H[0][4] == 4);
    RESET;
    RCtorThenMaybeInit(&G, o, 1, 2, 3, 0, 4, 0x500, call, call);
    CHECK(calls == 1);
    w32(o + 0x268, 0x3500);
    w16(0x3600 + 0x10, 5);
    w32(0x3600 + 8, 0x3700);
    RESET;
    ret = 0x40;
    CHECK(RRecordSlot0Then(&G, o, 0x3600, call, vc) == 0 && V[0] == 0x3700 && V[1] == 0 && H[0][0] == 0x3500 &&
          H[0][1] == 0x44 && H[0][2] == 0x3614 && H[0][3] == 5);
    w32(o + 0x28, 0x3800);
    RESET;
    RCountEnumerated(&G, o, 1, 0x3900, 0x77, call, call);
    CHECK(r16(0x3900) == 1 && H[1][2] == 0x77 && H[1][3] == 0x3900);
    w32(o + 0x28, 0);
    RCountEnumerated(&G, o, 1, 0x3900, 0x77, call, call);
    CHECK(r16(0x3900) == 0);
    w16(o + 0xb94, 0x47b7);
    RESET;
    RBaseSlot9cThenCheck(&G, o, call, vc, call);
    CHECK(V[1] == 0x9c && calls == 2 && H[1][1] == 1);
    w16(o + 0xb94, 0);
    RESET;
    RBaseSlot9cThenCheck(&G, o, call, vc, call);
    CHECK(calls == 1);
    RESET;
    ret = 0x3a00;
    RSlot30ThenSlot10(7, 1, call, vc);
    CHECK(V[0] == 0x3a00 && V[1] == 0x10 && V[2] == 0xd70001 && V[3] == 7 && V[4] == 1 && vcalls == 2);
    w32(o, 0x5010);
    w32(o + 0x128, 0x4d);
    RESET;
    RVbaseSlot80Then(&G, o, call, vc, call, call);
    CHECK(H[0][0] == o + 0x40 && V[1] == 0x80 && H[1][1] == 0x4d && calls == 3);
    RESET;
    RCtorWindowA(&G, o, call, call);
    CHECK(r32(o) == 0x35f46c && r32(o + 0x16c) == 0x35f5d0 && H[0][1] == 0x35f6e4);
    RESET;
    RDtorWindowA(&G, o, call, call);
    CHECK(H[0][0] == o + 0x16c && H[1][1] == 0x35f6e4 && r32(o) == 0x35f46c);
    RESET;
    RCtorSizedName(&G, o, 0x66, call);
    CHECK(H[0][1] == 0x200 && r32(o) == 0x363b68 && r32(o + 0x18) == 0x16 && r32(o + 0x14) == 0x66 &&
          r16(o + 0x1c) == 1);
    RESET;
    RDtorStreamB(&G, o, call, call, call);
    CHECK(r32(o) == 0x35d62c && r32(o + 0x140) == 0x35d7c8 && H[0][0] == o + 0x11c && calls == 3);
    RESET;
    RCtorMultiVptr(&G, o, 0x700, 0x800, call, call);
    CHECK(r32(o) == 0x70c && r32(o + 0x120) == 0x910 && r32(o + 0x108) == 0x7b8 && H[0][1] == 0x804);
    if (fails) return 1;
    puts("rleaf87 ok");
    return 0;
}
