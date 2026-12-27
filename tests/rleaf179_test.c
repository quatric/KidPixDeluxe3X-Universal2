#include "../src/Engine/RLeaf179.h"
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
#define A8 uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h
static char log_[256];
static int nend;
static uint32_t nums[4], nn, colorAt;
static void putsf(uint32_t o, const char *t)
{
    strcat(log_, t);
    strcat(log_, "|");
}
static void putn(uint32_t o, uint32_t v)
{
    nums[nn++] = v;
}
static uint32_t dumpf(A8)
{
    return 0;
}
static uint32_t colorf(A8)
{
    colorAt = b;
    return 0;
}
static uint32_t endf(A8)
{
    nend++;
    return 0;
}
static uint32_t vslot;
static uint32_t vc(uint32_t s, uint32_t sl, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    vslot = sl;
    return 0x31;
}
static uint32_t convf(A8)
{
    return a + b + c;
}
static double lookf(uint32_t a, uint32_t b)
{
    return a * 0.5 + b;
}
static char slog[256];
static uint32_t secs, setv;
static uint32_t msgf(uint32_t r, const char *s, uint32_t a, uint32_t b)
{
    strcat(slog, s);
    strcat(slog, "|");
    if (!strcmp(s, "NSDateComponents alloc")) return 1;
    if (!strcmp(s, "init")) return 0x40;
    if (!strcmp(s, "setSecond:")) secs = a;
    if (!strcmp(s, "dateFromComponents:")) return 0x77;
    if (!strcmp(s, "setObjectValue:")) setv = a;
    return 9;
}

int main(void)
{
    RPrintColorBox(100, 2, "t", 5, putsf, putn, colorf, endf);
    CHECK(strcmp(log_, "t|{width = |, color = {|}|") == 0 && nums[0] == 5 && colorAt == 124 && nend == 1);
    log_[0] = 0;
    nn = 0;
    RPrintRemoveAction(1, 2, 0, 1, 11, 22, putsf, putn, dumpf, endf);
    CHECK(strcmp(log_, "Remove Object Action: |, object identifier = |, depth = |") == 0 && nums[0] == 11 &&
          nums[1] == 22 && nend == 1);
    log_[0] = 0;
    nn = 0;
    RPrintRemoveAction(1, 2, "x", 0, 11, 22, putsf, putn, dumpf, endf);
    CHECK(strcmp(log_, "x|Remove Object Action: |, depth = |") == 0 && nn == 1 && nend == 2);
    CHECK(RReadFloatProperty(&G, 1, 2, 3, 4, 0x100, vc, convf, lookf) == 0x31 && vslot == 0x4c);
    CHECK(RReadFloatProperty(&G, 1, 4, 2, 3, 0x100, vc, convf, lookf) == 0);
    float f;
    memcpy(&f, M + 0x100, 4);
    CHECK(f == 6 * 0.5f + 4);
    RSetTimeIntervalField(0x55, 75.9, msgf);
    CHECK(secs == 75 && setv == 0x77 && strstr(slog, "release") != 0);
    return fails != 0 ? 1 : (printf("rleaf179 OK\n"), 0);
}
