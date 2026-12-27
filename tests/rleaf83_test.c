#include "../src/Engine/RLeaf83.h"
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
static uint8_t M[0x20000];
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
static uint32_t A[8], ret, hist[16];
static int calls;
static uint32_t call(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    A[0] = a;
    A[1] = b;
    A[2] = c;
    A[3] = d;
    if (calls < 16) hist[calls] = a;
    calls++;
    return ret;
}
static uint32_t vself, vslot, va[3], vret;
static int vcalls;
static uint32_t vc(uint32_t self, uint32_t slot, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    vself = self;
    vslot = slot;
    va[0] = a;
    va[1] = b;
    vcalls++;
    return vret;
}
int main(void)
{
    uint32_t o = 0x1000;
    w32(o + 0x48, 0);
    calls = 0;
    RFreeBlock48(&G, o, call, call);
    CHECK(calls == 0);
    w32(o + 0x48, 0x77);
    w16(o + 0x4c, 3);
    ret = 0;
    RFreeBlock48(&G, o, call, call);
    CHECK(calls == 2 && hist[1] == 0x77 && r32(o + 0x48) == 0 && r16(o + 0x4c) == 0);
    w32(o + 0x208, 0);
    calls = 0;
    RResetArray208(&G, o, call);
    CHECK(r32(o + 0x24c) == 0xffffffff && calls == 0);
    w32(o + 0x208, 5);
    RResetArray208(&G, o, call);
    CHECK(calls == 1 && hist[0] == 5 && r32(o + 0x208) == 0);
    w32(0x3000, 0x11);
    w32(0x3004, 0x22);
    RCallWithGlobalPick(&G, 1, 2, 3, 0, 0x3000, 0x3004, call);
    CHECK(A[3] == 0x11);
    RCallWithGlobalPick(&G, 1, 2, 3, 1, 0x3000, 0x3004, call);
    CHECK(A[3] == 0x22 && A[0] == 1);
    w32(o + 28, 9);
    calls = 0;
    RDtorSubArray(&G, o, call, call, call);
    CHECK(r32(o) == 0x34bc80 && calls == 3 && hist[0] == 9 && hist[1] == o + 0xc && r32(o + 28) == 0);
    w16(o + 0x64, 1);
    w32(o + 0x60, 5);
    calls = 0;
    RDtorGated(&G, o, call, call, call);
    CHECK(r32(o) == 0x34baa8 && r32(o + 0x60) == 0 && calls == 3);
    w16(o + 0x64, 0);
    calls = 0;
    RDtorGated(&G, o, call, call, NULL);
    CHECK(calls == 1);
    w32(o + 200, 0x44);
    w16(o + 0x60, 1);
    w16(o + 100, 2);
    w16(o + 0x62, 3);
    w16(o + 0x66, 4);
    calls = 0;
    RForwardSummedPoint(&G, o, call, call);
    CHECK(calls == 2 && hist[0] == 0x44 && A[0] == 0);
    w32(o + 0x54, 0);
    calls = 0;
    RCallIfLinked(&G, o, call, call);
    CHECK(calls == 0);
    w32(o + 0x54, 1);
    ret = 0;
    RCallIfLinked(&G, o, call, call);
    CHECK(calls == 1);
    ret = 0x5000;
    w32(0x5048, 0);
    calls = 0;
    RCallIfLinked(&G, o, call, call);
    CHECK(calls == 1);
    w32(0x5048, 9);
    calls = 0;
    RCallIfLinked(&G, o, call, call);
    CHECK(calls == 2);
    calls = 0;
    CHECK(RCallLinkedExtra(&G, o, 0x66, call, call) == 0 && calls == 2 && A[0] == 9 && A[1] == 0x66);
    w16(o + 0xb4, 0x4653);
    ret = 0x6000;
    calls = 0;
    CHECK(RNewOrOther(&G, o, call, call, call) == 0x6000 && calls == 2 && A[0] == 0x6000 && A[1] == o + 0x34);
    w16(o + 0xb4, 1);
    ret = 0x77;
    calls = 0;
    CHECK(RNewOrOther(&G, o, call, call, call) == 0x77 && calls == 1);
    w32(o + 0xcc, 0);
    calls = 0;
    RResetThenRedraw(&G, o, 1, 0x7000, call, call);
    CHECK(calls == 0);
    w32(o + 0xcc, 5);
    RResetThenRedraw(&G, o, 0, 0x7000, call, call);
    CHECK(calls == 1);
    calls = 0;
    RResetThenRedraw(&G, o, 1, 0x7000, call, call);
    CHECK(calls == 2 && r32(0x7000) == 0);
    w32(o + 0xac, 0x8000);
    vcalls = 0;
    calls = 0;
    RThenPaneSlot24(&G, o, call, vc);
    CHECK(calls == 1 && vself == 0x8000 && vslot == 0x24);
    RPaneSelect(&G, o, -1, vc);
    CHECK(vcalls == 3 && vslot == 0x3c && va[0] == 0xffffffff && va[1] == 1);
    w32(o + 0xac, 0);
    vcalls = 0;
    RPaneSelect(&G, o, 1, vc);
    CHECK(vcalls == 0);
    w32(o + 0x40, 0);
    calls = 0;
    RDtorDeleteMember(&G, o, call, call);
    CHECK(r32(o) == 0x34d888 && calls == 2);
    w32(o + 0x40, 7);
    calls = 0;
    RDtorDeleteMember(&G, o, call, call);
    CHECK(calls == 3 && hist[0] == 7);
    ret = 0x99;
    CHECK(RInitWithApp(5, 6, call, call) == 5 && A[0] == 5 && A[1] == 0x99 && A[2] == 4);
    w32(o + 4, 0x42);
    RForwardWithApp(&G, o, 7, 6, call, call);
    CHECK(A[0] == 0x99 && A[1] == 0x42 && A[2] == 7);
    w32(o + 0x10, 1);
    w32(o + 0x14, 2);
    calls = 0;
    RRegisterHandler(&G, o, 3, call, call);
    CHECK(calls == 2 && hist[0] == 1 && A[0] == 0);
    RCallFixedGlobal(call);
    CHECK(A[0] == 0x37a618);
    if (!fails) printf("rleaf83 ok\n");
    return fails;
}
