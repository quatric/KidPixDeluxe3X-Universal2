#include "../src/Engine/RLeaf97.h"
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
    } while (0)
static void setupTable(void)
{
    w16(0x1500 + 0x18, 2);
    w32(0x1500 + 0x1c, 0x1600);
    w16(0x1600, 3);
    w32(0x1604, 0x1700);
    w32(0x1700 - 4 + 16, 0x1800);
}
int main(void)
{
    uint32_t o = 0x1000;
    setupTable();
    RESET;
    ret = 0x1500;
    CHECK(RTableCall3Ok(&G, 7, -1, 2, call, call) == 0 && H[2][0] == 0x1800 && H[2][1] == 7 && H[2][2] == 0xffffffff &&
          r32(0x1500) == 0);
    w16(0x1500 + 0x18, 0);
    RESET;
    ret = 0x1500;
    CHECK(RTableCall3Ok(&G, 7, 1, 2, call, call) == 0x2a73 && r32(0x1500) == 0x2a73);
    setupTable();
    RESET;
    ret = 0x1500;
    vret = 0x66;
    CHECK(RTableSlotStore(&G, 0x1c, 9, call, vc) == 0x66 && V[0][0] == 0x1800 && V[0][1] == 0x1c && V[0][2] == 9 &&
          r32(0x1500) == 0x66);
    w16(0x1500 + 0x18, 9);
    RESET;
    ret = 0x1500;
    CHECK(RTableSlotStore(&G, 8, 0, call, vc) == 0x2a73 && vcalls == 0);
    setupTable();
    RESET;
    ret = 0x1500;
    vret = 5;
    CHECK(RTableSlot44(&G, 3, call, vc) == 5 && V[0][1] == 0x44 && V[0][2] == 3 && r32(0x1500) == 0);
    w16(0x1500 + 0x18, 9);
    RESET;
    ret = 0x1500;
    CHECK(RTableSlot44(&G, 3, call, vc) == 0 && r32(0x1500) == 0x2a73);
    setupTable();
    w16(0x1800 + 0x1c, 7);
    RESET;
    ret = 0x1500;
    CHECK(RTableCallClear(&G, 1, 2, call, call) == 0 && r16(0x1800 + 0x1c) == 0 && H[2][1] == 1);
    w16(0x1500 + 0x18, 9);
    RESET;
    ret = 0x1500;
    CHECK(RTableCallClear(&G, 1, 2, call, call) == 0x2a73);
    RESET;
    vret = 1;
    RResetPortState(&G, o, call, call, vc);
    CHECK(r32(o + 0x5c) == 1 && M[o + 0xd9] == 1 && r32(o + 0x24) == 0 && H[0][0] == o + 0x104 && H[1][0] == o &&
          V[0][0] == o + 0x118 && V[1][1] == 0xc);
    RESET;
    vret = 0;
    RResetPortState(&G, o, call, call, vc);
    CHECK(vcalls == 1);
    w32(0x1900, 0xaa);
    w32(0x1904, 0xbb);
    w32(0x1908, 0xcc);
    w32(o + 4, 1);
    RESET;
    vret = 2;
    RToggleAndNotify(&G, o, 0x1900, 0x1904, 0x1908, call, vc);
    CHECK(r32(o + 4) == 2 && V[1][1] == 0x14 && H[0][1] == 0xaa);
    w32(o + 4, 0);
    RESET;
    vret = 2;
    RToggleAndNotify(&G, o, 0x1900, 0x1904, 0x1908, call, vc);
    CHECK(V[1][1] == 0x18 && H[0][1] == 0xbb);
    w32(o + 4, 1);
    RESET;
    vret = 0;
    RToggleAndNotify(&G, o, 0x1900, 0x1904, 0x1908, call, vc);
    CHECK(V[1][1] == 0x1c && H[0][1] == 0xcc && r32(o + 4) == 0);
    w32(o + 0x56c, 0x1a00);
    w32(o + 0x8c, 0x1b00);
    w16(o + 0x90, 2);
    w16(o + 0x70e, 5);
    RESET;
    nrets = 2;
    rets[0] = 6;
    rets[1] = 5;
    RHighlightRows(&G, o, 0x56c, 0x640, 0x8c, 0x90, call, call, call, call, call);
    CHECK(H[0][0] == 0x1a00 && H[0][1] == 0x640 && H[0][3] == 1 && calls == 7 && H[6][1] == 2);
    w32(o + 0x8c, 0);
    RESET;
    RHighlightRows(&G, o, 0x56c, 0x640, 0x8c, 0x90, call, call, call, call, call);
    CHECK(calls == 1);
    w32(o + 0x570, 0x1c00);
    w16(o + 0x574, 3);
    RESET;
    vret = 7;
    RFindRowThenAct(&G, o, 3, call, call, vc);
    CHECK(calls == 1);
    RESET;
    vret = -2 & 0xffff;
    vret = 0xfffe;
    nrets = 3;
    rets[0] = 1;
    rets[1] = 2;
    rets[2] = 3;
    RFindRowThenAct(&G, o, 3, call, call, vc);
    CHECK(calls == 4 && H[1][0] == 0x1c00 + 0xb8);
    RESET;
    vret = 0xfffe;
    ret = 9;
    RFindRowThenAct(&G, o, 3, call, call, vc);
    CHECK(calls == 3);
    RESET;
    CHECK(RValidateAndSubmit(&G, o, 0, 1, call, call, call) == 9);
    RESET;
    ret = 1;
    w32(o + 4, 0);
    CHECK(RValidateAndSubmit(&G, o, 5, 1, call, call, call) == 0x2847);
    RESET;
    nrets = 2;
    rets[0] = 1;
    rets[1] = 0;
    CHECK(RValidateAndSubmit(&G, o, 5, 1, call, call, call) == 1 && calls == 2);
    w32(o + 4, 0x1d00);
    w32(o + 8, 0x1e00);
    w16(o + 0x12, 3);
    w16(o + 0x10, 4);
    RESET;
    nrets = 3;
    rets[0] = 1;
    rets[1] = 0;
    rets[2] = 0x44;
    CHECK(RValidateAndSubmit(&G, o, 5, -1, call, call, call) == 0x44 && H[2][0] == 0x1d00 && H[2][2] == 3 &&
          H[2][3] == 4 && H[2][4] == 5 && H[2][5] == 0xffffffff);
    RESET;
    ret = 0;
    CHECK(RValidateAndSubmit(&G, o, 5, 1, call, call, call) == 9);
    w32(o + 0x40, 0x1f00);
    w16(o + 0x16, 0);
    RESET;
    nrets = 6;
    rets[0] = 1;
    rets[1] = 2;
    rets[2] = 3;
    rets[3] = 4;
    rets[4] = 5;
    rets[5] = 6;
    RLoadAndBind(&G, o, 7, call, call, call, call, call, vc);
    CHECK(r16(o + 0x4a) == 1 && r32(o + 0x2c) == 3 && vcalls == 1 && V[0][1] == 0x14 && calls == 5 && H[4][2] == 3 &&
          H[4][3] == o && H[4][4] == 7);
    w32(o + 0x40, 0);
    RESET;
    ret = 9;
    RLoadAndBind(&G, o, 7, call, call, call, call, call, vc);
    CHECK(H[0][0] == o && H[0][3] == o + 0x40 && H[0][4] == o + 0x2c && vcalls == 0);
    RESET;
    ret = 0;
    RDispatchQueue(&G, 0x2000, call, call, call, call, vc);
    CHECK(calls == 3 && H[2][1] == 100);
    w32(0x2100 + 0x18, 0x2200);
    w32(0x2300 + 0x18, 0);
    w32(0x2300 + 0x14, 0x2400);
    RESET;
    nrets = 4;
    rets[0] = 0x2100;
    rets[1] = 0x2300;
    rets[2] = 0;
    rets[3] = 0;
    RDispatchQueue(&G, 0x2000, call, call, call, call, vc);
    CHECK(vcalls == 1 && V[0][0] == 0x2200 && V[0][1] == 8 && V[0][2] == 0x2100 && H[1][0] == 0x2000 &&
          H[2][0] == 0x2400 && H[2][1] == 0x2300);
    w32(o + 0xc4, 0);
    w32(o + 0xc0, 0);
    w32(o + 200, 0x377);
    w32(o + 0xb0, 0x2500);
    w32(o + 0xac, 0x2600);
    RESET;
    ret = 0x2700;
    RLoadPictures(&G, o, call, call, call, call, vc);
    CHECK(r32(o + 0xc4) == 0x2700 && H[0][1] == 0x46f6 && H[2][1] == 0x46e5 && H[4][0] == 0x2500 && H[4][1] == 0x11 &&
          vcalls == 2 && V[0][0] == 0x2600 && V[0][2] == 0x9f && V[1][1] == 0x50);
    w32(o + 0xc4, 1);
    w32(o + 0xc0, 0);
    w32(o + 200, 5);
    RESET;
    ret = 0x2700;
    RLoadPictures(&G, o, call, call, call, call, vc);
    CHECK(H[0][1] == 0x46ef && calls == 4);
    w16(o + 0x1c, 1);
    w16(o + 0x32, 1);
    w32(o + 0x10, 0x2800);
    RESET;
    nrets = 3;
    rets[0] = 0;
    rets[1] = 0x2900;
    rets[2] = 1;
    CHECK(RTrackAndRelease(&G, o, 0x88, call, call, call, vc) == 1 && r16(o + 0x34) == 0);
    RESET;
    nrets = 3;
    rets[0] = 0;
    rets[1] = 0x2900;
    rets[2] = 0;
    CHECK(RTrackAndRelease(&G, o, 0x88, call, call, call, vc) == 0 && r16(o + 0x34) == 0 && V[0][0] == 0x2800 &&
          V[0][1] == 0x20 && r32(o + 0x10) == 0);
    w16(o + 0x1c, 0);
    CHECK(RTrackAndRelease(&G, o, 0x88, call, call, call, vc) == 0);
    w32(o + 0xf0, 4);
    RESET;
    nrets = 0;
    ret = 0;
    CHECK(RSyncAllItems(&G, o, 1, 2, call, call, call, vc) == 0 && calls == 4 && r32(o + 0xf0) == 0 && vcalls == 1);
    w32(o + 0xf0, 0);
    RESET;
    ret = 0;
    RSyncAllItems(&G, o, 1, 2, call, call, call, vc);
    CHECK(vcalls == 0);
    w32(o + 0x24, 1);
    RESET;
    vret = 1;
    RRecalcWithGuard(&G, o, call, call, vc);
    CHECK(vcalls == 4 && V[1][1] == 0x90 && V[2][1] == 0xdc && V[2][2] == o + 0x3c && V[2][3] == o + 0x64 &&
          V[2][4] == o + 0x8c && V[3][1] == 0x8c && calls == 2);
    w32(o + 0x24, 0);
    RESET;
    vret = 0;
    RRecalcWithGuard(&G, o, call, call, vc);
    CHECK(vcalls == 2 && calls == 0);
    w32(o + 4, 0);
    RESET;
    CHECK(RReleaseTrackingRegion(&G, o, call, vc) == 0 && vcalls == 0);
    w32(o + 4, 1);
    w32(o + 0x10, 1);
    w32(o + 0x7c, 0x3000);
    M[o + 0x60] = 1;
    RESET;
    vret = 0;
    CHECK(RReleaseTrackingRegion(&G, o, call, vc) == 0 && H[0][0] == 0x3000 && V[1][1] == 0x38);
    RESET;
    vret = 5;
    w32(o + 0x7c, 9);
    CHECK(RReleaseTrackingRegion(&G, o, call, vc) == 5 && r32(o + 0x7c) == 9 && calls == 0);
    memcpy(M + 0x3100, "  [abc] rest", 13);
    w32(o + 0x18, 0);
    w32(o + 0x14, 12);
    RESET;
    nrets = 2;
    rets[0] = 12;
    rets[1] = 0x3106;
    CHECK(RNextSectionName(&G, o, 0x3100, call, call) == 3 && r32(o + 0x18) == 3);
    w32(o + 0x40, 2);
    w32(o + 0x60, 12);
    w32(0x3200 + 0x38, 0x3300);
    w32(0x3300 + 0xc, 0x3400);
    w16(0x3300, 5);
    w32(0x3400 - 4 + 24, 0x3500);
    w16(0x3600 + 2, 9);
    RESET;
    nrets = 3;
    rets[0] = 0x3200;
    rets[1] = 0x3600;
    rets[2] = 7;
    RAdjustTextSize(&G, o, call, call, call, call);
    CHECK(calls == 4 && H[3][0] == 7);
    w32(0x3700 + 0x10, 0);
    RESET;
    nrets = 0;
    ret = 0;
    CHECK(RSetHandleFlag(&G, 5, 1, call, call, call, call, call, call) == -1 && calls == 1);
    w16(0x3800 + 0xe, 2);
    w16(0x3800 + 0x10, 1);
    w32(0x3900, 0);
    RESET;
    nrets = 3;
    rets[0] = 0x3a00;
    rets[1] = 0x3800;
    rets[2] = 0x3900;
    CHECK(RSetHandleFlag(&G, 5, 1, call, call, call, call, call, call) == 2 && r16(0x3800 + 0xe) == 1);

    if (fails == 0) printf("rleaf97 ok\n");
    return fails != 0;
}
