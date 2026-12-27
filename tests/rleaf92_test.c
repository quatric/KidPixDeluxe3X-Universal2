#include "../src/Engine/RLeaf92.h"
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
static uint32_t H[24][8], ret, rets[8];
static int calls, nrets;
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
    return nrets ? rets[(calls - 1) % nrets] : ret;
}
static uint32_t V[24][8], vcalls;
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
static uint32_t vc8(uint32_t s, uint32_t sl, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f)
{
    V[0][0] = s;
    V[0][1] = sl;
    V[0][2] = a;
    V[0][3] = b;
    V[0][4] = c;
    V[0][5] = d;
    V[0][6] = e;
    V[0][7] = f;
    vcalls++;
    return 0;
}
#define RESET                                                                                                          \
    do {                                                                                                               \
        calls = 0;                                                                                                     \
        vcalls = 0;                                                                                                    \
        ret = 0;                                                                                                       \
        nrets = 0;                                                                                                     \
    } while (0)
int main(void)
{
    uint32_t o = 0x1000;
    w32(0x2000 + 0x18, 0x2100);
    for (uint32_t i = 0; i < 6; i++)
        w32(0x2100 + i * 4, 10 + i);
    RESET;
    CHECK(RSlot24WithRecord(&G, o, 0x2000, vc8) == 0 && V[0][0] == o && V[0][1] == 0x24 && V[0][2] == 10 &&
          V[0][7] == 15);
    w32(0x2000 + 0x18, 0);
    RESET;
    RSlot24WithRecord(&G, o, 0x2000, vc8);
    CHECK(vcalls == 0);
    RESET;
    ret = 1;
    RSlotCIfTrue(o, call, vc);
    CHECK(V[0][1] == 0xc);
    RESET;
    ret = 0x100;
    RSlotCIfTrue(o, call, vc);
    CHECK(vcalls == 0);
    w32(o, 0x2200);
    w32(o + 0x20, 5);
    RESET;
    ret = 9;
    CHECK(RWriteAndAdvance(&G, o, 1, 2, 3, call, call, call, call) == 9 && H[1][0] == 0x2200 && H[1][2] == 1 &&
          H[1][4] == 3 && H[3][0] == 9 + 0x5c && r32(o + 0x20) == 8);
    w32(0x2300, 0);
    RESET;
    ret = 0x2400;
    CHECK(RLazySingletonWithSlot(&G, 0x2300, 0xc, 0x10, call, vc) == 0x2400 && V[0][0] == 0x240c && V[0][1] == 0x10);
    RESET;
    RLazySingletonWithSlot(&G, 0x2300, 0xc, 0x10, call, vc);
    CHECK(vcalls == 0 && calls == 0);
    RESET;
    ret = 0;
    CHECK(RRetryWithSlot10(o, 1, 2, call, vc) == -0x2692 && V[0][0] == o + 100 && V[0][3] == 0xbff00000);
    RESET;
    ret = 5;
    CHECK(RRetryWithSlot10(o, 1, 2, call, vc) == 5 && vcalls == 0);
    RESET;
    ret = (uint32_t)-0x2692;
    CHECK(RRetryWithSlot10(o, 1, 2, call, vc) == -0x2692 && vcalls == 1);
    w16(o + 0x54, 3);
    w16(o + 0x56, 1);
    RESET;
    RSyncFlagThenClear(&G, o, 1, call, vc);
    CHECK(r16(o + 0x58) == 1 && r16(o + 0x56) == 0 && V[0][1] == 0x140);
    RESET;
    RSyncFlagThenClear(&G, o, 1, call, vc);
    CHECK(vcalls == 0);
    RESET;
    nrets = 2;
    rets[0] = 0x2500;
    rets[1] = 0x66;
    CHECK(RTakeConvertRelease(1, call, call, call) == 0x66 && calls == 3 && H[2][0] == 0x2500);
    RESET;
    ret = 0;
    CHECK(RTakeConvertRelease(1, call, call, call) == 0 && calls == 1);
    w32(o + 0x90, 1);
    w32(o + 0x94, 7);
    w32(o + 0x10c, 9);
    RESET;
    RResetAndNotify(&G, o, call, call, call, call);
    CHECK(H[0][1] == o + 0x68 && r32(o + 0x10c) == 0 && r32(o + 0x110) == 0 && H[3][0] == o + 0x90 &&
          H[3][1] == 0x3be && H[3][2] == 7);
    w8(0x2600, 0);
    w32(o + 0x44, 0);
    RESET;
    RFlagOrCall(&G, o, 0x2600, call);
    CHECK(calls == 1);
    w32(o + 0x44, 1);
    RESET;
    RFlagOrCall(&G, o, 0x2600, call);
    CHECK(calls == 0);
    w8(0x2600, 1);
    RFlagOrCall(&G, o, 0x2600, call);
    CHECK(M[0x2600] == 0);
    w16(o + 0x14, 1);
    w32(o + 0x10, 5);
    RESET;
    ret = 0;
    CHECK(RRefreshRead(&G, o, vc) == 0 && V[0][1] == 0x10 && V[0][2] == 5 && V[0][4] == o + 0x16 && r16(o + 0x14) == 0);
    w16(o + 0x14, 1);
    ret = 3;
    RRefreshRead(&G, o, vc);
    CHECK(r16(o + 0x14) == 1);
    w32(o + 0x28, 0x2700);
    w32(0x2700 + 4, 0x2800);
    w32(0x2700, 0x33);
    w16(o + 0x14, 4);
    RESET;
    RWriteRecordIfOk(&G, o, 9, call, call, call);
    CHECK(H[0][2] == 0x2802 && H[1][1] == 4 && H[2][1] == 0x2800 && H[2][2] == 0x33 && calls == 3);
    RESET;
    ret = 1;
    RWriteRecordIfOk(&G, o, 9, call, call, call);
    CHECK(calls == 1);
    w16(0x2900, 0);
    RESET;
    ret = 1;
    RExitWhenFatal(&G, 0x2900, call, call, call);
    CHECK(calls == 3 && H[2][0] == 1);
    RESET;
    ret = 0;
    RExitWhenFatal(&G, 0x2900, call, call, call);
    CHECK(calls == 1);
    w16(0x2900, 1);
    RESET;
    ret = 1;
    RExitWhenFatal(&G, 0x2900, call, call, call);
    CHECK(calls == 0);
    w32(o + 0x248, 0x2a00);
    w32(o + 0x24c, 0x2a00 + 12);
    w16(o + 0x68, 3);
    RESET;
    RRemoveAtIndex(&G, o, 1, call, vc);
    CHECK(H[0][0] == o + 0x248 && H[0][1] == 0x2a04 && r16(o + 0x68) == 2 && V[0][1] == 0x24);
    RESET;
    RRemoveAtIndex(&G, o, 3, call, vc);
    CHECK(calls == 0);
    RRemoveAtIndex(&G, o, -1, call, vc);
    CHECK(calls == 0);
    w16(o + 0x56, 9);
    RESET;
    ret = 1;
    RSlot98WhileDown(&G, o, 5, call, call, vc, call);
    CHECK(V[0][1] == 0x98 && r16(o + 0x56) == 0 && calls == 3);
    RESET;
    ret = 0x100;
    RSlot98WhileDown(&G, o, 5, call, call, vc, call);
    CHECK(vcalls == 0 && calls == 2);
    w16(0x2b00 + 0x236, 0);
    RESET;
    ret = 0x2b00;
    RGuardedAppCall(&G, 5, call, call);
    CHECK(calls == 3);
    w16(0x2b00 + 0x236, 1);
    RESET;
    ret = 0x2b00;
    RGuardedAppCall(&G, 5, call, call);
    CHECK(calls == 1);
    w32(o + 0x50, 0x2c00);
    w32(o + 0x54, 0x2c08);
    w32(0x2c00, 0x2d00);
    w32(0x2c04, 0x2e00);
    w16(0x2d00 + 0x180, 1);
    w16(0x2e00 + 0x180, 0);
    w32(o + 4, 9);
    RESET;
    RResetEachChild(&G, o, call);
    CHECK(r32(o + 4) == 0 && calls == 1 && H[0][0] == 0x2d00 + 0x180);
    RESET;
    ret = 0x2f00;
    RSendTwoCommands(7, 5, call, vc);
    CHECK(vcalls == 4 && V[1][2] == 0x690001 && V[3][2] == 0xf70001 && V[1][3] == 7 && V[1][0] == 0x2f00);
    w32(o + 100, 5);
    w32(o + 0x70, 6);
    w16(o + 0x214, 1);
    RESET;
    RRestoreAndSlot1c(&G, o, call, vc);
    CHECK(H[0][0] == 5 && H[1][0] == 6 && V[0][1] == 0x1c);
    w32(o + 0x198, 0x3000);
    RESET;
    RDestroyMemberAndPlugins(&G, o, call, vc);
    CHECK(V[0][0] == 0x3000 && V[0][1] == 4 && r32(o + 0x198) == 0 && H[2][1] == o + 0x1a8 && calls == 3);
    w32(o + 0xa3c, 1);
    w32(o + 0xa38, 2);
    w32(o + 0xa40, 3);
    w32(0x3100, 0x3200);
    w32(0x3200, 0x3300);
    RESET;
    RApplyThreeTargets(&G, o, 0xa3c, 0xa38, 0xa40, 9, 0x3100, call, call);
    CHECK(calls == 7 && H[0][0] == 1 && H[1][0] == 0x3300 + 0x4e && H[1][1] == 9 && H[2][0] == 2 && H[4][0] == 3);
    RESET;
    ret = 5;
    CHECK(RReadOrWriteCount(o, 0, 1, 2, call, call, call) == 5 && calls == 2 && H[1][3] == o + 0xc);
    RESET;
    ret = 6;
    CHECK(RReadOrWriteCount(o, 1, 1, 2, call, call, call) == 6 && H[0][0] == 0x371818);
    w32(o + 0x28, 1);
    RESET;
    ret = 1;
    CHECK(RReleaseThenQuery(&G, o, 4, call, vc) == 1 && r32(o + 0x28) == 0 && V[0][1] == 0x18 && V[1][1] == 0x10);
    w16(o + 0x2e, 1);
    CHECK(RInitIfNotSet(&G, o, call, call) == 1);
    w16(o + 0x2e, 0);
    RESET;
    ret = 0;
    CHECK(RInitIfNotSet(&G, o, call, call) == 0 && calls == 2);
    RESET;
    ret = 0x10003;
    CHECK(RInitIfNotSet(&G, o, call, call) == 3 && calls == 1);
    RESET;
    ret = 0x10009;
    CHECK(RBuildWindowContents(&G, o, call, call, call, vc) == 0x10009 && H[1][0] == 0x467c && V[0][2] == 0x47e0 &&
          V[1][3] == o + 0xac && r16(o + 0x7e) == 9 && V[2][1] == 0x50);
    w8(0x3400, 0);
    w32(0x3404, 1);
    RESET;
    ret = 1;
    RHookAfterInit(&G, 0x3400, 1, 1, call, call);
    CHECK(M[0x3400] == 1 && calls == 2);
    RESET;
    RHookAfterInit(&G, 0x3400, 0, 1, call, call);
    CHECK(calls == 0);
    w8(0x3400, 0);
    RESET;
    ret = 7;
    CHECK(RHookAfterInitResult(&G, 0x3400, 1, call, call) == 7 && calls == 2);
    RESET;
    CHECK(RHookAfterInitResult(&G, 0x3400, 0, call, call) == 0 && calls == 0);
    w16(o + 0x58, 0);
    w32(o + 0x114, 0x3500);
    RESET;
    RFinishIfIdle(&G, o, vc, call);
    CHECK(V[0][0] == 0x3500 && V[0][1] == 0x80 && V[1][2] == 0x271d && calls == 1);
    w16(o + 0x58, 1);
    RESET;
    RFinishIfIdle(&G, o, vc, call);
    CHECK(vcalls == 0 && calls == 1);
    w32(0x3600, 0x3700);
    w32(0x3700 + 0x14, 5);
    w32(0x3700 + 0x48, 0x3800);
    w32(0x3800 + 200, 1);
    w16(o + 0xa0, 3);
    w16(o + 0xa2, 4);
    RESET;
    RForwardPointWhenFront(&G, o, 0x3600, call);
    CHECK(H[0][0] == 5 && H[0][1] == 3 && H[0][2] == 4 && H[0][3] == 8);
    w32(0x3800 + 200, 2);
    RESET;
    RForwardPointWhenFront(&G, o, 0x3600, call);
    CHECK(calls == 0);
    w32(o + 0x48, 0x3900);
    w32(o + 0x4c, 0x3900 + 24);
    RESET;
    ret = 0x3900 + 24;
    CHECK(RFindThenReport(&G, o, 1, call, call, call) == 0 && calls == 2);
    RESET;
    ret = 0x3900;
    CHECK(RFindThenReport(&G, o, 1, call, call, call) == 0x3900 && calls == 3);
    RESET;
    ret = 0x3900 + 24;
    CHECK(RFindIndex24(&G, o, 1, call, call) == -1);
    RESET;
    ret = 0x3900 + 48;
    w32(o + 0x4c, 0x3900 + 72);
    CHECK(RFindIndex24(&G, o, 1, call, call) == 2);
    w16(o + 0x34, 1);
    w32(o + 0x10, 0x3a00);
    RESET;
    RCloseWhenZero(&G, o, 0, vc);
    CHECK(V[0][0] == 0x3a00 && V[0][1] == 0x20 && r32(o + 0x10) == 0 && r16(o + 0x34) == 0);
    w32(o + 0x10, 5);
    RCloseWhenZero(&G, o, 1, vc);
    CHECK(r32(o + 0x10) == 5);
    RESET;
    ret = 0x3b00;
    RAfterThenSlot8(1, call, call, vc);
    CHECK(V[0][0] == 0x3b00 && V[0][1] == 8 && calls == 2);
    RESET;
    ret = 0;
    RAfterThenSlot8(1, call, call, vc);
    CHECK(vcalls == 0);
    w32(o + 0x4c, 0x3c00);
    w32(o + 0x50, 0);
    w32(o + 0x54, 0x3d00);
    RESET;
    RForwardThenMarkThree(&G, o, 1, 2, call);
    CHECK(M[0x3c18] == 1 && M[0x3d18] == 1 && H[0][1] == 1);
    w32(o + 0x24, 5);
    w32(o + 0x20, 6);
    RESET;
    ret = 5;
    CHECK(RSearchThenReport(&G, o, 0x77, call, call) == 0 && H[0][0] == 6 && H[0][2] == 0x77);
    RESET;
    ret = 4;
    CHECK(RSearchThenReport(&G, o, 0x77, call, call) == 4 && calls == 2);
    w32(o + 8, 0x3e00);
    w16(0x3e00 + 0x46, 5);
    w16(0x3e00 + 0xfe72, 6);
    w16(o + 0xc, 1);
    w16(o + 0xe, 2);
    RESET;
    RSwapSelectionState(&G, o, call, call, call, call);
    CHECK(r16(o + 0xc) == 5 && r16(o + 0xe) == 6 && H[0][1] == 1 && H[1][1] == 2 && H[1][2] == 1 && calls == 4);
    w32(o, 0x3f00);
    RESET;
    ret = 1;
    CHECK(RPutFlavor(&G, o, 3, 4, 5, call) == 1 && H[0][0] == 0x3f00 && H[0][1] == 3 && H[0][3] == 5 && H[0][4] == 4);
    CHECK(RPutFlavor(&G, o, 3, 0, 5, call) == 9 && RPutFlavor(&G, o, 3, 4, 0, call) == 9);
    ret = 0;
    CHECK(RPutFlavor(&G, o, 3, 4, 5, call) == 0);
    RESET;
    ret = 1;
    CHECK(RPutKidPixFlavor(&G, o, 3, 4, call) == 1 && H[0][1] == 0x4b494654 && H[0][2] == 1 && H[0][3] == 4 &&
          H[0][4] == 3);
    CHECK(RPutKidPixFlavor(&G, o, 0, 4, call) == 9);
    RESET;
    ret = 0x4000;
    RStartTransferIfFound(&G, o, 0x4100, 7, 8, call, vc, call);
    CHECK(V[0][0] == 0x4100 && V[0][1] == 4 && V[0][2] == 0x4000 && r32(o + 0x14) == 8 && r32(o + 0x10) == 7 &&
          calls == 2);
    RESET;
    ret = 0;
    RStartTransferIfFound(&G, o, 0x4100, 7, 8, call, vc, call);
    CHECK(vcalls == 0);
    w32(o + 0x10, 0x10);
    w32(o + 0xc, 0);
    RESET;
    RRoundUpSize(&G, o, 1, vc);
    CHECK(r32(o + 0xc) == 0x210 && V[0][1] == 8);
    RESET;
    RRoundUpSize(&G, o, 1, vc);
    CHECK(vcalls == 0);
    w32(o + 0x58, 0x4200);
    w32(0x4200 + 0xc4, 1);
    RESET;
    RSetMemberValueNotify(&G, o, 2, vc);
    CHECK(r32(0x4200 + 0xc4) == 2 && V[0][1] == 0x28);
    RESET;
    RSetMemberValueNotify(&G, o, 2, vc);
    CHECK(vcalls == 0);
    w32(o + 0x24, 5);
    RESET;
    ret = 1;
    RDecrementUnlock(&G, o, vc);
    CHECK(r32(o + 0x24) == 4 && V[0][0] == o + 0x7c && V[1][1] == 0xc);
    RESET;
    ret = 0;
    RDecrementUnlock(&G, o, vc);
    CHECK(vcalls == 1);
    w32(o, 0x6010);
    w32(0x6010 - 0xc, 0x40);
    w32(o + 0xc, 0x4300);
    RESET;
    ret = 1;
    RDtorVbaseOwner(&G, o, vc, call, call, call);
    CHECK(V[0][0] == o + 0x40 && V[0][1] == 0x88 && H[0][0] == 0x4300 && calls == 3);
    RESET;
    ret = 0;
    RDtorVbaseOwner(&G, o, vc, call, call, call);
    CHECK(calls == 2);
    w32(0x4400, 0x4500);
    w32(0x4500, 0x4600);
    RESET;
    ret = 1;
    CHECK(RPopLockFree(&G, 0x4400, call) == 0x4500 && H[0][0] == 0x4500 && H[0][1] == 0x4600 && H[0][2] == 0x4400);
    w32(0x4400, 0);
    CHECK(RPopLockFree(&G, 0x4400, call) == 0);
    w32(o + 0x60, 0x2);
    RESET;
    CHECK(RClearBusyBits(&G, o, vc) == 0xffffd96eu && V[0][1] == 0x68 && r32(o + 0x60) == 2);
    w32(o + 0x60, 0xf);
    RESET;
    RClearBusyBits(&G, o, vc);
    CHECK(vcalls == 0 && r32(o + 0x60) == 3);
    w32(o + 0x60, 0x1);
    RClearBusyBits(&G, o, vc);
    CHECK(r32(o + 0x60) == 1 && vcalls == 0);
    w8(0x4700, 0);
    w32(0x4704, 1);
    RESET;
    ret = 2;
    CHECK(RNotSingleThreaded(&G, 0x4700, 0x4704, call, call) == 0);
    w32(0x4704, 2);
    CHECK(RNotSingleThreaded(&G, 0x4700, 0x4704, call, call) == 1);
    w32(0x4704, 0xffffffffu);
    RESET;
    ret = 2;
    CHECK(RNotSingleThreaded(&G, 0x4700, 0x4704, call, call) == 1);
    ret = 1;
    CHECK(RNotSingleThreaded(&G, 0x4700, 0x4704, call, call) == 1);
    w8(0x4700, 1);
    CHECK(RNotSingleThreaded(&G, 0x4700, 0x4704, call, call) == 1);
    w32(0x4800, 0);
    memset(M + 0x4900, 0xff, 16);
    RESET;
    ret = 0x4900;
    CHECK(RLazyRecord(&G, 0x4800, call) == 0x4900 && r32(0x4900) == 0 && r32(0x490c) == 0 && H[0][0] == 0x10);
    RESET;
    RLazyRecord(&G, 0x4800, call);
    CHECK(calls == 0);
    w32(0x4a00 + 0xc, 0);
    RESET;
    ret = 0x4a00;
    RDrainRecord(&G, call, call);
    CHECK(r16(0x4a00 + 4) == 0 && calls == 2);
    RESET;
    ret = 1;
    RSlotCWhenFlagged(o, vc, call);
    CHECK(vcalls == 2 && V[0][2] == 0x20 && V[1][1] == 0xc && calls == 1);
    RESET;
    ret = 0;
    RSlotCWhenFlagged(o, vc, call);
    CHECK(vcalls == 2 && V[1][2] == 0x10);
    RESET;
    ret = 0x4b00;
    CHECK(RQueryThenRelease(1, call, call, vc) == 0x4b00 && V[0][1] == 0x2c && V[1][1] == 4);
    RESET;
    ret = 0;
    RQueryThenRelease(1, call, call, vc);
    CHECK(vcalls == 0 && calls == 2);
    w16(0x4c00 + 0x44, 2);
    RESET;
    ret = 0x4c00;
    CHECK(RDecrementDepth(&G, call, call) == 1 && calls == 2);
    w16(0x4c00 + 0x44, 0);
    RESET;
    ret = 0x4c00;
    CHECK(RDecrementDepth(&G, call, call) == -1 && calls == 3);
    w32(0x4d00, 0x77);
    RESET;
    ret = 1;
    CHECK(RLastErrorOrZero(&G, call, call) == 0 && calls == 1);
    RESET;
    nrets = 2;
    rets[0] = 0;
    rets[1] = 0x4d00;
    CHECK(RLastErrorOrZero(&G, call, call) == 0x77);
    w8(0x4e00 + 2, 8);
    RESET;
    RBeepUnlessBackspace(&G, 1, 0x4e00, call, call, call);
    CHECK(calls == 1);
    w8(0x4e00 + 2, 1);
    RESET;
    ret = 1;
    RBeepUnlessBackspace(&G, 1, 0x4e00, call, call, call);
    CHECK(calls == 2 && H[1][0] == 0);
    RESET;
    ret = 0;
    RBeepUnlessBackspace(&G, 1, 0x4e00, call, call, call);
    CHECK(calls == 2);
    w32(0x4f00, 0x5000);
    w32(0x5000, 0x5100);
    w32(0x5100, 0x5000);
    w32(0x5100 + 8, 0x5200);
    w32(0x5200 + 0x2c, 9);
    CHECK(RFindInRing(&G, 0x4f00, 9) == 0x5200 && RFindInRing(&G, 0x4f00, 8) == 0);
    w16(o + 0x18, 2);
    RESET;
    RReleaseOnZeroCount(&G, o, vc);
    CHECK(vcalls == 0 && r16(o + 0x18) == 1);
    RReleaseOnZeroCount(&G, o, vc);
    CHECK(vcalls == 1 && V[0][1] == 4);
    w32(0x5300, 0);
    RESET;
    ret = 0x5300;
    CHECK(RSetErrnoReturnMinusOne(&G, 0, call) == 0xffff && r32(0x5300) == 9);
    RSetErrnoReturnMinusOne(&G, 1, call);
    CHECK(r32(0x5300) == 0x28d5);
    RESET;
    ret = 0x5400;
    RInstallCallbacksA(&G, o, call, call);
    CHECK(r32(o + 0x7c) == 0x5400 && r32(0x5400 + 0x5c) == 0x80200d && r32(0x5400 + 200) == o &&
          r32(0x5400 + 0x28) == 0x62628 && r32(0x5400 + 0x1c) == 0x637ec && H[0][0] == 0x2f);
    w32(o + 0x7c, 0x5500);
    w32(0x5500 + 0x68, 0x99);
    w32(o + 0x80, 0x5600);
    w32(o + 0x84, 0x5700);
    w32(o + 0x88, 0x5800);
    w32(o + 0x8c, 0x5900);
    w16(0x5900 + 0x38, 3);
    RESET;
    RShareBackground(&G, o, call);
    CHECK(r32(0x5600 + 0x68) == 0x99 && r32(0x5900 + 0x68) == 0x99 && H[0][2] == 3 && calls == 2);
    w32(o + 0x1c, 1);
    w32(o + 0x20, 0x5a00);
    RESET;
    RInstallCallbacksB(&G, o, call, call);
    CHECK(r16(o + 0x1a) == 1 && M[0x5a00 + 0xc0] == 1 && r32(0x5a00 + 0x28) == 0x7628a &&
          r32(0x5a00 + 0x1c) == 0x760dc && calls == 2);
    RESET;
    ret = 0x5b00;
    RInstallCallbacksC(&G, o, 1, 2, 3, 4, call, call, call, call);
    CHECK(H[0][0] == 0x400031 && H[0][3] == 0x932bd && H[0][5] == 0x93244 && r32(0x5b00 + 200) == o &&
          r32(o + 0xff88) == 0x5b00 && H[3][5] == 1 && calls == 4);
    if (fails) return 1;
    puts("rleaf92 ok");
    return 0;
}
