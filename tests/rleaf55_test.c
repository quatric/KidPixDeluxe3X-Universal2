#include "../src/Engine/RLeaf55.h"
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
static void w32(uint8_t *o, int off, uint32_t v)
{
    memcpy(o + off, &v, 4);
}
static uint32_t r32(const uint8_t *o, int off)
{
    uint32_t v;
    memcpy(&v, o + off, 4);
    return v;
}
static void w16(uint8_t *o, int off, int16_t v)
{
    memcpy(o + off, &v, 2);
}
static int grown;
static void gr(RVec55 *v, uint8_t *e, const void *i)
{
    (void)v;
    (void)e;
    (void)i;
    grown++;
}
static int calls;
static void c0(void)
{
    calls++;
}
static uint32_t rel;
static void rl(uint32_t h)
{
    rel += h;
}
static int cmpv;
static int cmpf(void)
{
    return cmpv;
}
int main(void)
{
    uint8_t o[0x200];
    memset(o, 0, sizeof o);
    RSetShortSlot4(o, 2, 7);
    RSetShortSlot4(o, 4, 9);
    CHECK(RGetShortSlot4(o, 2) == 7 && RGetShortSlot4(o, 4) == -1 && o[0x86 + 8] == 0);
    uint8_t buf[8];
    RVec55 v = {buf, buf, buf + 4};
    uint16_t it = 0x1234;
    RPushBackRoom(&v, &it, 2, gr);
    RPushBackRoom(&v, &it, 2, gr);
    CHECK(v.end == buf + 4 && buf[0] == 0x34 && grown == 0);
    RPushBackRoom(&v, &it, 2, gr);
    CHECK(grown == 1 && v.end == buf + 4);
    RIfSelMinusTwoWordSet(o, -2, c0);
    CHECK(calls == 0);
    w32(o, 200, 1);
    RIfSelMinusTwoWordSet(o, -2, c0);
    RIfSelMinusTwoWordSet(o, 1, c0);
    CHECK(calls == 1);
    w16(o, 0xa0, 0);
    w16(o, 0xa4, 5);
    w16(o, 0xa2, 0);
    w16(o, 0xa6, 5);
    RIfSelMinusTwoRect(o, -2, c0);
    RIfSelMinusTwoRect(o, 0, c0);
    CHECK(calls == 2);
    w16(o, 0xa4, 0);
    RIfSelMinusTwoRect(o, -2, c0);
    CHECK(calls == 2);
    w32(o, 0xcc, 5);
    w32(o, 0x2c, 9);
    RIfSelMinusTwoRelease(o, 0, rl);
    CHECK(rel == 0);
    RIfSelMinusTwoRelease(o, -2, rl);
    CHECK(rel == 5 && r32(o, 0x2c) == 0);
    cmpv = 0;
    CHECK(RStringsThenCmp("a", "a", cmpf) == 1 && RStringsThenCmp("a", "b", cmpf) == 0 &&
          RStringsThenCmp(NULL, "b", cmpf) == 0);
    cmpv = 1;
    CHECK(RStringsThenCmp("a", "a", cmpf) == 0);
    CHECK(RStringsThenCmpNot("a", "a", cmpf) == 1 && RStringsThenCmpNot("a", "b", cmpf) == 1);
    cmpv = 0;
    CHECK(RStringsThenCmpNot("a", "a", cmpf) == 0);
    calls = 0;
    CHECK(RClearShort78Then(o, c0) == 0 && calls == 0);
    w16(o, 0x78, 1);
    RClearShort78Then(o, c0);
    CHECK(calls == 1 && o[0x78] == 0);
    uint32_t s = 4;
    rel = 0;
    RTwoReleaseClear(&s, rl, rl);
    CHECK(rel == 8 && s == 0);
    RTwoReleaseClear(&s, rl, rl);
    CHECK(rel == 8);
    if (!fails) printf("rleaf55 ok\n");
    return fails != 0;
}
