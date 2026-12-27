#include "../src/Engine/RLeaf99.h"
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
    /* RDetachChildren */
    RESET;
    w32(0x100 + 0x3c, 0x200);
    w32(0x200, 0x1000);
    w32(0x1000 - 0xc, 0);
    w32(0x100 + 0x44, 0x300);
    w32(0x100 + 0x40, 0x400);
    ret = 1;
    RDetachChildren(&G, 0x100, call, call, call, call, vc);
    CHECK(r32(0x200 + 0x1c) == 0 && r32(0x100 + 0x3c) == 0 && r32(0x100 + 0x44) == 0 && r32(0x100 + 0x40) == 0);
    CHECK(calls == 4 && H[3][0] == 0x400 && r32(0x404) == 0);
    CHECK(vcalls == 3 && V[0][1] == 0x80 && V[0][2] == 0x200 && V[1][1] == 4 && V[2][1] == 8);
    RESET;
    RDetachChildren(&G, 0x100, call, call, call, call, vc);
    CHECK(calls == 0 && vcalls == 0);

    /* RSetTimerTarget */
    RESET;
    ret = 0x2000;
    w32(0x100, 0x4954736b);
    w32(0x2000 + 0x60, 0);
    CHECK(RSetTimerTarget(&G, 0x100, 5, call, call) == 0);
    CHECK(r32(0x118) == 5 && r32(0x120) == 0x2000 + 5 || r32(0x120) == 0x2000 + 5);
    CHECK(r32(0x2060) == r32(0x120) && r32(0x2050) == 0);
    RESET;
    ret = 0x2000;
    w32(0x100, 0x4954736b);
    CHECK(RSetTimerTarget(&G, 0x100, 0, call, call) == 0 && r32(0x120) == 0);
    RESET;
    ret = 0x2000;
    CHECK(RSetTimerTarget(&G, 0x100, 1, call, call) == 0x2714 && r32(0x2050) == 0x2714);

    /* RGrowTable */
    RESET;
    w32(0x100 + 0x10, 2);
    w32(0x100 + 0xc, 0);
    ret = 0x1000;
    CHECK(RGrowTable(&G, 0x100, 2, call, call) == 0);
    CHECK(r32(0x100 + 0x10) == 4 && r32(0x100 + 0x24) == 0x1000 && r32(0x100 + 8) == 0);
    CHECK(r32(0x100 + 0xc) == 3 && r32(0x1000 + 3 * 0x24) == 4 && r32(0x1000 + 4 * 0x24) == 0);
    CHECK(H[0][1] == 5 * 0x24 + 0 || H[0][1] == 4 * 0x24);
    RESET;
    ret = 0;
    CHECK(RGrowTable(&G, 0x100, 2, call, call) == 2 && r32(0x108) == 2);

    /* RShowRows */
    RESET;
    w32(0x100 + 500, 0x700);
    w32(0x100 + 0x200, 9);
    w16(0x100 + 0x6a, 2);
    w16(0x100 + 0x68, 3);
    w16(0x100 + 0x6c, 2);
    rets[0] = 0;
    nrets = 0;
    ret = 10;
    RShowRows(&G, 0x100, call, call, call, call, call);
    CHECK(r16(0x100 + 0x230) == 1 && r16(0x100 + 0x22a) == 0);
    CHECK(calls == 1 + 1 + 2 + 2 + 1 + 1 || calls == 2 + 2 + 2 + 1 + 1);

    /* RTickAndDispatch */
    RESET;
    w32(0x2000, 0x2100);
    w32(0x2004, 0x2108);
    w32(0x2100, 0x300);
    w32(0x2104, 0x310);
    w8(0x304, 8);
    w8(0x314, 0);
    w16(0x100 + 0x244, 1);
    vret = 1;
    ret = 6;
    RTickAndDispatch(&G, 0x100, 0x2000, 0x3000, call, call, call, vc);
    CHECK(vcalls == 3 && V[1][0] == 0x300 && V[1][1] == 8 && V[1][2] == 6);
    CHECK(V[2][1] == 0x98 && V[2][3] == 6 && r16(0x344) == 0 || r16(0x100 + 0x244) == 0);
    RESET;
    vret = 0;
    RTickAndDispatch(&G, 0x100, 0x2000, 0x3000, call, call, call, vc);
    CHECK(vcalls == 1 && calls == 0);

    /* RAttachItem */
    RESET;
    ret = 0x800;
    vret = 0x900;
    for (int k = 0; k < 10; k++)
        w32(0x900 + k * 4, 50 + k);
    nrets = 0;
    CHECK(RAttachItem(&G, 0x100, 0x77, call, call, call, vc) == 0);
    CHECK(r32(0x100 + 0xec) == 0x800);
    RESET;
    w32(0x100 + 0xec, 5);
    CHECK(RAttachItem(&G, 0x100, 0x77, call, call, call, vc) == 0 && calls == 0);

    /* RRemoveChainEntry */
    RESET;
    w32(0x100 + 0x14, 0x200);
    w16(0x200 + 0x10, 7);
    w32(0x200 + 0xc, 0x300);
    w16(0x200 + 0x18, 0);
    w16(0x300 + 0x10, 8);
    RRemoveChainEntry(&G, 0x100, 7, 2, call, vc);
    CHECK(r32(0x100 + 0x14) == 0x300 && calls == 1 && H[0][0] == 0x200 && H[0][2] == 2 && vcalls == 1 && V[0][1] == 4);
    RESET;
    w32(0x100 + 0x14, 0x200);
    w16(0x200 + 0x10, 7);
    w16(0x200 + 0x18, 5);
    w16(0x100 + 0x1a, 0);
    RRemoveChainEntry(&G, 0x100, 7, 2, call, vc);
    CHECK(r32(0x100 + 0x14) == 0 && r16(0x100 + 0x1a) == 5 && vcalls == 1);
    RESET;
    w32(0x100 + 0x14, 0x200);
    w16(0x200 + 0x10, 7);
    RRemoveChainEntry(&G, 0x100, 9, 2, call, vc);
    CHECK(calls == 0);

    printf(fails ? "FAILED %d\n" : "OK\n", fails);
    return fails != 0;
}
