#include "../src/Engine/RLeaf80.h"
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
    va[2] = c;
    va[3] = d;
    va[4] = e;
    return vret;
}
int main(void)
{
    uint32_t o = 0x1000;
    uint32_t offs[3] = {0, 20, 0x48}, vals[3] = {0x11, 0x22, 0x33};
    calls = 0;
    ret = 0;
    RVptrsDtor(&G, o, offs, vals, 3, call, call, call);
    CHECK(r32(o) == 0x11 && r32(o + 20) == 0x22 && r32(o + 0x48) == 0x33 && calls == 3 && A[0] == o);
    calls = 0;
    RVptrsDtor(&G, o, offs, vals, 2, call, NULL, NULL);
    CHECK(calls == 1);
    calls = 0;
    RDisposeThree(&G, o, call);
    CHECK(calls == 0);
    w32(o + 0x50, 0x9);
    RDisposeThree(&G, o, call);
    CHECK(calls == 1 && A[0] == 9 && A[1] == 1 && A[2] == 1);
    RCallIfShort8480(&G, o, call);
    CHECK(calls == 1);
    w16(o + 0x84, 1);
    CHECK(RCallIfShort8480(&G, o, call) == 0 && calls == 2 && A[0] == o);
    calls = 0;
    RFreeContextRec(&G, 0, call, call);
    CHECK(calls == 0);
    w32(0x3000 + 4, 0);
    RFreeContextRec(&G, 0x3000, call, call);
    CHECK(calls == 1 && A[0] == 0x3000);
    calls = 0;
    w32(0x3004, 7);
    RFreeContextRec(&G, 0x3000, call, call);
    CHECK(calls == 2 && A[0] == 0x3000);
    calls = 0;
    vret = 0x10000;
    ret = 5;
    CHECK(RSingletonNotify(call, vc) == 0 && calls == 1 && vslot == 0xc);
    calls = 0;
    vret = 1;
    CHECK(RSingletonNotify(call, vc) == 0 && calls == 2 && vslot == 0x10);
    w32(o + 0x20, 0x444);
    calls = 0;
    CHECK(RWindowRegion(&G, o, 5, 0x55, call, call, call) == 0 && A[0] == 0x444 && A[1] == 0x55);
    RWindowRegion(&G, o, 0x20, 0x56, call, call, call);
    CHECK(A[1] == 0x56);
    RWindowRegion(&G, o, 0x23, 0x57, call, call, call);
    CHECK(A[0] == 0x57);
    RWindowRegion(&G, o, 7, 0x58, call, call, call);
    CHECK(A[0] == o && A[1] == 7);
    calls = 0;
    RWindowRegion(&G, o, 0x22, 0x58, call, call, call);
    CHECK(A[0] == o && calls == 1);
    w32(o + 0x10, 0x777);
    calls = 0;
    CHECK(RDialogResult(&G, o, 0x6f6b2020, call) == 0 && r16(o + 0x38) == 1 && A[0] == 0x777);
    CHECK(RDialogResult(&G, o, 0x6e6f7421, call) == 0 && r16(o + 0x38) == 2);
    CHECK(RDialogResult(&G, o, 1, call) == 0xffffd96e);
    CHECK(RDialogClose(&G, o, 0x636c6f73, call) == 0 && r16(o + 0x38) == 3);
    CHECK(RDialogClose(&G, o, 0x6f6b2020, call) == 0 && r16(o + 0x38) == 1);
    CHECK(RDialogNot(&G, o, 0x6e6f7421, call) == 0 && M[o + 0x54] == 1);
    CHECK(RDialogNot(&G, o, 5, call) == 0xffffd96e);
    calls = 0;
    RBackColorOn23(0x16, call);
    CHECK(calls == 0);
    CHECK(RBackColorOn23(0x17, call) == 0 && A[0] == 0x2921a2);
    calls = 0;
    RSetFontStyle(&G, o, 3, call, call);
    CHECK(calls == 0);
    w32(o + 0x3c, 0x66);
    ret = 1;
    RSetFontStyle(&G, o, 3, call, call);
    CHECK(calls == 1 && A[2] == 0x63667374 && A[3] == 4 && A[4] == 3);
    ret = 0;
    calls = 0;
    RSetFontStyle(&G, o, 3, call, call);
    CHECK(calls == 2);
    ret = 0x42;
    vself = 0;
    CHECK(RCallThenPane54(&G, o, 1, 2, call, vc) == 0x42 && vself == 0);
    w32(o + 0x44, 0x88);
    CHECK(RCallThenPane54(&G, o, 1, 2, call, vc) == 0x42 && vself == 0x88 && vslot == 0x54 && va[1] == 0xfffffffb);
    ret = 0x5000;
    CHECK(RNewThenSlot68(1, 2, 3, 4, call, call, vc) == 0x5000 && vslot == 0x68 && vself == 0x5000);
    CHECK(RNewDialog(&G, 1, 2, 3, -1, call, call, call) == 0x5000 && r32(0x5000) == 0x347d28 &&
          r32(0x5004) == 0x347da0);
    calls = 0;
    w32(o + 0x10, 0);
    w16(o + 0x38, 2);
    CHECK(RRunModal(&G, o, call, call, call, call) == 2 && calls == 0);
    calls = 0;
    w32(o + 0x10, 0x777);
    w32(o + 0x28, 0x9);
    CHECK(RRunModal(&G, o, call, call, call, call) == 2 && calls == 4);
    w32(0x6000, 0x6100);
    w16(0x6100 + 0x84, 1);
    w32(o + 0x238, 0x9);
    vself = 0;
    RForwardIfEnabled(&G, 0x6000, o, 0xc, vc);
    CHECK(vself == o && vslot == 0x124 && va[0] == 9 && va[1] == 0xc);
    w16(0x6100 + 0x84, 0);
    vself = 0;
    RForwardIfEnabled(&G, 0x6000, o, 0xc, vc);
    CHECK(vself == 0);
    w32(o + 0xa4, 0x55);
    calls = 0;
    ret = 3;
    RSetThenMaybe(&G, o, 1, call, call, call);
    CHECK(calls == 3);
    calls = 0;
    ret = 2;
    RSetThenMaybe(&G, o, 1, call, call, call);
    CHECK(calls == 2);
    calls = 0;
    ret = 3;
    RSetThenMaybe(&G, o, 0, call, call, call);
    CHECK(calls == 2);
    w32(0x6200, 0x6300);
    w16(0x6300 + 0x236, 0);
    w32(0x6400 + 0, 0);
    ret = 0x6300;
    calls = 0;
    RDisposeThenIdle(&G, o, 0x6200, call, call, call);
    CHECK(calls == 4);
    w16(0x6300 + 0x236, 1);
    calls = 0;
    RDisposeThenIdle(&G, o, 0x6200, call, call, call);
    CHECK(calls == 2);
    w32(0x6500, 0x6600);
    w32(0x6600, 0);
    w32(0x6604, 0x1);
    RAlertSlot50(&G, o, 0x6500, 8, 9, vc);
    CHECK(vslot == 0x50 && va[0] == 2 && va[1] == 0x2200000 && va[2] == 1 && va[3] == 8 && va[4] == 9);
    w32(0x6604, 0);
    RAlertSlot50(&G, o, 0x6500, 8, 9, vc);
    CHECK(va[0] == 1);
    if (!fails) printf("rleaf80 ok\n");
    return fails;
}
