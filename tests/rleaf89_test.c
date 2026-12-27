#include "../src/Engine/RLeaf89.h"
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
        H[calls][6] = g;
        H[calls][7] = h;
    }
    calls++;
    return nrets ? rets[(calls - 1) % nrets] : ret;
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
        nrets = 0;                                                                                                     \
    } while (0)
int main(void)
{
    uint32_t o = 0x1000, vb = 0x5000;
    w32(vb, 0x6010);
    w32(0x6010 - 0xc, 0x40);
    RESET;
    ret = 9;
    RRunSlot78Then(&G, vb, vc, call, call, call);
    CHECK(V[0][0] == vb && V[0][1] == 0x78 && H[0][1] == 0x40000000 && H[0][2] == vb + 0x40 + 100 && H[1][0] == vb &&
          H[1][1] == 9 && calls == 3);
    RESET;
    RCtorAutoPool(&G, o, 0x66, call, call, call);
    CHECK(H[1][0] == o + 0x18 && r32(o + 0x30) == 0 && M[o + 0x34] == 1 && H[2][0] == o + 0x4c && H[2][1] == 0x66 &&
          calls == 4);
    RESET;
    ret = 0x77;
    RCtorRegisterSelf(&G, o, call, call);
    CHECK(r32(o) == 0x35d968 && r32(o + 4) == 0x77 && H[1][0] == 0x77 && H[1][1] == o);
    w32(0x2000, 0x33);
    RESET;
    RCtorWithGlobalWord(&G, o, 5, 0x2000, 0x100, 0x200, call, call);
    CHECK(r32(o) == 0x208 && r32(o + 4) == 0x33 && r32(o + 8) == 5 && H[1][1] == 5 + 0x6c && H[1][2] == 0x33);
    w8(o + 0x24, 0);
    w32(0x2100, 1);
    w32(0x2104, 2);
    RESET;
    RInitUnlessLocked(&G, o, 7, 8, 0x2100, 0x2104, call);
    CHECK(H[0][1] == 7 && r32(o + 0x58) == 8 && r32(o + 0x5c) == 1 && r32(o + 0x60) == 2);
    w8(o + 0x24, 1);
    RESET;
    RInitUnlessLocked(&G, o, 7, 8, 0x2100, 0x2104, call);
    CHECK(calls == 0);
    w32(o, 0x2200);
    w8(o + 4, 1);
    RESET;
    RSlotOfHeldIfEnabled(&G, o, 0xc, vc);
    CHECK(V[0][0] == 0x2200 && V[0][1] == 0xc);
    w8(o + 4, 0);
    RESET;
    RSlotOfHeldIfEnabled(&G, o, 0xc, vc);
    CHECK(vcalls == 0);
    RESET;
    RDtorWindowB(&G, o, call, call, call);
    CHECK(r32(o) == 0x35cfac && r32(o + 0x24) == 0x35d008 && r32(o + 0x20) == 0x35cfd0 && H[0][1] == 0x35cf7c &&
          H[1][1] == 0x35cf74 && calls == 3);
    RESET;
    ret = 0;
    RSlot10IfNotHandled(o, 1, call, vc);
    CHECK(V[0][0] == o + 100 && V[0][3] == 0x3fd00000);
    RESET;
    ret = 1;
    RSlot10IfNotHandled(o, 1, call, vc);
    CHECK(vcalls == 0);
    RESET;
    ret = 0x10005;
    CHECK(RSlot1cThenShort(o, 0x2300, vc, call, call) == 5 && V[0][2] == 0x2300 && V[0][3] == o && H[1][0] == 0x2300);
    RESET;
    w16(o + 0x54, 3);
    RSetThenResetFlags(&G, o, -1, call, vc);
    CHECK(r16(o + 0x58) == 1 && r16(o + 0x56) == 0 && H[0][1] == 0xffff && V[0][1] == 0x140);
    RESET;
    ret = 4;
    RSlot1cThenChain(&G, vb, vc, call, call, call);
    CHECK(H[0][0] == vb + 0x40 && H[0][1] == 4 && H[1][0] == 4 && calls == 3);
    RESET;
    w32(o + 100, 5);
    w32(o + 0x90, 1);
    w32(o + 0x94, 6);
    RDtorWithCallback(&G, o, call, call, call);
    CHECK(H[1][0] == 5 && r32(o + 100) == 0 && H[2][0] == o + 0x90 && H[2][1] == 0x3bf && H[2][2] == 6);
    w32(o + 0x90, 0);
    RESET;
    RDtorWithCallback(&G, o, call, call, call);
    CHECK(calls == 2);
    RESET;
    ret = 3;
    CHECK(RCallIfNonZero(1, call) == 3 && RCallIfNonZero(0, call) == 0);
    w16(0x2400 + 0x16, 1);
    w16(0x2400 + 0x12, 0);
    RESET;
    ret = 0x2400;
    CHECK(RDefaultTenThousand(&G, call) == 0 && calls == 2);
    w16(0x2400 + 0x12, 1);
    CHECK(RDefaultTenThousand(&G, call) == 10000);
    w16(0x2400 + 0x16, 0);
    RESET;
    ret = 0x2400;
    CHECK(RDefaultTenThousand(&G, call) == 10000 && calls == 1);
    w32(o + 8, 0);
    CHECK(RWordOrDefault(&G, o, 0x44) == 0x44);
    w32(o + 8, 9);
    CHECK(RWordOrDefault(&G, o, 0x44) == 9);
    RESET;
    ret = 0x2500;
    w32(0x2500, 0x2600);
    CHECK(RStoreThenRelease(&G, 0x77, call, vc) == 0 && r32(0x2500) == 0x77 && V[0][0] == 0x77 && V[0][1] == 8);
    w16(0x2700, 3);
    w16(0x2702, 5);
    w32(o + 0x24, 0x88);
    RESET;
    RSelectEach(&G, o, 2, 0x2700, call);
    CHECK(calls == 2 && H[0][0] == 1 && H[0][1] == 2 && H[1][1] == 4 && H[1][2] == 0x88);
    w32(0x2800, 0x4);
    RESET;
    ret = 0;
    w32(o + 4, 0x55);
    CHECK(RSignExtendField(&G, o, 3, 0x2800, call) == 0x55 && r32(0x2800) == 0xfffffffcu);
    w32(0x2800, 0x3);
    RSignExtendField(&G, o, 3, 0x2800, call);
    CHECK(r32(0x2800) == 3);
    w32(o + 0x7c, 0x2900);
    w32(0x2900 + 8, 0x2a00);
    w32(0x2a00 + 8, 0);
    RESET;
    RForEachNode89(&G, o, call, call);
    CHECK(H[0][0] == 0x2900 && H[1][0] == 0x2a00 && calls == 3);
    w32(o + 8, 0x2b00);
    RESET;
    ret = 0;
    CHECK(RInitLinkOwner(&G, o, 1, 2, call) == 0 && r32(0x2b00 + 0x48) == o);
    RESET;
    RDtorWindowC(&G, o, call, call, call);
    CHECK(r32(o + 0x11c) == 0x364684 && H[0][0] == o + 0x10c && H[1][1] == 0x36449c);
    RESET;
    RDtorWindowD(&G, o, call, call, call);
    CHECK(r32(o + 0x150) == 0x364ec4 && H[0][0] == o + 0x12c && H[1][1] == 0x364ce4);
    RESET;
    RCtorWindowE(&G, o, call, call);
    CHECK(r32(o + 0x120) == 0x360b84 && r32(o + 0x108) == 0x360b20 && H[0][1] == 0x360da4);
    RESET;
    RDtorWindowE(&G, o, 7, call, call);
    CHECK(H[0][0] == o + 0x150 && H[1][2] == 7 && r32(o + 0x150) == 0x360c8c);
    RESET;
    RDtorTripleVptr(&G, o, 0x100, 1, 2, 3, call, call);
    CHECK(r32(o) == 1 && r32(o + 4) == 2 && r32(o + 0xc) == 3 && H[0][0] == o + 4 && H[1][0] == o + 0xc);
    w32(0x2c00, 0x99);
    RESET;
    ret = 0x3000;
    CHECK(RNewNodeWord(&G, 1, 0x2c00, call) == 0x3000 && r32(0x3010) == 0x99);
    RESET;
    ret = (uint32_t)-0x10;
    CHECK(RNewNodeWord(&G, 1, 0x2c00, call) == -0x10);
    w16(0x2d00, 7);
    w32(0x2d00 + 4, 1);
    RESET;
    ret = 0x3100;
    CHECK(RNewNodeShortPair(&G, 1, 0x2d00, call, call) == 0x3100 && r16(0x3110) == 7 && H[1][0] == 0x3114 &&
          H[1][1] == 0x2d04);
    RESET;
    RCtorFlagsBlock(&G, o, 1, -2, call);
    CHECK(H[0][2] == 0xfffffffeu && r32(o) == 0x346388 && r32(o + 0xf0) == 0x346468 && r32(o + 0x1f8) == 0);
    w32(o + 0x22c, 0x3200);
    w32(0x3200 + 4, 1);
    RESET;
    RCallIfSlotSet(&G, o, 1, call);
    CHECK(calls == 1 && H[0][3] == 8);
    w32(0x3204, 0);
    RESET;
    RCallIfSlotSet(&G, o, 1, call);
    CHECK(calls == 0);
    w32(o + 0x22c, 0x3300);
    w32(o + 0x230, 0x3300 + 12);
    RESET;
    RRefillList(&G, o, 7, 1, call, call, vc);
    CHECK(H[1][0] == o + 0x22c && H[1][1] == 7);
    CHECK(r16(o + 0x68) == 3 && r16(o + 0x238) == 0 && V[1][1] == 0x6c && V[1][2] == 7);
    RESET;
    RRefillList(&G, o, 7, 0, call, call, vc);
    CHECK(H[1][0] == o);
    w32(o + 0x1f8, 0x3400);
    w16(o + 0x226, 5);
    w16(o + 0x224, 6);
    RESET;
    RResetPair89(&G, o, call, call, call);
    CHECK(H[0][0] == 0x3400 + 0xb8 && H[0][2] == 5 && H[1][2] == 6 && calls == 6 && r16(o + 0x22e) == 0);
    w32(o + 0x98, 0x3500);
    RESET;
    RForwardThenSlot20(&G, o, 4, call, vc);
    CHECK(H[0][0] == o + 0x34 && V[0][0] == 0x3600 && V[0][1] == 0x20);
    w32(o + 0x98, 0);
    RESET;
    RForwardThenSlot20(&G, o, 4, call, vc);
    CHECK(vcalls == 0);
    w32(o + 0x230, 0x3700);
    RESET;
    RSendThreeValues(&G, o, 1, 2, 3, 0x88, call, vc);
    CHECK(vcalls == 4 && V[0][2] == 0xca0001 && V[1][2] == 0xcb0001 && V[2][3] == 3 && V[3][0] == 0x3700 &&
          V[3][1] == 0x10);
    w32(0x3800 + 8, 1);
    w32(o + 0x224, 0x11);
    w32(o + 0x21c, 0x22);
    RESET;
    RNotifyOnOne(&G, o, 0x3800, 0x3900, vc);
    CHECK(r32(0x3900) == 0x11 && V[0][0] == o + 0x14 && V[0][1] == 8 && V[0][2] == 0x22 && V[0][3] == 0x3900 &&
          V[0][4] == o);
    w32(0x3800 + 8, 2);
    RESET;
    RNotifyOnOne(&G, o, 0x3800, 0x3900, vc);
    CHECK(vcalls == 0);
    w32(o + 0x88, 0x3a00);
    RESET;
    RSlotOfInnerOrCall(&G, o, vc, call);
    CHECK(V[0][0] == 0x3a34 && V[0][1] == 0xc && calls == 0);
    w32(o + 0x88, 0);
    RSlotOfInnerOrCall(&G, o, vc, call);
    CHECK(calls == 1);
    RESET;
    ret = 5;
    RForwardIfApp(1, -1, 2, call, call, call);
    CHECK(calls == 3 && H[2][1] == 5 && H[2][2] == 1 && H[2][3] == 0xffff);
    RESET;
    ret = 0;
    RForwardIfApp(1, -1, 2, call, call, call);
    CHECK(calls == 1);
    RESET;
    RReleaseThird(0, vc);
    CHECK(vcalls == 0);
    RReleaseThird(4, vc);
    CHECK(V[0][1] == 8);
    w32(o + 0x58, 0x3b00);
    w32(o + 0x94, 0x3c00);
    w32(0x3c00 + 0x98, 0x3d00);
    RESET;
    RSetupPageA(&G, o, call, call);
    CHECK(H[0][0] == 0x467a && H[1][0] == 0x3b00 && H[1][1] == 2 && H[3][3] == 1 && r16(0x3d00 + 0xca) == 0x29 &&
          r16(0x3d00 + 0xdc) == 0x29 && r16(o + 0x3dc) == 0x58);
    w32(o + 0x54, 0x3e00);
    RESET;
    RSetupPageB(&G, o, call, call, call);
    CHECK(H[0][0] == 0x47b4 && H[2][3] == 1 && H[3][3] == 0 && H[4][0] == 0x3e00 + 0x7e8 && r16(0x3d00 + 0xca) == 0xd8);
    RESET;
    ret = 6;
    RFillFromApp(o, 1, 0x3f00, call, call, call, call);
    CHECK(H[1][0] == 0x3f00 && H[1][1] == 6 && H[1][2] == 2 && H[2][1] == o + 0x97e && calls == 4);
    w16(o + 0xc0, 1);
    w16(o + 1 * 2 + 0xc4, 0x1234);
    w32(o + 0xac, 0x4000);
    RESET;
    RSelectIndexedItem(&G, o, 9, vc);
    CHECK(r16(o + 0xc8) == 9 && V[0][1] == 0x88 && V[1][0] == 0x4000 && V[1][2] == 0x1234 && V[2][1] == 0x3c &&
          V[2][3] == 1);
    w16(o + 0xee, 3);
    w16(o + 0xf0, 4);
    RESET;
    ret = 0x10001;
    CHECK(RMatchPairThenForward(&G, o, 0x00040003, 5, 0xee, 0xf0, vc, call) == 1 && V[0][1] == 0x4c && V[0][4] == 5);
    RESET;
    RMatchPairThenForward(&G, o, 0x00050003, 5, 0xee, 0xf0, vc, call);
    CHECK(vcalls == 0 && calls == 1);
    RESET;
    ret = 0x77;
    RPushTwoLookups(&G, o, 0x4100, 0x4104, call, call);
    CHECK(r32(0x4100) == 0x77 && r32(0x4104) == 0x77 && H[0][0] == 0xe10 && H[2][0] == 0xe11 && H[3][1] == 0x4104);
    w32(o + 4, 0);
    RESET;
    ret = 1;
    CHECK(RReallocBuffer(&G, o, 0x44, call, call) == 0x378 && calls == 1 && r32(o + 4) == 1);
    w32(o + 4, 1);
    RESET;
    ret = 0;
    CHECK(RReallocBuffer(&G, o, 0x44, call, call) == 0x37a && calls == 2);
    w32(0x4200, 5);
    w32(0x4204, 6);
    RESET;
    ret = 0x4200;
    CHECK(RSlotCcThenForward(&G, o, 1, 2, vc, call, call, call) == 0x4200 && V[0][1] == 0xcc && H[1][0] == 5 &&
          H[1][1] == 6 && H[2][1] == 1);
    w32(o + 4, 0x55);
    RESET;
    RDtorFreeMemberThen(&G, o, call, call);
    CHECK(H[0][0] == 0x55 && r32(o + 4) == 0 && r32(o) == 0x355b68 && calls == 2);
    RESET;
    ret = 0x9;
    CHECK(RGuardedForward(1, 2, 0x4300, 0x4400, call, call, call, call) == 9 && H[0][0] == 0x4300 &&
          H[1][0] == 0x4400 && H[2][1] == 2 && H[3][0] == 0x4300);
    w32(o + 4, 0x4500);
    w16(o + 8, -1);
    w32(o, 0x4600);
    RESET;
    RBuildAndApply(&G, o, 0x4700, call, call, call);
    CHECK(H[0][1] == 0x4500 && H[0][2] == 0xffff && H[1][0] == 0x4600 && calls == 3);
    w32(o + 4, 0);
    RESET;
    RBuildAndApply(&G, o, 0x4700, call, call, call);
    CHECK(calls == 0);
    w32(0x4800, 0x4900);
    RESET;
    RShutdownGlobalObject(&G, 0x4800, vc);
    CHECK(vcalls == 2 && V[0][1] == 0x14 && V[1][1] == 4 && r32(0x4800) == 0);
    RESET;
    RShutdownGlobalObject(&G, 0x4800, vc);
    CHECK(vcalls == 0);
    RESET;
    ret = 0x4a00;
    CHECK(RRegisterAndShow(&G, o, 1, call, call, vc) == 1 && V[0][0] == o + 0x14 && V[0][2] == 0x37 &&
          H[1][0] == 0x4a00 + 0x7c && r16(o + 0x20) == 0 && V[1][1] == 0x18 && V[1][2] == 1);
    w16(0x4b00, 2);
    w16(0x4b04, 9);
    w32(o + 0x168, 0x4c00);
    RESET;
    RRecordSelection(&G, o, 3, 0x4b00, 0x4b04, call, vc);
    CHECK(r16(o + 0x3d4) == 2 && r16(o + 0x3d6 + 4) == 9 && V[0][0] == 0x4c00 && V[0][1] == 0x30 && V[0][2] == 9);
    RESET;
    RBuildThenSlot10(o, 1, 2, 3, 0x4d00, call, vc, call);
    CHECK(H[0][0] == 0x4d00 && V[0][2] == 0x4d00 && H[1][0] == 0x4d00);
    RESET;
    ret = 0;
    CHECK(RAdoptAndStart(&G, o, 1, call, vc) == 0 && vcalls == 0);
    RESET;
    ret = 0x4e00;
    CHECK(RAdoptAndStart(&G, o, 1, call, vc) == 1 && r32(o + 0x10) == 0x4e00 && V[0][0] == 0x4e00 && V[0][1] == 0x24);
    w32(0x3710b8, 5);
    RESET;
    RShutdownSharedBuffer(&G, 1, call, call, call);
    CHECK(r32(0x3710bc) == 0 && r32(0x3710b8) == 0 && calls == 3 && H[2][3] == 0x21);
    RESET;
    RShutdownSharedBuffer(&G, 1, call, call, call);
    CHECK(calls == 1);
    RESET;
    ret = 6;
    CHECK(RClearAppFlagThen(&G, 0x4f00, call, call) == 1 && r16(0x4f00 + 0x124) == 0 && H[1][0] == 6);
    w32(o + 0xf4, 1);
    RESET;
    ret = 5;
    RRefreshIfStale(&G, o, 2, call, call, call);
    CHECK(calls == 3);
    w32(o + 0xf4, 9);
    RESET;
    ret = 5;
    RRefreshIfStale(&G, o, 2, call, call, call);
    CHECK(calls == 2);
    RESET;
    ret = 0;
    CHECK(RInitThenSlots(o, 1, call, vc) == 0 && V[1][1] == 0x48 && V[1][2] == 0x49d6);
    RESET;
    ret = 3;
    CHECK(RInitThenSlots(o, 1, call, vc) == 3 && vcalls == 0);
    RESET;
    ret = 0x100;
    RCallIfTrue(5, call, call);
    CHECK(calls == 1);
    RESET;
    ret = 1;
    RCallIfTrue(5, call, call);
    CHECK(calls == 2 && H[0][0] == 9);
    w32(0x5100, 0x5200);
    w32(0x5200 + 3 * 4, 0xabc);
    RESET;
    RCtorSelectedItem(&G, o, 7, 0x5100, 3, call);
    CHECK(H[0][1] == 0x73 && r32(o + 0x118) == 7 && r32(o + 0x11c) == 2 && r32(o + 0x120) == 0xabc &&
          r32(o) == 0x357f88);
    if (fails) return 1;
    puts("rleaf89 ok");
    return 0;
}
