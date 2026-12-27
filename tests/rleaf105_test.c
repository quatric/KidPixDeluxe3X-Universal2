#include "../src/Engine/RLeaf105.h"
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
static uint32_t A[8], calls;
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
    return 0;
}
int main(void)
{
    RSetEventsHandler(&G, 0x100, 0xaa, 0xbb);
    CHECK(r32(0x100 + 44) == 0xaa && r32(0x100 + 48) == 0xbb);
    RSetFontMenuCallback(&G, 0x200, 0xcc, 0xdd);
    CHECK(r32(0x200 + 120) == 0xcc && r32(0x200 + 124) == 0xdd);
    char s[5];
    RFourCCString(0x4d6f6f56, s);
    CHECK(strcmp(s, "MooV") == 0);
    for (int k = 0; k < 4; k++)
        w32(0x300 + 12 + 4 * k, 10 + k);
    RFrameItemRect(&G, 0x300, 0x400);
    CHECK(r32(0x400) == 10 && r32(0x40c) == 13);
    w32(0x500 + 8, 7);
    w32(0x500 + 12, 9);
    uint32_t i, c;
    RChunkGroupType(&G, 0x500, 8, &i, &c);
    CHECK(i == 7 && c == 9);
    w32(0x600 + 0x2c, 0x700);
    w32(0x600 + 0x38, 2);
    w32(0x700 + 8, 0x55);
    RPathAddLine(&G, 0x600, 3, 4, call);
    CHECK(calls == 1 && A[0] == 0x55 && A[1] == 0 && A[2] == 3 && A[3] == 4);
    RPathAddCurve(&G, 0x600, 1, 2, 3, 4, 5, 6, call);
    CHECK(calls == 2 && A[0] == 0x55 && A[2] == 1 && A[7] == 6);
    calls = 0;
    w32(0x800, 0);
    w8(0x900 + 152, 0);
    CHECK(RRequestChangeUser(&G, 0x900, 0x800, call) == 1 && calls == 1 && A[0] == 0x900);
    w8(0x900 + 152, 1);
    CHECK(RRequestChangeUser(&G, 0x900, 0x800, call) == 0 && calls == 1);
    w8(0x900 + 152, 0);
    w32(0x800, 1);
    CHECK(RRequestChangeUser(&G, 0x900, 0x800, call) == 0 && calls == 1);
    printf(fails ? "FAILED %d\n" : "OK\n", fails);
    return fails != 0;
}
