#include "../src/Engine/RLeaf34.h"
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
static uint32_t r32(const uint8_t *o, int off)
{
    uint32_t v;
    memcpy(&v, o + off, 4);
    return v;
}
static int16_t r16(const uint8_t *o, int off)
{
    int16_t v;
    memcpy(&v, o + off, 2);
    return v;
}
static void w32(uint8_t *o, int off, uint32_t v)
{
    memcpy(o + off, &v, 4);
}
static void w16(uint8_t *o, int off, int16_t v)
{
    memcpy(o + off, &v, 2);
}
static int bv, cv_;
static int bs(void)
{
    return bv;
}
static int cl(int z, uint32_t t)
{
    (void)z;
    return t == 0x3fd00000 ? cv_ : 99;
}
static char tz(void)
{
    return 0;
}
static char tn(void)
{
    return 1;
}
static uint8_t seen168;
static void inner(uint8_t *o)
{
    seen168 = o[0x168];
}
static uint32_t args[6];
static void cw(uint32_t a, uint32_t x, uint32_t b, uint32_t c, uint32_t y, const uint32_t *z)
{
    args[0] = a;
    args[1] = x;
    args[2] = b;
    args[3] = c;
    args[4] = y;
    args[5] = *z;
}
static int ak;
static int askf(void)
{
    return ak;
}
static char lines[4][16];
static int ln;
static void lf(const char *t, size_t n)
{
    memcpy(lines[ln], t, n);
    lines[ln][n] = 0;
    ln++;
}
int main(void)
{
    bv = 5;
    CHECK(RRetryWhenZero(bs, cl) == 5);
    bv = 0;
    cv_ = 0;
    CHECK(RRetryWhenZero(bs, cl) == -0x2692);
    cv_ = 4;
    CHECK(RRetryWhenZero(bs, cl) == 4);
    uint8_t o[0x200] = {0};
    o[8] = 3;
    CHECK(RLatchOrTest(o, tz) == 3 && o[0x10] == 1);
    o[8] = 0;
    CHECK(RLatchOrTest(o, tz) == 1 && RLatchOrTest(o, tn) == 0);
    o[8] = 2;
    CHECK(RLatchOrTest(o, tn) == 1);
    memset(o, 0, sizeof o);
    RForceFlagAround(o, inner);
    CHECK(seen168 == 0 && o[0x168] == 0);
    o[0x169] = 1;
    RForceFlagAround(o, inner);
    CHECK(seen168 == 1 && o[0x168] == 0);
    o[0x168] = 1;
    RForceFlagAround(o, inner);
    CHECK(seen168 == 1 && o[0x168] == 1);
    memset(o, 0, sizeof o);
    w32(o, 0x64, 3);
    o[0x43] = 1;
    RClearFlagBits(o, 3);
    CHECK(o[0x43] == 0 && r32(o, 0x58) == 2 && r32(o, 0x64) == 0);
    w32(o, 0x64, 2);
    RClearFlagBits(o, 1);
    CHECK(r32(o, 0x58) == 2 && r32(o, 0x64) == 2);
    RClearFlagBits(o, 2);
    CHECK(r32(o, 0x58) == 3);
    w16(o, 0x18, 5);
    RDecrementShort(o);
    CHECK(r16(o, 0x18) == 4);
    RStoreWordAt40(o, 77);
    CHECK(r32(o, 0x40) == 77);
    uint32_t rec[3] = {1, 2, 3};
    RReorderArgsCall(10, rec, 20, 30, cw);
    CHECK(args[0] == 10 && args[1] == 3 && args[2] == 20 && args[3] == 30 && args[4] == 1 && args[5] == 2);
    w32(o, 0x2c, 100);
    w32(o, 0x28, 40);
    uint32_t out = 0;
    ak = 0;
    CHECK(RAskThenSpan(o, 1, &out, askf) == 0 && out == 60);
    ak = 3;
    out = 0;
    CHECK(RAskThenSpan(o, 1, &out, askf) == 3 && out == 0);
    CHECK(RAskThenSpan(o, 0, &out, askf) == 7);
    RForEachLine("ab\rcde\r\rf", lf);
    CHECK(ln == 4 && strcmp(lines[0], "ab") == 0 && strcmp(lines[1], "cde") == 0 && strcmp(lines[2], "") == 0 &&
          strcmp(lines[3], "f") == 0);
    ln = 0;
    RForEachLine(NULL, lf);
    RForEachLine("", lf);
    CHECK(ln == 0);
    if (!fails) printf("rleaf34 ok\n");
    return fails != 0;
}
