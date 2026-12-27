#include "../src/Engine/RLeaf102.h"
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
    for (int k = 0; k < 5; k++)
        w32(0x500 + k * 4, 10 + k);
    RCopyFive(&G, 0x100, 0x500);
    CHECK(r32(0x100) == 10 && r32(0x110) == 14 && r32(0x114) == 0);

    RESET;
    {
        uint32_t ids[3] = {0x1000, 0x1100, 0x1200}, offs[3] = {0, 0, 4};
        w32(0x300 + 4, 0x1200);
        CHECK(RQueryInterface(&G, 0x100, 0x300, 0x400, 3, ids, offs, 8, vc) == 0 && r32(0x400) == 0x104 &&
              vcalls == 1 && V[0][1] == 8);
        w32(0x300 + 4, 0x9999);
        CHECK(RQueryInterface(&G, 0x100, 0x300, 0x400, 3, ids, offs, 8, vc) == 8 && r32(0x400) == 0 && vcalls == 1);
    }

    RESET;
    w32(0x100 + 4, 2);
    w32(0x100 + 8, 0x700);
    RReleaseCallback(&G, 0x100, call);
    CHECK(calls == 0 && r32(0x104) == 1);
    RReleaseCallback(&G, 0x100, call);
    CHECK(calls == 1 && H[0][0] == 0x700 && H[0][1] == 0x100);

    RESET;
    w16(0x100 + 0x10, 1);
    w32(0x100 + 0x28, 0x900);
    w32(0x100 + 0x2c, 5);
    RDtorCounted(&G, 0x100, call, call);
    CHECK(r16(0x110) == 0 && r32(0x128) == 0 && r32(0x12c) == 0 && calls == 2 && H[0][0] == 0x900);

    RESET;
    w32(0x100, 0x1000);
    w32(0x1000 - 0xc, 0);
    ret = 3;
    vret = 0x55;
    CHECK(RMatchStatus(&G, 0x100, 0x400, 0x404, 3, call, vc) == 1 && r32(0x400) == 0x55 && r32(0x404) == 0);
    CHECK(RMatchStatus(&G, 0x100, 0x400, 0x404, 4, call, vc) == 0);

    RESET;
    w32(0x100 + 4, 0x200);
    w8(0x200 + 0xd, 1);
    w32(0x200 + 0xa4, 0x42);
    vret = 1;
    RRefreshTarget(&G, 0x100, 0, call, vc);
    CHECK(calls == 1 && H[0][0] == 0x15c && H[0][1] == 0x134 && H[0][2] == 0x42);
    RESET;
    vret = 0;
    w32(0x100 + 4, 0x200);
    w8(0x200 + 0xd, 1);
    RRefreshTarget(&G, 0x100, 7, call, vc);
    CHECK(H[0][2] == 0);
    RESET;
    w32(0x100 + 4, 0x200);
    RRefreshTarget(&G, 0x100, 7, call, vc);
    CHECK(calls == 0);

    RESET;
    w32(0x600 + 12, 1);
    w32(0x600 + 8, 7);
    w32(0x600, 8);
    w32(0x600 + 4, 9);
    w32(0x600 + 20, 11);
    w32(0x600 + 16, 12);
    CHECK(RDispatchEntries(&G, 0x100, 0x600, 2, call, vc) == 0 && vcalls == 1 && V[0][2] == 7 && V[0][3] == 8 &&
          V[0][4] == 9 && V[0][5] == 11);
    CHECK(calls == 2 && H[1][0] == 0x1b8 && H[1][1] == 0x620);

    RESET;
    w32(0x200 + 4, 77);
    RCopyConstruct(&G, 0x100, 0x200, 0x500, call, call);
    CHECK(r32(0x100) == 0x508 && r32(0x104) == 77 && calls == 2 && H[0][0] == 0x108 && H[1][1] == 0x208);

    RESET;
    w32(0x100 + 8, 0x200);
    w32(0x100 + 0xc, 0x300);
    w32(0x100 + 0x14, 0x400);
    RDtorLinked(&G, 0x100, call, call);
    CHECK(r32(0x20c) == 0x300 && r32(0x308) == 0x200 && r32(0x108) == 0 && r32(0x10c) == 0 && calls == 2);

    RESET;
    w32(0x2000, 0x2100);
    w32(0x2104, 0x2200);
    w32(0x2108, 0x2208);
    w32(0x2200, 0x300);
    w32(0x2204, 0x310);
    vret = 0;
    CHECK(RFindHandler(&G, 0x2000, 0x400, 5, vc) == 0 && r32(0x400) == 0 && vcalls == 2);
    RESET;
    w32(0x2000, 0x2100);
    w32(0x2104, 0x2200);
    w32(0x2108, 0x2208);
    w32(0x2200, 0x300);
    w32(0x2204, 0x310);
    vret = 0x77;
    CHECK(RFindHandler(&G, 0x2000, 0x400, 5, vc) == 0x300 && r32(0x400) == 0x77 && V[0][2] == 5 && V[0][1] == 0x74);

    RESET;
    CHECK(RForwardSlot3c(0, vc) == 0xffffd96e);
    vret = 4;
    CHECK(RForwardSlot3c(5, vc) == 4 && V[0][1] == 0x3c);

    RESET;
    w16(0x200 + 0x18, 1);
    w32(0x200 + 8, 0x300);
    RClearAndNotify(&G, 0x200, vc);
    CHECK(r16(0x218) == 0 && vcalls == 1 && V[0][0] == 0x300 && V[0][1] == 0x14);
    RClearAndNotify(&G, 0x200, vc);
    CHECK(vcalls == 1);

    RESET;
    w32(0x100 + 0x14, 5);
    RSetAndNotify(&G, 0x100, 5, vc);
    CHECK(vcalls == 0);
    RSetAndNotify(&G, 0x100, 6, vc);
    CHECK(vcalls == 1 && V[0][1] == 0x2c && r32(0x114) == 6);

    RESET;
    RInitEmptyRing(&G, 0x100);
    CHECK(r32(0x100) == 0x34da10 && r32(0x108) == 0x108 && r32(0x10c) == 0x108 && r16(0x114) == 0);

    RESET;
    w32(0x500, 1);
    w32(0x504, 2);
    w32(0x508, 3);
    w32(0x50c, 4);
    ret = 0x99;
    CHECK(RUuidFromBytes(&G, 0x500, 8, 0x400, call) == 0 && calls == 0);
    CHECK(RUuidFromBytes(&G, 0x500, 16, 0x400, call) == 0x99 && r32(0x400) == 0x10 && H[0][3] == 4);

    RESET;
    RInitCursor(&G, 0x100, 5, 0x200);
    CHECK(r32(0x100) == 0x363a60 && r32(0x114) == 5 && r32(0x10c) == 0x23c && r32(0x110) == 0xffffffff &&
          r32(0x134) == 0);

    RESET;
    w32(0x100, 3);
    w32(0x104, 4);
    w32(0x2000, 8);
    w32(0x2004, 9);
    ret = 1;
    RReleasePair102(&G, 0x100, 0x2000, call, call, call, call);
    CHECK(calls == 4 && r32(0x100) == 8 && r32(0x104) == 9);
    RESET;
    ret = 0;
    RReleasePair102(&G, 0x100, 0x2000, call, call, call, call);
    CHECK(calls == 1);

    RESET;
    ret = 0x800;
    vret = 16;
    CHECK(RAllocRead(&G, 0x100, 0x400, 0x404, call, call, vc) == 0x800);
    CHECK(r32(0x404) == 16 && r32(0x400) == 0x800 && r32(0x800 + 15) == 0x46454542);
    RESET;
    ret = 0;
    vret = 16;
    CHECK(RAllocRead(&G, 0x100, 0x400, 0x404, call, call, vc) == -1);

    RESET;
    w32(0x100 + 0x28, 0x300);
    CHECK(RLoadAndRef(&G, 0x100, 1, 2, 3, 0x600, call, call, vc) == 0 && r16(0x600) == 1 && vcalls == 1 &&
          V[0][0] == 0x300 && calls == 2);
    RESET;
    ret = 5;
    CHECK(RLoadAndRef(&G, 0x100, 1, 2, 3, 0x600, call, call, vc) == 5 && calls == 1);

    RESET;
    w16(0x100 + 0x14, 2);
    w32(0x100 + 0x18, 0x700);
    w32(0x704, 0xa);
    w32(0x70c, 0xb);
    RDtorEntries(&G, 0x100, call, call, call);
    CHECK(calls == 5 && H[1][0] == 0xa && H[2][0] == 0xb && H[3][0] == 0x700 && r32(0x100) == 0x363b48);

    RESET;
    w16(0x200, 1);
    w16(0x202, 2);
    w16(0x204, 11);
    w16(0x206, 22);
    ret = 0x66;
    RInitSurface(&G, 0x100, 0x200, call, call, call);
    CHECK(H[0][0] == 10 && H[0][1] == 20 && H[0][2] == 0x20 && r32(0x104) == 0x66 && r32(0x108) == 0x66 &&
          r16(0x10c) == 1 && calls == 3);

    printf(fails ? "FAILED %d\n" : "OK\n", fails);
    return fails != 0;
}
