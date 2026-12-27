#include "../src/Engine/RLeaf125.h"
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
static void wb(uint32_t a, uint8_t v)
{
    M[a] = v;
}
static const RGuest70 G = {r32, r16, w32, w16, wb};
static char sels[16][40];
static uint32_t recv[16], ma[16], mb[16], nm;
static uint32_t msg(uint32_t r, const char *sel, uint32_t a, uint32_t b)
{
    if (nm < 16) {
        strcpy(sels[nm], sel);
        recv[nm] = r;
        ma[nm] = a;
        mb[nm] = b;
    }
    nm++;
    return !strcmp(sel, "channelCount") ? 2 : 0x77;
}
static uint32_t endcb(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return 0x100 | (a == 0x10 && b == 0x30 && c == 0x20);
}
static uint32_t ret_(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return a + 5;
}
static uint32_t zero(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return 0;
}
static uint32_t n_ = 0, relobj;
static uint32_t rel(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    relobj = a;
    return 0;
}
static uint32_t seven(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return 7;
}
static uint32_t minus1(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return (uint32_t)-1;
}
static uint32_t thr(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return 0x5000 + a;
}
static float vol(uint32_t a, uint32_t b)
{
    return a + b * 0.5f;
}

int main(void)
{
    memset(M, 0, sizeof M);
    w32(0x100 + 4, 0x10);
    w32(0x100 + 8, 0x20);
    w32(0x100 + 12, 0x30);
    w32(0x100 + 16, 9);
    w32(0x100 + 20, 9);
    nm = 0;
    CHECK(REndConstruction(&G, 0x100, endcb, msg) == 1);
    CHECK(nm == 2 && !strcmp(sels[0], "release") && recv[0] == 0x10 && recv[1] == 0x20);
    CHECK(r32(0x100 + 4) == 0 && r32(0x100 + 8) == 0 && r32(0x100 + 16) == 0 && r32(0x100 + 20) == 0);
    nm = 0;
    w32(0x100 + 4, 0);
    CHECK(REndConstruction(&G, 0x100, endcb, msg) == 1);
    w32(0x100 + 4, 0x10);
    CHECK(REndConstruction(&G, 0x100, 0, msg) == 1);
    w32(0x100 + 4, 0x10);
    w32(0x100 + 8, 0x20);
    CHECK(REndConstruction(&G, 0x100, zero, msg) == 0);
    /* init group */
    w32(0x200, 0);
    CHECK(RInitChunksGroup(&G, 0x300, 11, 22, 5, ret_, seven, rel) == 0x305);
    CHECK(r32(0x305 + 12) == 7 && r32(0x305 + 4) == 11 && r32(0x305 + 8) == 22 && r16(0x305 + 16) == 5);
    relobj = 1;
    CHECK(RInitChunksGroup(&G, 0x300, 11, 22, 5, ret_, zero, rel) == 0 && relobj == 0x305);
    CHECK(RInitChunksGroup(&G, 0x300, 11, 22, 5, zero, seven, rel) == 0 && relobj == 0);
    /* xml end */
    memset(M, 0, sizeof M);
    w32(0x400 + 8, 0x10);
    w32(0x400 + 4, 0x500);
    w32(0x400 + 12, 100);
    w32(0x500, 0x600);
    w32(0x504, 33);
    nm = 0;
    CHECK(REndXmlDocument(&G, 0x400, 0xd, 0xe, seven, seven, thr, msg) == 0x77);
    CHECK(r32(0x400 + 12) == 114 && nm == 1 && !strcmp(sels[0], "dataWithBytes:length:") && recv[0] == 0xd &&
          ma[0] == 0x600 && mb[0] == 33);
    nm = 0;
    CHECK(REndXmlDocument(&G, 0x400, 0xd, 0xe, minus1, seven, thr, msg) == 0x5000 + 0x77 &&
          !strcmp(sels[0], "exceptionFromLastError") && recv[0] == 0xe);
    w32(0x400 + 8, 0);
    CHECK(REndXmlDocument(&G, 0x400, 0xd, 0xe, seven, seven, thr, msg) == 0);
    /* channel volume */
    CHECK(RChannelVolume(&G, 0x700, 1, vol, msg) == 0.5f);
    CHECK(RChannelVolume(&G, 0x700, 2, vol, msg) == 0.0f);
    printf(fails ? "FAILED %d\n" : "OK\n", fails);
    return fails != 0;
}
