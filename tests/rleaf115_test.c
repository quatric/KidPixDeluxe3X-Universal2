#include "../src/Engine/RLeaf115.h"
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
static uint32_t calls, A[16];
static uint32_t call(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    if (calls < 16) A[calls] = a;
    calls++;
    return r32(a);
}
static uint32_t vcn, VS;
static uint32_t vc(uint32_t s, uint32_t sl, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    vcn++;
    VS = sl;
    return 0;
}
static float fr[4];
static void fill(uint32_t ctx, float x, float y, float w, float h)
{
    fr[0] = x;
    fr[1] = y;
    fr[2] = w;
    fr[3] = h;
}
int main(void)
{
    uint32_t p = 0x1000;
    w32(p + 0x21c, 0x2000);
    w32(0x2000, 0x2040);
    w32(0x2040, p + 0x214);
    w32(0x2010, 0x3000);
    w32(0x2050, 0);
    w32(p + 0x218, 0x77);
    w16(p + 0x20c, 5);
    RClearOwnedTree(&G, p, call, call, call, call);
    CHECK(calls == 5 && A[0] == 0x3000 && A[1] == 0x3000 && A[2] == 0x2000 && A[3] == 0x2040 && A[4] == p + 0x210 &&
          r32(p + 0x21c) == p + 0x214 && r32(p + 0x220) == p + 0x214 && r32(p + 0x218) == 0 && r16(p + 0x20c) == 0);
    calls = 0;
    w32(0x4000 + 0x30, 0x9);
    w32(0x4000 + 4, 0x4100);
    w32(0x4100, 0x4200);
    w32(0x4200 + 0x14, 0x4400);
    w32(0x4104, 0x66 | 1u << 24);
    w32(0x4400 + 0x1c, 10);
    w32(0x4400 + 0x20, 20);
    w32(0x4400 + 0x24, 50);
    w32(0x4400 + 0x28, 80);
    RFillBoundsRect(&G, 0x4000, call, vc, fill, call);
    CHECK(calls == 2 && vcn == 1 && VS == 0x40 && fr[0] == 10 && fr[1] == 20 && fr[2] == 40 && fr[3] == 60);
    M[0x4100 + 7] = 0;
    calls = 0;
    RFillBoundsRect(&G, 0x4000, call, vc, fill, call);
    CHECK(calls == 0);
    printf(fails ? "FAILED %d\n" : "OK\n", fails);
    return fails != 0;
}
