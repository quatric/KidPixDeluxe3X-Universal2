#include "../src/Engine/RLeaf106.h"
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
static uint8_t M[0x4000];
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
static uint32_t A[8], calls, vcalls, V[8][6];
static uint32_t call(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    A[0] = a;
    A[1] = b;
    A[2] = c;
    A[3] = d;
    A[4] = e;
    A[5] = f;
    A[6] = g;
    A[7] = h;
    calls++;
    return 0x1234;
}
static uint32_t vc(uint32_t s, uint32_t sl, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    if (vcalls < 8) {
        V[vcalls][0] = s;
        V[vcalls][1] = sl;
        V[vcalls][2] = a;
        V[vcalls][3] = b;
    }
    vcalls++;
    return 0;
}
static uint64_t base64(void)
{
    return 0x100000005ull;
}
static uint32_t f1(uint32_t a, uint32_t b, uint32_t lo, uint32_t hi, uint32_t e)
{
    A[0] = a;
    A[1] = lo;
    A[2] = hi;
    A[3] = e;
    return 9;
}
static double gt;
static uint32_t gbuf;
static void mk(uint32_t buf, double t)
{
    gt = t;
    gbuf = buf;
}
static uint32_t okf(uint32_t p, double t)
{
    return t > 0;
}
static int32_t g2f(double d, uint32_t b)
{
    return (int32_t)d + (int32_t)b;
}
int main(void)
{
    uint64_t pp = RPackShortPair(7, 0xabcd);
    CHECK((uint32_t)(pp >> 32) == 7 && (uint32_t)pp == 0xabcd);
    w32(0x100 + 4 * 3, 0x777);
    w32(0x200 + 8, 3);
    int bad;
    CHECK(RNameByIndex(&G, 0x100, 0x200, 1, &bad) == 0x777 && !bad);
    RNameByIndex(&G, 0x100, 0x200, 0, &bad);
    CHECK(bad);
    w32(0x300, 0x310);
    w32(0x310, 0x55);
    w32(0x304, 4);
    RDeleteBlockA(&G, 0x300, vc, call);
    CHECK(vcalls == 1 && V[0][1] == 8 && V[0][2] == 0x55 && V[0][3] == 4 && calls == 1 && A[0] == 0x300);
    calls = vcalls = 0;
    RDeleteBlockA(&G, 0, vc, call);
    CHECK(calls == 0 && vcalls == 0);
    w32(0x400 + 0x10, 0x420);
    w32(0x420, 0x66);
    w32(0x400 + 0x14, 5);
    RDeleteBlockB(&G, 0x400, vc, call);
    CHECK(vcalls == 1 && V[0][0] == 0x410 && V[0][2] == 0x66 && V[0][3] == 5 && calls == 1);
    calls = vcalls = 0;
    w32(0x500, 0x520);
    w32(0x520, 0x540);
    w32(0x540, 0x500);
    RDestroyRing(&G, 0x500, vc, call);
    CHECK(vcalls == 2 && V[0][0] == 0x528 && V[1][0] == 0x548 && calls == 2);
    w32(0x600, 0);
    uint32_t n = RLazyRingHead(&G, 0x600, 0x1000, call);
    CHECK(n == 0x1234 && r32(0x600) == 0x1234 && r32(n) == 0x1008 && r32(n + 0x10) == n + 8 && r32(n + 0x14) == n + 8);
    w32(0x700, 0x7f0);
    CHECK(RLazyRingHead(&G, 0x700, 0x1000, call) == 0x7f0);
    RZeroRectCall(&G, 0x800, 1, 2, call);
    CHECK(A[0] == 1 && A[1] == 2 && A[2] == 0x800 && r16(0x800) == 0);
    w32(0x900 + 0x80, 0xa00);
    w16(0xa00 + 0xae, 30);
    w16(0xa00 + 0xaa, 10);
    w16(0xa00 + 0xac, 50);
    w16(0xa00 + 0xa8, 20);
    w32(0xb00, 100 | 200 << 16);
    w32(0xb04, 300 | 400 << 16);
    RInsetRect(&G, 0xc00, 0x900, 0xb00);
    CHECK(r16(0xc00) == 129 && r16(0xc02) == 219 && r16(0xc04) == 271 && r16(0xc06) == 381);
    uint64_t rr = 10 | 20ull << 16 | 30ull << 32 | 40ull << 48;
    w16(0xd00 + 0xa4, 5);
    w16(0xd00 + 0xa0, 1);
    w16(0xd00 + 0xa6, 6);
    w16(0xd00 + 0xa2, 2);
    RGrowRect(&G, 0xe00, 0xd00, rr);
    CHECK(r16(0xe00) == 7 && r16(0xe02) == 17 && r16(0xe04) == 31 && r16(0xe06) == 41);
    w32(0xf00 + 0x24, 0xf20);
    w32(0xf20, 0xf40);
    w32(0xf40, 0x00020001);
    w32(0xf44, 0x00040003);
    uint64_t bc = RBoxCorners(&G, 0xf00);
    CHECK((uint32_t)bc == (1u << 16 | 2) && (uint32_t)(bc >> 32) == (3u << 16 | 4));
    w16(0xf00 + 0x18, 1);
    bc = RBoxCorners(&G, 0xf00);
    CHECK((uint32_t)(bc >> 32) == (3u << 16 | 0x13));
    calls = 0;
    w8(0x1000, 0);
    w32(0x1004, 0);
    CHECK(RGuardedHook(&G, 0x1000, 0x1004, 5, 6, call, call) == 0 && M[0x1000] == 0x34 && calls == 1);
    w32(0x1004, 1);
    CHECK(RGuardedHook(&G, 0x1000, 0x1004, 5, 6, call, call) == 0x1234 && calls == 2);
    CHECK(RCallAtOffset64(1, 2, 3, 1, 4, base64, f1) == 9 && A[1] == 8 && A[2] == 2 && A[3] == 4);
    w8(0x1100 + 0xfa, 1);
    w32(0x1100 + 0x1c, 0x42);
    calls = 0;
    RCallIfFlagged(&G, 0x1100, 0x1200, 1.5f, 7, mk, call);
    CHECK(gt == 1.5 && gbuf == 0x1200 && calls == 1 && A[0] == 0x42 && A[2] == 7);
    w8(0x1100 + 0xfa, 0);
    calls = 0;
    RCallIfFlagged(&G, 0x1100, 0x1200, 1.5f, 7, mk, call);
    CHECK(calls == 0);
    RTimePair(&G, 0x1300, 9, 2.5, -1, call);
    CHECK(RGuestDouble(&G, 0x1300) == 2.5 && RGuestDouble(&G, 0x1308) == 2.5 + 4294967295.0 && A[0] == 9 &&
          A[1] == 0x1300);
    w32(0x1400 + 0x3c, 0x1500);
    w32(0x1500, 0x1600);
    w32(0x1600 - 0xc, 0x20);
    RGuestPutDouble(&G, 0x1520 + 100, 6.0);
    RGuestPutDouble(&G, 0x1520 + 0x3c, 3.0);
    RStoreRatios(&G, 0x1400);
    float fa;
    uint32_t wa = r32(0x1448);
    memcpy(&fa, &wa, 4);
    CHECK(fa == 2.0f);
    w32(0x1700, 0);
    RGuestPutDouble(&G, 0x1700, 1.0);
    w32(0x1700 + 0x14, 10);
    w32(0x1700 + 0x1c, 3);
    CHECK(RClampedTime(&G, 0x1700, 4.0, okf, g2f) == 10 + 3 + 3);
    CHECK(RClampedTime(&G, 0x1700, -1.0, okf, g2f) == 0);
    calls = vcalls = 0;
    w32(0x1800 + 0x6c, 3);
    RStepOrRestart(&G, 0x1800, 1.0, 0x99, call, vc);
    CHECK(r32(0x186c) == 4 && calls == 1 && vcalls == 0);
    RStepOrRestart(&G, 0x1800, 3.0, 0x99, call, vc);
    CHECK(calls == 2 && A[1] == 0x99 && A[2] == 0x3f800000 && vcalls == 1 && V[0][1] == 0x48);
    printf(fails ? "FAILED %d\n" : "OK\n", fails);
    return fails != 0;
}
