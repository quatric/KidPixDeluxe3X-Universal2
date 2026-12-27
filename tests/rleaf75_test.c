#include "../src/Engine/RLeaf75.h"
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
    uint32_t self, slot, a, b, c, d, e;
} L[16];
static int nl;
static uint32_t ret;
static uint32_t vc(uint32_t s, uint32_t sl, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    L[nl].self = s;
    L[nl].slot = sl;
    L[nl].a = a;
    L[nl].b = b;
    L[nl].c = c;
    L[nl].d = d;
    L[nl].e = e;
    nl++;
    return ret;
}
static uint32_t ga, gb;
static int cn;
static void b1(uint32_t o)
{
    ga = o;
    cn++;
}
static void b0(void)
{
    cn++;
}
static void b2(uint32_t o, uint32_t u)
{
    ga = o;
    gb = u;
}
static void b4(uint32_t o, uint32_t a, uint32_t b, uint32_t c)
{
    ga = o;
    gb = a + b + c;
    cn++;
}
static uint32_t b3(uint32_t o, uint32_t a, uint32_t b)
{
    return o + a + b;
}
static void f2(uint32_t a, uint32_t b)
{
    ga = a;
    gb = b;
}
static uint32_t mk(uint32_t a, uint32_t u, uint32_t f)
{
    return a + u + f;
}
#define RESET nl = 0
int main(void)
{
    uint32_t o = 0x1000;
    RESET;
    CHECK(RTwoSlotsRet1(o, vc) == 1 && nl == 2 && L[0].slot == 0x80 && L[1].slot == 0x90 && L[1].self == o);
    RESET;
    RFourStepClose(o, vc, b1);
    CHECK(nl == 3 && L[0].slot == 0xb4 && L[1].slot == 100 && L[2].slot == 0xb8 && ga == o);
    w8(o + 0x24, 5);
    RESET;
    RCloseAndClearByte(&G, o, vc, b1);
    CHECK(nl == 1 && L[0].slot == 0x48 && M[o + 0x24] == 0);
    RESET;
    RFiveStepSetup(o, vc, b1);
    CHECK(nl == 4 && L[3].slot == 0xdc && L[3].a == o + 0x3c && L[3].b == o + 0x64 && L[3].c == o + 0x8c);
    w32(o, 0x2000);
    w32(0x2000 - 0xc, 0x40);
    RESET;
    RSlotThenVirtualBase(&G, o, vc, b1);
    CHECK(L[0].slot == 0x80 && ga == o + 0x40);
    w32(o + 0x15c, 9);
    RVirtualBaseThenClear(&G, o, b1);
    CHECK(ga == o + 0x40 && r32(o + 0x15c) == 0);
    ret = 33;
    RESET;
    RStoreSlotResult(&G, o, vc, b0);
    CHECK(L[0].slot == 0x38 && r32(o + 0x160) == 33);
    RESET;
    RStoreThenTwoSlots(&G, o, 8, vc);
    CHECK(r32(o + 0x54) == 8 && nl == 2 && L[0].slot == 0xc && L[1].slot == 0x20);
    RESET;
    RSlotThenBase(o, 1, 2, vc, b0);
    CHECK(L[0].slot == 0x11c && L[0].a == 1 && L[0].b == 2);
    RESET;
    RBaseThenTwoSlots(o, 1, 2, 3, vc, b4);
    CHECK(gb == 6 && nl == 2 && L[0].slot == 0x80 && L[1].slot == 0x98);
    RESET;
    RCloseEmbedded(o, vc);
    CHECK(L[0].self == o + 0xc && L[1].self == o + 0x28 && L[1].slot == 0x2c);
    w32(o + 0x114, 0x3000);
    RESET;
    RBracketedBase(&G, o, 1, 2, 3, vc, b4);
    CHECK(nl == 2 && L[0].self == 0x3000 && L[0].a == 1 && L[1].a == 0 && L[1].slot == 0xbc && gb == 6);
    w32(o + 0x108, 0x4000);
    RESET;
    CHECK(RSlotThenReturnBase(&G, o, 1, 2, vc, b3) == o + 3 && L[0].self == 0x4000 && L[0].slot == 0x24 && L[0].a == 1);
    w32(o + 4, 0x5000);
    w32(o + 0x28, 0x6000);
    RESET;
    RFirstThenSlot(&G, o, vc, f2);
    CHECK(ga == 0x5000 && gb == 0x6000 && L[0].self == 0x5000 && L[0].slot == 0xc);
    RESET;
    RAlertSlot(o, 7, 8, vc);
    CHECK(L[0].slot == 0x50 && L[0].a == 2 && L[0].b == 0x2200000 && L[0].c == 1 && L[0].d == 7 && L[0].e == 8);
    RESET;
    CHECK(RSlotWithBool(o, 4, 'x', 5, vc) == 0 && L[0].slot == 0x2c && L[0].b == 1 && L[0].c == 5);
    RSlotWithBool(o, 4, 0, 5, vc);
    CHECK(L[1].b == 0);
    RESET;
    CHECK(RSlotFive(o, 1, 2, 3, 4, 5, vc) == 0 && L[0].slot == 0x28 && L[0].e == 5);
    w32(0x7000, 0xabc);
    RESET;
    CHECK(RSlotThenCopyWord(&G, o, 1, 0x7000, 3, 4, 0x7100, vc) == 0 && L[0].slot == 0x1c && r32(0x7100) == 0xabc);
    ret = 0x1ffff;
    RESET;
    CHECK(RSlotShort(o, 3, vc) == -1 && L[0].slot == 0x10);
    w32(o + 8, 0x8000);
    ret = 55;
    RESET;
    CHECK(RSlotOfLink(&G, o, 3, vc) == 55 && L[0].self == 0x8000 && L[0].slot == 8);
    RESET;
    RSlot40(o, 1, 2, 3, 4, vc);
    CHECK(L[0].slot == 0x40 && L[0].d == 4);
    RSlot44(o, 1, 2, vc);
    CHECK(L[1].slot == 0x44 && L[1].b == 2);
    ret = 77;
    RESET;
    RSlotThenBaseOnVirtual(&G, o, vc, b2);
    CHECK(L[0].self == o + 0x40 && L[0].slot == 0xe4 && ga == o + 0x40 && gb == 77);
    ret = 0x9000;
    w32(0x9000 + 0x28, 61);
    RESET;
    CHECK(RSlot0Field28(&G, o, vc) == 61 && L[0].slot == 0);
    RESET;
    RSlot0Then28(o, vc);
    CHECK(L[1].self == 0x9000 && L[1].slot == 0x28);
    ret = 5;
    w32(o + 0x5c, 10);
    RESET;
    RStoreMade75(&G, o, vc, mk);
    CHECK(L[0].slot == 8 && r32(o + 0x58) == 10 + 5 + o + 4);
    if (!fails) printf("rleaf75 ok\n");
    return fails != 0;
}
