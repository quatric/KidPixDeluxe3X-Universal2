#include "../src/Engine/RLeaf145.h"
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
static uint8_t M[0x400];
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
static uint32_t gotSlot;
static double vc(uint32_t self, uint32_t slot)
{
    gotSlot = slot;
    return self == 0x77 ? 2.5 : 0;
}
static double fn(uint32_t a)
{
    return a == 0x77 ? 0.1 : -1;
}

int main(void)
{
    w32(0x104, 0x77);
    CHECK(RPlayerSlotFloat(&G, 0x100, vc) == 2.5f && gotSlot == 0x10);
    CHECK(RPlayerFnFloat(&G, 0x100, fn) == 0.1f);
    if (!fails) printf("rleaf145 OK\n");
    return fails != 0;
}
