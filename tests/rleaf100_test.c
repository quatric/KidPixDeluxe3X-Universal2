#include "../src/Engine/RLeaf100.h"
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
    for (uint32_t w = 0x38; w < 0x11c; w += 2)
        w16(0x400 + w, (int16_t)(w + 1));
    w32(0x400 + 0xe0, 0x1234);
    w32(0x400 + 0x104, 0x5678);
    w16(0x400 + 0x118, 7);
    CHECK(RCopyRecordChain(&G, 0x100, 0x400, call, call) == 0x100);
    CHECK(calls == 10 && H[0][0] == 0x104 && H[1][0] == 0x124 && H[2][0] == 0x13c && H[9][0] == 0x1e4);
    CHECK(r32(0x100 + 0xe0) == 0x1234 && r32(0x100 + 0x104) == 0x5678 && r16(0x100 + 0x118) == 7);

    RESET;
    CHECK(RAssignIfDifferent(&G, 0x100, 0, 5, vc) == 0x27a7 && r32(0x11c) == 0x27a7);
    vret = 0;
    CHECK(RAssignIfDifferent(&G, 0x100, 5, 6, vc) == 0 && vcalls == 4 && V[3][1] == 0xc && r32(0x11c) == 0);
    RESET;
    vret = 1;
    CHECK(RAssignIfDifferent(&G, 0x100, 5, 6, vc) == 0x27a8);

    RESET;
    w32(0x100 + 0x54, 0x1000);
    w16(0x100 + 0x1a6, 5);
    w16(0x500, 3);
    ret = 1;
    vret = 2;
    { /* f returns info pointer 1 -> read short at 1 is not valid; use pointer return via nrets */
        rets[0] = 0x500;
        rets[1] = 1;
        nrets = 2;
        RSyncButtons(&G, 0x100, 0x2000, call, call, call, vc);
    }
    CHECK(calls == 4 && H[2][0] == 0x1000 + 2 * 0xb8 && H[2][1] == 1);
    CHECK(vcalls == 3 && V[1][1] == 0x90 && V[1][2] == 5 && V[1][3] == 2);
    RESET;
    vret = 2;
    rets[0] = 0;
    nrets = 1;
    RSyncButtons(&G, 0x100, 0x2000, call, call, call, vc);
    CHECK(V[1][2] == 0xffffff80 && H[2][1] == 0);

    RESET;
    CHECK(RApplyOptionalValues(&G, 0x100, call, call, call, call) == 0x29ff);
    w32(0x100 + 0x34, 9);
    w32(0x100 + 0x40, 0x800);
    w32(0x800, 0x42);
    w8(0x80c, 1);
    w8(0x80d, 0);
    ret = 0;
    RESET;
    w32(0x100 + 0x34, 9);
    w32(0x100 + 0x40, 0x800);
    w8(0x80c, 1);
    rets[0] = 0x77;
    rets[1] = 0;
    rets[2] = 0;
    rets[3] = 0;
    nrets = 4;
    CHECK(RApplyOptionalValues(&G, 0x100, call, call, call, call) == 0);
    CHECK(calls == 4 && H[2][1] == 0x804 && H[3][1] == 0);

    RESET;
    CHECK(RReadChunk(&G, 0, 0, 0, 0x900, 4, 0, call, call, call, call) == 0xffffffff);
    RESET;
    rets[0] = 0;
    rets[1] = 1;
    rets[2] = 0;
    nrets = 3;
    CHECK(RReadChunk(&G, 0, 5, 10, 0x900, 4, 6, call, call, call, call) == 0 && H[0][1] == 16 && H[1][1] == 1 &&
          H[1][2] == 4);
    RESET;
    CHECK(RReadChunk(&G, 0x700, 0, 0, 0x900, 4, 8, call, call, call, call) == 0 && H[0][1] == 0x708);
    RESET;
    CHECK(RReadChunk(&G, 0, 5, 0, 0x900, 4, 6, call, call, call, call) == 0xffffffd9);
    RESET;
    CHECK(RReadChunk(&G, 0, 0, 0, 0x900, 0, 0, call, call, call, call) == 0);

    printf(fails ? "FAILED %d\n" : "OK\n", fails);
    return fails != 0;
}
