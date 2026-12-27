#include "../src/Engine/RLeaf104.h"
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
    w32(0x500, 0x78);
    w32(0x300 + 8, 0);
    ret = 0x900;
    M[0x600] = 'a';
    RInitNamedNode(&G, 0x100, 0x600, 0x200, 0x300, 0x44, 7, 1, 9, call, call);
    CHECK(r32(0x100) == 0x355a20 && r32(0x104) == 0x44 && r16(0x110) == 7 && r32(0x114) == 0x900 && r16(0x118) == 9);
    CHECK(r32(0x108) == 0x200 && r32(0x10c) == 0x300 && r32(0x308) == 0x100 && r32(0x20c) == 0x100 && calls == 2);
    RESET;
    RInitNamedNode(&G, 0x100, 0, 0, 0, 0, 0, 0, 0, call, call);
    CHECK(r32(0x114) == 0 && calls == 0);

    RESET;
    w32(0x300 + 4, 0x500);
    w32(0x300 + 8, 0x508);
    w32(0x500, 0x700);
    w32(0x504, 0x710);
    w16(0x300, 1);
    w32(0x200 + 8, 0x800);
    w16(0x800 + 0x7a, 1);
    w16(0x800 + 0x78, 1);
    RResetGroup(&G, 0x200, 0x300, call, call, vc);
    CHECK(vcalls == 2 && V[0][1] == 0x54 && r32(0x308) == 0x500 && calls == 2 && r16(0x300) == 0);
    RESET;
    RResetGroup(&G, 0, 0x300, call, call, vc);
    CHECK(calls == 0 && vcalls == 0);

    RESET;
    for (int k = 0; k < 10; k++)
        w32(0x400 + k * 4, 50 + k);
    w32(0x100 + 0x158, 0x77);
    RFetchTenTwice(&G, 0x100, 0x400, 0x500, 0x600, call, call);
    CHECK(r32(0x500 + 36) == 59 && r32(0x600) == 50 && calls == 2 && H[0][0] == 0x77 && H[0][2] == 2);
    RESET;
    for (int k = 0; k < 10; k++)
        w32(0x400 + k * 4, 50 + k);
    w32(0x100 + 0x20, 0x11);
    w32(0x100 + 0x18, 0x22);
    RFetchTenPublish(&G, 0x100, 0x400, 0x500, 0x600, call, call, call);
    CHECK(r32(0x500 + 36) == 59 && r32(0x600 + 8) == 52 && calls == 4 && H[1][0] == 0x11 && H[2][0] == 0x22);
    RESET;
    for (int k = 0; k < 10; k++)
        w32(0x130 + k * 4, 70 + k);
    w32(0x100 + 0x14, 0x33);
    RFetchTenCached(&G, 0x100, 0x500, 5, call, call);
    CHECK(M[0x12c] == 1 && calls == 2 && H[0][2] == 0x1fcff2 && r32(0x500) == 70 && r32(0x524) == 79);
    calls = 0;
    RFetchTenCached(&G, 0x100, 0x500, 5, call, call);
    CHECK(calls == 0);

    RESET;
    w16(0x100, 3);
    RReleaseSlots(&G, 0x100, call, call);
    CHECK(r16(0x100) == 0 && calls == 1 && H[0][0] == 3);
    RESET;
    ret = 0x800;
    w32(0x800 + 0x10, 0);
    w32(0x800 + 0x14, 0);
    RReleaseSlots(&G, 0, call, call);
    CHECK(calls == 1);
    RESET;
    w32(0x800 + 0x10, 1);
    w32(0x800 + 0x14, 0x900);
    w16(0x800 + 0x38, 6);
    w32(0x900 + 0x10, 0);
    w32(0x900 + 0x14, 0);
    ret = 0x800;
    { /* f returns 0x800 first; gg then also returns 0x800, harmless */
        RReleaseSlots(&G, 0, call, call);
    }
    CHECK(calls == 2 && H[1][0] == 6);

    RESET;
    w32(0x100 + 8, 0x300);
    w32(0x300, 0x400);
    w32(0x400, 0x300);
    w32(0x408, 0x700);
    vret = 0;
    CHECK(RVisitTree(&G, 0x100, 5, call, vc) == 5 && vcalls == 3);
    RESET;
    w32(0x100 + 8, 0x300);
    w32(0x300, 0x400);
    w32(0x400, 0x300);
    w32(0x408, 0x700);
    vret = 0;
    { /* make slot 0x58 non-zero only: vc returns ret unless vret */
        ret = 1;
        vret = -1;
        CHECK(RVisitTree(&G, 0x100, 5, call, vc) == 5);
    }

    RESET;
    w8(0x100 + 0x290, 1);
    ret = 0;
    RRunQuery(&G, 0x100, call, call, call, call, call);
    CHECK(calls == 5);
    RESET;
    w8(0x100 + 0x290, 1);
    nrets = 1;
    rets[0] = 5;
    RRunQuery(&G, 0x100, call, call, call, call, call);
    CHECK(r32(0x394) == 5);

    RESET;
    w32(0x2000, 0x99);
    w32(0x300, 0x77);
    w32(0x600 + 0x98, 0x700);
    w32(0x700 + 0x158, 0x77);
    w16(0x700 + 0x150, 1);
    w16(0x700 + 0x152, 2);
    w32(0x700 + 0x1b0, 0x900);
    RNotifyBoxes(&G, 0x600, 1, 0x300, 0x2000, vc);
    CHECK(vcalls == 2 && V[0][1] == 0x20 && V[0][3] == (3u | (4u << 16)) && V[0][5] == 0x99 && V[1][1] == 0x24);

    RESET;
    {
        uint32_t vts[5] = {1, 2, 3, 4, 5}, offs[2] = {0x700, 0x704};
        w32(0x100 + 0x904, 0xaa);
        w32(0x100 + 0x214, 0xbb);
        w32(0x100 + 0x700, 0x800);
        w32(0x100 + 0x704, 0x810);
        RDtorWindow(&G, 0x100, vts, 0x904, offs, 2, call, 0x7b0f, call, call, call, call, call, vc);
        CHECK(r32(0x100) == 1 && r32(0x114) == 2 && r32(0x148) == 3 && r32(0x150) == 4 && r32(0x65c) == 5);
        CHECK(r32(0x800 - 0x800 + 0x100 + 0x700) == 0 && vcalls == 2 && calls == 6 && H[0][0] == 0xbb &&
              H[1][0] == 0x7b0f && H[3][0] == 0x65c);
    }
    RESET;
    {
        uint32_t vts[5] = {1, 2, 3, 4, 5}, offs[1] = {0x700};
        w16(0x100 + 0x220, 1);
        RDtorWindow(&G, 0x100, vts, 0x904, offs, 1, 0, 0, call, call, call, call, call, vc);
        CHECK(calls == 3 && vcalls == 0);
    }

    RESET;
    w32(0x2000, 0x1234);
    w32(0x100 + 0x30, 9);
    RInitCounters(&G, 0x100, 0x2000);
    CHECK(r32(0x100) == 0x362be8 && r32(0x104) == 0x1234 && r32(0x130) == 0 && r32(0x168) == 0);
    RESET;
    w32(0x10c, 5);
    RInitIndex(&G, 0x100);
    CHECK(r32(0x100) == 0x34b740 && r16(0x164) == 1 && r16(0x134) == 1 && r32(0x104) == 0 && r32(0x108) == 0);
    RESET;
    RInitFlags(&G, 0x100, 5, 6, 7, 8, call);
    CHECK(r32(0x104) == 5 && r16(0x108) == 6 && r32(0x10c) == 7 && r32(0x11c) == 8 && r16(0x128) == 2 &&
          r16(0x12a) == 7 && M[0x12d] == 1 && M[0x12f] == 1 && H[0][0] == 0x138 && r32(0x100) == 0x34bd38);
    RESET;
    w32(0x2000, 11);
    w32(0x2004, 12);
    w32(0x3040, 0x66);
    RInitSelection(&G, 0x100, 0x2000, 0x3000);
    CHECK(r32(0x100) == 0x34d8e8 && r32(0x12a) == 11 && r32(0x12e) == 12 && r32(0x114) == 0x100 && r32(0x118) == 0x66 &&
          r32(0x120) == 0x66 && r16(0x110) == 1);
    RESET;
    w32(0x2000, 0x3000);
    w32(0x3004, 0x55);
    RInitPageState(&G, 0x100, 8, 0x2000);
    CHECK(r32(0x100) == 0x34d7c8 && r16(0x122) == 8 && r16(0x126) == 300 && r32(0x158) == 0x55 && r16(0x11c) == 1 &&
          r16(0x11a) == 0);

    RESET;
    w32(0x100 + 500, 0x700);
    w32(0x100 + 0x200, 9);
    w16(0x100 + 0x6a, 2);
    w16(0x100 + 0x68, 5);
    w16(0x100 + 0x6c, 4);
    ret = 3;
    RShowRowsClamped(&G, 0x100, 0, call, call, call, call);
    CHECK(calls == 1 + 2 * 2 + 1 + 1 || calls >= 5);
    RESET;
    w32(0x100 + 500, 0x700);
    w16(0x100 + 0x6a, 2);
    w16(0x100 + 0x68, 1);
    w16(0x100 + 0x6c, 4);
    RShowRowsClamped(&G, 0x100, 5, call, call, call, call);
    CHECK(H[0][1] == 5);

    RESET;
    w32(0x300 + 8, 0x6c70636d);
    w8(0x300 + 0xc, 0x20);
    w32(0x300 + 0x1c, 3);
    w32(0x300 + 0x18, 4);
    ret = 0x900;
    RSizeBuffers(&G, 0x100, 0x300, 5, call);
    CHECK(calls == 2 && H[0][1] == 3 * 0xc + 4 && H[1][1] == 96 && r32(0x110) == 3 && r32(0x118) == 96 &&
          r32(0x114) == 5 && r32(0x100) == 0);
    RESET;
    w32(0x300 + 18, 0);
    w32(0x300 + 0x18, 4);
    w32(0x100 + 0x10, 1);
    w32(0x100 + 0x18, 100);
    RSizeBuffers(&G, 0x100, 0x300, 5, call);
    CHECK(calls == 0 && r32(0x114) == 5);

    RESET;
    w16(0x100 + 0x62, 2);
    w16(0x100 + 0x6c, 1);
    w16(0x100 + 0x6a, 3);
    w16(0x100 + 0x68, 2);
    w32(0x100 + 0x70, 0x400);
    RUpdateSlot(&G, 0x100, 5, call, call, call, vc);
    CHECK(r32(0x170) == 0 && vcalls == 1 && V[0][1] == 4);
    RESET;
    w16(0x100 + 0x62, 2);
    w16(0x100 + 0x6c, 1);
    w16(0x100 + 0x6a, 3);
    w16(0x100 + 0x68, 2);
    ret = 0x55;
    RUpdateSlot(&G, 0x100, 2, call, call, call, vc);
    CHECK(r32(0x170) == 0x55 && calls == 2 && H[0][1] == 3);
    RESET;
    w16(0x100 + 0x62, 2);
    w16(0x100 + 0x6c, 1);
    w16(0x100 + 0x6a, 3);
    w16(0x100 + 0x68, 2);
    w32(0x100 + 0x70, 0x400);
    RUpdateSlot(&G, 0x100, 2, call, call, call, vc);
    CHECK(calls == 1 && H[0][1] == 3 && H[0][3] == 1);
    RESET;
    w16(0x100 + 0x62, -1);
    RUpdateSlot(&G, 0x100, 2, call, call, call, vc);
    CHECK(calls == 0);

    RESET;
    w16(0x100 + 0xa6, 1);
    w32(0x100 + 0xdc, 0x400);
    w16(0x400 + 6, 5);
    w32(0x100 + 0xe0, 0x500);
    ret = 8;
    RCopyToHandle(&G, 0x100, 0x2000, call, call, call, call, call, call);
    CHECK(calls == 3 && H[2][0] == 0x400 && r32(0x2000) == 0);
    RESET;
    w16(0x100 + 0xa6, 1);
    w32(0x100 + 0xdc, 0x400);
    w16(0x400 + 6, 1);
    w32(0x100 + 0xe0, 0x500);
    ret = 8;
    RCopyToHandle(&G, 0x100, 0x2000, call, call, call, call, call, call);
    CHECK(r32(0x2000) == 8 && calls == 6);
    RESET;
    RCopyToHandle(&G, 0x100, 0x2000, call, call, call, call, call, call);
    CHECK(calls == 0 && r32(0x2000) == 0);

    RESET;
    w32(0x100 + 0x58, 0);
    w16(0x100 + 0x56, 0);
    w16(0x100 + 0x26, 10);
    w16(0x100 + 0x2a, 3);
    w16(0x100 + 0x24, 20);
    w16(0x100 + 0x28, 5);
    RMoveToScaled(&G, 0x100, 2, 4, call, call, vc);
    CHECK(calls == 1 && H[0][0] == 2 + 20 - 5 && H[0][1] == 4 + 10 - 3 && vcalls == 2 && V[0][1] == 0x34 &&
          V[1][1] == 0x38);

    RESET;
    w32(0x300 + 0x20, 0x500);
    w32(0x500 + 200, 0x700);
    w32(0x900, 11);
    w32(0x904, 12);
    RSetPoint(&G, 0x300, 0x900, vc);
    CHECK(r32(0x310) == 11 && r32(0x314) == 12 && r16(0x560) == 11 && r32(0x5a0) == 11 && r32(0x720) == 11 &&
          r32(0x724) == 12 && vcalls == 1 && V[0][0] == 0x700 && V[0][1] == 0x2c);
    RESET;
    RSetPoint(&G, 0x300, 0x900, vc);
    CHECK(vcalls == 0);

    RESET;
    w32(0x100 + 8, 0x400);
    w32(0x100 + 0xc, 0x408);
    w32(0x400, 0x500);
    w32(0x404, 0);
    w32(0x100 + 4, 0x600);
    w16(0x600 + 0x34, 0);
    w16(0x100 + 0x7e, 7);
    CHECK(RShowAll(&G, 0x100, 1, 9, vc) == 7 && vcalls == 3 && V[0][1] == 0x58 && V[0][2] == 9 && V[2][1] == 0x40 &&
          r16(0x17e) == 1);
    RESET;
    w32(0x100 + 4, 0x600);
    RShowAll(&G, 0x100, 0, 9, vc);
    CHECK(vcalls == 1 && V[0][1] == 0x54);

    RESET;
    w32(0x100 + 0x14, 0x400);
    w16(0x400 + 0x30, 3);
    w16(0x100 + 0x28, 0);
    nrets = 2;
    rets[0] = 0;
    rets[1] = 1;
    CHECK(RAdvanceTo(&G, 0x100, 0xffff, call, call) == 0 && calls == 2 && r32(0x138) == 0);
    RESET;
    w32(0x100 + 0x14, 0x400);
    w16(0x400 + 0x30, 3);
    CHECK(RAdvanceTo(&G, 0x100, 5, call, call) == 7 && calls == 0);
    RESET;
    w32(0x100 + 0x14, 0x400);
    w16(0x400 + 0x30, 3);
    w16(0x100 + 0x28, 2);
    w32(0x100 + 0x2c, 1);
    ret = 1;
    RAdvanceTo(&G, 0x100, 1, call, call);
    CHECK(calls == 2 && r16(0x128) == 0 && r32(0x12c) == 0);

    printf(fails ? "FAILED %d\n" : "OK\n", fails);
    return fails != 0;
}
