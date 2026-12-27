#include "../src/Engine/RLeaf96.h"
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
/* helper: a fake table at T for the table-dispatch tests: get() returns ret */
int main(void)
{
    uint32_t o = 0x1000;
    w32(o + 0x58, 0x1100);
    RESET;
    RSetSixStates(&G, o, 0x4845, call, call, call);
    CHECK(calls == 7 && H[0][0] == 0x1100 && H[0][1] == 0x471b && H[0][3] == 0 && H[3][3] == 2 && H[5][1] == 0x4719);
    RESET;
    RSetSixStates(&G, o, 1, call, call, call);
    CHECK(calls == 7 && H[0][3] == 3 && H[5][3] == 1);
    w32(0x1200, 0x77);
    RESET;
    vret = 1;
    ret = 0x1301;
    RShutdownHelper(&G, 0x1200, call, call, call, vc);
    CHECK(vcalls == 2 && V[1][1] == 0x10 && H[3][0] == 0x77 && r32(0x1200) == 0);
    RESET;
    ret = 0;
    RShutdownHelper(&G, 0x1200, call, call, call, vc);
    CHECK(calls == 1);
    w16(0x1400, 5);
    w16(o + 0x18, 5);
    RESET;
    CHECK(RApplyEntryIfChanged(&G, o, 9, 0x1400, call) == 2 && calls == 0);
    w16(o + 0x18, 6);
    w32(o + 0x10, 6);
    w32(o + 0x14, 0x33);
    RESET;
    CHECK(RApplyEntryIfChanged(&G, o, 9, 0x1400, call) == 0 && H[0][1] == 6 && H[0][2] == 0x33 && H[0][3] == o + 0x1c &&
          H[0][4] == o + 0x34);
    w32(o + 0x10, 0);
    RESET;
    RApplyEntryIfChanged(&G, o, 9, 0x1400, call);
    CHECK(H[0][3] == 0 && H[0][4] == 0);
    w32(o + 0x44, 1);
    RESET;
    ret = 1;
    RHandleWithGuard(&G, o, 4, call, call, vc);
    CHECK(calls == 2 && vcalls == 0);
    w32(o + 0x44, 0);
    M[o + 0x6c] = 1;
    RESET;
    RHandleWithGuard(&G, o, 4, call, call, vc);
    CHECK(vcalls == 2 && V[0][2] == 1 && H[0][0] == o && H[0][1] == 4);
    M[o + 0x6c] = 0;
    RESET;
    RHandleWithGuard(&G, o, 4, call, call, vc);
    CHECK(vcalls == 0);
    w32(o + 4, 9);
    RESET;
    vret = 1;
    ret = 12;
    CHECK(RFileTell(&G, o, call, call, call, vc) == 12 && H[0][0] == 9 && H[0][2] == 1 && H[1][0] == 0 && calls == 2);
    RESET;
    vret = 1;
    ret = -1;
    RFileTell(&G, o, call, call, call, vc);
    CHECK(calls == 4);
    RESET;
    vret = 0;
    CHECK(RFileTell(&G, o, call, call, call, vc) == -1 && H[0][0] == 0x286f);
    /* table: get() returns 0x1500; object at 0x1500: short +0x18, word +0x1c -> tbl */
    w16(0x1500 + 0x18, 2);
    w32(0x1500 + 0x1c, 0x1600);
    w16(0x1600, 3);
    w32(0x1604, 0x1700);
    w32(0x1700 - 4 + 16, 0x1800);
    RESET;
    ret = 0x1500;
    CHECK(RTableCall2(&G, 5, 6, call, call) == 0x1500 && H[calls - 1][0] == 0x1800 && H[calls - 1][1] == 5 &&
          H[calls - 1][2] == 6);
    w16(0x1500 + 0x18, 5);
    RESET;
    ret = 0x1500;
    CHECK(RTableCall2(&G, 5, 6, call, call) == 0x2a73 && r32(0x1500) == 0x2a73);
    w16(0x1500 + 0x18, 2);
    RESET;
    ret = 0x1500;
    w32(0x1500, 0);
    CHECK(RTableCall4(&G, 1, 2, 3, -4, call, call) == 0x1500 && H[calls - 2][0] == 0x1800 &&
          H[calls - 2][4] == 0xfffffffc && r32(0x1500) == 0x1500);
    w16(0x1500 + 0x18, 0);
    RESET;
    ret = 0x1500;
    CHECK(RTableCall4(&G, 1, 2, 3, -4, call, call) == 0x2a73);
    w16(0x1500 + 0x18, 0);
    RESET;
    ret = 0x1500;
    CHECK(RTableSlot28(&G, 2, call, vc) == 0x1500 && V[0][0] == 0x1800 && V[0][1] == 0x28 && r32(0x1500) == 0x1500);
    RESET;
    ret = 0x1500;
    CHECK(RTableSlot28(&G, 9, call, vc) == 0x2a73 && vcalls == 0);
    RESET;
    RDeleteOrRelease(&G, 0, call, call, call, vc);
    CHECK(calls == 0);
    w32(o, 0x1900);
    w32(0x1900 - 0xc, 0);
    RESET;
    ret = 1;
    w32(o + 0x128, 1);
    M[o + 0x124] = 0;
    RDeleteOrRelease(&G, o, call, call, call, vc);
    CHECK(calls == 2 && H[0][0] == o && vcalls == 0);
    RESET;
    ret = 0;
    RDeleteOrRelease(&G, o, call, call, call, vc);
    CHECK(V[0][1] == 4);
    w16(0x1a00 + 0xe, 3);
    RESET;
    ret = 0x1a00;
    CHECK(RCopyHandleData(&G, 5, 6, call, call, call, call, call) == 0 && H[1][0] == 6 && H[2][0] == 5 &&
          H[2][1] == 3 && H[2][2] == 0x1a10 && calls == 5);
    RESET;
    ret = 0x1a00;
    CHECK(RCopyHandleData(&G, 6, 6, call, call, call, call, call) == 0 && r32(0x1a00) == 0);
    RESET;
    CHECK(RCopyHandleData(&G, 6, 0, call, call, call, call, call) == 0x2937);
    w16(o + 0xb4e, 1);
    w32(0x1b00, 0x1b10);
    w16(0x1b10 + 0x84, 1);
    w32(o + 0xb58, 0x44);
    w32(o + 0xb60, 0x55);
    w16(o + 0xb54, 7);
    w16(o + 0xb56, 8);
    RESET;
    CHECK(RCommitDrag(&G, o, 3, 0x1b00, 0x1b20, call, call, call, vc) == 1 && H[0][0] == 0x55 && H[0][1] == 9 &&
          H[1][1] == 0x44 && H[2][1] == 7 && H[2][2] == 8 && r16(o + 0xb56) == -1 && r16(o + 0xb54) == -1 &&
          V[0][1] == 0xc4);
    w16(o + 0xb4e, 0);
    RESET;
    CHECK(RCommitDrag(&G, o, 3, 0x1b00, 0x1b20, call, call, call, vc) == 0 && calls == 0);
    w16(o + 0x68, 10);
    w16(o + 0x6a, 3);
    w16(o + 0x22e, 1);
    RESET;
    RClampScroll(&G, o, 4, vc);
    CHECK(r16(o + 0x6c) == 4 && vcalls == 2);
    RESET;
    RClampScroll(&G, o, 9, vc);
    CHECK(r16(o + 0x6c) == 7 && V[0][1] == 0xa4);
    RESET;
    RClampScroll(&G, o, 0, vc);
    CHECK(r16(o + 0x6c) == 0);
    w32(o + 0x4c, 0x1c00);
    w32(o + 0x50, 0x1d00);
    w16(0x1e00 + 4, 10);
    w16(0x1e00 + 6, 20);
    w32(0x1e04, 0x00140010);
    RESET;
    ret = 0x1e00;
    CHECK(RMoveToPoint(&G, o, (25u << 16) | 13u, call, call, call) == 0x00140010 && H[1][1] == 0xfffffffd &&
          H[1][2] == 5 && H[2][0] == 0x1d00 && H[2][1] == 0x1c00 && calls == 3);
    RESET;
    ret = 0x1e00;
    CHECK(RMoveToPoint(&G, o, (20u << 16) | 16u, call, call, call) == 0x00140010 && calls == 1);
    w32(o + 0x198, 0x1f00);
    w32(0x1fa0, 0x11);
    w32(0x1fa4, 0x22);
    w16(o + 0x196, 5);
    w16(o + 0x1b6, 0);
    w16(o + 0x1ba, 30);
    w32(0x2000, 0x2010);
    w16(0x2010 + 0x54, 8);
    RESET;
    RComputeGridPosition(&G, o, 7, 0x2000, vc);
    CHECK(V[0][1] == 0x78 && V[0][2] == 0x1f00 && V[0][3] == o + 0x1ac && V[0][4] == 7 && r16(o + 0x1b4) == 0x11 &&
          r32(o + 0x1b8) == 0x22 && r16(o + 0x1b6) == 5 && r16(o + 0x1c4) == 1 && r16(o + 0x1ba) == 0);
    w16(0x1fa2, 0);
    w16(o + 0x1be, 5);
    w16(o + 0x1b6, 5);
    w16(0x1fa6, 20);
    w16(0x2010 + 0x54, 8);
    w16(o + 0x1c2, 5);
    w16(o + 0x1ba, 5);
    RESET;
    CHECK(RScrollIfAtEdge(&G, o, 0x2000, vc) == 1 && vcalls == 2 && V[0][2] == 0 && V[1][2] == 1);
    w16(o + 0x1be, 9);
    w16(o + 0x1c2, 9);
    RESET;
    CHECK(RScrollIfAtEdge(&G, o, 0x2000, vc) == 0 && vcalls == 0);
    w32(o + 4, 1);
    w32(o + 8, 2);
    w16(o + 0x14, 3);
    w32(o + 0x70, 4);
    w32(o + 0x74, 5);
    w32(o + 0x78, 6);
    w32(o + 0x7c, 0x2100);
    w32(o + 0x80, 0x2110);
    RESET;
    RResetTransferState(&G, o, call, call);
    CHECK(r32(o + 4) == 0 && r32(o + 0x78) == 0 && r16(o + 0x14) == 0 && r32(o + 0x80) == 0x2100 && calls == 4 &&
          H[0][0] == 1 && H[1][0] == 4 && H[2][0] == 0x2100 && H[3][0] == 0x2108);
    w16(o + 0x14, 0);
    w16(o + 0x12, 7);
    w16(o + 0x3a, 0);
    w16(o + 0x38, 5);
    RESET;
    CHECK(RSetPendingState(&G, o, 9, 0, vc) == 7 && r16(o + 0x38) == 0 && r16(o + 0x12) == 9);
    RESET;
    RSetPendingState(&G, o, 9, 1, vc);
    CHECK(r16(o + 0x38) == 1);
    w16(o + 0x14, 1);
    RESET;
    vret = 6;
    CHECK(RSetPendingState(&G, o, 9, 1, vc) == 6 && V[0][1] == 0x30);
    w32(o + 0x58, 5);
    RESET;
    ret = 0;
    RSwapRetained96(&G, o, 5, call, call, call, call);
    CHECK(calls == 0);
    RESET;
    RSwapRetained96(&G, o, 6, call, call, call, call);
    CHECK(r32(o + 0x58) == 6 && calls == 4 && H[0][0] == 5 && H[2][0] == 5);
    w32(o + 0x58, 5);
    RESET;
    ret = 1;
    RSwapRetained96(&G, o, 0, call, call, call, call);
    CHECK(calls == 2 && r32(o + 0x58) == 0);
    w32(0x2200 + 4, 1);
    w32(0x2200 + 8, 2);
    w16(0x2200 + 0xc, 3);
    w16(0x2200 + 0x10, 4);
    w32(0x2200 + 0x40, 0x2300);
    w32(0x2200 + 0x44, 9);
    RESET;
    ret = 0x77;
    CHECK(RCopyRecordWithHandle(&G, 0x2400, 0x2200, call, call) == 0x2400 && r32(0x2400 + 0x2c) == 0x77 &&
          r16(0x2400 + 0x10) == 5 && H[1][0] == 0x2440 && H[1][1] == 0x2300 && r32(0x2400 + 0x3c) == 0 &&
          r32(0x2444) == 9);
    RESET;
    RInitGlobalObjects(call);
    CHECK(calls == 18 && H[0][0] == 0x37a0a0 && H[17][0] == 0x37a520);
    RESET;
    RReleaseGlobalObjects(vc);
    CHECK(vcalls == 19 && V[18][0] == 0x37a3a0 && V[0][1] == 0xc);
    w32(o + 0x54, 0x2500);
    w32(0x2500 + 0x98, 0x2600);
    w32(0x2500 + 0x78, 0x66);
    w32(0x2500 + 0xb8 + 0x98, 0x2700);
    w32(0x2500 + 0xb8 + 0x78, 0x67);
    RESET;
    ret = 0;
    vret = 0;
    {
        uint32_t cnt = 0;
        (void)cnt;
    }
    RESET;
    vret = 0;
    ret = 4;
    CHECK(RInstallRowHandlers(&G, o, 1, 0x99, call, call, call, vc) == 4 && calls == 3 && H[1][0] == 0x2500 &&
          H[1][3] == 0x99 && H[2][1] == o && r32(0x2600 + 0x184) == 0x66);
    for (uint32_t k = 0; k < 5; k++)
        w32(0x2800 + k * 4, 70 + k);
    RESET;
    RBeginTrack(&G, o, (9u << 16) | 8u, 1, 0x2800, call);
    CHECK(r16(o + 0x5d2) == 9 && r16(o + 0x5d0) == 8 && r16(o + 0x58) == 1 && r32(o + 0x44) == 70 &&
          r32(o + 0x54) == 74 && r16(o + 0x22) == 9 && r16(o + 0x20) == 8 && r32(o + 0xe8) == 0 && H[0][3] == 0x2800);
    w16(o + 0x18, 0);
    w16(o + 0x1a, 1);
    w32(o + 0x14, 0x2900);
    w32(0x290c, 0);
    w16(0x2900 + 0x18, 0);
    RESET;
    ret = 0;
    CHECK(RRefreshTree(&G, o, 0, call, call, call) == 0 && calls == 4 && H[1][0] == o);
    RESET;
    ret = 1;
    RRefreshTree(&G, o, 1, call, call, call);
    CHECK(calls == 4 && H[2][0] == 0x2900);
    w32(0x2a00, 0x2a10);
    w32(0x2a04, 0x2a14);
    RESET;
    nrets = 0;
    ret = 0;
    CHECK(RLoadResource(&G, 0x2a00, 1, 2, call, call, call, call, call) == 0 && calls == 2);
    RESET;
    nrets = 5;
    rets[0] = 0;
    rets[1] = 1;
    rets[2] = 3;
    rets[3] = 0;
    rets[4] = 0x88;
    CHECK(RLoadResource(&G, 0x2a00, 1, 2, call, call, call, call, call) == 0x88 && calls == 5);
    RESET;
    nrets = 5;
    rets[0] = 0;
    rets[1] = 1;
    rets[2] = 3;
    rets[3] = 5;
    rets[4] = 0;
    CHECK(RLoadResource(&G, 0x2a00, 1, 2, call, call, call, call, call) == 0 && calls == 5 && H[4][0] == 0x2a00);
    w32(0x2b00, 0x2c00);
    w32(0x2c00 + 8, 0x2d00);
    w32(0x2b00 + 0x1c, 0x2e00);
    w32(0x2e00, 0x2f00);
    w32(0x2e04, 0x2f04);
    w32(0x2f00, 5);
    w32(0x2f90, 5);
    RESET;
    ret = 4;
    w32(0x3000, 100);
    CHECK(RFindPlaybackRate(&G, 0x2b00, 0x3000, call, call) == 10 && calls == 2);
    RESET;
    ret = 0;
    w32(0x3000, 100);
    CHECK(RFindPlaybackRate(&G, 0x2b00, 0x3000, call, call) == 10);
    w32(0x3100, 0x3110);
    w32(0x3110 + 4, 0);
    w32(0x3100 + 4, 0);
    RESET;
    CHECK(RLazyFactory(&G, 0x3100, 0x3200, call, vc) == 0 && r32(0x3104) == 0 && calls == 0);
    w32(0x3110 + 4, 0x3300);
    w32(0x3110, 0x31f0);
    w32(0x3108, 4);
    w32(0x310c, 5);
    RESET;
    ret = 0x3400;
    CHECK(RLazyFactory(&G, 0x3100, 0x3200, call, vc) == 0x3400 && H[0][0] == 0x3300 && H[0][1] == 0x31f0 &&
          V[0][0] == 0x3200 && V[0][1] == 0 && V[0][2] == 0x3400 && V[0][3] == 4 && V[0][4] == 5);
    RESET;
    CHECK(RLazyFactory(&G, 0x3100, 0x3200, call, vc) == 0x3400 && calls == 0);
    w32(o + 0xd4, 0x3500);
    w32(o + 0xd8, 0x3600);
    w32(o + 0xc4, 9);
    w32(0x3500 + 0xc4, 1);
    w32(0x3600 + 0xc4, 9);
    RESET;
    RSyncTwoChildren(&G, o, vc);
    CHECK(r32(0x35c4) == 9 && vcalls == 1 && V[0][0] == 0x3500 && V[0][1] == 0x28);
    w32(0x3600 + 0xc4, 1);
    RESET;
    RSyncTwoChildren(&G, o, vc);
    CHECK(vcalls == 1 && V[0][0] == 0x3600);
    w32(o, 0x3700);
    w32(0x3700 - 0xc, 0);
    w32(o + 0x24, 2);
    RESET;
    vret = 1;
    RBumpAndLock(&G, o, vc);
    CHECK(r32(o + 0x24) == 3 && vcalls == 3 && V[0][0] == o + 0x7c && V[1][1] == 0x88 && V[2][1] == 0xc);
    RESET;
    vret = 0;
    RBumpAndLock(&G, o, vc);
    CHECK(vcalls == 3 && V[2][1] == 0x80);
    M[o + 0x11d] = 0;
    M[o + 0x11c] = 1;
    w32(o + 0x80, 1);
    w32(o + 0xb0, 2);
    RESET;
    vret = 1;
    ret = 0;
    RRefreshLocked(&G, o, 5, call, call, call, vc);
    CHECK(calls == 3 && H[1][0] == o + 0x84 && H[2][0] == o + 0x28 && V[1][1] == 0xc);
    M[o + 0x11c] = 0;
    RESET;
    vret = 0;
    RRefreshLocked(&G, o, 5, call, call, call, vc);
    CHECK(calls == 1 && vcalls == 1);
    RESET;
    nrets = 3;
    rets[0] = 1;
    rets[1] = 2;
    rets[2] = 0x3800;
    vret = 0;
    RDispatchToFront(&G, 9, 0x3900, call, call, call, vc);
    CHECK(r32(0x3900) == 0x3800 && vcalls == 2 && V[0][1] == 0xd4 && V[1][1] == 0xdc && V[1][2] == 9);
    RESET;
    ret = 0;
    RDispatchToFront(&G, 9, 0x3900, call, call, call, vc);
    CHECK(r32(0x3900) == 0 && vcalls == 0);
    w32(0x3a00 + 4, 0x414f424a);
    RESET;
    ret = 0x3b00;
    vret = 0;
    CHECK(RCheckedObjectCall(&G, 0x3a00, 5, 0x60, call, vc) == 0 && vcalls == 3 && V[1][1] == 0x60 && V[1][2] == 5 &&
          V[2][1] == 0x3c);
    RESET;
    ret = 0x3b00;
    vret = 1;
    RCheckedObjectCall(&G, 0x3a00, 5, 0x60, call, vc);
    CHECK(vcalls == 1);
    RESET;
    ret = 0x3b00;
    CHECK(RCheckedObjectCall(&G, 0, 5, 0x60, call, vc) == 0x29ff && r32(0x3b00) == 0x29ff);
    w32(o + 0x44, 0);
    M[o + 0x6c] = 0;
    w16(0x3c00, 5);
    RESET;
    ret = 6;
    CHECK(RFilterHitResult(&G, o, 9, 0x3c00, call, call) == 6);
    M[o + 0x6c] = 2;
    CHECK(RFilterHitResult(&G, o, 9, 0x3c00, call, call) == 0 &&
          RFilterHitResult(&G, o, (1u << 16) | 9, 0x3c00, call, call) == 6);
    RESET;
    ret = 0;
    CHECK(RFilterHitResult(&G, o, 9, 0x3c00, call, call) == 0 && calls == 1);
    RESET;
    nrets = 3;
    rets[0] = 0x3d00;
    rets[1] = 0x3e00;
    w32(0x3e00, 0);
    RNewRgnHandle(&G, call, call, call, call);
    RESET;
    ret = 0x3f00;
    w32(0x3f00, 0xffffffff);
    RESET;
    ret = 0;
    w32(0x4000, 0);
    CHECK(RNewRgnHandle(&G, call, call, call, call) == 0 && calls == 3);
    w32(0x4100 + 0x10, 0);
    RESET;
    ret = 0x4100;
    w32(0x4100 + 4, 0x4200);
    CHECK(RCombineRects(&G, 5, 0, call, call, call) == 0x2937);
    RESET;
    nrets = 1;
    ret = 0x4100;
    w32(0x4100, 0);
    CHECK(RCombineRects(&G, 0, 6, call, call, call) == 0x2937);
    w16(0x4300 + 0, 0);
    w32(0x4300 + 0, 0);
    w16(0x4000, 0);
    RESET;
    nrets = 0;
    ret = 0x4400;
    w32(0x4400 + 4, 0);
    w32(0x4404, 0x11);
    w32(0x4408, 0x22);
    w16(0x4500, 1);
    w32(0x4600, 7);
    w32(0x4700, 7);
    w32(0x4800, 7);
    w32(0x4900, 7);
    M[0x4a00 + 0xd9] = 0;
    RESET;
    ret = 0x4a00;
    w32(0x4a00 + 0x108, 5);
    CHECK(RResetSelection(&G, 0x4600, 0x4500, 0x4700, 0x4800, call, vc) == 0 && r32(0x4a00 + 0x108) == 0 &&
          r32(0x4a00 + 0x114) == 0 && r16(0x4500) == 0 && r32(0x4700) == 0xffffffffu && r32(0x4800) == 0 &&
          r32(0x4600) == 0 && V[0][1] == 0xc);
    w16(0x4500, 1);
    M[0x4a00 + 0xd9] = 1;
    RESET;
    ret = 0x4a00;
    CHECK(RResetSelection(&G, 0x4600, 0x4500, 0x4700, 0x4800, call, vc) == 0x21 && r32(0x4600) == 0x21 && vcalls == 0);
    w16(0x4500, 0);
    RESET;
    CHECK(RResetSelection(&G, 0x4600, 0x4500, 0x4700, 0x4800, call, vc) == 0 && calls == 0);
    RESET;
    ret = 0;
    RTrackStateChange(&G, o, 0x6f696e6b, call, call, vc);
    CHECK(vcalls == 2 && calls == 1);
    RESET;
    RTrackStateChange(&G, o, 1, call, call, vc);
    CHECK(vcalls == 0);
    w32(o + 0x78, 0);
    w32(o + 0x90, 1);
    w32(o + 0x88, 0x4b00);
    w32(0x4b14, 0x4c);
    RESET;
    vret = 1;
    CHECK(RPopFromEither(&G, o, call, call, vc) == 0x4c && H[0][0] == o + 0x7c && H[0][1] == 0x4b00 && V[1][1] == 0xc);
    w32(o + 0x78, 1);
    w32(o + 0x70, 0x4d00);
    w32(0x4d10, 0x4e);
    RESET;
    vret = 0;
    CHECK(RPopFromEither(&G, o, call, call, vc) == 0x4e && H[0][0] == o + 100);
    RESET;
    CHECK(RDisposeObject(&G, o, 0, vc) == 0x27a7 && r32(o + 0x1c) == 0x27a7);
    RESET;
    vret = 0;
    CHECK(RDisposeObject(&G, o, 0x4f00, vc) == 0 && vcalls == 2 && r32(o + 0x1c) == 0);
    RESET;
    vret = 1;
    CHECK(RDisposeObject(&G, o, 0x4f00, vc) == 0x27a8);
    w32(0x5000, 0x5010);
    w32(0x5004, 0x5018);
    w32(0x5010, 0x5100);
    w32(0x5014, 0x5110);
    M[0x5104] = 0x20;
    M[0x5114] = 0x20;
    RESET;
    vret = 1;
    RFirstHandler20(&G, 0x5000, -1, 2, 7, vc);
    CHECK(vcalls == 1 && V[0][0] == 0x5100 && V[0][1] == 0x2c && V[0][2] == 0xffffffff);
    RESET;
    vret = 0;
    RFirstHandler20(&G, 0x5000, 1, 2, 7, vc);
    CHECK(vcalls == 2);
    w32(o + 0x74, 0x5200);
    w16(o + 0x54, 1);
    w32(0x5204, 0x5300);
    w32(0x5304, 0x5400);
    w32(o + 0x58, 0x5500);
    RESET;
    nrets = 5;
    rets[0] = 0x5600;
    rets[1] = 0x5700;
    rets[2] = 0x5800;
    rets[3] = 0x1234;
    rets[4] = 0;
    RSyncFromList(&G, o, 0x88, call, call, call, call, call, call);
    w32(0x5700 + 8, 0x5900);
    RESET;
    nrets = 6;
    rets[0] = 0x5700;
    rets[1] = 0x5a00;
    rets[2] = 0x5b00;
    rets[3] = 0;
    rets[4] = 0x12345678;
    rets[5] = 0;
    RSyncFromList(&G, o, 0x88, call, call, call, call, call, call);
    RESET;
    ret = 0;
    RSyncFromList(&G, o, 0x88, call, call, call, call, call, call);
    CHECK(calls == 1);
    w32(o + 0x58, 0x5c00);
    w16(o + 0x60, 2);
    RESET;
    ret = 0x5d00;
    CHECK(RBuildRows(&G, o, 3, 1, call, call, call) == 0 && r32(o + 0x5c) == 0x5d00 && H[0][3] == 3 &&
          H[0][4] == 0xc08000 && calls == 4 && H[2][0] == 0x5d00 + 0xb8 && H[3][0] == 1);
    RESET;
    ret = 0;
    RBuildRows(&G, o, 3, 0, call, call, call);
    CHECK(calls == 1);
    CHECK(RCommitDocument(0, call, call, call, call, call, call) == 1);
    RESET;
    nrets = 0;
    ret = 0;
    CHECK(RCommitDocument(0x5e00, call, call, call, call, call, call) == 1 && calls == 1);
    RESET;
    nrets = 6;
    rets[0] = 1;
    rets[1] = 0;
    rets[2] = 0;
    rets[3] = 0x44;
    rets[4] = 0;
    rets[5] = 0;
    CHECK(RCommitDocument(0x5e00, call, call, call, call, call, call) == 0 && calls == 6 && H[4][0] == 0x44 &&
          H[4][1] == 0x5e04 && H[5][0] == 0x5e00);
    RESET;
    nrets = 3;
    rets[0] = 1;
    rets[1] = 0;
    rets[2] = 9;
    CHECK(RCommitDocument(0x5e00, call, call, call, call, call, call) == 9);
    w32(o + 0xd0, 0x5f00);
    w32(o + 0xac, 0x6000);
    RESET;
    vret = 3;
    ret = 0x6100;
    RRebuildCurrentPage(&G, o, 2, call, vc);
    CHECK(V[0][0] == 0x5f00 && V[0][1] == 4 && r32(o + 0xd0) == 0x6100 && H[0][1] == 2 && V[2][1] == 0x38);
    RESET;
    vret = 3;
    RRebuildCurrentPage(&G, o, 1, call, vc);
    CHECK(H[0][1] == 2);
    w16(o + 0x15c, 2);
    RESET;
    RPickLayoutByDepth(&G, o, 1, 2, 3, call, vc);
    CHECK(r16(o + 0x1e2) == 0xc80 && r16(o + 0x1e4) == 8 && r16(o + 0x1e6) == 0 && V[0][1] == 0x98);
    w16(o + 0x15c, 4);
    RPickLayoutByDepth(&G, o, 1, 2, 3, call, vc);
    CHECK(r16(o + 0x1e2) == 0xc88 && r16(o + 0x1e4) == 0x10);
    w16(o + 0x15c, 9);
    RPickLayoutByDepth(&G, o, 1, 2, 3, call, vc);
    CHECK(r16(o + 0x1e2) == 0xc98);
    w32(0x6200 + 0xa0, 0x11);
    w32(0x6200 + 0xa4, 0x22);
    w16(0x6200 + 0xa0, 3);
    w16(0x6200 + 0xa2, 4);
    RESET;
    vret = 0;
    ret = 1;
    RTrackPointer(&G, o, 0x6200, 7, call, call, call, vc);
    RESET;
    vret = 1;
    RTrackPointer(&G, o, 0x6200, 7, call, call, call, vc);
    CHECK(calls == 0);
    w32(0x6300 + 6 - 6, 0);
    RESET;
    ret = 0;
    CHECK(RIsSignatureAt(&G, 0, call, call, call) == 0 && RIsSignatureAt(&G, 5, call, call, call) == 0);
    M[0x6400 + 6] = 0x80;
    w32(0x6410, 0x504d4274);
    RESET;
    nrets = 3;
    rets[0] = 0x6400;
    rets[1] = 0x10;
    rets[2] = 0x20;
    CHECK(RIsSignatureAt(&G, 5, call, call, call) == 1);
    w32(0x6410, 1);
    RESET;
    nrets = 3;
    rets[0] = 0x6400;
    rets[1] = 0x10;
    rets[2] = 0x20;
    CHECK(RIsSignatureAt(&G, 5, call, call, call) == 0);
    w32(0x6500, 0x6510);
    w32(0x6510 + 0x3c, 0x6520);
    w16(0x6520 + 0x38, -5);
    w32(0x6520 + 0x14, 0x6530);
    w16(0x6530 + 0x38, 3);
    w32(0x6530 + 0x14, 0);
    CHECK(RMaxIdPlusOne(&G, 0x6500) == 6);
    w32(0x6510 + 0x3c, 0);
    CHECK(RMaxIdPlusOne(&G, 0x6500) == 1);
    w32(0x6500, 0);
    CHECK(RMaxIdPlusOne(&G, 0x6500) == 1);
    w32(0x6600 + 0x10, 0);
    w32(0x6600 + 0x14, 0);
    w16(0x6600 + 0x38, 4);
    w32(0x6700 + 0x10, 0x6800);
    w32(0x6900, 0x6910);
    RESET;
    ret = 0x6700;
    w32(0x6910 + 0x44, 0);
    RLinkAfterHead(&G, 0x6600, 0x6900, call, call, call);
    CHECK(r32(0x6614) == 0x6700 && r32(0x6610) == 0x6800 && r32(0x6800 + 0x14) == 0x6600 && r32(0x6710) == 0x6600 &&
          calls == 2);
    w32(0x6600 + 0x10, 1);
    RESET;
    ret = 0x6700;
    RLinkAfterHead(&G, 0x6600, 0x6900, call, call, call);
    CHECK(calls == 3 && H[1][0] == 4);
    w32(0x6a00 + 0x10, 0x6b00);
    w32(0x6a00 + 0x14, 0x6b18);
    w32(0x6a00 + 0x1c, 0x6c00);
    w32(0x6a00 + 0x20, 0x6c0c);
    w32(0x6a04, 0x6d00);
    RESET;
    RResetTwoVectors(&G, 0x6a00, call, call, vc);
    CHECK(calls == 3 && H[1][0] == 0x6b0c && H[2][0] == 0x6c00 && r32(0x6a14) == 0x6b00 && r32(0x6a20) == 0x6c00 &&
          V[0][0] == 0x6d00 && V[0][1] == 0x18);
    w32(0x6e00 + 8, 5);
    RESET;
    RReplaceBuffer(&G, 0x6e00, 5, call, call, call, call);
    CHECK(calls == 0);
    RESET;
    ret = 0x6f00;
    RReplaceBuffer(&G, 0x6e00, 6, call, call, call, call);
    CHECK(r32(0x6e08) == 0x6f00 && calls == 4 && H[0][0] == 5 && H[3][1] == 6 && H[3][2] == 0x6e0c);
    RESET;
    RReplaceBuffer(&G, 0x6e00, 0, call, call, call, call);
    CHECK(r32(0x6e08) == 0 && calls == 2);
    w32(0x7000, 0x7010);
    w32(0x7004, 0x7018);
    w32(0x7014, 0x7100);
    w32(0x7010, 0x7200);
    w16(0x7300, 1);
    RESET;
    vret = 0;
    RFindBusyObject(&G, 0x7300, 0x7000, 0x7004, vc);
    w32(0x7000, 0x7008);
    w32(0x7004, 0x7010);
    w32(0x700c, 0x7400);
    RESET;
    vret = 1;
    RFindBusyObject(&G, 0x7300, 0x7000, 0x7004, vc);
    w16(0x7300, 0);
    RESET;
    RFindBusyObject(&G, 0x7300, 0x7000, 0x7004, vc);
    CHECK(vcalls == 0);
    RESET;
    ret = 6;
    CHECK(RGuardedLocked(&G, o, 5, 1, 2, call, call, call, call, vc) == 6 && calls == 1);
    RESET;
    vret = 1;
    ret = 0;
    CHECK(RGuardedLocked(&G, o, 0xfa01, 1, 2, call, call, call, call, vc) == 0 && calls == 3 && V[1][1] == 0xc);
    RESET;
    vret = 0;
    ret = 7;
    CHECK(RGuardedLocked(&G, o, 0, 1, 2, call, call, call, call, vc) == 7 && calls == 2);
    RESET;
    vret = 1;
    ret = 0;
    CHECK(RLockedTransfer(&G, o, 1, 2, 3, call, call, call, call, call, vc) == 0 && calls == 5 && H[2][0] == 0 &&
          H[2][1] == 1 && H[2][2] == 2 && H[2][4] == 3 && H[3][0] == 0x5c && H[4][0] == 0x5c && V[1][1] == 0xc);
    RESET;
    vret = 0;
    ret = 3;
    CHECK(RLockedTransfer(&G, o, 1, 2, 3, call, call, call, call, call, vc) == 3 && calls == 4 && vcalls == 1);
    if (fails == 0) printf("rleaf96 ok\n");
    return fails != 0;
}
