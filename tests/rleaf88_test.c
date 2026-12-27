#include "../src/Engine/RLeaf88.h"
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
static uint32_t H[16][8], ret;
static int calls;
static uint32_t call(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    if (calls < 16) {
        H[calls][0] = a;
        H[calls][1] = b;
        H[calls][2] = c;
        H[calls][3] = d;
        H[calls][4] = e;
        H[calls][5] = f;
        H[calls][6] = g;
        H[calls][7] = h;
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
    w32(o + 0x18, 0);
    RCallStoredCallback(&G, o, call);
    CHECK(calls == 0);
    w32(o + 0x18, 1);
    w32(o + 0x1c, 7);
    w32(o, 8);
    w32(o + 4, 9);
    RCallStoredCallback(&G, o, call);
    CHECK(H[0][0] == 7 && H[0][1] == 8 && H[0][2] == 9);
    RESET;
    w32(o + 8, 3);
    w32(o + 0x1c, 0x1ff);
    w32(o + 0xc, 4);
    w32(0x2000, 5);
    RApplyThreeSettings(&G, o, 0x2000, call, call, call);
    CHECK(H[0][1] == 3 && H[0][2] == 0xff && H[1][1] == 4 && H[2][1] == 5);
    RESET;
    RCtorWithWord54(&G, o, 1, 2, 0x100, call);
    CHECK(r32(o) == 0x108 && r32(o + 0x54) == 2 && H[0][1] == 1);
    RESET;
    w32(o + 0x98, 5);
    RResetAndApply88(&G, o, 0x77, call, call, call);
    CHECK(H[0][0] == o + 0x2c && H[1][0] == o + 0x84 && H[1][1] == 0x77 && H[2][1] == 1);
    w32(o + 0x98, 0);
    RESET;
    RResetAndApply88(&G, o, 0x77, call, call, call);
    CHECK(H[2][1] == 0);
    RESET;
    RResetAndApplyOne(o, 0x77, call, call, call);
    CHECK(H[2][1] == 1 && calls == 3);
    RESET;
    RCtorEmbeddedBase(&G, o, 1, 2, 0x200, call);
    CHECK(H[0][0] == o + 4 && r32(o) == 0x20c && r32(o + 4) == 0x244);
    RCtorChainedVptr(&G, o, 9, 0x300, 0x400);
    CHECK(r32(o) == 0x408 && r32(o + 4) == 9);
    RESET;
    RSlotOfSecond(5, 0x8c, vc);
    CHECK(V[0] == 5 && V[1] == 0x8c);
    RESET;
    RCtorTwoVptrs(&G, o, 1, 2, 3, 4, 0x500, call);
    CHECK(H[0][4] == 4 && r32(o) == 0x508 && r32(o + 8) == 0x5ec);
    RESET;
    RForwardIfSetThen(1, 2, -1, 0, call, call);
    CHECK(calls == 1);
    RESET;
    RForwardIfSetThen(1, 2, -1, 9, call, call);
    CHECK(calls == 2 && H[0][2] == 0xffff && H[0][3] == 9);
    RESET;
    RCtorTwoVptrsThen(&G, o, 0x43, 0x1a0, 0x600, 0x700, call, call);
    CHECK(r32(o) == 0x60c && r32(o + 0x10c) == 0x7a0 && H[0][1] == 0x704 && calls == 2);
    RESET;
    RCallGlobalFunction(call);
    CHECK(calls == 1);
    RESET;
    w32(o + 0x268, 0x3000);
    RBuildThenForward(&G, o, 1, 2, 3, -1, 5, 0x3100, call, call);
    CHECK(H[0][0] == 0x3100 && H[0][3] == 0xffff && H[1][0] == 0x3000 && H[1][2] == 0x3100 && H[1][3] == 1);
    RESET;
    RInitPortRects(&G, o, 1, 2, -3, call, call, call);
    CHECK(r32(o + 0x268) == o + 0x30 && r32(o + 0x26c) == o + 0x14c && H[2][0] == o + 0x34 && H[2][3] == 0xfffffffdu &&
          H[2][5] == 1);
    RESET;
    RBuildThenUse(1, 2, 3, 4, -1, -2, 0xab, 0x3200, call, call);
    CHECK(H[0][0] == 0x3200 && H[0][1] == 1 && H[0][2] == 3 && H[0][3] == 2 && H[0][5] == 0xffff && H[0][7] == 0xab &&
          H[1][0] == 0x3200);
    RESET;
    ret = 0x1234;
    CHECK(RResultToByteCall(1, 0x55, call, call) == 0x34 && H[1][0] == 0x55 && H[1][1] == 0x1234);
    w32(0x3300, 0x4000);
    w32(0x3304, 0x4040);
    w32(o, 0x99);
    RESET;
    ret = 0x7;
    RSizeThenFill(&G, o, 0x3300, call, call);
    CHECK(H[0][1] == 4 && r32(o + 4) == 7 && H[1][2] == 0x99);
    RESET;
    RCtorBufferManager(&G, o, 0x66, call, call, call);
    CHECK(H[1][0] == o + 0x58 && H[2][0] == o + 0x94 && M[o + 0xd0] == 0 && H[3][0] == o + 0xd4 && H[3][1] == 0x66 &&
          calls == 4);
    RESET;
    w32(o + 0xc, 8);
    w32(o + 0x4c, 5);
    RHideAndKillTimer(&G, o, call, call);
    CHECK(H[0][0] == 8 && H[1][0] == 5 && r32(o + 0x4c) == 0 && calls == 2);
    RESET;
    RHideAndKillTimer(&G, o, call, call);
    CHECK(calls == 1);
    RESET;
    ret = 0x10;
    RAdvanceThenCall(9, call, call, call);
    CHECK(H[1][0] == 9 && H[1][1] == 0x18 && calls == 3);
    RESET;
    w32(o + 8, 1);
    w32(o + 4, 2);
    RLoadLibraryDirs(&G, o, 0xa, 0xb, call, call, call);
    CHECK(H[0][2] == 0xa && H[0][3] == o + 0x28 && H[1][2] == 0xb && H[1][3] == o + 0x228 && H[3][1] == 0xffff8003u &&
          calls == 4);
    w32(0x3400 + 8, 0x44ef);
    RESET;
    RSlotOnCode(&G, o, 0x3400, 0x44ef, 0x68, vc);
    CHECK(vcalls == 1 && V[1] == 0x68);
    w32(0x3400 + 8, 1);
    RESET;
    RSlotOnCode(&G, o, 0x3400, 0x44ef, 0x68, vc);
    CHECK(vcalls == 0);
    w32(0x3400 + 8, 0x544f7574);
    w16(o + 0x48, 0);
    RESET;
    RSlotOnCodeIfShort(&G, o, 0x3400, 0x544f7574, 0x60, vc);
    CHECK(vcalls == 0);
    w16(o + 0x48, 1);
    RSlotOnCodeIfShort(&G, o, 0x3400, 0x544f7574, 0x60, vc);
    CHECK(vcalls == 1);
    RESET;
    w16(o + 0x2f4, 0);
    RSlot24IfShort2f4(&G, o, vc);
    CHECK(vcalls == 0);
    w16(o + 0x2f4, 3);
    RSlot24IfShort2f4(&G, o, vc);
    CHECK(V[1] == 0x24);
    RESET;
    w32(o + 4, 0x55);
    RDtorFreeMember(&G, o, call);
    CHECK(H[0][0] == 0x55 && r32(o + 4) == 0 && r32(o) == 0x355b68);
    RESET;
    RDtorFreeMember(&G, o, call);
    CHECK(calls == 0);
    RESET;
    w32(o + 0x48, 0x5000);
    w32(o + 0x4c, 0x5000);
    RSortRecords(&G, o, 1, 2, call, call, call);
    CHECK(calls == 1);
    w32(o + 0x4c, 0x5000 + 24);
    RESET;
    RSortRecords(&G, o, 1, 2, call, call, call);
    CHECK(calls == 3 && H[1][1] == 1 && H[2][0] == 0x5000 && H[2][3] == 2);
    RESET;
    ret = 0x9;
    w32(0x3500, 0x66);
    CHECK(RLookupWithTemp(&G, 1, 0x3500, 0x3600, call, call, call) == 9 && H[1][0] == 0x66 && H[1][1] == 0x3500 &&
          H[1][2] == 0x3600 && H[2][0] == 0x3600);
    RESET;
    ret = 5;
    w16(o + 0x6e, 7);
    CHECK(RSetupThenSlots(&G, o, 1, 2, 3, 4, call, call, vc) == 5 && V[0] == o + 0x48 && V[1] == 0x30 && V[2] == 0x24 &&
          calls == 2);
    RESET;
    w8(0x3700 + 0x34, 0);
    RJoinWorker(&G, 0x3700, call, call, call);
    CHECK(calls == 0);
    w8(0x3700 + 0x34, 1);
    w32(0x3700 + 100, 6);
    RJoinWorker(&G, 0x3700, call, call, call);
    CHECK(calls == 3 && H[0][0] == 0x3738 && H[2][0] == 6 && H[2][1] == 0);
    w32(o, 0x5010);
    w32(0x5010 - 0xc, 0x40);
    w32(o + 0xf0, 0x11);
    RESET;
    RSetAndForwardVbase(&G, o, 0x22, call);
    CHECK(r32(o + 0xf4) == 0x22 && H[0][0] == 0x11 && H[0][1] == o + 0x40 + 100 && H[0][2] == 0x22);
    RESET;
    w32(o, 0x77);
    RForwardSelfCallback(&G, o, 0x88, call, call);
    CHECK(H[0][0] == 0x77 && H[0][1] == o && H[0][2] == 0x88 && calls == 2);
    RESET;
    RCallWithShortArg(0xffff, call);
    CHECK(H[0][0] == 0xffff);
    RCallWithSecond(1, 2, call);
    CHECK(H[1][0] == 2);
    RESET;
    RStoreDoubleThen(&G, 0x3800, 0x1122334455667788ull, call);
    CHECK(r32(0x3800) == 0x55667788 && r32(0x3804) == 0x11223344 && calls == 1);
    if (fails) return 1;
    puts("rleaf88 ok");
    return 0;
}
