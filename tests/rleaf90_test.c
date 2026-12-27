#include "../src/Engine/RLeaf90.h"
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
static uint8_t M[0x380000];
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
static uint32_t H[24][8], ret;
static int calls;
static uint32_t call(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    if (calls < 24) {
        H[calls][0] = a;
        H[calls][1] = b;
        H[calls][2] = c;
        H[calls][3] = d;
        H[calls][4] = e;
        H[calls][5] = f;
    }
    calls++;
    return ret;
}
static uint32_t V[24][6], vcalls;
static uint32_t vc(uint32_t s, uint32_t sl, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    if (vcalls < 24) {
        V[vcalls][0] = s;
        V[vcalls][1] = sl;
        V[vcalls][2] = a;
        V[vcalls][3] = b;
        V[vcalls][4] = c;
        V[vcalls][5] = d;
    }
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
    uint32_t o = 0x1000, vb = 0x5000;
    w32(vb, 0x6010);
    w32(0x6010 - 0xc, 0x40);
    RESET;
    CHECK(RSetColourForCommand(0x17, 5, 6, call, call) == 0 && H[0][0] == 5 && calls == 1);
    RSetColourForCommand(0x1e, 5, 6, call, call);
    CHECK(H[1][0] == 6);
    RSetColourForCommand(0, 5, 6, call, call);
    CHECK(calls == 2);
    w32(0x2000 + 8, 0x544f7574);
    w32(0x2100, 1);
    RESET;
    RSlot34OnQuit(&G, o, 0x2000, 0x2100, vc);
    CHECK(V[0][0] == o && V[0][1] == 0x34);
    w32(0x2100, 0);
    RESET;
    RSlot34OnQuit(&G, o, 0x2000, 0x2100, vc);
    CHECK(vcalls == 0);
    RESET;
    ret = 3;
    RChainWithZero(o, call, call, call, call);
    CHECK(H[0][1] == 0 && H[1][0] == 3 && H[2][0] == o && calls == 4);
    RESET;
    ret = 9;
    RInitWithAppWord(&G, o, 1, 2, 5, call);
    CHECK(r32(o) == 1 && r32(o + 4) == 2 && r32(o + 8) == 9);
    w32(o + 0x18, 0x100);
    w32(o + 0x1c, 0x200);
    CHECK(RDequeBack(&G, o) == 0xf0);
    w32(o + 0x1c, 0x100);
    w32(o + 0x24, 0x2200);
    w32(0x2200 - 4, 0x3000);
    CHECK(RDequeBack(&G, o) == 0x3000 + 0x200 - 0x10);
    w16(0x2300, 1);
    w32(0x2304, 1);
    w32(0x2308, 2);
    w32(0x2308 - 0, 0x2400);
    w32(0x2400 - 4, 0x2500);
    RESET;
    RSlotOfTopWhenEnabled(&G, 0x2300, 0x2304, 0x2308, 0x10, vc);
    CHECK(V[0][0] == 0x2500 && V[0][1] == 0x10);
    w32(0x2304, 0x2400);
    RESET;
    RSlotOfTopWhenEnabled(&G, 0x2300, 0x2304, 0x2308, 0x10, vc);
    CHECK(vcalls == 0);
    w32(0x2600 + 0x38, 1);
    w32(0x2600 + 0x3c, 7);
    w32(0x2600 + 0x30, 8);
    w32(0x2600 + 0x34, 9);
    RESET;
    RRunAndFreeRecord(&G, 0x2600, 0x38, call, call);
    CHECK(H[0][0] == 7 && H[0][1] == 8 && H[0][2] == 9 && H[1][0] == 0x2600);
    w32(0x2700 + 0x40, 1);
    w32(0x2700 + 0x44, 7);
    w32(0x2700 + 0x38, 8);
    w32(0x2700 + 0x3c, 9);
    RESET;
    RRunAndFreeRecord(&G, 0x2700, 0x40, call, call);
    CHECK(H[0][0] == 7 && H[0][1] == 8 && H[0][2] == 9 && calls == 2);
    w32(0x2700 + 0x40, 0);
    RESET;
    RRunAndFreeRecord(&G, 0x2700, 0x40, call, call);
    CHECK(calls == 1);
    RESET;
    ret = 0x44;
    RSlot18OfResult(1, 2, 3, call, vc);
    CHECK(V[0][0] == 0x44 && V[0][1] == 0x18);
    w32(o, 0x6010);
    w32(o + 0xc, 0);
    RESET;
    RVbaseOrOwner(&G, o, call, call);
    CHECK(H[0][0] == o + 0x40);
    w32(o + 0xc, 0x77);
    RESET;
    RVbaseOrOwner(&G, o, call, call);
    CHECK(H[0][0] == 0x77 && H[0][1] == o);
    w32(o + 8, 0x2800);
    w32(0x2800 + 0x164, 5);
    RESET;
    RDtorClearOwnerWord(&G, o, 0x100, call, call);
    CHECK(r32(o) == 0x108 && H[0][0] == 0x2800 && r32(0x2800 + 0x164) == 0 && calls == 2);
    w32(0x2a00, 0x6010);
    w32(0x2a00 + 0x14, 0x66);
    RESET;
    RCopyVbaseCtor(&G, 0x2b00, 0x2a00, 5, call);
    CHECK(r32(0x2b00) == 0x6010 && r32(0x2b00 + 0x40) == 0x66);
    w8(o + 0x110, 1);
    RESET;
    RSetFlagOrClose(&G, o, 0, vc);
    CHECK(M[o + 0x110] == 0 && V[0][1] == 0x9c);
    RESET;
    RSetFlagOrClose(&G, o, 0, vc);
    CHECK(vcalls == 0);
    RSetFlagOrClose(&G, o, 2, vc);
    CHECK(M[o + 0x110] == 2 && vcalls == 0);
    w32(o + 0x11c, 0);
    RESET;
    ret = 0x33;
    RLazySlot9cThen(&G, o, vc, call);
    CHECK(r32(o + 0x11c) == 0x33 && calls == 1);
    RESET;
    RLazySlot9cThen(&G, o, vc, call);
    CHECK(vcalls == 0);
    RESET;
    RSlot18OnEight(5, 8, 3, vc);
    CHECK(V[0][2] == 3);
    RSlot18OnEight(0, 8, 3, vc);
    RSlot18OnEight(5, 7, 3, vc);
    CHECK(vcalls == 1);
    RESET;
    ret = 1;
    RCallIfVbaseTrue(&G, o, call, call);
    CHECK(calls == 2);
    RESET;
    ret = 0x100;
    RCallIfVbaseTrue(&G, o, call, call);
    CHECK(calls == 1);
    RESET;
    ret = 0;
    RAllocIfEmpty(o, call, call);
    CHECK(H[0][0] == o + 8 && H[1][0] == 0x10);
    RESET;
    ret = 1;
    RAllocIfEmpty(o, call, call);
    CHECK(calls == 1);
    RESET;
    RCtorFlagIfNull(&G, o, 0, 0x100, call);
    CHECK(M[o + 0x18] == 1 && r32(o) == 0x108);
    RCtorFlagIfNull(&G, o, 4, 0x100, call);
    CHECK(M[o + 0x18] == 0 && r32(o + 0x14) == 4);
    w32(0x2c00, 0x2d00);
    w32(0x2d00, 0x2e00);
    w32(0x2e00, 0x2d00);
    w32(0x2e00 + 8, 0x99);
    RESET;
    RBroadcastToList(&G, 0x2c00, 1, 2, 3, vc);
    CHECK(vcalls == 1 && V[0][0] == 0x99 && V[0][1] == 0xc0 && V[0][4] == 3);
    w32(o + 0x3c, 0x2f00);
    w32(0x2f00 + 0x20, 0x3000);
    w32(0x3000 + 0x14, 5);
    RESET;
    RSlot78OnMatch(&G, o, 5, 8, 2, vc);
    CHECK(V[0][1] == 0x78);
    RSlot78OnMatch(&G, o, 5, 8, 3, vc);
    RSlot78OnMatch(&G, o, 6, 8, 1, vc);
    CHECK(vcalls == 1);
    w32(0x3100, 0x3200);
    w32(0x3204, 1);
    RESET;
    ret = 7;
    CHECK(RCallOrReportError(&G, 0x3100, call, call) == 7 && calls == 1);
    w32(0x3204, 0);
    RESET;
    CHECK(RCallOrReportError(&G, 0x3100, call, call) == 0 && H[0][0] == 0x2843);
    RESET;
    ret = 1;
    RSlot18ThenCall(o, 4, vc, call, call);
    CHECK(H[0][0] == o + 4 && H[0][1] == 4 && calls == 2);
    RESET;
    ret = 0;
    RSlot18ThenCall(o, 4, vc, call, call);
    CHECK(calls == 1);
    w8(o + 0x16a, 1);
    RESET;
    RClearFlagSlot8(&G, o, vc);
    CHECK(M[o + 0x169] == 0 && V[0][1] == 8);
    w8(o + 0x16a, 0);
    RESET;
    RClearFlagSlot8(&G, o, vc);
    CHECK(vcalls == 0);
    w8(0x3300 + 0xd9, 1);
    w32(0x3400, 5);
    RESET;
    ret = 0x3300;
    CHECK(RStopAndClear(&G, 0x3400, call, vc) == 0 && V[0][1] == 0x24 && r32(0x3400) == 0);
    RESET;
    ret = 1;
    CHECK(RSwapIfActive(1, 2, call, vc) == 1 && calls == 1);
    RESET;
    ret = 0;
    CHECK(RSwapIfActive(1, 2, call, vc) == 2 && calls == 0);
    w32(o + 0x18, 10);
    w32(o + 8, 1);
    RESET;
    RSeekFromStart(&G, o, 4, vc);
    CHECK(r32(o + 8) == 0 && r32(o + 0x18) == 0 && V[0][3] == 4);
    w32(o + 0x18, 2);
    RESET;
    RSeekFromStart(&G, o, 5, vc);
    CHECK(V[0][3] == 3);
    w32(o + 0x28, 0x3500);
    w32(0x3500 + 0x1c, 0x55);
    RESET;
    CHECK(RLazyHandle(&G, o, vc) == 0x55 && vcalls == 0);
    w32(0x3500 + 0x1c, 0);
    w32(o + 0x28, 0x3500);
    RESET;
    RLazyHandle(&G, o, vc);
    CHECK(V[0][1] == 0x28);
    RESET;
    ret = 1;
    RUnmapOrReport(1, 2, call, call, call);
    CHECK(calls == 3);
    RESET;
    ret = 0;
    RUnmapOrReport(1, 2, call, call, call);
    CHECK(calls == 2);
    w8(o + 0x118, 1);
    w32(o + 0x110, 1);
    w32(o + 0x114, 9);
    RESET;
    RFinishWithCallback90(&G, o, call, call);
    CHECK(M[o + 0x118] == 0 && H[0][0] == o && H[1][0] == 2 && H[1][2] == 0x3ff00000 && H[1][3] == 9);
    w32(0x3600, 0x6010);
    w32(0x3600 + 0x20, 1);
    w32(0x3600 + 0x24, 2);
    RESET;
    RCopyVbaseCtor2(&G, 0x3700, 0x3600, call);
    CHECK(r32(0x3700) == 0x6010 && r32(0x3700 + 0x40) == 1 && r32(0x3700 + 0x108) == 2 && H[0][1] == 0x3604);
    w32(0x3800, 0);
    RESET;
    ret = 0;
    CHECK(RSystemVersionWords(&G, 0x3900, 0x3800, 0x3804, 0x3808, call) == 0x3900 && calls == 3 &&
          H[1][0] == 0x73797332);
    w32(0x3800, 1);
    RESET;
    RSystemVersionWords(&G, 0x3900, 0x3800, 0x3804, 0x3808, call);
    CHECK(calls == 0);
    w32(0x3a00, 0);
    RESET;
    ret = 0;
    RLazyRegisterExit(&G, 0x3a00, 0x77, call, call);
    CHECK(calls == 1);
    w32(0x3a00, 1);
    RESET;
    RLazyRegisterExit(&G, 0x3a00, 0x77, call, call);
    CHECK(calls == 0);
    w32(o + 0x10, 0x3b00);
    w32(o + 0x4c, 0x5);
    w16(o + 0x38, 7);
    RESET;
    CHECK(RShowModal(&G, o, call, call, call, call) == 7 && calls == 4 && H[1][1] == 0 && H[2][0] == o && H[2][1] == 5);
    w32(o + 0x10, 0);
    RESET;
    CHECK(RShowModal(&G, o, call, call, call, call) == 7 && calls == 0);
    w32(o + 0xcc, 0x3c00);
    w16(0x3c00 + 0x6f0, 5);
    RESET;
    RResetOnMinusTwo(&G, o, -2, vc);
    CHECK(V[0][1] == 0x114 && V[1][1] == 0xa4 && r16(0x3c00 + 0x6f0) == 0);
    RESET;
    RResetOnMinusTwo(&G, o, 1, vc);
    CHECK(vcalls == 0);
    w32(o + 0x22c, 0x3d00);
    w32(o + 0x230, 0x3d00 + 20);
    w16(o + 0x6e, 4);
    RESET;
    ret = 0x10005;
    CHECK(RSetupListThenSlots(&G, o, 1, 2, 3, 9, call, vc) == 5 && r16(o + 0x68) == 5 && V[0][1] == 0xa4 &&
          V[1][1] == 0x6c && V[2][2] == 4 && V[3][0] == o + 0x48 && H[0][1] == 9);
    w32(o + 0x248, 0x3e00);
    w32(o + 0x24c, 0x3e00 + 8);
    RESET;
    RInsertWhenValid(&G, o, 1, 2, call, vc, call);
    CHECK(calls == 2 && H[0][2] == 2 && H[0][3] == 1 && V[0][1] == 0xb8);
    RESET;
    RInsertWhenValid(&G, o, 1, 3, call, vc, call);
    CHECK(calls == 1);
    RESET;
    RInsertWhenValid(&G, o, -1, 3, call, vc, call);
    CHECK(calls == 0 && vcalls == 0);
    RESET;
    ret = 0x77;
    CHECK(RSetupDialogItem(&G, o, 5, 3, 4, call, call, vc) == 0 && r32(o + 0xa18) == 5 && r16(o + 0xa1c) == 4 &&
          H[0][0] == 3 && H[0][1] == o + 0x56c && r32(o + 0x9f8) == 0x77 && V[0][1] == 0x48 && V[0][4] == 0x77);
    w32(o + 0xb50, 5);
    RESET;
    RRefillThenNotify(&G, o, 7, 0x260, call, call, call, vc);
    CHECK(H[0][0] == o + 0x260 && H[1][1] == 7 && H[2][0] == 5 && V[0][1] == 0x6c);
    w32(o + 0xb50, 0);
    RESET;
    RRefillThenNotify(&G, o, 7, 0x254, call, call, call, vc);
    CHECK(calls == 2);
    w32(o + 0x248, 0x3e00);
    w32(o + 0x24c, 0x3e00 + 12);
    RESET;
    RRefillPlain(&G, o, 7, call, call, vc);
    CHECK(r16(o + 0xb96) == 1 && r16(o + 0x68) == 3 && V[0][1] == 0x78 && V[1][1] == 0x6c);
    w16(o + 0x90, 1);
    RESET;
    RSetThenBothSlots(&G, o, 2, vc);
    CHECK(r16(o + 0x92) == 2 && vcalls == 2 && V[0][2] == 1 && V[0][3] == 2 && V[1][1] == 0xd0);
    RESET;
    RSetThenBothSlots(&G, o, 0, vc);
    CHECK(vcalls == 0);
    w16(o + 0x72, 1);
    w16(0x3f00, 5);
    RESET;
    ret = 0x10009;
    CHECK(RForwardIfCurrent(&G, o, 5, 1, 2, 0x3f00, vc) == 9 && V[0][1] == 0x38 && V[0][2] == 5);
    CHECK(RForwardIfCurrent(&G, o, 6, 1, 2, 0x3f00, vc) == 0);
    w32(o + 0x20, 5);
    w32(o + 0x1c, 6);
    w32(o + 8, 0x4000);
    w32(0x4000 + 0x68, 0x88);
    RESET;
    RReleaseTwoMembers(&G, o, call, call);
    CHECK(H[0][0] == o + 0x20 && H[1][0] == 0x88 && H[1][1] == 6 && r32(o + 0x20) == 0 && r32(o + 0x1c) == 0);
    w32(o + 200, 0x4100);
    w32(0x4100 + 0x5c, 0x4200);
    RESET;
    ret = 2;
    RMarkItemOnMinusTwo(&G, o, -2, vc, call, call);
    CHECK(V[0][2] == 0x138d && H[0][0] == 2 * 0xb8 + 0x4200 && H[0][1] == 2 && H[1][1] == 1);
    RESET;
    RMarkItemOnMinusTwo(&G, o, 1, vc, call, call);
    CHECK(vcalls == 0);
    w32(o + 0x64, 5);
    w32(o + 0x70, 6);
    w16(o + 0x212, 9);
    RESET;
    RRestoreSelection(&G, o, call, vc);
    CHECK(H[0][0] == 5 && H[1][0] == 6 && r16(o + 0x214) == 9 && V[0][1] == 0x20);
    w8(0x4300, 5);
    RESET;
    ret = 3;
    CHECK(RSlot24IfInRange(&G, o, 0x4300, 5, vc) == 3 && vcalls == 1);
    RESET;
    CHECK(RSlot24IfInRange(&G, o, 0x4300, 6, vc) == 0 && RSlot24IfInRange(&G, o, 0, 1, vc) == 0 &&
          RSlot24IfInRange(&G, o, 0x4300, 0, vc) == 0 && vcalls == 0);
    w32(o + 4, 0x44);
    RESET;
    ret = 0x9;
    RSlot28ThenForward(&G, o, 1, 2, vc, call, call);
    CHECK(V[0][1] == 0x28 && V[0][2] == 1 && H[1][0] == 9 && H[1][1] == 0x44 && H[1][2] == 9 && H[1][3] == 2);
    w32(o + 4, 0x4400);
    w16(0x4400 + 0x10, 3);
    RESET;
    RReleaseUnlessSentinel(&G, o, vc, call);
    CHECK(V[0][1] == 0xc && r32(o + 4) == 0 && calls == 1);
    w32(o + 4, 0x4400);
    w16(0x4400 + 0x10, -1);
    RESET;
    RReleaseUnlessSentinel(&G, o, vc, call);
    CHECK(vcalls == 0 && r32(o + 4) == 0x4400);
    RESET;
    RSlot18OrReset(&G, o, 1, 5, vc);
    CHECK(V[0][1] == 0x18);
    RSlot18OrReset(&G, o, 0, 5, vc);
    CHECK(r32(o + 0x2c) == 5 && r32(o + 0x28) == 0 && vcalls == 1);
    RESET;
    RCtorToolbarPalette(&G, o, 1, 9, 0x4500, 0x4504, call);
    CHECK(r32(o) == 0x34c7c8 && r32(o + 0x34) == 0x34c864 && r32(o + 0x48) == 0x34c87c && r32(o + 0x50) == 0x34c8bc &&
          r16(o + 0xb4) == 9 && r16(0x4500) == -1 && r16(0x4504) == 0x88);
    w16(0x4600, 1);
    RESET;
    RSlot3cOnOne(&G, 0x4600, o, vc);
    CHECK(r16(o + 0x10) == 1 && V[0][1] == 0x3c);
    w16(0x4600, 2);
    RESET;
    RSlot3cOnOne(&G, 0x4600, o, vc);
    CHECK(vcalls == 0);
    w32(0x4700, 0x4800);
    w32(0x4800 + 0xc, 0x55);
    RESET;
    ret = 0x66;
    RGuardedInitOnMinusTwo(&G, o, -2, 0x4700, call, call);
    CHECK(calls == 3 && M[o + 0xd4] == 1 && H[2][0] == 0x66);
    RESET;
    RGuardedInitOnMinusTwo(&G, o, 0, 0x4700, call, call);
    CHECK(calls == 0);
    w16(o + 0x12, 0);
    RESET;
    ret = 4;
    CHECK(RSlot0IfActive(&G, o, 0, vc) == 0 && RSlot0IfActive(&G, o, 1, vc) == 4);
    w16(o + 0x12, 2);
    CHECK(RSlot0IfActive(&G, o, 0, vc) == 4);
    memset(M + 0x4a00, 0xff, 16);
    RESET;
    ret = 0x4a00;
    RCtorZeroedBuffer(&G, o, 8, call);
    CHECK(r32(o + 4) == 0x4a00 && r32(o) == 0x355aa8 && M[0x4a00] == 0 && M[0x4a07] == 0 && M[0x4a08] == 0xff);
    RESET;
    ret = 0x7;
    CHECK(RForwardAndRegister(1, 2, 3, 4, 0x55, call, call, call) == 7 && H[1][0] == 0x55 && H[2][0] == 1 + 0xf8 &&
          H[2][1] == 7 && H[2][2] == 4);
    w32(0x4b00, 0x99);
    RESET;
    RCtorTripleBase(&G, o, 1, 2, 3, 4, 0x4b00, call, call, call);
    CHECK(r32(o + 8) == 0x359c9c && r32(o) == 0x359ba8 && r32(o + 0x180) == 0x359cb0 && H[1][0] == o + 0x180 &&
          H[2][4] == 0x99 && calls == 3);
    if (fails) return 1;
    puts("rleaf90 ok");
    return 0;
}
