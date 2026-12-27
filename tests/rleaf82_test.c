#include "../src/Engine/RLeaf82.h"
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
    A[4] = e;
    if (calls < 16) hist[calls] = a;
    calls++;
    return ret;
}
static uint32_t vself, vslot, va[5], vret;
static uint32_t vc(uint32_t self, uint32_t slot, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    vself = self;
    vslot = slot;
    va[0] = a;
    va[1] = b;
    return vret;
}
int main(void)
{
    uint32_t o = 0x1000;
    calls = 0;
    w32(o + 32, 0);
    RDtorArrayMember(&G, o, call, call, call, call);
    CHECK(r32(o) == 0x358468 && calls == 3 && hist[0] == o + 0x28);
    calls = 0;
    w32(o + 32, 9);
    RDtorArrayMember(&G, o, call, call, call, call);
    CHECK(calls == 4 && hist[0] == 9);
    w8(0x3000 + 0x18, 2);
    ret = 0x4000;
    calls = 0;
    CHECK(RDupTagRecord(&G, 0x3000, call, call) == 0x4000 && A[2] == 0x23 && calls == 2);
    ret = 0;
    calls = 0;
    CHECK(RDupTagRecord(&G, 0x3000, call, call) == 0 && calls == 1);
    w32(o + 8, 0xffffffff);
    w8(o + 4, 1);
    calls = 0;
    CHECK(RReleaseLockFile(&G, o, call, call, call) == 0 && calls == 0);
    w8(o + 4, 0);
    CHECK(RReleaseLockFile(&G, o, call, call, call) == 1);
    w32(o + 8, 5);
    w32(o, 0x77);
    w8(o + 4, 1);
    ret = 0;
    calls = 0;
    CHECK(RReleaseLockFile(&G, o, call, call, call) == 1 && calls == 3 && hist[2] == 0x77 && r32(o + 8) == 0xffffffff &&
          M[o + 4] == 0);
    w32(o + 8, 5);
    w8(o + 4, 1);
    ret = 0xffffffff;
    calls = 0;
    CHECK(RReleaseLockFile(&G, o, call, call, call) == 0 && calls == 2 && M[o + 4] == 1);
    w32(o + 4, 0x66);
    RRemoveDeviceListener(&G, o, call);
    CHECK(A[0] == 0x66 && A[1] == 0xffffffff && A[2] == 0xff && A[3] == 0x2a2a2a2a && A[4] == o + 0x10);
    ret = 0x100;
    CHECK(RSingletonFlagAt28(call, call) == 0 && A[0] == 0x128);
    w32(0x6000, 0);
    ret = 0x5000;
    calls = 0;
    CHECK(RLazyNamedGuard(&G, 0x6000, 0x99, call, call) == 0x5000 && calls == 2 && A[0] == 0x5000 && A[1] == 0x99);
    calls = 0;
    CHECK(RLazyNamedGuard(&G, 0x6000, 0x99, call, call) == 0x5000 && calls == 0);
    w32(o + 0xc8, 0);
    w32(o + 0x5c, 4);
    vret = 0;
    RRecomputeBuffers(&G, o, 7, call, vc);
    CHECK(r32(o + 0xa8) == 7 && vslot == 0x14 && va[0] == o + 0xc8 && va[1] == o + 0xcc && A[1] == 0 &&
          r32(o + 0xcc) == 0);
    w32(o + 0xc8, 40);
    RRecomputeBuffers(&G, o, 7, call, vc);
    CHECK(A[0] == o);
    calls = 0;
    w32(0x7000 + 0x34, 0);
    RDtorFreeBuffer(&G, 0x7000, call, call, call);
    CHECK(r32(0x7000) == 0x358aa8 && calls == 2);
    w32(0x7000 + 0x34, 5);
    w32(0x7000 + 0x38, 6);
    calls = 0;
    RDtorFreeBuffer(&G, 0x7000, call, call, call);
    CHECK(calls == 3 && r32(0x7034) == 0 && r32(0x7038) == 0 && r32(0x703c) == 0);
    w32(0x7100 + 0xd4, 1);
    w32(0x7100 + 0xd8, 2);
    w32(0x7100 + 0xdc, 0);
    calls = 0;
    vself = 0;
    RDtorThreeMembers(&G, 0x7100, call, call, call, vc);
    CHECK(r32(0x7100) == 0x358c68 && calls == 4 && vself == 0 && hist[0] == 1 && hist[1] == 2);
    w32(0x7100 + 0xdc, 0x8000);
    RDtorThreeMembers(&G, 0x7100, call, call, call, vc);
    CHECK(vself == 0x8000 && vslot == 4);
    calls = 0;
    w8(0x7200 + 0x308, 1);
    RCtorAudioUnit(&G, 0x7200, 3, call, call);
    CHECK(r32(0x7200) == 0x358d28 && r32(0x7208) == 0x358e18 && M[0x7508] == 0 && calls == 2 && hist[1] == 0x72ec);
    w32(0x7600 + 0x1a4, 5);
    RCtorFileInput(&G, 0x7600, 3, 0x44, call);
    CHECK(r32(0x7600) == 0x358e88 && r32(0x7608) == 0x358f7c && r32(0x7780) == 0x358f90 && r32(0x77a4) == 0 &&
          A[1] == 3 && A[2] == 1 && A[4] == 0x44);
    ret = 0x10;
    calls = 0;
    CHECK(RForwardComposite(o, 2, 3, 4, call, call, call, call) == 0 && calls == 4 && A[0] == 0x10 && A[1] == 0x10);
    w32(o + 0x1a4, 0);
    CHECK(RNewIfSource(&G, o, call, call) == 0);
    w32(o + 0x1a4, 9);
    calls = 0;
    ret = 0x5000;
    CHECK(RNewIfSource(&G, o, call, call) == 0x5000 && A[0] == 0x5000 && A[1] == o && A[2] == 9);
    w32(0x7800, 0x31);
    calls = 0;
    CHECK(RForwardPair(&G, o, 0x7800, call, call, call, call) == 0 && calls == 5 && A[1] == 0x31 && A[2] == o + 0x18);
    w32(o + 0x128, 0);
    calls = 0;
    ret = 0x44;
    CHECK(RFillMissingMember(&G, o, call, call, call) == 0x44 && r32(o + 0x128) == 0x44 && calls == 3);
    w32(o + 0x128, 0x1);
    calls = 0;
    RFillMissingMember(&G, o, call, call, call);
    CHECK(calls == 2 && r32(o + 0x128) == 1);
    CHECK(RStoreMember128(o, call, call, call) == 0x44 && A[0] == o + 0x128 && A[1] == 0x44);
    w32(0x7900, 5);
    w32(0x7904, 6);
    calls = 0;
    RReleaseTwoGlobals(&G, 0x7900, 0x7904, call);
    CHECK(calls == 2 && hist[0] == 5 && hist[1] == 6);
    w8(o + 0xd, 1);
    vslot = 0;
    CHECK(RInitOnce(&G, o, vc) == 0 && vslot == 0);
    w8(o + 0xd, 0);
    vret = 0;
    vslot = 0;
    CHECK(RInitOnce(&G, o, vc) == 0 && M[o + 0xd] == 1 && vslot == 0xbc);
    w8(o + 0xd, 0);
    vret = 3;
    CHECK(RInitOnce(&G, o, vc) == 3 && M[o + 0xd] == 0);
    ret = 0x9;
    calls = 0;
    CHECK(RForwardAfter(1, 2, 3, 4, 5, call, call, call) == 0 && calls == 3 && A[0] == 1 && A[1] == 2 && A[2] == 1 &&
          A[3] == 3);
    if (!fails) printf("rleaf82 ok\n");
    return fails;
}
