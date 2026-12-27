#include "../src/Engine/RLeaf114.h"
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
static uint8_t M[0x10000];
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
static void wf(uint32_t a, float f)
{
    memcpy(M + a, &f, 4);
}
static float rf(uint32_t a)
{
    float f;
    memcpy(&f, M + a, 4);
    return f;
}
static uint32_t calls, A[8][4], ret;
static uint32_t call(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    if (calls < 8) {
        A[calls][0] = a;
        A[calls][1] = b;
        A[calls][2] = c;
        A[calls][3] = d;
    }
    calls++;
    return ret;
}
static uint32_t vcn, V[8][2];
static uint32_t vc(uint32_t s, uint32_t sl, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    if (vcn < 8) {
        V[vcn][0] = s;
        V[vcn][1] = sl;
    }
    vcn++;
    return 0;
}
static uint32_t mods(void)
{
    return 0x20;
}
static uint32_t nextNode(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return r32(a);
}
static uint32_t cnt(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return 3;
}
static float ga(uint32_t a)
{
    return 2048.0f;
}
static float gb(uint32_t a)
{
    return 0.0f;
}
static uint32_t nodeFn(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return 0x900;
}
static char got[16];
static uint32_t gslot;
static void sendT(uint32_t t, uint32_t slot, const char *s)
{
    strcpy(got, s);
    gslot = slot;
}
int main(void)
{
    w32(0x104, 0x200);
    w32(0x108, 0x300);
    RDeallocPlayer(&G, 0x100, vc, call);
    CHECK(vcn == 3 && V[0][1] == 0x9c && V[1][1] == 4 && V[2][0] == 0x300 && calls == 1);
    w16(0x400, 7);
    w16(0x402, 8);
    calls = 0;
    ret = 0;
    CHECK(RAllKeysAccepted(&G, 0x400, 2, 0x500, mods, call) == 1 && calls == 2 && A[1][1] == 8 && A[1][3] == 0x20);
    ret = 1;
    calls = 0;
    CHECK(RAllKeysAccepted(&G, 0x400, 2, 0x500, mods, call) == 0 && calls == 1);
    w8(0x600 + 0x20, 0);
    w32(0x600 + 0x14, 0x700);
    w32(0x700, 0x740);
    w32(0x740, 0x600 + 0xc);
    w32(0x700 + 0x10, 11);
    w32(0x740 + 0x10, 22);
    RCopyKeys(&G, 0x600, 0x800, nextNode, cnt);
    CHECK(r32(0x800) == 11 && r32(0x804) == 22 && r32(0x808) == 0);
    w8(0x600 + 0x20, 1);
    RCopyKeys(&G, 0x600, 0x800, nextNode, cnt);
    CHECK(r32(0x804) == 1 && r32(0x808) == 2);
    w32(0x900 + 0xc, 0xa00);
    wf(0xa00, 1.0f);
    wf(0xa04, 2.0f);
    w16(0xb00 + 0x132, 5);
    w16(0xb00 + 0x134, 6);
    calls = 0;
    RRecomputeScrollScale(&G, 0xb00, ga, gb, nodeFn, call);
    CHECK(rf(0xb00 + 0x140) == 2.0f && rf(0xb00 + 0x144) == 2.0f && r32(0xb00 + 0x148) == 0 && A[0][1] == 2 &&
          A[0][0] == 0x900);
    w32(0xc00 + 4, 0x77);
    ret = 0xd00;
    RDeliverText(&G, 0xc00, "hi", 0x10, call, sendT);
    CHECK(strcmp(got, "hi") == 0 && gslot == 0x10);
    RDeliverText(&G, 0xc00, NULL, 0x14, call, sendT);
    CHECK(got[0] == 0 && gslot == 0x14);
    printf(fails ? "FAILED %d\n" : "OK\n", fails);
    return fails != 0;
}
