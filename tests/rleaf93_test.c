#include "../src/Engine/RLeaf93.h"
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
    /* vbase notify */
    w32(0x1100, 0x1200);
    w32(0x1200 - 0xc, 0x10);
    RESET;
    ret = 1;
    RVbaseNotifySlot24(&G, o, 0x1100, call, call, vc);
    CHECK(V[0][1] == 0x10 && V[0][2] == 0x1100 && H[0][0] == 0x1110 && calls == 2 && H[1][0] == 0x1110 &&
          V[1][0] == 0x1100 && V[1][1] == 0x24);
    RESET;
    RVbaseNotifySlot24(&G, o, 0x1100, call, call, vc);
    CHECK(calls == 1 && vcalls == 2);
    /* lock around call, top with lock */
    RESET;
    ret = 1;
    RLockAroundCall(o, 0x118, 7, call, vc);
    CHECK(V[0][0] == o + 0x118 && V[0][1] == 8 && H[0][0] == o + 0x104 && H[0][1] == 7 && V[1][1] == 0xc);
    RESET;
    RLockAroundCall(o, 0x118, 7, call, vc);
    CHECK(vcalls == 1);
    w32(o + 4, 0x1400);
    w32(o + 8, 0x1410);
    w32(0x140c, 99);
    RESET;
    ret = 1;
    CHECK(RTopWithLock(&G, o, vc) == 99 && vcalls == 2);
    w32(o + 8, 0x1400);
    RESET;
    CHECK(RTopWithLock(&G, o, vc) == 0 && vcalls == 1);
    /* walk list callback */
    w32(o, 0x1500);
    w32(0x1500, 0x1510);
    w32(0x1510, 0);
    RESET;
    RWalkListCallback(&G, o, 0x77, 5, call, call);
    CHECK(calls == 6 && H[0][0] == 4 && H[1][0] == o && H[1][1] == 0x77 && H[1][2] == 0x1500 && H[1][3] == 5 &&
          H[2][0] == 5 && H[4][2] == 0x1510);
    RESET;
    RWalkListCallback(&G, o, 0, 5, call, call);
    CHECK(calls == 0);
    /* app check */
    RESET;
    ret = 5;
    RAppCheckThen(o, 3, 0x88, call, call, call);
    CHECK(calls == 4 && H[0][0] == 0x88 && H[2][0] == 5 && H[2][1] == 3 && H[3][0] == o && H[3][2] == 1);
    RESET;
    RAppCheckThen(o, 3, 0x88, call, call, call);
    CHECK(calls == 2);
    /* toggle */
    w16(o + 0x298, 0);
    RESET;
    ret = 1;
    RToggleFlag93(&G, o, 0x88, call, call, call, call);
    CHECK(H[0][1] == 0x7d1 && r16(o + 0x298) == 1 && calls == 3);
    RESET;
    RToggleFlag93(&G, o, 0x88, call, call, call, call);
    CHECK(H[0][1] == 0x7d2 && r16(o + 0x298) == 0);
    /* drain */
    RESET;
    nrets = 5;
    rets[0] = 1;
    rets[1] = 0x1700;
    rets[2] = 1;
    rets[3] = 0;
    rets[4] = 0;
    RDrainHandleA(9, call, call, call, call, call);
    CHECK(calls == 6);
    RESET;
    ret = 0;
    RDrainHandleA(9, call, call, call, call, call);
    CHECK(calls == 1);
    RESET;
    ret = 0;
    RDrainHandleB(9, call, call, call, call, call, call);
    CHECK(calls == 2 + 0 + 0 || calls >= 2);
    RESET;
    ret = 1;
    RDrainHandleB(9, call, call, call, call, call, call);
    CHECK(calls == 2);
    /* reset buffer */
    w32(o + 0x370, 0x1800);
    RESET;
    ret = 0x1900;
    RResetBuffer(&G, o, call, call, call);
    CHECK(H[0][0] == 0x1800 && H[1][0] == o + 600 && r16(o + 0x374) == 0x10 && r32(o + 0x370) == 0x1900 &&
          H[2][0] == o + 0x26e);
    /* replace global */
    w32(0x1a00, 0x1b00);
    RESET;
    RReplaceGlobalObject(&G, 0x1a00, 0x1c00, vc);
    CHECK(V[0][0] == 0x1b00 && V[0][1] == 4 && r32(0x1a00) == 0x1c00);
    RESET;
    RReplaceGlobalObject(&G, 0x1a00, 0x1c00, vc);
    CHECK(vcalls == 0);
    /* submit */
    w32(o + 4, 0x2100);
    w32(o + 0x30, 6);
    w16(o + 0x28, 4);
    w32(o + 0x58, 0x2200);
    RESET;
    ret = 7;
    CHECK(RSubmitWhenSet(&G, o, call, call) == 7 && calls == 2 && H[1][0] == 0x2100 && H[1][2] == o + 0x5c &&
          H[1][3] == o + 0x14);
    w32(o + 4, 0);
    RESET;
    CHECK(RSubmitWhenSet(&G, o, call, call) == 1 && calls == 0);
    /* remove by key */
    w32(o + 8, 0x2300);
    w32(0x2300, 0x2310);
    w32(0x2300 + 16, 1);
    w32(0x2310 + 16, 5);
    w32(0x2310, o + 8);
    RESET;
    CHECK(RRemoveByKey(&G, o, 5, call) == 0 && H[0][0] == o + 8 && H[0][1] == 0x2310);
    RESET;
    CHECK(RRemoveByKey(&G, o, 6, call) == 0 && calls == 0);
    /* free chain */
    w32(o + 0x14, 0x2400);
    w32(0x2400 + 12, 0x2410);
    w32(0x2410 + 12, 0);
    RESET;
    RFreeChain93(&G, o, 3, call, vc);
    CHECK(calls == 2 && vcalls == 2 && H[1][0] == 0x2410 && H[1][2] == 3 && r32(o + 0x14) == 0);
    /* find or create */
    RESET;
    ret = 0;
    CHECK(RFindOrCreate(1, 2, call, call, call) == 0 && calls == 1);
    RESET;
    nrets = 3;
    rets[0] = 1;
    rets[1] = 0;
    rets[2] = 9;
    CHECK(RFindOrCreate(1, 2, call, call, call) == 9 && H[2][2] == 0);
    /* lookup and store */
    w16(0x2500 + 0x10, 3);
    RESET;
    nrets = 3;
    rets[0] = 0x2500;
    rets[1] = 0x2500;
    rets[2] = 0x2600;
    RLookupAndStore(&G, o, 4, 0x58e, 0x88, call, call, call);
    CHECK(H[1][1] == 5 && H[2][1] == 0x58e && r32(o + 0x7c) == 0x2600);
    w16(0x2500 + 0x10, 0);
    w32(o + 0x7c, 0);
    RESET;
    nrets = 2;
    rets[0] = 0x2500;
    rets[1] = 0x2500;
    RLookupAndStore(&G, o, 4, 0x58e, 0x88, call, call, call);
    CHECK(calls == 2 && r32(o + 0x7c) == 0);
    /* pair and refresh */
    RESET;
    RSetPairAndRefresh(&G, o, 1, 2, call, call, call, vc);
    CHECK(r32(o + 0x54) == 1 && r32(o + 0x58) == 2 && calls == 3 && V[0][0] == o + 0x48 && V[0][1] == 0x30 &&
          V[0][2] == 0xffffffff);
    RESET;
    RSetPairAndRefresh(&G, o, 0, 2, call, call, call, vc);
    CHECK(calls == 0);
    /* draw unless full */
    w16(0x2700 + 6, 0xf);
    RESET;
    CHECK(RDrawUnlessFull(&G, 0x2700, 5, 6, call, call, call, call) == 0 && calls == 0);
    w16(0x2700 + 6, 3);
    RESET;
    ret = 8;
    CHECK(RDrawUnlessFull(&G, 0x2700, 5, 6, call, call, call, call) == 1 && calls == 5 && H[2][0] == 0x2700 &&
          H[2][1] == 6 && H[3][0] == 8);
    /* install target */
    RESET;
    ret = 3;
    RInstallTarget(&G, o, 0x2800, 1, 2, 3, 4, call, vc8, call);
    CHECK(V[0][0] == 0x2800 && V[0][1] == 8 && V[0][2] == 3 && V[0][6] == 4 && r32(o + 0x14) == 4 &&
          r32(o + 0x10) == 3 && calls == 2);
    RESET;
    RInstallTarget(&G, o, 0x2800, 1, 2, 3, 4, call, vc8, call);
    CHECK(vcalls == 0 && calls == 1);
    /* rebuild */
    w32(o + 0x128, 0x2900);
    RESET;
    nrets = 3;
    rets[0] = 0;
    rets[1] = 0;
    rets[2] = 0x2a00;
    CHECK(RRebuildOnZero(&G, o, 1, 2, 3, 4, call, call, call) == 0 && H[1][0] == 0x2900 && r32(o + 0x128) == 0x2a00 &&
          H[2][0] == 4);
    w32(o + 0x128, 5);
    RESET;
    ret = 6;
    CHECK(RRebuildOnZero(&G, o, 1, 2, 3, 4, call, call, call) == 6 && r32(o + 0x128) == 5 && calls == 1);
    /* dispatch */
    RESET;
    ret = 4;
    CHECK(RDispatchOrForward(o, 1, 3, 2, 5, call, call, vc) == 4 && V[0][1] == 0x48 && calls == 0);
    RESET;
    ret = 4;
    CHECK(RDispatchOrForward(o, 1, 2, 3, 5, call, call, vc) == 0 && calls == 2 && H[1][0] == 4 && H[1][1] == 1 &&
          H[1][2] == 5);
    /* lazy zero block */
    w32(0x2b00, 0);
    memset(M + 0x2c00, 0xff, 0x24);
    RESET;
    ret = 0x2c00;
    CHECK(RLazyZeroBlock(&G, 0x2b00, call) == 0x2c00 && r32(0x2c00) == 0 && r32(0x2c20) == 0 && H[0][0] == 0x24);
    RESET;
    CHECK(RLazyZeroBlock(&G, 0x2b00, call) == 0x2c00 && calls == 0);
    /* checked setters */
    w16(o + 0x20, 1);
    w16(o + 0x2a, 1);
    w32(0x2d00, 0x77);
    w32(0x2d10, 0x77);
    RESET;
    ret = 0x2d00;
    CHECK(RSetFieldChecked18(&G, o, 5, call, vc) == 0x77 && V[0][1] == 0x18);
    w32(0x2d10, 0x77);
    RESET;
    w16(o + 0x2a, 0);
    ret = 0x2d10;
    CHECK(RSetFieldChecked18(&G, o, 5, call, vc) == 0 && r32(o + 0x18) == 5 && r32(0x2d10) == 0);
    w16(o + 0x2a, 1);
    w32(0x2d10, 0x78);
    RESET;
    ret = 0x2d10;
    CHECK(RSetFieldChecked14(&G, o, 6, call, vc) == 0x78);
    w16(o + 0x2a, 0);
    RESET;
    ret = 0x2d10;
    CHECK(RSetFieldChecked14(&G, o, 6, call, vc) == 0 && r32(o + 0x14) == 6);
    /* pen mode */
    w16(0x2e00 + 2 * 3, -4);
    w16(o + 0x3c, 9);
    RESET;
    ret = 0;
    CHECK(RSetPenMode(&G, o, 3, 0x2e00, call, vc) == 9 && r16(o + 0x3c) == 3 && H[0][0] == 0xfffffffc &&
          V[1][1] == 0x38);
    RESET;
    ret = 0x10005;
    CHECK(RSetPenMode(&G, o, 3, 0x2e00, call, vc) == 5 && vcalls == 1);
    /* capture flag */
    w32(o, 0x3000);
    w32(0x3000 - 0xc, 0x20);
    RESET;
    ret = 1;
    RCaptureFlag(&G, o, call, vc);
    CHECK(H[0][0] == o + 0x20 && M[o + 0x16a] == 1 && M[o + 0x169] == 1 && V[0][1] == 0xc);
    RESET;
    ret = 0;
    RCaptureFlag(&G, o, call, vc);
    CHECK(M[o + 0x16a] == 0 && vcalls == 0);
    /* find and adjust */
    w32(o + 0x10c, 0x3100);
    w32(0x3200, 0x3300);
    w32(0x3300 - 0xc, 8);
    RESET;
    nrets = 0;
    ret = 0x3200;
    CHECK(RFindAndAdjust(&G, o, call, vc) == 0x3208 && r32(o + 0x138) == 0x3200 && V[0][0] == o + 0x108 &&
          V[0][1] == 0 && H[0][0] == 0x3100);
    /* the vtable read of obj 0x3200 is vptr 0x3300 */
    RESET;
    ret = 0;
    CHECK(RFindAndAdjust(&G, o, call, vc) == 0);
    /* set or error */
    w32(0x3400, 0x3410);
    w32(0x3410, 5);
    RESET;
    nrets = 3;
    rets[0] = 0x3500;
    rets[1] = 0;
    rets[2] = 0x3410;
    CHECK(RSetOrError(&G, 4, -2, 3, call, call, call) == 0 && H[1][1] == 0xfffffffe && H[1][2] == 3);
    RESET;
    ret = 0x3410;
    CHECK(RSetOrError(&G, 0, 1, 1, call, call, call) == 0x2937 && r32(0x3410) == 0x2937);
    /* ring */
    w32(o + 0xc, 0x3600);
    w32(0x3600, 0x3610);
    w32(0x3610, 0x3600);
    w32(0x3618, 0x3700);
    w16(0x3700 + 0x10, 12);
    CHECK(RFindRingByShort(&G, o, 12) == 0x3700 && RFindRingByShort(&G, o, 13) == 0);
    RESET;
    RRingSlot50(&G, o, vc);
    CHECK(vcalls == 2 && V[0][1] == 0x70 && V[1][0] == 0x3700 && V[1][1] == 0x50);
    /* mode handler */
    w32(0x3800, 0x3900);
    M[o + 0x18] = 0;
    RESET;
    RSetModeHandler(&G, o, 1, 0x3800, 0x55, call, call);
    CHECK(calls == 2 && H[0][0] == 0x3900 && H[0][1] == 0x55 && H[1][1] == 0);
    RESET;
    RSetModeHandler(&G, o, 0, 0x3800, 0x55, call, call);
    CHECK(calls == 1 && H[0][1] == 1 && H[0][2] == 1);
    /* insert at index */
    w32(o + 0x248, 0x3a00);
    w32(o + 0x24c, 0x3a10);
    w32(0x3b00, 0x66);
    w16(o + 0x68, 2);
    RESET;
    RInsertAtIndex(&G, o, 0x3b00, 2, call, call, vc);
    CHECK(H[0][1] == 0x3a08 && H[0][2] == 0x66 && r16(o + 0x68) == 3 && V[0][1] == 0x24);
    RESET;
    RInsertAtIndex(&G, o, 0x3b00, 4, call, call, vc);
    CHECK(calls == 1 && H[0][0] == o + 0x248 && H[0][1] == 0x66);
    RESET;
    RInsertAtIndex(&G, o, 0x3b00, -1, call, call, vc);
    CHECK(calls == 1);
    /* command */
    w32(0x3c00 + 8, 7000);
    RESET;
    RHandleCommand(&G, o, 0x3c00, call, call, vc);
    CHECK(H[0][0] == 1 && V[0][1] == 0x70 && calls == 1);
    w32(0x3c00 + 8, 0x1b59);
    RESET;
    RHandleCommand(&G, o, 0x3c00, call, call, vc);
    CHECK(calls == 1 && V[0][0] == o);
    w32(0x3c00 + 8, 1);
    RESET;
    RHandleCommand(&G, o, 0x3c00, call, call, vc);
    CHECK(calls == 0 && vcalls == 0);
    /* release owned */
    w32(o + 100, 0x3d00);
    w32(0x3d00 + 0x1b0, 0);
    RESET;
    RReleaseOwned(&G, o, call, vc);
    CHECK(V[0][1] == 4 && r32(o + 100) == 0);
    w32(o + 100, 0x3d00);
    w32(0x3d00 + 0x1b0, 0x3e00);
    RESET;
    RReleaseOwned(&G, o, call, vc);
    CHECK(H[0][0] == 0x3e00 && H[0][1] == 0x3d00 && vcalls == 0);
    /* test flags */
    w32(o + 0x5c, 0x3f00);
    w32(0x3f00 + 0x58, 0x4000);
    w32(0x4000 + 0xfc, 0x4100);
    RESET;
    ret = 5;
    CHECK(RTestFlags5(&G, o, 0xfc, call) == 1 && H[0][0] == o + 0x50 && H[0][1] == 0x4100);
    RESET;
    ret = 4;
    CHECK(RTestFlags5(&G, o, 0xfc, call) == 0);
    CHECK(RTestFlags5(&G, o, 1, call) == 0);
    /* forward by selector */
    w16(o + 0x92, 0x3a9);
    w32(o + 0x6c, 0x4200);
    w32(o + 0x70, 0x4300);
    RESET;
    CHECK(RForwardBySelector(&G, o, 1, 2, vc) == 0 && V[0][0] == 0x4200 && V[0][1] == 0xdc && V[0][2] == 1);
    w16(o + 0x92, 0x3aa);
    RESET;
    RForwardBySelector(&G, o, 1, 2, vc);
    CHECK(V[0][0] == 0x4300 && V[0][1] == 0xd4);
    /* flush owner */
    w32(o + 200, 0x4400);
    w16(0x4400 + 0x14, 0);
    RESET;
    RFlushOwner(&G, o, call, call);
    CHECK(calls == 1 && H[0][1] == 1);
    w16(0x4400 + 0x14, 1);
    RESET;
    RFlushOwner(&G, o, call, call);
    CHECK(calls == 2 && H[1][0] == 0x4400 + 0xfa4c);
    /* guarded query */
    w16(o + 0x7a, 0);
    RESET;
    ret = 7;
    CHECK(RGuardedQuery(&G, o, call, call, call, call) == 7 && calls == 1);
    w16(o + 0x7a, 1);
    RESET;
    nrets = 3;
    rets[0] = 1;
    rets[1] = 0xfffe;
    rets[2] = 0;
    CHECK(RGuardedQuery(&G, o, call, call, call, call) == 0xfffffffe && calls == 3 && H[2][0] == 1);
    /* try advance */
    w32(o + 0x48, 0x4500);
    w16(0x4500 + 0x46, 1);
    RESET;
    ret = 0;
    CHECK(RTryAdvance(&G, o, call, vc) == 1 && V[0][1] == 0x2c && V[0][2] == 1);
    w16(0x4500 + 0x46, 0);
    RESET;
    CHECK(RTryAdvance(&G, o, call, vc) == 0 && vcalls == 0);
    /* clear and release */
    w32(o + 0xcc, 0x4600);
    RESET;
    ret = 3;
    RClearAndRelease(&G, o, 0x88, call, call, call, vc);
    CHECK(H[0][1] == 0xffffffff && V[0][0] == 0x4600 && r32(o + 0xcc) == 0 && r16(o + 0xd0) == 0 && H[2][0] == 3 &&
          H[2][1] == 1);
    /* reset state */
    w32(o + 0x40, 0x4700);
    RESET;
    ret = 0;
    RResetStateThenRun(&G, o, 1, 2, call, vc);
    CHECK(r32(0x4700) == 1 && M[0x470c] == 0 && V[0][1] == 0x50);
    RESET;
    ret = 1;
    RResetStateThenRun(&G, o, 1, 2, call, vc);
    CHECK(vcalls == 0);
    /* colour bytes */
    w32(o + 0x40, 0x04030201);
    RESET;
    ret = 9;
    RSendColourBytes(&G, o, 0x88, call, call);
    CHECK(H[1][0] == 9 && H[1][1] == 1 && H[1][2] == 2 && H[1][3] == 3 && H[1][4] == 4);
    /* choose refresh */
    w32(o + 0x4de8, 0x4800);
    RESET;
    ret = 0;
    RChooseRefresh(&G, o, call, call, vc);
    CHECK(calls == 1);
    RESET;
    ret = 1;
    RChooseRefresh(&G, o, call, call, vc);
    CHECK(calls == 1 && V[0][1] == 0x1c);
    /* select slot */
    RESET;
    ret = 1;
    RSelectSlot(o, vc);
    CHECK(V[1][1] == 0x80);
    RESET;
    ret = 0x10000;
    RSelectSlot(o, vc);
    CHECK(V[1][1] == 0x98);
    /* count and compare */
    w32(o + 0x10, 0x4900);
    w32(0x4900, 0x4910);
    w32(0x4910, o + 0x10);
    w16(0x4a00, 1);
    RESET;
    CHECK(RCountAndCompare(&G, o, 0x4a00, call) == 1 && r16(0x4a00) == 2);
    RESET;
    CHECK(RCountAndCompare(&G, o, 0x4a00, call) == 0);
    /* rect status */
    w16(0x4b00, 0);
    w16(0x4b02, 0);
    w16(0x4b04, 3);
    w16(0x4b06, 3);
    RESET;
    ret = 7;
    CHECK(RRectStatus(&G, 5, 0x4b00, call, call) == 7);
    w16(0x4b04, 0);
    CHECK(RRectStatus(&G, 0, 0x4b00, call, call) == 0xffff);
    w16(0x4c00 + 0xe, 0);
    RESET;
    ret = 0x4c00;
    CHECK(RRectStatus(&G, 5, 0x4b00, call, call) == 1);
    /* guarded pair */
    w32(o + 0x40, 0x4d00);
    w16(0x4e00 + 4, 1);
    RESET;
    ret = 0x4e00;
    RGuardedPair(&G, o, 0x88, call, vc);
    CHECK(vcalls == 2 && V[0][1] == 0x18 && V[1][1] == 0x14);
    w16(0x4e00 + 4, 0);
    RESET;
    ret = 0x4e00;
    RGuardedPair(&G, o, 0x88, call, vc);
    CHECK(vcalls == 0);
    /* release two */
    w32(o + 0x14, 0x4f00);
    w32(o + 0x18, 0x4f10);
    RESET;
    RReleaseTwo(&G, o, vc);
    CHECK(vcalls == 2 && r32(o + 0x14) == 0 && r32(o + 0x18) == 0);
    /* new and init */
    RESET;
    nrets = 3;
    rets[0] = 0x5000;
    rets[1] = 0;
    rets[2] = 0;
    CHECK(RNewAndInit(0x560, 1, 2, 5, call, call, call, vc) == 0x5000 && H[0][0] == 0x560 && H[2][1] == 5);
    RESET;
    nrets = 3;
    rets[0] = 0x5000;
    rets[1] = 0;
    rets[2] = 1;
    CHECK(RNewAndInit(0x560, 1, 2, 5, call, call, call, vc) == 0 && V[0][1] == 4);
    /* locked call */
    w32(o + 0x10, 0x5100);
    w32(0x5100 + 200, 0x5200);
    w32(0x5200 + 0x40, 0x5300);
    RESET;
    nrets = 4;
    rets[0] = 1;
    rets[1] = 2;
    rets[2] = 9;
    rets[3] = 0;
    CHECK(RLockedCall93(&G, o, 4, call, call, call, call) == 9 && H[2][0] == 4 && H[2][1] == 1 && H[2][2] == 2);
    RESET;
    ret = 0;
    CHECK(RLockedCall93(&G, o, 4, call, call, call, call) == 0 && calls == 1);
    /* key handler */
    w32(o + 0x54, 0x11);
    w32(o + 0x58, 0x22);
    RESET;
    ret = 1;
    CHECK(RKeyHandler(&G, o, 8, call, call, call, call) == 1 && calls == 4 && H[1][0] == 0x11 && H[1][1] == 0x22 &&
          H[3][0] == o);
    RESET;
    CHECK(RKeyHandler(&G, o, 'x', call, call, call, call) == 0 && calls == 0);
    /* add when room */
    CHECK(RAddWhenRoom(&G, 0, 1, 0x88, call) == 1);
    w32(0x5400, 0x5410);
    w32(0x5404, 0x5430);
    w32(0x5500, 6);
    RESET;
    CHECK(RAddWhenRoom(&G, 0x5400, 1, 0x5500, call) == 0 && calls == 1);
    w32(0x5404, 0x540c);
    w32(0x5400, 0x5400);
    w32(0x5500, 1);
    RESET;
    CHECK(RAddWhenRoom(&G, 0x5400, 1, 0x5500, call) == 6);
    /* install range */
    w32(o + 4, 0);
    RESET;
    ret = 3;
    RInstallRange(&G, o, 0x5600, 1, 2, call, vc);
    CHECK(r32(o + 0xc) == 2 && r32(o + 8) == 1 && r32(o + 0x14) == 2 && r32(o + 0x10) == 1 && V[0][1] == 0 &&
          V[0][2] == 3);
    w32(o + 4, 1);
    RESET;
    RInstallRange(&G, o, 0x5600, 1, 2, call, vc);
    CHECK(calls == 0);
    /* apply if changed */
    w16(0x5700, 5);
    w16(o + 0xe, 5);
    RESET;
    CHECK(RApplyIfChanged(&G, o, 9, 0x5700, call) == 2 && calls == 0);
    w16(o + 0xe, 6);
    M[o + 10] = 1;
    RESET;
    CHECK(RApplyIfChanged(&G, o, 9, 0x5700, call) == 0 && H[0][0] == 9 && H[0][1] == 6 && H[0][2] == o + 0xc);
    M[o + 10] = 0;
    RESET;
    RApplyIfChanged(&G, o, 9, 0x5700, call);
    CHECK(H[0][2] == 0);
    /* system version */
    M[0x5800] = 0;
    w32(0x5810, 0x1030);
    RESET;
    ret = 0;
    CHECK(RSystemVersionAtLeast(&G, 0x5800, 0x5810, call) == 1 && M[0x5800] == 1 && H[0][0] == 0x73797376);
    M[0x5800] = 0;
    w32(0x5810, 0x1000);
    RESET;
    ret = 1;
    CHECK(RSystemVersionAtLeast(&G, 0x5800, 0x5810, call) == 0 && M[0x5800] == 0);
    /* sync selection */
    w32(o + 0xf0, 4);
    RESET;
    nrets = 2;
    rets[0] = 0;
    rets[1] = 5;
    CHECK(RSyncSelection(&G, o, call, call, vc) == 0 && r32(o + 0xf0) == 5 && r32(o + 0xf4) == 0 &&
          V[0][0] == o + 0xec && V[0][1] == 8);
    RESET;
    ret = 3;
    CHECK(RSyncSelection(&G, o, call, call, vc) == 3 && calls == 1);
    /* reset then slots */
    M[o + 0x111] = 1;
    RESET;
    ret = 1;
    RResetThenSlots(&G, o, vc);
    CHECK(M[o + 0x111] == 0 && vcalls == 5 && V[1][1] == 0xc4 && V[3][1] == 200 && V[4][1] == 0xc);
    /* update window */
    w32(o + 2, 0x5900);
    RESET;
    ret = 0x5a00;
    RUpdateWindow(&G, o, call, call, call, vc);
    CHECK(V[0][0] == 0x5a00 && V[0][1] == 0xb8 && calls == 1);
    RESET;
    ret = 0;
    RUpdateWindow(&G, o, call, call, call, vc);
    CHECK(calls == 3 && H[1][0] == 0x5900);
    /* update size flag */
    w32(0x5b00, 0);
    M[0x5b10] = 7;
    w32(0x5c00 + 4, 0x3000);
    RESET;
    RUpdateSizeFlag(&G, 0x3c0, 0x5c00, 0x5b00, 0x5b10, call);
    CHECK(M[0x5b10] == 7 && calls == 2);
    w32(0x5c00 + 4, 0x10);
    RUpdateSizeFlag(&G, 0x3c0, 0x5c00, 0x5b00, 0x5b10, call);
    CHECK(M[0x5b10] == 1);
    /* alloc cleared */
    RESET;
    nrets = 4;
    rets[0] = 0x60;
    rets[1] = 0x70;
    CHECK(RAllocCleared(8, call, call, call, call) == 0x60 && calls == 4 && H[2][0] == 0x70 && H[2][2] == 8);
    RESET;
    ret = 0;
    CHECK(RAllocCleared(8, call, call, call, call) == 0 && calls == 1);
    /* run when ready */
    w32(o + 0x12c, 0x1234);
    RESET;
    ret = 1;
    CHECK(RRunWhenReady(&G, o, call, call, call, vc) == 1 && H[2][1] == 0x1234 && H[2][2] == o + 0x108 &&
          V[0][1] == 0x30);
    RESET;
    ret = 0;
    CHECK(RRunWhenReady(&G, o, call, call, call, vc) == 0 && calls == 1);
    /* lazy build */
    w32(o + 0x40, 0);
    w32(0x5d00, 0x5d10);
    w32(0x5d10 + 0xc, 0x5d20);
    RESET;
    ret = 0x5e00;
    RLazyBuildThenRun(&G, o, 4, 1, 0x5d00, call, call, call);
    CHECK(r32(o + 0x40) == 0x5e00 && H[1][1] == 0x5d20 && H[1][2] == o + 0x44 && H[1][3] == 4 && calls == 3);
    RESET;
    RLazyBuildThenRun(&G, o, 4, 0, 0x5d00, call, call, call);
    CHECK(calls == 0);
    /* find and release */
    w32(0x5f00, 0x5f10);
    w32(0x5f04, 0x5f20);
    w32(0x5f10, 0x5f30);
    RESET;
    ret = 0x5f10;
    RFindAndRelease(&G, 0x5f00, call, call, vc);
    CHECK(V[0][0] == 0x5f30 && calls == 2);
    RESET;
    ret = 0x5f20;
    RFindAndRelease(&G, 0x5f00, call, call, vc);
    CHECK(calls == 1);
    /* make from rect */
    w16(0x6000, 1);
    w16(0x6002, 2);
    w16(0x6004, 11);
    w16(0x6006, 22);
    RESET;
    nrets = 6;
    rets[0] = 0x6100;
    rets[1] = 0;
    rets[2] = 0x7;
    rets[3] = 0;
    rets[4] = 0;
    rets[5] = 0;
    CHECK(RMakeFromRect(&G, 0x6000, 1, 2, 3, call, call, call, call, call) == 0x6100 && H[0][0] == 10 &&
          H[0][1] == 20 && calls == 6 && H[3][0] == 1 && H[3][1] == 2 && H[5][0] == 7);
    RESET;
    ret = 0;
    CHECK(RMakeFromRect(&G, 0x6000, 1, 2, 3, call, call, call, call, call) == 0 && calls == 1);
    if (fails == 0) printf("rleaf93 ok\n");
    return fails != 0;
}
