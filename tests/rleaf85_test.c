#include "../src/Engine/RLeaf85.h"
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
static uint32_t A[8], ret;
static int calls;
static uint32_t call(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    A[0] = a;
    A[1] = b;
    A[2] = c;
    A[3] = d;
    A[4] = e;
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
#define VC(self, slot, a, b) (V[0] == (self) && V[1] == (slot) && V[2] == (a) && V[3] == (b))
int main(void)
{
    uint32_t o = 0x1000;
    RSlot50Fwd(o, 0x77, 5, 1, vc);
    CHECK(VC(o, 0x50, o + 0x20, 0x77) && V[4] == 5 && V[5] == 1);
    w32(0x2000, 0x2100);
    w32(0x2190, 0x40);
    w32(o + 0x4c, 2);
    RSetFromGlobalPlus(&G, o, 0x2000);
    CHECK(r32(o + 0x48) == 0x42);
    w32(o + 8, 0x3000);
    RSetInnerByte26(&G, o, 9);
    CHECK(M[0x3026] == 9);
    RSlot98Const(o, vc);
    CHECK(VC(o, 0x98, 0x2718, 0));
    w32(0x2200, 0x4000);
    RSlot54Holder(&G, 0x2200, 7, vc);
    CHECK(VC(0x4000, 0x54, 7, 0) && V[4] == 4);
    RSlot24Global(&G, 0x2200, vc);
    CHECK(V[0] == 0x4000 && V[1] == 0x24);
    w32(o + 0x3c, 0x5000);
    RSlot24Member3c(&G, o, vc);
    CHECK(V[0] == 0x5000 && V[1] == 0x24);
    calls = 0;
    RCallPairArg(9, call, call);
    CHECK(calls == 2);
    w32(0x2300, 0x66);
    RSlot30ThenCopy(&G, o, 0x2300, vc);
    CHECK(VC(o + 0x34, 0x30, 0xffffffffu, 0) && r32(o + 0x7c) == 0x66);
    RRegisterShort(&G, 0x2400, 0x2500);
    CHECK(r16(0x2400) == 1 && r32(0x2500) == 0x2400);
    w32(0x2600 + 8, 0x1111);
    w32(0x2600 + 12, 0x2222);
    calls = 0;
    RCopyQwordThen(&G, 0x2600, call);
    CHECK(r32(0x2600) == 0x1111 && r32(0x2604) == 0x2222 && calls == 1);
    ret = 0;
    RBaseThenVptr(&G, o, 0x500000, call);
    CHECK(A[0] == o && r32(o) == 0x500008);
    RBase2ThenVptr(&G, o, 3, 4, 0x600000, call);
    CHECK(A[1] == 3 && A[2] == 4 && r32(o) == 0x600008);
    RBaseZeroThenVptr(&G, o, 8, 0x700000, call);
    CHECK(A[1] == 8 && A[2] == 0 && r32(o) == 0x700008);
    RBaseThenSlot10Quarter(o, 6, call, vc);
    CHECK(A[1] == 6 && VC(o + 0x80, 0x10, 0, 0x3fd00000));
    calls = 0;
    RSlot10MinusOneThen(o, 100, call, vc);
    CHECK(VC(o + 100, 0x10, 0, 0xbff00000) && calls == 1);
    w32(o + 0x3c, 0x5000);
    RCallMemberThenFlag(&G, o, call);
    CHECK(A[0] == 0x5000 && A[1] == 0 && r16(o + 0x24) == 1);
    w32(o + 0x48, 0x6000);
    vcalls = 0;
    CHECK(RTwoSlotsMember48(&G, o, 1, 2, 3, vc) == 0 && VC(0x6000, 8, 3, 2) && vcalls == 2);
    w32(o + 500, 0x7000);
    ret = 0x12345;
    CHECK(RSlot24Member1f4(&G, o, -1, 5, vc) == 0x2345 && VC(0x7000, 0x24, 0xffff, 5));
    CHECK(RSlot100Short(o, 4, vc) == 0x2345 && V[1] == 100);
    CHECK(RSlot18Byte(o, 0xff, vc) == 0x2345 && V[2] == 0xff);
    ret = 0xffff;
    CHECK(RSlot8Short(o, -3, vc) == -1 && V[2] == 0xfffffffdu);
    w32(o + 0xc, 0x99);
    calls = 0;
    RBaseSaveWordThen(&G, o, 0x2700, call, call);
    CHECK(r32(0x2700) == 0x99 && calls == 2);
    RSetTwoBytesThen(&G, o, 3, call);
    CHECK(M[o + 0xfa70] == 3 && M[0x5004] == 3);
    calls = 0;
    w32(o + 0x54, 0);
    RCallWithArgAddr(&G, o, 0x88, call);
    CHECK(calls == 0);
    w32(o + 0x54, 0x8000);
    RCallWithArgAddr(&G, o, 0x88, call);
    CHECK(A[0] == 0x8000 && A[1] == 0x88 && A[2] == 4 && A[4] == o + 0x58);
    w32(0x2800, 0x00050003);
    w32(0x2804, 0x00090007);
    CHECK(RInflatedRect(&G, 0x2800) == (((uint64_t)10 << 48) | ((uint64_t)8 << 32) | (4u << 16) | 2u));
    if (fails) return 1;
    puts("rleaf85 ok");
    return 0;
}
