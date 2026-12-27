#include "../src/Engine/RLeaf147.h"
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
static uint8_t M[0x1000];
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
static void wb(uint32_t a, uint8_t v)
{
    M[a] = v;
}
static const RGuest70 G = {r32, r16, w32, w16, wb};
static double get2(uint32_t a, uint32_t b)
{
    return a + b;
}
static uint32_t ap[8][2];
static int na;
static void applyf(uint32_t a, uint32_t b, uint32_t n, float f)
{
    ap[na][0] = a;
    ap[na][1] = b;
    na++;
}

int main(void)
{
    w32(0x100, 1);
    w32(0x104, 3);
    w32(0x108, 8);
    w32(0x10c, 0x400);
    RScaleRecordsShift(&G, 0x100, 1, 2, 2, get2, applyf);
    CHECK(na == 3 && ap[0][0] == 0x400 && ap[0][1] == 0x400 + 8 && ap[1][0] == 0x404 && ap[1][1] == 0x400 + 12 &&
          ap[2][1] == 0x400 + 16);
    na = 0;
    RScaleRecordsShift(&G, 0x100, 1, 2, 1, get2, applyf);
    CHECK(na == 3 && ap[0][1] == 0x400 + 8 && ap[1][0] == 0x402 && ap[1][1] == 0x400 + 10);
    na = 0;
    w32(0x10c, 0);
    RScaleRecordsShift(&G, 0x100, 1, 2, 1, get2, applyf);
    CHECK(na == 0);
    if (!fails) printf("rleaf147 OK\n");
    return fails != 0;
}
