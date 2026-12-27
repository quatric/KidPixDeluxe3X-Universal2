#include "../src/Engine/RLeaf95.h"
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
static int64_t vret = -1;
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
    return vret >= 0 ? (uint32_t)vret : ret;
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
        vret = -1;                                                                                                     \
        calls = 0;                                                                                                     \
        vcalls = 0;                                                                                                    \
        ret = 0;                                                                                                       \
        nrets = 0;                                                                                                     \
    } while (0)
int main(void)
{
    uint32_t o = 0x1000;
    w32(o + 0x44, 1);
    RESET;
    ret = 1;
    RGuardedModeSwitch(&G, o, 1, call, call, vc);
    CHECK(V[1][1] == 0x138 && V[1][2] == 1 && calls == 1);
    RESET;
    ret = 1;
    RGuardedModeSwitch(&G, o, 0, call, call, vc);
    CHECK(calls == 1);
    RESET;
    ret = 0;
    RGuardedModeSwitch(&G, o, 1, call, call, vc);
    CHECK(vcalls == 1 && calls == 0);
    M[0x1100 + 0xd9] = 0;
    w32(0x1200 + 0x10, 7);
    RESET;
    ret = 0x1100;
    CHECK(RClearFlagOrError(&G, 0x1200, 0x1300, call) == 0 && r32(0x1200 + 0x10) == 5 && r32(0x1300) == 0 &&
          r32(0x121c) == 0);
    M[0x1100 + 0xd9] = 1;
    RESET;
    ret = 0x1100;
    CHECK(RClearFlagOrError(&G, 0x1200, 0x1300, call) == 0x21 && r32(0x1300) == 0x21);
    for (uint32_t k = 0; k < 10; k++)
        w32(0x1400 + k * 4, 100 + k);
    RESET;
    RCopyTenAndNotify(&G, o, 0x1400, 5, call, call, call);
    CHECK(r32(o + 0x44) == 100 && r32(o + 0x68) == 109 && calls == 4 && H[0][0] == o + 8 && H[2][0] == o + 0x24 &&
          H[2][2] == 5);
    w16(o + 0x54, 3);
    RESET;
    RSyncFlagsThenSlot(&G, o, 2, 0x88, call, call, vc);
    CHECK(r16(o + 0x58) == 1 && r16(o + 0x56) == 0 && V[0][1] == 0x140 && calls == 2);
    w32(o + 0x52c, 0x11);
    w32(o + 0x528, 0x22);
    w16(o + 0x530, 0x1975);
    RESET;
    ret = 3;
    RPickAndApply(&G, o, 1, call, call, call);
    CHECK(calls == 4 && H[2][0] == 0x11);
    w16(o + 0x530, 0);
    RESET;
    ret = 3;
    RPickAndApply(&G, o, 1, call, call, call);
    CHECK(H[2][0] == 0x22);
    RESET;
    ret = 2;
    RPickAndApply(&G, o, 1, call, call, call);
    CHECK(calls == 2);
    w32(o + 0x130, 0);
    w32(o + 300, 0x1500);
    w16(0x150c, 0);
    RESET;
    RCleanupOrInit(&G, o, call, call, vc);
    CHECK(calls == 1);
    w32(o + 0x130, 0x1600);
    w16(0x160c, 0);
    RESET;
    RCleanupOrInit(&G, o, call, call, vc);
    CHECK(V[0][1] == 4 && r32(o + 0x130) == 0 && calls == 1);
    w32(o + 0x198, 0x1700);
    w16(0x17a0, 0);
    w16(0x17a2, 0);
    w16(0x17a4, 10);
    w16(0x17a6, 10);
    w16(o + 0x50, 9);
    RESET;
    ret = 5 + (5u << 16);
    RHitTestUpdate(&G, o, 0x88, call, vc);
    CHECK(V[0][1] == 0x74 && r32(o + 0x54) == 5);
    RESET;
    ret = 20;
    RHitTestUpdate(&G, o, 0x88, call, vc);
    CHECK(V[0][1] == 0x7c && V[0][2] == 9 && r32(o + 0x54) == 20);
    RESET;
    ret = 0;
    RConditionalApply(&G, 4, 0, call, call, call, call, call);
    CHECK(calls == 1);
    w32(0x1800 + 0x48, 0x77);
    RESET;
    nrets = 2;
    rets[0] = 3;
    rets[1] = 0x1800;
    RConditionalApply(&G, 4, 1, call, call, call, call, call);
    CHECK(calls == 4 && H[2][0] == 0x77);
    w16(o + 200, 0x571c);
    w16(o + 0xd2, 1);
    w32(o + 0xcc, 0x1900);
    w16(0x1900 + 0x6c, 0);
    RESET;
    ret = 9;
    CHECK(RDeleteKeyHandler(&G, o, 0x7f, 0, 0x88, call, call, call, call) == 1 && calls == 4 && H[1][1] == o + 0x88 &&
          H[1][2] == o + 0x34 && H[2][1] == 1);
    RESET;
    CHECK(RDeleteKeyHandler(&G, o, 0x7f, 1, 0x88, call, call, call, call) == 0 &&
          RDeleteKeyHandler(&G, o, '.', 1, 0x88, call, call, call, call) == 1);
    RESET;
    CHECK(RDeleteKeyHandler(&G, o, 8, 0, 0x88, call, call, call, call) == 1);
    w16(o + 200, 1);
    CHECK(RDeleteKeyHandler(&G, o, 8, 0, 0x88, call, call, call, call) == 0);
    w32(o + 0x54, 0x1a00);
    w16(o + 0x3d4, 1);
    RESET;
    RSelectRadio(&G, o, 3, 0x5000, call, vc);
    CHECK(calls == 3 && H[0][0] == 0x1a00 && H[0][1] == 0x5000 && H[1][0] == 0x1a00 + 0xb8 && H[1][1] == 0x5003 &&
          H[2][1] == 0x5000 && V[0][1] == 0x40);
    w32(0x1b00 + 8, 0x1c00);
    w16(0x1c00 + 0x2a4, 1);
    w16(0x1c00 + 0x2a6, 6);
    w16(0x1c00 + 0x2a8, 7);
    RESET;
    nrets = 2;
    rets[0] = 4;
    rets[1] = 0;
    RLoadFromRecord(&G, 0x1d00, 0x1b00, call);
    CHECK(r16(0x1d00 + 0xc) == 4 && r16(0x1d00 + 0xe) == 1 && r16(0x1d00 + 0x10) == 6 && r16(0x1d00 + 0x12) == 7 &&
          calls == 2);
    w16(0x1c00 + 0x2a4, 0);
    RESET;
    ret = 3;
    RLoadFromRecord(&G, 0x1d00, 0x1b00, call);
    CHECK(r16(0x1d00 + 0xe) == 0 && calls == 1);
    w16(0x1d00 + 0xc, 1);
    w16(0x1d00 + 0xe, 2);
    w16(0x1d00 + 0x10, 3);
    w16(0x1d00 + 0x12, 4);
    w16(0x1c00 + 0x2a4, 5);
    w16(0x1c00 + 0x2a6, 6);
    w16(0x1c00 + 0x2a8, 7);
    RESET;
    ret = 9;
    RSwapWithRecord(&G, 0x1d00, 0x1b00, call, call);
    CHECK(r16(0x1d00 + 0xc) == 9 && H[1][1] == 1 && r16(0x1c00 + 0x2a4) == 2 && r16(0x1d00 + 0xe) == 5 &&
          r16(0x1c00 + 0x2a8) == 4 && r16(0x1d00 + 0x12) == 7);
    RESET;
    RSwapWithRecord(&G, 0x1d00, 0, call, call);
    CHECK(calls == 0);
    w32(o + 4, 7);
    RESET;
    nrets = 0;
    ret = 0;
    vret = 1;
    RCloseRetry(&G, o, call, call, call, call, vc);
    CHECK(calls == 2 && H[0][0] == 7);
    RESET;
    vret = 1;
    ret = 1;
    RCloseRetry(&G, o, call, call, call, call, vc);
    RESET;
    vret = 0;
    RCloseRetry(&G, o, call, call, call, call, vc);
    CHECK(calls == 1);
    w32(0x1e00 + 0x1c, 0x1f00);
    w16(0x1f00, 3);
    w32(0x1f04, 0x2000);
    w32(0x2000 - 4 + 2 * 8, 0x2100);
    RESET;
    ret = 0x1e00;
    vret = 0x55;
    CHECK(RSlotFromTable(&G, 2, 0x70, call, call, vc) == 0x55 && V[0][0] == 0x2100 && V[0][1] == 0x70);
    RESET;
    ret = 0x1e00;
    CHECK(RSlotFromTable(&G, 4, 0x70, call, call, vc) == 0 && H[calls - 1][0] == 0x2a73);
    w16(0x2200, 0);
    w16(0x2202, 0);
    w16(0x2204, 4);
    w16(0x2206, 4);
    w16(0x2210, 5);
    w16(0x2212, 5);
    w16(0x2214, 9);
    w16(0x2216, 9);
    RESET;
    RCopyBitsOrTable(&G, 2, 1, 0x2200, 0x2210, 3, 0, call, call, call, call);
    CHECK(calls == 1);
    RESET;
    ret = 0x1e00;
    RCopyBitsOrTable(&G, 2, 1, 0x2200, 0x2210, 3, 0x10, call, call, call, call);
    w32(0x2300, 0x2400);
    w32(0x2400 + 8, 0x2500);
    w32(0x2600, 0x1234);
    RESET;
    ret = 0x2600;
    CHECK(RMapPop(&G, 0x2300, 0x20000, call, call) == 0x1234 && calls == 2 && H[0][1] == 3 && H[1][1] == 3);
    RESET;
    ret = 0x2500;
    w32(0x2700 + 0x40, 0);
    RESET;
    ret = 0x2700;
    CHECK(RTakeOrError(&G, call) == 0 && r32(0x2750) == 0x2711);
    w32(0x2700 + 0x40, 9);
    RESET;
    ret = 0x2700;
    CHECK(RTakeOrError(&G, call) == 9 && r32(0x2750) == 0);
    w16(0x2800, 1);
    w32(0x2810, 4);
    w32(0x2900 + 4, 4);
    w32(0x2900 + 0x108, 1);
    RESET;
    ret = 0x2900;
    CHECK(RCheckAndSlot20(&G, 0x2800, 0x2810, 0x2820, call, vc) == 0 && V[0][1] == 0x20 && r32(0x2820) == 0);
    w32(0x2810, 5);
    RESET;
    ret = 0x2900;
    CHECK(RCheckAndSlot20(&G, 0x2800, 0x2810, 0x2820, call, vc) == 5 && r32(0x2820) == 5 && vcalls == 0);
    w32(0x2a00 + 0x24, 0x2b00);
    w32(0x2b00 + 0x24 + 8, 0x77);
    w32(0x2b00 + 0x24 + 0x18, 0x2c00);
    for (uint32_t k = 0; k < 6; k++)
        w32(0x2c00 + k * 4, 20 + k);
    RESET;
    RApplyEntry(&G, o, 0x2a00, 1, vc, vc8);
    CHECK(V[0][0] == o && V[0][1] == 0x24 && V[0][2] == 20 && V[0][7] == 25 && vcalls == 2);
    RESET;
    RApplyEntry(&G, o, 0x2a00, -1, vc, vc8);
    CHECK(vcalls == 0);
    w32(o + 0x1d0, 0x2d00);
    w16(0x2d0c, 1);
    w32(0x2e00 + 4, 0);
    w16(0x2e04, 1);
    RESET;
    ret = 0x2e00;
    RGuardedOwnerCalls(&G, o, 0x88, call, vc);
    w32(o + 0x248, 0x3000);
    w32(o + 0x24c, 0x3008);
    w16(0x3100 + 0x10, 0);
    w16(0x3200 + 0x10, -1);
    RESET;
    nrets = 2;
    rets[0] = 0x3100;
    rets[1] = 0x3200;
    ret = 0;
    RShiftRows(&G, o, 0, 0x88, call, call, call);
    w16(o + 0x68, 5);
    w16(o + 0x6a, 2);
    w16(o + 0x20c, 2);
    w16(o + 0x22e, 1);
    RESET;
    RScrollToRow(&G, o, 3, vc);
    CHECK(r16(o + 0x6c) == 2 && vcalls == 2 && V[0][1] == 0xa4);
    w16(o + 0x22e, 0);
    RESET;
    RScrollToRow(&G, o, 9, vc);
    CHECK(r16(o + 0x6c) == 4 && vcalls == 1);
    w32(o + 500, 0x3300);
    w32(o + 0x200, 0x3310);
    w16(o + 0x6a, 2);
    RESET;
    ret = 4;
    RResetRows(&G, o, call, call, call, call);
    CHECK(calls == 6 && r16(o + 0x230) == 0 && r16(o + 0x22a) == 1 && H[4][1] == 5);
    w32(o + 0x870, 0x3400);
    w16(o + 0x90, 5);
    w32(o + 0x8c, 0x3500);
    w16(0x3500 + 2 * 0xb8 + 0x84, 1);
    RESET;
    vret = 2;
    RChoosePanel(&G, o, call, call, call, vc);
    CHECK(H[0][0] == 0x3400 && calls == 2);
    w16(0x3500 + 2 * 0xb8 + 0x84, 2);
    RESET;
    vret = 2;
    RChoosePanel(&G, o, call, call, call, vc);
    CHECK(H[0][0] == 0x3400 && calls == 2);
    w32(o + 0xcc, 0x3600);
    w16(0x3670, 1);
    M[o + 0x70] = 0;
    RESET;
    ret = 1;
    RUpdateVisibility(&G, o, 5, call, call, call, call);
    CHECK(M[o + 0x70] == 1 && calls == 3 && H[2][1] == o + 0xa0);
    w16(0x3670, 0);
    RESET;
    ret = 1;
    RUpdateVisibility(&G, o, 5, call, call, call, call);
    w32(o + 0x108, 0);
    RESET;
    vret = 0;
    CHECK(RLoadStringResource(&G, o, 7, call, call, vc) == 1 && V[1][1] == 0x1c && V[1][2] == o + 0x10c &&
          V[1][3] == 0x5354524c);
    RESET;
    vret = 0x3700;
    ret = 0x3800;
    M[0x3800] = 0x2a;
    CHECK(RLoadStringResource(&G, o, 7, call, call, vc) == 0 && r16(o + 0x104) == 0x2a && H[1][0] == 0x3700);
    w32(o + 0x28, 0x3900);
    w32(o + 0x2c, 0x390c);
    w32(0x3900, 1);
    w32(0x3904, 2);
    w32(0x3908, 3);
    RESET;
    RRemoveFromVector(&G, o, 2, call, vc);
    CHECK(H[0][0] == o + 0x28 && H[0][1] == 0x3904 && V[0][0] == 2 && V[0][1] == 4);
    RESET;
    RRemoveFromVector(&G, o, 9, call, vc);
    CHECK(calls == 0 && vcalls == 0);
    RRemoveFromVector(&G, o, 0, call, vc);
    CHECK(calls == 0);
    w32(0x3a00 + 4, 1);
    w32(0x3a00 + 8, 2);
    w16(0x3a00 + 0xc, 3);
    w16(0x3a00 + 0x16, 4);
    w16(0x3a00 + 0x10, 5);
    w16(0x3a00 + 0x12, 6);
    w16(0x3a00 + 0x34, 7);
    w16(0x3a00 + 0x36, 8);
    w32(0x3a00 + 0x40, 9);
    w32(0x3a00 + 0x4c, 10);
    w32(0x3b00, 11);
    w32(0x3b04, 12);
    RCopyRecordFields(&G, 0x3c00, 0x3a00, 0x3b00);
    CHECK(r32(0x3c04) == 1 && r16(0x3c0c) == 3 && r16(0x3c10) == 6 && r16(0x3c12) == 6 && r16(0x3c34) == 7 &&
          r32(0x3c4c) == 10 && r32(0x3c50) == 11 && r32(0x3c54) == 12);
    w32(o + 0x3c, 0x77);
    w32(o + 0x40, 0x3d00);
    w16(o + 0x4a, 1);
    RESET;
    ret = 1;
    RReleaseDocument(&G, o, call, call, call);
    CHECK(calls == 4 && H[2][1] == 0x77 && r16(o + 0x4a) == 0 && r16(o + 0x16) == 0 && r16(o + 0x48) == 1);
    RESET;
    ret = 0;
    RReleaseDocument(&G, o, call, call, call);
    CHECK(calls == 1);
    w32(o + 0x400, 0x3e00);
    RESET;
    nrets = 5;
    rets[0] = 1;
    rets[1] = 1;
    rets[2] = 0;
    rets[3] = 0;
    rets[4] = 0;
    CHECK(RDrainHandleAt400(&G, o, call, call, call, call) == 1 && r32(o + 0x400) == 0 && r16(o + 0x404) == 0 &&
          calls == 5);
    RESET;
    CHECK(RDrainHandleAt400(&G, o, call, call, call, call) == 0 && calls == 0);
    w16(o + 0x170, -1);
    CHECK(RTryPlay(&G, o, 1, call, call, call, vc) == 1);
    w16(o + 0x170, 2);
    w32(o + 0x150, 0x3f00);
    w32(o + 0xac, 0x4000);
    RESET;
    ret = 5;
    vret = 7;
    CHECK(RTryPlay(&G, o, 1, call, call, call, vc) == 7 && V[0][0] == 0x3f00 && V[0][1] == 0x44 && V[0][3] == 1 &&
          H[1][0] == o);
    RESET;
    ret = 5;
    vret = 0;
    CHECK(RTryPlay(&G, o, 1, call, call, call, vc) == 0 && calls == 1);
    w32(0x4100, 0x4200);
    w16(0x4284, 0);
    RESET;
    nrets = 4;
    rets[0] = 0x4300;
    rets[1] = 0;
    rets[2] = 0x4400;
    rets[3] = 1;
    w32(0x4400 + 0x48, 0x8);
    w32(0x4500 + 0xc4, 0x4600);
    w32(0x4500 + 0xc0, 0x4610);
    w32(0x4500 + 0xb0, 0x4620);
    w32(0x4500 + 0xac, 0x4630);
    RESET;
    RReleasePair(&G, 0x4500, call, call, vc);
    CHECK(vcalls == 4 && r32(0x45c4) == 0 && r32(0x45c0) == 0 && H[0][0] == 0x4620 && H[0][1] == 0xffffffff &&
          V[2][0] == 0x4630 && V[2][1] == 0x4c);
    w16(o + 0x66, 10);
    w16(o + 0x6a, 20);
    w16(o + 100, 30);
    w16(o + 0x68, 50);
    RESET;
    RRecenterRect(&G, o, (100u << 16) | 60u, 1, 2, call);
    CHECK(r16(o + 0x20) == 60 && r16(o + 0x22) == 100 && r16(o + 100) == 60 - 40 + 30 && r16(o + 0x68) == 50 + 20 &&
          r16(o + 0x66) == 10 + 85 && r32(o + 0xf4) == 0 && H[0][2] == 1);
    for (uint32_t k = 0; k < 5; k++)
        w32(0x4700 + k * 4, 40 + k);
    w32(o + 0x114, 0x4800);
    RESET;
    RCopyFiveAndForward(&G, o, 1, 2, 0x4700, call, vc);
    CHECK(r32(o + 0x44) == 40 && r32(o + 0x54) == 44 && H[0][3] == 0x4700 && V[0][0] == 0x4800 && V[0][1] == 0x20 &&
          V[1][1] == 0x94);
    w32(o + 0x114, 0);
    RESET;
    RCopyFiveAndForward(&G, o, 1, 2, 0x4700, call, vc);
    CHECK(vcalls == 0);
    w32(o + 0x14, 0x4900);
    w32(o + 0x18, 0x4908);
    w32(0x4900, 1);
    w32(0x4904, 2);
    w32(o + 0x10, 0x4a00);
    w16(0x4a16, 3);
    RESET;
    RDestroyOwned95(&G, o, call, call, call, call, call);
    CHECK(calls == 6 && H[0][0] == 1 && H[1][0] == 2 && r16(0x4a16) == 2 && H[2][0] == o + 0x20 && H[4][0] == o + 0x14);
    w32(o + 0x18, o + 0x18);
    RESET;
    CHECK(RFindNameInRing(&G, o, 7, call, call) == 0 && calls == 0);
    w32(o + 0x18, 0x4b00);
    w32(0x4b00, o + 0x18);
    w32(0x4b08, 0x4c00);
    RESET;
    ret = 0;
    CHECK(RFindNameInRing(&G, o, 7, call, call) == 0x4c00 && calls == 3);
    RESET;
    ret = 5;
    RFindNameInRing(&G, o, 7, call, call);
    CHECK(calls >= 3);
    RESET;
    RCallSixteen(call);
    CHECK(calls == 16 && H[15][0] == 15);
    w32(0x4d00, 1);
    w32(0x4d08, 2);
    w32(0x4d0c, 3);
    w32(0x4e00, 0);
    w32(0x4e04, 0x4e0c);
    w32(0x4e0c, 4);
    w32(0x4f00, 0);
    w32(0x4f04, 100);
    w32(0x4f08, 0);
    w32(0x4f0c, 0);
    RESET;
    CHECK(RAddRangeChecked(&G, 0x4e00, 0x4d00, 7, 8, 9, 0x4f00, 0x4f04, call) == 6 ||
          RAddRangeChecked(&G, 0x4e00, 0x4d00, 7, 8, 9, 0x4f00, 0x4f04, call) == 0);
    CHECK(RAddRangeChecked(&G, 0, 0x4d00, 7, 8, 9, 0x4f00, 0x4f04, call) == 1);
    w32(o + 0x1c, 0x1111);
    M[o + 0xfa] = 1;
    M[o + 0xf9] = 1;
    w32(o + 0xb8, 0);
    RESET;
    nrets = 0;
    ret = 0;
    w32(o, 0x7000);
    w32(0x7000 - 0xc, 0);
    w32(o + 0xc, 0x2222);
    ret = 1;
    RDetachFromParent(&G, o, call, call, vc);
    CHECK(V[0][1] == 0x94 && V[1][1] == 0x90 && V[2][1] == 0x88 && H[1][0] == 0x2222 && H[1][1] == o &&
          r32(o + 0xc) == 0 && calls == 2);
    w32(o + 0xb8, 0x7100);
    RESET;
    ret = 1;
    RResetFlagsThenUnlock(&G, o, call, call, vc);
    CHECK(V[0][0] == o + 0xb8 && V[0][1] == 8 && M[o + 0xf9] == 0 && H[1][0] == 0x1111 && V[1][1] == 0xc && calls == 2);
    w32(o + 0x5c, 1);
    w32(o + 0x60, 3);
    RESET;
    RReleaseRef95(&G, o, vc);
    CHECK(r32(o + 0x5c) == 0 && vcalls == 0);
    RESET;
    RReleaseRef95(&G, o, vc);
    CHECK(r32(o + 0x5c) == 0xffffffffu && V[0][1] == 0x60);
    w32(o + 0x5c, 1);
    w32(o + 0x60, 1);
    RESET;
    RReleaseRef95(&G, o, vc);
    RReleaseRef95(&G, o, vc);
    CHECK(V[0][1] == 0x54);
    w32(o + 0x1c, 0);
    w32(o + 0x24, 0);
    w32(o + 0x40, 0);
    w32(o + 0x50, 0);
    w32(0x5000 + 0x24, 0);
    w32(0x5000 + 0x48, 0);
    w32(0x5000 + 0x1c, 0x5100);
    w32(0x5000 + 0x40, 0);
    w16(0x5000 + 0x54, 1);
    w32(0x5000 + 100, 0x5200);
    w32(0x5200 + 0x44, 0x5300);
    w32(0x5304, 0x5310);
    w32(0x5310 + 0x14, 0);
    RESET;
    ret = 0;
    w32(0x5500 + 0x14, 0x5600);
    w32(0x5600 + 0x44, 0x5700);
    w32(0x5700 + 0x14, 0);
    RESET;
    ret = 0;
    CHECK(RFindNamedEntry(&G, 0x5500, 1, call, call, call) == 0 && calls == 3);
    RESET;
    ret = 1;
    CHECK(RFindNamedEntry(&G, 0x5500, 1, call, call, call) == 7);
    w32(0x5800 + 0x20, 4);
    w32(0x5800 + 0x10, 0x5900);
    w32(0x5900 + 0x3c, 0x5a00);
    w16(0x5a00, 0);
    w16(0x5a02, 1);
    w16(0x5a04, 2);
    M[o + 8] = 0;
    RESET;
    CHECK(RDispatchEntryKind(&G, o, 0x5800, vc) == 0 && V[0][1] == 0x5c && V[0][2] == 0x5900 + 0x28 &&
          V[0][3] == 0x5a00 + 2 && V[0][4] == 0x5a00 + 0 && V[0][5] == 0x5a00 + 1);
    M[o + 8] = 4;
    RESET;
    RDispatchEntryKind(&G, o, 0x5800, vc);
    CHECK(V[0][1] == 0x58 && V[0][2] == 0x5a02);
    w32(0x5800 + 0x20, 6);
    w32(0x5900 + 0x2c, 0x66);
    RESET;
    RDispatchEntryKind(&G, o, 0x5800, vc);
    CHECK(V[0][1] == 0x60 && V[0][2] == 0x66);
    w32(0x5800 + 0x20, 1);
    RESET;
    RDispatchEntryKind(&G, o, 0x5800, vc);
    CHECK(vcalls == 0);
    M[0x5b00] = 0x80;
    M[0x5c00 + 7] = 0;
    M[0x5d00 + 7] = 0;
    w32(0x5c00, 1);
    w32(0x5d00, 2);
    CHECK(RCompareFlagged(&G, 0x5c00, 0x5d00, 0x5b00) == 0xffffffffu);
    w32(0x5c00, 3);
    CHECK(RCompareFlagged(&G, 0x5c00, 0x5d00, 0x5b00) == 1);
    w32(0x5c00, 2);
    CHECK(RCompareFlagged(&G, 0x5c00, 0x5d00, 0x5b00) == 0);
    M[0x5d00 + 7] = 0x80;
    CHECK(RCompareFlagged(&G, 0x5c00, 0x5d00, 0x5b00) == 0xffffffffu);
    M[0x5c00 + 7] = 0x80;
    CHECK(RCompareFlagged(&G, 0x5c00, 0x5d00, 0x5b00) == 0);
    M[0x5d00 + 7] = 0;
    CHECK(RCompareFlagged(&G, 0x5c00, 0x5d00, 0x5b00) == 1);
    w32(0x5e00 + 0x48, 0x55);
    RESET;
    CHECK(RSetCurrentItem(&G, o, 0x5e00, 6, call, call, vc) == 0 && r32(o + 0xfc) == 0x5e00 && H[0][0] == 0x55 &&
          r16(o + 0x14a) == 6 && V[0][2] == 0x5e00 && H[1][0] == o + 0x118);
    w32(0x5e00 + 0x48, 0);
    CHECK(RSetCurrentItem(&G, o, 0x5e00, 6, call, call, vc) == 1);
    RESET;
    CHECK(RSetCurrentItem(&G, o, 0, 6, call, call, vc) == 0 && r32(o + 0xfc) == 0 && H[0][0] == 0);
    w32(o + 0xc, 0x11);
    w32(o + 0xec, 0x22);
    w16(o + 0x1c, 3);
    w16(o + 0xfc, 4);
    RESET;
    ret = 0;
    CHECK(RSetupBothLists(&G, o, call, call, call) == 0 && calls == 7 && H[0][0] == o + 8 && H[1][0] == o + 0xe8 &&
          H[3][1] == 1 && H[4][1] == 3 && H[6][1] == 4);
    RESET;
    ret = 5;
    CHECK(RSetupBothLists(&G, o, call, call, call) == 5 && calls == 1);
    w32(o + 0x70, 0);
    w32(o + 8, 0x77);
    RESET;
    nrets = 3;
    rets[0] = 5;
    rets[1] = 0;
    rets[2] = 0;
    CHECK(RBeginTransfer(&G, o, 8, 9, call, call) == 1 && r32(o + 0x70) == 5 && r32(o + 0x74) == 0x77 &&
          r32(o + 0x78) == 8 && r32(o + 8) == 0 && H[1][0] == o + 0x7c && calls == 3);
    w32(o + 0x70, 3);
    RESET;
    CHECK(RBeginTransfer(&G, o, 8, 9, call, call) == 1 && calls == 0);
    w32(o + 0x70, 0);
    RESET;
    ret = 0;
    CHECK(RBeginTransfer(&G, o, 8, 9, call, call) == 1 && calls == 1);
    w32(o + 0x250, 0x5f00);
    w32(o + 0x254, 0x6000);
    w32(o + 600, 0x6008);
    RESET;
    RClearVectorWith(&G, o, 0x99, call, call, vc);
    CHECK(V[0][1] == 4 && r32(o + 0x250) == 0 && H[0][2] == 0x99 && calls == 3 && r32(o + 600) == 0x6000);
    if (fails == 0) printf("rleaf95 ok\n");
    return fails != 0;
}
