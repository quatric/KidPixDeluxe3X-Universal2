#include "../src/Engine/RLeaf77.h"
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
static struct {
    uint32_t self, slot, a;
} L[8];
static int nl;
static uint32_t ret;
static uint32_t vc(uint32_t s, uint32_t sl, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    (void)b;
    (void)c;
    (void)d;
    (void)e;
    L[nl].self = s;
    L[nl].slot = sl;
    L[nl].a = a;
    nl++;
    return ret;
}
static uint32_t ga, gb, gc;
static int cn;
static void h1(uint32_t h)
{
    ga = h;
    cn++;
}
static uint32_t hr(uint32_t h)
{
    return h + 1;
}
static uint32_t tk(uint32_t h, uint32_t p, uint32_t q)
{
    return h + p + q;
}
static uint32_t al(uint32_t s)
{
    ga = s;
    return 0x8000;
}
static void ini(uint32_t p)
{
    gb = p;
}
static void ini3(uint32_t p, uint32_t b, uint32_t w)
{
    gb = p;
    gc = b + w;
}
static void fr(uint32_t w)
{
    ga = w;
    cn++;
}
static void sh(uint32_t w, uint32_t b)
{
    ga = w;
    gb = b;
}
static void bs(uint32_t o)
{
    ga = o;
}
static uint32_t bs3(uint32_t o, uint32_t a, uint32_t b)
{
    w16(o + 0xec, 0);
    return a + b;
}
int main(void)
{
    uint32_t o = 0x1000;
    w32(o + 4, 7);
    RCallIfHandleAt(&G, o, 4, h1);
    CHECK(ga == 7 && cn == 1);
    w32(o + 0x30, 9);
    RCallIfHandleAt(&G, o, 0x30, h1);
    CHECK(ga == 9);
    w32(o + 4, 0);
    RCallIfHandleAt(&G, o, 4, h1);
    CHECK(cn == 2);
    CHECK(RCallIfHandleRet(&G, o, hr) == 0);
    w32(o + 4, 7);
    CHECK(RCallIfHandleRet(&G, o, hr) == 8);
    uint32_t pv = 20;
    CHECK(RTrackIfHandle(&G, o, &pv, 3, tk) == 30);
    w32(o + 4, 0);
    CHECK(RTrackIfHandle(&G, o, &pv, 3, tk) == 0);
    uint32_t gl = 0;
    CHECK(RLazyObject(&gl, 0x48, al, ini) == 0x8000 && ga == 0x48 && gb == 0x8000);
    ga = 0;
    CHECK(RLazyObject(&gl, 0x48, al, ini) == 0x8000 && ga == 0);
    gl = 0;
    memset(M + 0x8000, 0xff, 0x80);
    CHECK(RLazyZeroed77(&G, &gl, 0x70, al) == 0x8000 && r32(0x8000) == 0 && r32(0x8000 + 0x6c) == 0 &&
          r32(0x8070) == 0xffffffff);
    w32(o + 0x84, 0);
    w32(0x2000 + 4, 5);
    CHECK(RLazyMember(&G, o, 0x84, o + 8, 0x2000, al, ini3) == 0x8000 && ga == 0x58 && gc == o + 8 + 5 &&
          r32(o + 0x84) == 0x8000);
    ga = 0;
    RLazyMember(&G, o, 0x84, o + 8, 0x2000, al, ini3);
    CHECK(ga == 0);
    nl = 0;
    w32(o + 0x5c, 0x3000);
    CHECK(RReleaseMember5c(&G, o, vc) == 1 && L[0].self == 0x3000 && L[0].slot == 4 && r32(o + 0x5c) == 0);
    CHECK(RReleaseMember5c(&G, o, vc) == 0 && nl == 1);
    w32(o + 4, 0x44);
    cn = 0;
    RCloseThenFree(&G, o, vc, fr);
    CHECK(L[1].slot == 0xc && ga == 0x44 && r32(o + 4) == 0);
    nl = 2;
    RCloseThenFree(&G, o, vc, fr);
    CHECK(nl == 2);
    w32(o + 4, 0x55);
    RSlotThenFreeWord(&G, o, vc, fr);
    CHECK(L[2].slot == 0xc && ga == 0x55 && r32(o + 4) == 0);
    RSlotThenFreeWord(&G, o, vc, fr);
    CHECK(nl == 4 && ga == 0x55);
    gl = 6;
    nl = 0;
    RSlotAndClearGlobal(&gl, vc);
    CHECK(L[0].self == 6 && gl == 0);
    RSlotAndClearGlobal(&gl, vc);
    CHECK(nl == 1);
    RSetGlobalIf(&gl, 5, 1);
    CHECK(gl == 5);
    RSetGlobalIf(&gl, 6, 0);
    CHECK(gl == 0);
    ret = 21;
    CHECK(RSlot50OrZero(4, 0, vc) == 0 && RSlot50OrZero(4, 9, vc) == 21 && L[1].slot == 0x50 && L[1].a == 4);
    gl = 8;
    w32(0x4000 + 0x18, 1);
    CHECK(RResetRec(&G, 0x4000, &gl) == 0 && r32(0x4018) == 0 && r32(0x4010) == 2 && gl == 0);
    nl = 0;
    w8(o + 0xd, 1);
    RSlotIfByteThenClear(&G, o, vc);
    CHECK(nl == 1 && L[0].slot == 0x18 && M[o + 0xd] == 0);
    RSlotIfByteThenClear(&G, o, vc);
    CHECK(nl == 1);
    w8(o + 0x18, 1);
    w32(o + 0x14, 0);
    ret = 0x66;
    RFillFromSlot(&G, o, vc);
    CHECK(r32(o + 0x14) == 0x66 && nl == 2);
    RFillFromSlot(&G, o, vc);
    CHECK(nl == 2);
    uint32_t cnt = 2, buf = 9;
    cn = 0;
    RDropCountAndFree(&cnt, &buf, fr);
    CHECK(cnt == 1 && cn == 0);
    RDropCountAndFree(&cnt, &buf, fr);
    CHECK(cnt == 0 && ga == 9 && cn == 1);
    buf = 0;
    cnt = 1;
    RDropCountAndFree(&cnt, &buf, fr);
    CHECK(cn == 1);
    gl = 5;
    nl = 0;
    RBaseThenSlotOfGlobal(o, &gl, vc, bs);
    CHECK(ga == o && L[0].self == 5 && L[0].slot == 0x114 && L[0].a == o);
    gl = 0;
    RBaseThenSlotOfGlobal(o, &gl, vc, bs);
    CHECK(nl == 1);
    w32(0x5000 - 4, 0xabc);
    CHECK(RTopWord(&G, 0x4000, 0x5000) == 0xabc && RTopWord(&G, 0x5000, 0x5000) == 0);
    ret = 3;
    nl = 0;
    CHECK(RSlot44OrError(0, 1, 2, 3, 4, 5, vc) == 0xffffffceu && RSlot44OrError(o, 1, 2, 3, 4, 5, vc) == 3 &&
          L[0].slot == 0x44);
    w16(o + 0x146, 1);
    ret = 0x10000;
    CHECK(RSlotShortNonZero(&G, o, 1, vc) == 0);
    ret = 5;
    CHECK(RSlotShortNonZero(&G, o, 1, vc) == 1);
    w16(o + 0x146, 2);
    CHECK(RSlotShortNonZero(&G, o, 1, vc) == 0);
    w16(o + 0x24, 1);
    w32(o + 0x2c, 0x77);
    w8(o + 0x1a, 3);
    RShowHideAndClear(&G, o, sh);
    CHECK(ga == 0x77 && gb == 3 && r16(o + 0x24) == 0);
    ga = 0;
    RShowHideAndClear(&G, o, sh);
    CHECK(ga == 0);
    nl = 0;
    w16(o + 0xec, 4);
    CHECK(RBaseThenSlotOnChange(&G, o, 1, 2, vc, bs3) == 3 && nl == 1 && L[0].slot == 0x98);
    w16(o + 0xec, 0);
    RBaseThenSlotOnChange(&G, o, 1, 2, vc, bs3);
    CHECK(nl == 1);
    if (!fails) printf("rleaf77 ok\n");
    return fails != 0;
}
