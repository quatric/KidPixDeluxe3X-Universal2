#include "../src/Engine/RLeaf103.h"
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
    w32(0x100 + 500, 0x700);
    w32(0x100 + 0x200, 9);
    w16(0x100 + 0x6a, 2);
    ret = 3;
    RShowRowsFrom(&G, 0x100, 0, call, call, call);
    CHECK(calls == 5 && H[0][1] == 9 && H[1][1] == 3 && H[3][1] == 4);
    RESET;
    w16(0x100 + 0x6a, 0);
    RShowRowsFrom(&G, 0x100, 5, call, call, call);
    CHECK(calls == 1 && H[0][1] == 5);

    RESET;
    w32(0x100 + 0x54, 1);
    vret = 0;
    CHECK(RAdvanceUntil(&G, 0x100, 1, 2, 3, 0x400, vc) == 0 && vcalls == 1);
    RESET;
    w32(0x100 + 0x54, 1);
    vret = 1;
    CHECK(RAdvanceUntil(&G, 0x100, 2, 2, 3, 0x400, vc) == 0 && vcalls == 3 && V[1][1] == 0x1c && V[1][2] == 2 &&
          V[2][1] == 0xc && M[0x400] == 0);

    RESET;
    w32(0x100 + 0x3c, 0x200);
    w32(0x100 + 0x40, 0x300);
    rets[0] = 1;
    rets[1] = 1;
    rets[2] = 0;
    nrets = 3;
    RDtorQueue(&G, 0x100, call, call, call, call, call, call, call, call);
    CHECK(r32(0x13c) == 0 && r32(0x140) == 0 && r32(0x100) == 0x34b8a8 && calls >= 8);

    RESET;
    w32(0x2000, 0x3000);
    w32(0x3000 + 0x104 + 5 * 4, 0x800);
    ret = 5;
    w32(0x804, 0x10);
    M[0x810] = 0x12;
    M[0x811] = 0x34;
    M[0x812] = 0x56;
    M[0x813] = 0x78;
    CHECK(RReadSwappedPair(&G, 0x2000, 0, 0x400, 0x402, call) == 1 && H[0][0] == 20000);
    CHECK(r16(0x400) == 0x1234 && r16(0x402) == 0x5678);
    RESET;
    w32(0x2000, 0x3000);
    CHECK(RReadSwappedPair(&G, 0x2000, 0, 0x400, 0x402, call) == 0);

    RESET;
    w32(0x200 + 0x28, 0x300);
    w16(0x300 + 0x20, 4);
    RInitChunkShared(&G, 0x100, 0x200);
    CHECK(r16(0x104) == 6 && r32(0x100) == 0x363fe8 && r32(0x128) == 0x300 && r16(0x320) == 5);
    RESET;
    RInitChunkKind(&G, 0x100, 0x16);
    CHECK(r32(0x138) == 2 && r16(0x104) == 0x16 && r32(0x100) == 0x363e68);
    RInitChunkKind(&G, 0x100, 2);
    CHECK(r32(0x138) == 1);
    RInitChunkKind(&G, 0x100, 7);
    CHECK(r32(0x138) == 0);
    RInitChunkKind(&G, 0x100, 0x20);
    CHECK(r32(0x138) == 3);
    RESET;
    RInitChunkSized(&G, 0x100, 0x30, call);
    CHECK(r32(0x128) == 2 && H[0][0] == 0x130 && r32(0x100) == 0x363ea8);
    RInitChunkSized(&G, 0x100, 10, call);
    CHECK(r32(0x128) == 1);

    RESET;
    w32(0x100, 0x1000);
    w32(0x1000 - 0xc, 0);
    ret = 3;
    vret = 0x55;
    CHECK(RMatchStatusOr(&G, 0x100, 0x400, 0x404, 3, 1, 2, call, call, vc) == 1 && r32(0x400) == 0x55 && calls == 1);
    ret = 3;
    calls = 0;
    nrets = 2;
    rets[0] = 9;
    rets[1] = 0x77;
    CHECK(RMatchStatusOr(&G, 0x100, 0x400, 0x404, 4, 1, 2, call, call, vc) == 0x77 && calls == 2 && H[1][0] == 0x100 &&
          H[1][5] == 2);

    RESET;
    ret = 0x40;
    CHECK(RMakeHandle(&G, 0x400, 0x500, 16, call, call, call, call, call, call) == 0 && r32(0x400) == 0x40 &&
          calls == 4);
    RESET;
    nrets = 3;
    rets[0] = 5;
    rets[1] = 0;
    rets[2] = 0x66;
    CHECK(RMakeHandle(&G, 0x400, 0x500, 16, call, call, call, call, call, call) == 0x66 && r32(0x400) == 0 &&
          calls == 4 && H[3][0] == 5);
    RESET;
    ret = 0;
    CHECK(RMakeHandle(&G, 0x400, 0x500, 16, call, call, call, call, call, call) == 0 && calls == 2);

    RESET;
    RPickDispatch(0x100, 7, vc);
    CHECK(vcalls == 2 && V[0][1] == 0xa4 && V[1][1] == 0x114);
    RPickDispatch(0x100, 1, vc);
    CHECK(V[2][1] == 0xa8 && V[3][1] == 0x118);

    RESET;
    w32(0x100 + 0x50, 0x1000);
    w32(0x100 + 0x54, 0x1010);
    w32(0x100 + 4, 0x77);
    w32(0x100 + 0x5c, 1);
    RMoveItems(&G, 0x100, 0x400, call, call, call);
    CHECK(calls == 3 && H[1][1] == 4 && H[2][1] == 0x1000 && H[2][2] == 0x1010 && r32(0x400) == 0x77 &&
          r32(0x154) == 0x1000 && r32(0x15c) == 0);
    RESET;
    w32(0x100 + 0x50, 8);
    w32(0x100 + 0x54, 8);
    RMoveItems(&G, 0x100, 0x400, call, call, call);
    CHECK(calls == 0);

    RESET;
    w32(0x100 + 0x70, 0x300);
    ret = 0x900;
    w16(0x900 + 0x10, 2);
    vret = 4;
    RLookupAndStore103(&G, 0x100, -1, 0x2000, call, call, call, vc);
    CHECK(H[1][1] == 5 && r32(0x17c) == 0x900 && H[2][1] == 0x58a);
    RESET;
    w32(0x100 + 0x70, 0x300);
    ret = 0x900;
    w16(0x900 + 0x10, 0);
    RLookupAndStore103(&G, 0x100, 3, 0x2000, call, call, call, vc);
    CHECK(r32(0x17c) == 0 && vcalls == 0 && H[1][1] == 4);

    RESET;
    w16(0x100 + 0xc, 5);
    CHECK(RFindInChildren(&G, 0x100, 5, vc) == 0x100);
    w32(0x100 + 0x14, 0x400);
    w32(0x404, 0x500);
    w32(0x408, 0x508);
    w32(0x500, 0x300);
    w32(0x504, 0x310);
    vret = 0;
    CHECK(RFindInChildren(&G, 0x100, 6, vc) == 0 && vcalls == 2);
    vret = 9;
    vcalls = 0;
    CHECK(RFindInChildren(&G, 0x100, 6, vc) == 9 && V[0][0] == 0x300 && V[0][1] == 0x74 && V[0][2] == 6);

    RESET;
    w32(0x100 + 0x58, 0x300);
    w32(0x100 + 0x4c, 0x44);
    vret = 0x55;
    ret = 0;
    RRunHandler(&G, 0x100, 0, call, call, call, vc);
    CHECK(calls == 3 && vcalls == 2 && V[1][1] == 0xc && V[1][2] == 1 && H[1][0] == 0x44 && H[1][1] == 0x55);
    RESET;
    w32(0x100 + 0x58, 0x300);
    vret = 0;
    RRunHandler(&G, 0x100, 0, call, call, call, vc);
    CHECK(calls == 0 && vcalls == 1);

    RESET;
    RInitDirectory(&G, 0x100, 5, 0, 0xaaa, 0xbbb);
    CHECK(r32(0x108) == 5 && r32(0x104) == 0xaaa && r32(0x118) == 0x110 && r32(0x100) == 0x34b428 &&
          r32(0x100 + 0x911 * 4) == 0);
    RInitDirectory(&G, 0x100, 5, 1, 0xaaa, 0xbbb);
    CHECK(r32(0x104) == 0xbbb && r32(0x124) == 1);

    RESET;
    w32(0x100 + 4, 0x600);
    w32(0x400, 7);
    ret = 0x700;
    CHECK(RFetchHandle(&G, 0x100, 0x400, 8, 1, call, call, call, call, vc) == 0 && r32(0x400) == 0x600 && vcalls == 1 &&
          V[0][1] == 0x10);
    RESET;
    w32(0x100 + 4, 0x600);
    ret = 0x700;
    CHECK(RFetchHandle(&G, 0x100, 0x400, 8, 0, call, call, call, call, vc) == 0x700 && calls == 3);
    RESET;
    CHECK(RFetchHandle(&G, 0x100, 0x400, 8, 0, call, call, call, call, vc) == 0x27a7);

    RESET;
    w32(0x2000, 0x3000);
    w32(0x3000, 0x3100);
    w32(0x3100, 0x3000);
    w32(0x3108, 0x500);
    vret = 1;
    ret = 0x44;
    CHECK(RVisitObjects(&G, 0x2000, 7, call, vc) == 0x44 && vcalls == 3 && H[0][0] == 0x500 && H[0][1] == 7);

    RESET;
    w32(0x160, 0xff);
    w32(0x100 + 0x60, 0xff);
    RInitRecordList(&G, 0x100);
    CHECK(r32(0x100) == 0x35e0e8 && r16(0x114) == 0x21 && r32(0x160) == 0xf0 && r32(0x15c) == 0 && r32(0x118) == 0);

    RESET;
    w32(0x100, 0x2000);
    w32(0x104, 0x2100);
    w32(0x108, 5);
    w32(0x10c, 0x2200);
    w32(0x110, 7);
    w32(0x300, 0xabcd);
    w32(0x304, 2);
    w32(0x308, 3);
    CHECK(RAdvanceCursors(&G, 0x100, 0x300) == 0);
    CHECK(r32(0x2000) == 0xabcd && r16(0x2008) == 5 && r16(0x2010) == 7 && r32(0x2004) == 0x2100 &&
          r32(0x200c) == 0x2200);
    CHECK(r32(0x100) == 0x2014 && r32(0x104) == 0x2100 + 2 + 8 && r16(0x108) == 5 + 2 + 8 &&
          r32(0x10c) == 0x2200 + 2 + 12 && r16(0x110) == 7 + 2 + 12 && r16(0x2100) == 0);

    RESET;
    w32(0x100 + 0x230, 0x300);
    vret = 0x1ff;
    RQueryFour(&G, 0x100, 0x400, 0x401, 0x402, 0x403, vc);
    CHECK(vcalls == 4 && V[0][2] == 0xca0001 && V[3][2] == 0x770001 && M[0x400] == 0xff && M[0x403] == 0xff);

    RESET;
    w32(0x100 + 2, 0x9);
    w16(0x100 + 0xe, 0);
    ret = 0x300;
    RDispatchByFlag(&G, 0x100, 0x2000, call, vc);
    CHECK(vcalls == 1 && V[0][1] == 0xc4 && r32(0x2000) == 0);
    RESET;
    w16(0x100 + 0xe, 1);
    ret = 0x300;
    RDispatchByFlag(&G, 0x100, 0x2000, call, vc);
    CHECK(V[0][1] == 0xc && r32(0x2000) == 0x300);
    RESET;
    RDispatchByFlag(&G, 0x100, 0x2000, call, vc);
    CHECK(vcalls == 0);

    RESET;
    ret = 0x2000;
    CHECK(RFreeChainNode(&G, 0, call, call, call) == 0x296a && r32(0x2000) == 0x296a);
    RESET;
    w32(0x100, 0x43464748);
    w32(0x100 + 4, 5);
    w32(0x100 + 8, 0x200);
    w32(0x100 + 0xc, 0x300);
    w32(0x300 + 8, 0);
    ret = 0x2000;
    CHECK(RFreeChainNode(&G, 0x100, call, call, call) == 0 && r32(0x20c) == 0x300 && r32(0x308) == 0x200 &&
          r32(0x100) == 0 && r32(0x2000) == 0);
    RESET;
    w32(0x100, 0x43464748);
    w32(0x100 + 8, 0x200);
    ret = 0x2000;
    RFreeChainNode(&G, 0x100, call, call, call);
    CHECK(r32(0x2030) == 0x200);

    RESET;
    ret = 0x2000;
    CHECK(RFreeTimerNode(&G, 0, call, call) == 0x2714 && r32(0x2050) == 0x2714);
    RESET;
    ret = 0x2000;
    w32(0x100 + 8, 0x200);
    w32(0x100 + 0xc, 0x300);
    CHECK(RFreeTimerNode(&G, 0x100, call, call) == 0 && r32(0x308) == 0x200 && r32(0x20c) == 0x300 && r32(0x2050) == 0);
    RESET;
    ret = 0x2000;
    w32(0x100 + 0xc, 0x300);
    RFreeTimerNode(&G, 0x100, call, call);
    CHECK(r32(0x2064) == 0x300);

    RESET;
    M[0x500] = 1;
    M[0x501] = 2;
    M[0x502] = 3;
    M[0x503] = 4;
    M[0x504] = 0xaa;
    M[0x505] = 0xbb;
    M[0x506] = 0xcc;
    M[0x507] = 0xdd;
    ret = 0x99;
    CHECK(RParseSwappedRecord(&G, 0x100, 0x500, 20, 0x400, 8, call) == 1);
    CHECK(r32(0x104) == 0x01020304 && r16(0x10c) == (int16_t)0xaabb && r16(0x108) == (int16_t)0xccdd &&
          r32(0x100) == 0x99 && H[0][1] == 12 && r32(0x400) == 8);
    CHECK(RParseSwappedRecord(&G, 0x100, 0x500, 4, 0x400, 8, call) == 0);

    RESET;
    w32(0x100 + 4, 0x01020304);
    w16(0x100 + 0xc, (int16_t)0xaabb);
    w16(0x100 + 8, (int16_t)0xccdd);
    w32(0x100, 6);
    ret = 1;
    CHECK(RWriteSwappedRecord(&G, 0x100, 0x500, 20, 0x400, 8, call) == 1 && M[0x500] == 1 && M[0x503] == 4 &&
          M[0x504] == 0xaa && M[0x507] == 0xdd && r32(0x400) == 8);
    RESET;
    ret = 0;
    CHECK(RWriteSwappedRecord(&G, 0x100, 0x500, 20, 0x400, 8, call) == 0);

    printf(fails ? "FAILED %d\n" : "OK\n", fails);
    return fails != 0;
}
