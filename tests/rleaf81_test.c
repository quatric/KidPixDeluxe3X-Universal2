#include "../src/Engine/RLeaf81.h"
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
static uint32_t A[8], ret;
static int calls;
static uint32_t call(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    A[0] = a;
    A[1] = b;
    A[2] = c;
    A[3] = d;
    A[4] = e;
    A[5] = f;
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
    ret = 0x7;
    calls = 0;
    w16(o + 0x3da, 5);
    RLazyWindowId(&G, o, call, call, call);
    CHECK(calls == 0);
    w16(o + 0x3da, 0);
    ret = 0x3000;
    RLazyWindowId(&G, o, call, call, call);
    CHECK(calls == 3 && r16(o + 0x3da) == 0x3000 && r32(0x3000 + 200) == o);
    w16(o + 0x3dc, 0x59);
    ret = 1;
    CHECK(RPickByMode(&G, o, 1, 2, call, call, call) == 1 && A[0] == o && A[1] == 2 && A[2] == 0);
    ret = 0;
    calls = 0;
    w16(o + 0x3dc, 0x59);
    RPickByMode(&G, o, 1, 2, call, call, call);
    CHECK(calls == 2 && A[1] == 1 && A[2] == 2);
    w16(o + 0x3dc, 5);
    calls = 0;
    ret = 0x12345;
    CHECK(RPickByMode(&G, o, 1, 2, call, call, call) == 0x2345 && calls == 1);
    w32(0x3100, 0x77);
    calls = 0;
    ret = 0;
    RResetTwice(&G, 0x3100, call, call, call);
    CHECK(calls == 2);
    ret = 5;
    calls = 0;
    RResetTwice(&G, 0x3100, call, call, call);
    CHECK(calls == 6);
    calls = 0;
    w32(o + 4, 0x44);
    M[0x3200 + 0x10] = 0;
    ret = 0;
    CHECK(RUnprepare(&G, o, 0x3200, 8, 9, call, call, call) == 0 && calls == 1);
    M[0x3210] = 2;
    calls = 0;
    CHECK(RUnprepare(&G, o, 0x3200, 8, 9, call, call, call) == 0 && calls == 2 && A[0] == 0x44 && A[2] == 0x20);
    ret = 1;
    calls = 0;
    CHECK(RUnprepare(&G, o, 0x3200, 8, 9, call, call, call) == 1 && calls == 3 && A[0] == 8 && A[1] == 9 && A[2] == 4);
    w32(o + 4, 1);
    calls = 0;
    CHECK(ROpenRecord(&G, o, 0x55, 8, 9, call, call) == 0 && calls == 0);
    w32(o + 4, 0);
    ret = 0;
    CHECK(ROpenRecord(&G, o, 0x55, 8, 9, call, call) == 0 && calls == 1 && A[0] == o + 4 && A[1] == 0xffff &&
          A[2] == o + 8 && A[3] == 0x55 && A[4] == o && A[5] == 0x30000);
    ret = 1;
    calls = 0;
    CHECK(ROpenRecord(&G, o, 0x55, 8, 9, call, call) == 1 && calls == 2);
    ret = 0;
    calls = 0;
    RRecordStart(o, call, call, call);
    CHECK(calls == 3);
    ret = 1;
    calls = 0;
    RRecordStart(o, call, call, call);
    CHECK(calls == 1);
    w32(0x4000, 0);
    calls = 0;
    RRecordCallback(&G, 0x3c0, 0x4000, 0x4004, 0x4008, call, call);
    CHECK(calls == 1);
    w32(0x4000, 1);
    w32(0x4004, 2);
    calls = 0;
    RRecordCallback(&G, 0x3c0, 0x4000, 0x4004, 0x4008, call, call);
    CHECK(calls == 2 && r32(0x4004) == 1 && r32(0x4000) == 1 && r16(0x4008) == 0);
    RRecordCallback(&G, 0x3c0, 0x4000, 0x4004, 0x4008, call, call);
    CHECK(r32(0x4004) == 0 && r32(0x4000) == 0 && r16(0x4008) == 1);
    memset(M + 0x5000, 0xff, 0x100);
    w32(0x4004, 9);
    RRecordInit(&G, 0x5000, 0x4004);
    CHECK(r32(0x5000) == 0x34c0c8 && r32(0x5044) == 0xd67a2 && r32(0x5004) == 0 && r32(0x5028) == 0 &&
          r32(0x502c) == 0 && r32(0x5030) == 0 && r32(0x5034) == 0 && r32(0x5038) == 0 && r32(0x503c) == 0 &&
          r32(0x5040) == 0 && r32(0x5048 - 4 * 0) == 0xffffffff && r32(0x4004) == 0);
    vret = 0x10005;
    CHECK(RShortSlotAc(o, vc) == 5 && vslot == 0xac);
    calls = 0;
    w32(o + 0xcc, 0);
    RRefreshAfterBase(&G, o, call, vc);
    CHECK(calls == 1);
    w32(o + 0xcc, 0x6000);
    w32(0x6000 + 0xe3 * 4, 11);
    w32(0x6000 + 0xe4 * 4, 12);
    RRefreshAfterBase(&G, o, call, vc);
    CHECK(vself == 0x6000 && vslot == 0x84 && va[0] == 11 && va[1] == 12);
    calls = 0;
    w32(o + 0x388, 0);
    RApplySlotTwice(&G, o, call, call, vc);
    CHECK(calls == 0);
    w32(o + 0x388, 0x70);
    vret = 0xffff;
    RApplySlotTwice(&G, o, call, call, vc);
    CHECK(calls == 2 && A[0] == 0x70 && A[1] == 0xffffffff);
    w32(0x7000, 1);
    w32(0x7004, 0);
    w32(0x7008, 5);
    calls = 0;
    RDisposeTwoGlobals(&G, 0x7000, 0x7004, 0x7008, call);
    CHECK(calls == 1 && r32(0x7000) == 0 && r32(0x7008) == 0);
    calls = 0;
    ret = 0;
    CHECK(RCastRecordLink(&G, 0x80, 1, 2, call, call) == 0 && calls == 1);
    ret = 0x7100;
    w32(0x7108, 0x7200);
    w32(0x7280, 0);
    calls = 0;
    CHECK(RCastRecordLink(&G, 0x80, 1, 2, call, call) == 0 && calls == 1);
    w32(0x7280, 0x99);
    ret = 0x7100;
    calls = 0;
    w32(0x7108, 0x7200);
    CHECK(RCastRecordLink(&G, 0x80, 1, 2, call, call) == 0x7100 && A[0] == 0x99 && A[1] == 1 && A[2] == 2);
    w32(o + 0xf7 * 4, 0x58);
    calls = 0;
    RModeThenSlot40(&G, o, call, call, call, vc);
    CHECK(calls == 1 && vslot == 0x40);
    w32(o + 0xf7 * 4, 0x57);
    calls = 0;
    RModeThenSlot40(&G, o, call, call, call, vc);
    CHECK(calls == 2);
    w32(0x7300, 0);
    w32(0x7304, 0);
    w32(o + 0x3ec, 0x7400);
    w32(0x7400 + 0xc, 0);
    calls = 0;
    RMaybeFlush(&G, o, 0x7300, 0x7304, call, call);
    CHECK(calls == 0);
    w32(0x7300, 1);
    RMaybeFlush(&G, o, 0x7300, 0x7304, call, call);
    CHECK(calls == 1);
    w32(0x7304, 1);
    calls = 0;
    RMaybeFlush(&G, o, 0x7300, 0x7304, call, call);
    CHECK(calls == 2 && r32(0x7304) == 0);
    if (!fails) printf("rleaf81 ok\n");
    return fails;
}
