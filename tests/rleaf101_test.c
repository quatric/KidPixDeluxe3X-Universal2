#include "../src/Engine/RLeaf101.h"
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
        memset(M, 0, 0x10000);                                                                                         \
    } while (0)

int main(void)
{
    RESET;
    RInitDerived(&G, 0x100, 0x500, call);
    CHECK(calls == 1 && H[0][0] == 0x100 && r32(0x100) == 0x508 && r32(0x158) == 0);
    RESET;
    RInitDerivedArgs(&G, 0x100, 7, 8, 0x500, call, call);
    CHECK(calls == 2 && H[0][1] == 7 && H[0][2] == 0 && H[1][2] == 8 && r32(0x100) == 0x508);

    RESET;
    w32(0x300, 0);
    CHECK(RFetchCallbackResult(&G, 0x100, 0x300, 0x304, call) == 1 && calls == 0);
    w32(0x300, 0x900);
    w32(0x304, 5);
    ret = 0x77;
    CHECK(RFetchCallbackResult(&G, 0x100, 0x300, 0x304, call) == 0 && r32(0x100) == 0x77 && H[0][0] == 0x900 &&
          H[0][1] == 5);

    RESET;
    w32(0x100 + 0x18, 0x200);
    RDtorSlot4(&G, 0x100, 0x363028, 0x18, call, vc);
    CHECK(r32(0x100) == 0x363028 && vcalls == 1 && V[0][0] == 0x200 && V[0][1] == 4 && calls == 1);

    RESET;
    w32(0x400, 0x500);
    RPushNode(&G, 0x400, 0x600);
    CHECK(r32(0x600) == 0x500 && r32(0x400) == 0x600);

    RESET;
    RInitFloatDefaults(&G, 0x100, 0x500);
    CHECK(r32(0x104) == 0x3f000000 && r32(0x108) == 0x3f800000 && r32(0x10c) == 3 && r32(0x100) == 0x508);

    RESET;
    w32(0x100, 9);
    w32(0x110, 9);
    RInitStringBuf(&G, 0x100, 5, 0x500, call);
    CHECK(r32(0x100) == 0 && r32(0x110) == 0 && r32(0x114) == 0x50c && calls == 1);
    RESET;
    RInitStringBuf(&G, 0x100, 0, 0x500, call);
    CHECK(calls == 0);

    RESET;
    ret = 0x800;
    RInitZeroBuffer(&G, 0x100, 16, call, call);
    CHECK(r32(0x104) == 0x800 && r32(0x100) == 0x355b28 && calls == 2 && H[1][0] == 0x800 && H[1][2] == 16);

    RESET;
    w32(0x100 + 8, 1);
    w32(0x100 + 4, 0x700);
    RDtorBuffer(&G, 0x100, call, call, call);
    CHECK(r32(0x108) == 0 && r32(0x104) == 0 && calls == 3);

    RESET;
    w32(0x100 + 0x48, 0x700);
    RDtorPair(&G, 0x100, call, call, call, call, call);
    CHECK(r32(0x148) == 0 && calls == 5 && H[0][1] == 1 && r32(0x100) == 0x34b9a8);

    RESET;
    w32(0x100 + 0x3c, 0x200);
    w32(0x100 + 0x40, 0x300);
    RDtorOwner(&G, 0x100, call, call, call, vc);
    CHECK(calls == 3 && vcalls == 1 && r32(0x100) == 0x34b928);

    RESET;
    w32(0x100 + 0x20, 9);
    RInitHeader(&G, 0x100, 5, 0x60);
    CHECK(r32(0x100) == 5 && r32(0x110) == 0x60 && r32(0x124) == 0 && r32(0x120) == 0);

    RESET;
    RInitWindow(&G, 0x100, 3, 0x500, call);
    CHECK(r32(0x100) == 0x508 && r32(0x1f0) == 0x5e4 && calls == 1);
    RESET;
    RInitRing(&G, 0x100, 0x500);
    CHECK(r32(0x100) == 0x50c && r32(0x104) == 0x50c && r32(0x120) == 0);
    RESET;
    RInitNode(&G, 0x100, 4, call);
    CHECK(r16(0x104) == 4 && r32(0x100) == 0x363cf8 && H[0][0] == 0x11c && r16(0x12c) == 0);
    RESET;
    w32(0x100 + 8, 0x500);
    w32(0x100 + 0xc, 0x600);
    RDtorLists101(&G, 0x100, call, call, call, call, call);
    CHECK(calls == 6 && H[2][0] == 0x500 && H[3][0] == 0x600 && r32(0x100) == 0x355a10);

    RESET;
    w32(0x3000, 10);
    w32(0x3004, 11);
    w32(0x3008, 12);
    CHECK(RSystemVersion(&G, 0x100, 0x3000, call) == 0x100 && calls == 0 && r32(0x108) == 12);
    RESET;
    RSystemVersion(&G, 0x100, 0x3000, call);
    CHECK(calls == 3 && H[1][0] == 0x73797332 && H[2][1] == 0x3008);

    RESET;
    vret = 1;
    ret = 0x80000000u;
    RStoreSigned64(&G, 0x100, 0x400, call, call, vc);
    CHECK(r32(0x400) == 0x80000000u && r32(0x404) == 0xffffffffu && calls == 2);
    RESET;
    vret = 0;
    RStoreSigned64(&G, 0x100, 0x400, call, call, vc);
    CHECK(calls == 1);

    RESET;
    vret = 1;
    RGuardedCall(&G, 0x100, call, vc);
    CHECK(vcalls == 2 && V[0][0] == 0x14c && V[1][1] == 0xc && calls == 1);

    RESET;
    w32(0x100 + 0xb4, 0x200);
    ret = 0x300;
    w32(0x380, 0x400);
    w32(0x480, 0x1234);
    CHECK(RCastedField(&G, 0x100, call) == 0x1234);
    RESET;
    CHECK(RCastedField(&G, 0x100, call) == 0 && calls == 0);

    RESET;
    w32(0x2000, 0x3000);
    ret = 0x300;
    w32(0x380, 0x44);
    RToggleActive(&G, 0x1000, 0x2000, 1, call, call, call);
    CHECK(r16(0x304c) == 1 && calls == 3 && H[2][0] == 0x44);

    printf(fails ? "FAILED %d\n" : "OK\n", fails);
    return fails != 0;
}
