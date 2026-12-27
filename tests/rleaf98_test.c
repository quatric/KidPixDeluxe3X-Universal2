#include "../src/Engine/RLeaf98.h"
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
    /* RDispatchThree2 / 4 */
    RESET;
    w32(0x100 + 0x5c, 0x200);
    w32(0x200 + 0x30, 7);
    w32(0x200 + 0x34, 8);
    w32(0x200 + 0x38, 9);
    ret = 5;
    RDispatchThree2(&G, 0x100, 11, 12, call, call, call, vc);
    CHECK(calls == 5);
    CHECK(H[1][0] == 5 && H[1][1] == 0x100 && H[1][2] == 11 && H[1][3] == 12);
    CHECK(vcalls == 1 && V[0][1] == 4 && V[0][2] == 5);
    RESET;
    w32(0x100 + 0x5c, 0x200);
    w32(0x200 + 0x38, 9);
    RDispatchThree4(&G, 0x100, 1, 2, 3, 4, call, call, call, vc);
    CHECK(calls == 1 && vcalls == 1 && V[0][1] == 8);
    RESET;
    RDispatchThree2(&G, 0x100, 1, 2, call, call, call, vc);
    CHECK(calls == 0 && vcalls == 0);

    /* RMoveOverlap */
    RESET;
    w32(0x300, 2);
    w32(0x304 + 4, 16);
    w32(0x304 + 8, 0x1000);
    w32(0x304 + 12 + 4, 8);
    w32(0x304 + 12 + 8, 0x2000);
    w32(0x400, 2);
    w32(0x404 + 4, 4);
    w32(0x404 + 8, 0x3000);
    w32(0x404 + 12 + 4, 8);
    w32(0x404 + 12 + 8, 0x2000);
    RMoveOverlap(&G, 0x300, 0x400, call);
    CHECK(calls == 1 && H[0][0] == 0x1000 && H[0][1] == 0x3000 && H[0][2] == 4);

    /* RRefreshAfterQuery */
    RESET;
    w32(0x500 + 0x1e8 - 0x1e8, 0);
    for (int k = 0; k < 10; k++)
        w32(0x600 + k * 4, 100 + k);
    w8(0x500 + 0xd, 1);
    w32(0x500 + 0xf4, 0x77);
    vret = 0x600;
    CHECK(RRefreshAfterQuery(&G, 0x500, 1, 2, 3, 4, call, call, call, vc) == 0);
    CHECK(r32(0x500 + 0x1e8) == 100 && r32(0x500 + 0x1e8 + 36) == 109 && r32(0x500 + 0xf4) == 0);
    CHECK(calls == 3 && H[1][0] == 0x77 && H[2][0] == 0x500);
    RESET;
    ret = 3;
    CHECK(RRefreshAfterQuery(&G, 0x500, 1, 2, 3, 4, call, call, call, vc) == 3 && vcalls == 0);

    /* RStatusMessage */
    RESET;
    CHECK(RStatusMessage(&G, 0x100, 0, vc) == 0xffffffce);
    w16(0x102, -3);
    w32(0x104, 0xfffffffc);
    CHECK(RStatusMessage(&G, 0x100, 5, vc) == 1);
    w32(0x104, 5);
    CHECK(RStatusMessage(&G, 0x100, 5, vc) == 0);
    w16(0x102, -2);
    CHECK(RStatusMessage(&G, 0x100, 5, vc) == 0 && vcalls == 2 && V[0][1] == 0x10 && V[1][1] == 4);
    w16(0x102, -4);
    ret = 9;
    CHECK(RStatusMessage(&G, 0x100, 5, vc) == 9);
    w16(0x102, 1);
    CHECK(RStatusMessage(&G, 0x100, 5, vc) == 0x80008002);

    /* RFillDefaultCallbacks */
    RESET;
    w32(0x100 + 0x18, 0x55);
    CHECK(RFillDefaultCallbacks(&G, 0x100) == 1);
    CHECK(r32(0x100 + 0x50) == 0x21535a && r32(0x100 + 0x18) == 0x55 && r32(0x100 + 0x40) == 0x2142fa);

    /* RSetTrackedValue */
    RESET;
    w32(0x100 + 0x128, 4);
    w8(0x2000, 1);
    w8(0x100 + 0x124, 1);
    ret = 1;
    RSetTrackedValue(&G, 0x100, 1, 0x2000, call, call, call, call, vc);
    CHECK(r32(0x100 + 0x128) == 1 && vcalls == 1 && V[0][1] == 0xac);
    CHECK(calls == 4 && H[0][1] == 4 && H[1][1] == 1 && H[3][1] == 0);
    RESET;
    w8(0x2000, 0);
    w32(0x100 + 0x128, 4);
    RSetTrackedValue(&G, 0x100, 1, 0x2000, call, call, call, call, vc);
    CHECK(r32(0x100 + 0x128) == 0 && vcalls == 0 && calls == 3 && H[1][1] == 0);

    /* RResizeBuffer */
    RESET;
    w32(0x100 + 8, 0x900);
    ret = 0x950;
    RResizeBuffer(&G, 0x100, 64, call, call, vc);
    CHECK(r32(0x100 + 0xc) == 64 && r32(0x100 + 8) == 0x950 && calls == 1);
    RESET;
    w32(0x100 + 8, 0x900);
    w32(0x100 + 0xc, 32);
    w32(0x100 + 0x14, 1);
    vret = 0x700;
    RResizeBuffer(&G, 0x100, 64, call, call, vc);
    CHECK(r32(0x100 + 8) == 0 && r32(0x100 + 0x14) == 0 && calls == 1);
    CHECK(H[0][0] == 0x700 && H[0][1] == 0x900 && H[0][2] == 32);

    /* RSetOptionalPair */
    RESET;
    w32(0x100 + 0x40, 0x800);
    w32(0x900, 0xaa);
    w32(0x904, 0xbb);
    RSetOptionalPair(&G, 0x100, 5, -2, 0x42, 0x900, 0, call, vc);
    CHECK(r32(0x800) == 0x42 && r32(0x804) == 0xaa && M[0x80c] == 1 && M[0x80d] == 0);
    CHECK(calls == 1 && H[0][1] == 5 && H[0][2] == 0xfffffffe && vcalls == 1 && V[0][1] == 0x50);
    RESET;
    ret = 1;
    w32(0x100 + 0x40, 0x800);
    w32(0x904, 0xbb);
    RSetOptionalPair(&G, 0x100, 5, 0, 1, 0, 0x904, call, vc);
    CHECK(M[0x80c] == 0 && M[0x80d] == 1 && r32(0x808) == 0xbb && vcalls == 0);

    /* RAssignRecord */
    RESET;
    w32(0x100 + 8, 0x11);
    w32(0x100 + 0xc, 0);
    w32(0x200 + 8, 0x22);
    w32(0x200 + 0xc, 0);
    w16(0x200 + 0x10, 3);
    w16(0x200 + 0x12, 4);
    ret = 0x66;
    CHECK(RAssignRecord(&G, 0x100, 0x200, call, call, call) == 0x100);
    CHECK(r32(0x108) == 0x66 && r32(0x10c) == 0 && r16(0x110) == 3 && r16(0x112) == 4 && calls == 3);
    RESET;
    CHECK(RAssignRecord(&G, 0x100, 0x100, call, call, call) == 0x100 && calls == 0);

    /* RSelectNameString */
    RESET;
    {
        uint32_t s[6] = {10, 11, 12, 13, 14, 15};
        CHECK(RSelectNameString(7, 0x100, 5, s, call, call) == 7 && H[0][1] == 14 && H[0][2] == 1);
        RESET;
        RSelectNameString(7, 0x100, 6, s, call, call);
        CHECK(H[0][1] == 15);
        RESET;
        RSelectNameString(7, 0x100, 9, s, call, call);
        CHECK(H[0][1] == 0x1ec && H[0][2] == 9);
    }

    /* RSetShownFlag */
    RESET;
    w32(0x100, 0x1000);
    w32(0x1000 - 0xc, 0);
    w8(0x100 + 0xfa, 0);
    w32(0x100 + 0x1c, 0x33);
    ret = 1;
    vret = 1;
    RSetShownFlag(&G, 0x100, 1, call, call, call, call, call, vc);
    CHECK(M[0x100 + 0xfa] == 1 && calls == 4 && H[1][0] == 0x100 && H[2][0] == 0x33);
    RESET;
    vret = 1;
    ret = 0;
    w32(0x100, 0x1000);
    w32(0x100 + 0x1c, 0x33);
    w8(0x100 + 0xfa, 1);
    RSetShownFlag(&G, 0x100, 0, call, call, call, call, call, vc);
    CHECK(calls == 2 && H[1][0] == 0x33);
    RESET;
    w8(0x100 + 0xfa, 1);
    RSetShownFlag(&G, 0x100, 1, call, call, call, call, call, vc);
    CHECK(calls == 0 && vcalls == 0);

    /* RDispatchByKind */
    RESET;
    w32(0x2000, 0x300);
    vret = 0xffff;
    CHECK(RDispatchByKind(&G, 0x2000, 1, 2, 3, vc) == -1 && V[0][1] == 0x50 && V[0][4] == 3);
    RDispatchByKind(&G, 0x2000, 1, 2, 9, vc);
    CHECK(V[1][1] == 0x40);

    /* RCheckedStart / RFlagMask */
    RESET;
    ret = 0x1000;
    CHECK(RCheckedStart(&G, 0, call, vc) == 0x29ff && r32(0x1000) == 0x29ff);
    w32(0x104, 0x414f424a);
    w16(0x12a, 1);
    vret = 0;
    ret = 0x1000;
    w32(0x1000, 5);
    CHECK(RCheckedStart(&G, 0x100, call, vc) == 0 && vcalls == 3 && V[1][1] == 0x68 && V[2][1] == 0x3c);
    RESET;
    ret = 0x1000;
    w32(0x104, 0x414f424a);
    vret = 0;
    CHECK(RCheckedStart(&G, 0x100, call, vc) == 0x2a03);
    RESET;
    ret = 0x1000;
    w32(0x104, 0x414f424a);
    vret = 0;
    w16(0x12a, 1);
    w16(0x126, 1);
    w16(0x124, 1);
    w16(0x122, 1);
    CHECK(RFlagMask(&G, 0x100, call, vc) == 0x1b);
    CHECK(RFlagMask(&G, 0, call, vc) == 0xffff);

    printf(fails ? "FAILED %d\n" : "OK\n", fails);
    return fails != 0;
}
