#include "../src/Engine/RLeaf86.h"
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
static uint8_t M[0x30000];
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
    w16(o + 0x2a, 5);
    RBaseSlot24Clear(&G, o, call, vc);
    CHECK(H[0][0] == o && V[0] == o && V[1] == 0x24 && r16(o + 0x2a) == 0);
    ret = 0x1ffff;
    CHECK(RSlot24Short(o, vc) == -1);
    w32(o + 4, 0x2000);
    w32(o + 0x10, 3);
    w32(o + 0x14, 4);
    RSlot14Scaled(&G, o, 9, 5, vc);
    CHECK(V[0] == 0x2000 && V[1] == 0x14 && V[2] == 12 && V[3] == 15 && V[4] == 9);
    RESET;
    w32(0x2100 + 0x20, 0x77);
    w16(0x2100 + 0x4e, 3);
    RDecrementShortCalls(&G, 0x2100, call);
    CHECK(H[0][0] == 0x77 && r16(0x2100 + 0x4e) == 2 && calls == 2);
    RESET;
    w32(o + 0x70, 0x2200);
    w16(0x2200 + 0x84, 2);
    RLoadFrameworkIfOne(&G, o, 0x99, call);
    CHECK(calls == 0);
    w16(0x2200 + 0x84, 1);
    RLoadFrameworkIfOne(&G, o, 0x99, call);
    CHECK(H[0][0] == 0x2200 && H[0][1] == 0x99 && H[0][2] == 1);
    RESET;
    w32(0x2300, 0x55);
    CHECK(RFetchTypeBMP(&G, 7, 0x2300, call) == 0 && H[0][1] == 0x74424d50 && H[0][2] == 1 && H[0][3] == 0x2300);
    RESET;
    RCtorEmbedded(&G, o, 6, 8, call, call);
    CHECK(r32(o + 4) == 8 && r32(o) == 0x34b7e8 && H[0][0] == o + 8 && H[1][1] == 6 && calls == 2);
    RESET;
    w16(o + 0xb4, 4);
    ret = 0x30005;
    RIndexThenCall(&G, o, call, call);
    CHECK(H[0][1] == 4 && H[1][0] == 5 && H[1][1] == 1);
    RESET;
    w32(o + 0xfc, 0);
    RSlot10IfSetThen(&G, o, vc, call);
    CHECK(vcalls == 0 && calls == 1);
    w32(o + 0xfc, 1);
    w32(o + 0x118, 0x3000);
    RSlot10IfSetThen(&G, o, vc, call);
    CHECK(V[0] == 0x3000 && V[1] == 0x10);
    RESET;
    w32(o + 4, 0x44);
    RDtorTwoVptrs(&G, o, call);
    CHECK(H[0][0] == 0x44 && r32(o + 4) == 0 && r32(o) == 0x355b68);
    RESET;
    w32(0x2400, 0);
    RCallIfSet86(&G, 0x2400, call);
    CHECK(calls == 0);
    w32(0x2400, 1);
    RCallIfSet86(&G, 0x2400, call);
    CHECK(calls == 1);
    RESET;
    w32(o + 0x18, 0x66);
    RDtorMembers(&G, o, call, call, call);
    CHECK(r32(o) == 0x357e18 && H[1][0] == o + 0x10 && H[1][1] == 0x66 && calls == 3);
    RESET;
    CHECK(RCallOutByteIsZero(&G, 1, 2, 3, 0x2500, call) == 1 && H[0][3] == 0x2500);
    M[0x2500] = 1;
    w8(0x2500, 0);
    CHECK(RCallOutByteIgnored(&G, 1, 2, 3, 0x2500, call) == 1);
    RESET;
    w8(0x2600, 0);
    w32(0x2604, 0x7000000);
    CHECK(RQuickTimeNewEnough(&G, 0x2600, 0x2604, call) == 1 && calls == 1 && H[0][0] == 0x7174696d && M[0x2600] == 1);
    RESET;
    w32(0x2604, 0x61fffff);
    CHECK(RQuickTimeNewEnough(&G, 0x2600, 0x2604, call) == 0 && calls == 0);
    uint32_t vb = 0x4000;
    w32(vb, 0x5010);
    w32(0x5010 - 0xc, 0x20);
    w32(vb + 0xc, 0);
    RESET;
    RVbaseThenOwner(&G, vb, call, call);
    CHECK(H[0][0] == vb + 0x20 && calls == 1);
    RESET;
    w32(vb + 0xc, 0x77);
    ROwnerThenVbase(&G, vb, call, call);
    CHECK(H[0][0] == 0x77 && H[0][1] == vb && H[1][0] == vb + 0x20 && calls == 2);
    RESET;
    w32(vb + 0x20 + 0x5c, 0xabc);
    RVbaseInitUse(&G, vb, 0x5c, 1, 0x6000, call, call);
    CHECK(H[0][0] == 0x6000 && H[0][1] == 0xabc && H[0][2] == 1 && H[0][3] == 1 && H[1][0] == vb + 0x20 &&
          H[1][1] == 0x6000);
    RESET;
    RVbaseCloseSeq(&G, vb, call, call, vc);
    CHECK(H[0][1] == 1 && H[1][0] == vb + 0x20 && V[0] == vb + 0x20 && V[1] == 0x80);
    RESET;
    w16(0x2700, 0);
    RCallIfShortSet(&G, 0x2700, call);
    CHECK(calls == 0);
    w16(0x2700, 2);
    RCallIfShortSet(&G, 0x2700, call);
    CHECK(calls == 1);
    RESET;
    w32(0x2800, 5);
    ret = 0x2800;
    CHECK(RClearReturnedWord(&G, call) == 0 && r32(0x2800) == 0);
    RESET;
    ret = 0x12;
    CHECK(RFeedResult(call, call, 3) == 0 && H[1][0] == 0x12 && H[1][1] == 3);
    RESET;
    RBaseThenSlot88(o, -1, call, vc);
    CHECK(H[0][1] == 0xffff && V[1] == 0x88);
    w32(o + 0x24, 6);
    w32(0x2900, 7);
    w32(o + 0x58, 0x8000);
    RScaleThenSlot10(&G, o, 0x2900, 0x2904, vc);
    CHECK(r32(0x2904) == 42 && V[0] == 0x8000 && V[1] == 0x10);
    CHECK(RAddPointFrom(0x00020001, 0x00040003) == ((0x0001 + 0x0004) << 16 | (0x0002 + 0x0003)));
    CHECK(RSubPointFrom(0x00020001, 0x00040003) == ((0x0004 - 0x0001) << 16 | (0x0003 - 0x0002)));
    RESET;
    w32(o + 0x2c, 0x100);
    RRecordThenTail(&G, o, 1, 2, call, call);
    CHECK(H[0][2] == 0x100 + 0x30 && calls == 2);
    RESET;
    RBufferThenForward(1, 2, 3, -4, 0x9000, call, call);
    CHECK(H[0][0] == 2 && H[0][1] == 0x9000 && H[1][0] == 1 && H[1][3] == 0xfffffffcu);
    RESET;
    RInitThenForward(1, 2, 5, 0x9000, call, call);
    CHECK(H[0][0] == 0x9000 && H[1][2] == 0x9000 && H[1][3] == 5);
    RESET;
    ret = 0x33;
    CHECK(RInitWithAppArg(9, 0x1, call, call) == 9 && H[1][0] == 9 && H[1][1] == 0x33);
    RESET;
    ret = 0x33;
    RForwardAppFirst(4, 1, call, call);
    CHECK(H[1][0] == 0x33 && H[1][1] == 4);
    RESET;
    w32(o + 0x4c, 0x1234);
    ret = 0x55;
    RForwardWordAndResult(&G, o, call, call);
    CHECK(H[1][0] == 0x1234 && H[1][1] == 0x55);
    RESET;
    ret = 0x66;
    RForwardResult(call, call);
    CHECK(H[1][0] == 0x66);
    RESET;
    ret = 0x77;
    RForwardColourBytes(o, 1, call, call);
    CHECK(H[1][0] == 0x77 && H[1][1] == o + 0x40 && H[1][4] == o + 0x43);
    if (fails) return 1;
    puts("rleaf86 ok");
    return 0;
}
