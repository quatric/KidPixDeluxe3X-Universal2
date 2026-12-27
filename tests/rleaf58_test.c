#include "../src/Engine/RLeaf58.h"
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
static int calls;
static void c0(void)
{
    calls++;
}
static uint32_t f0(void)
{
    calls++;
    return 4;
}
static uint32_t ooo;
static void ow(uint32_t *o)
{
    *o = 7;
}
static void os(uint16_t *o)
{
    *o = 5;
}
static uint32_t gv;
static void gs(uint32_t v, uint32_t c)
{
    gv = v * 10 + c;
}
static uint32_t ff(uint32_t a, uint32_t b)
{
    return a + b;
}
static uint32_t pa, pb;
static void pc(uint32_t *p)
{
    pa = p[0];
    pb = p[1];
}
static int rdok;
static int rdf(uint16_t *v)
{
    *v = 0x1234;
    return rdok;
}
static void pf(const uint8_t *at, uint32_t v)
{
    (void)at;
    gv = v;
}
static void p8(const uint8_t *at, uint32_t w, uint32_t a, uint32_t b)
{
    (void)at;
    gv = w + a + b;
}
static void rc(uint32_t p, uint32_t q)
{
    gv = p + q;
}
int main(void)
{
    uint8_t buf[8] = {0};
    RMemStream s = {buf, buf, 4};
    int er = 0;
    CHECK(RMemStreamWrite(&s, "abc", 3, &er) == 3 && buf[2] == 'c');
    CHECK(RMemStreamWrite(&s, "xy", 2, &er) == 0xffffffffu && er == 0x1b);
    CHECK(RMemStreamWrite(&s, "", 0, &er) == 0);
    RMemStream r = {buf, buf, 4};
    uint8_t out[8];
    CHECK(RMemStreamRead(&r, out, 3) == 3 && out[0] == 'a');
    CHECK(RMemStreamRead(&r, out, 5) == 1);
    CHECK(RMemStreamRead(&r, out, 5) == 0);
    uint32_t cnt = 2;
    RDropRef(&cnt, c0, c0);
    CHECK(calls == 0);
    RDropRef(&cnt, c0, c0);
    CHECK(calls == 2);
    cnt = 1;
    RDropRef(&cnt, NULL, c0);
    CHECK(calls == 3);
    uint16_t be = 0x0200;
    CHECK(RStrcasecmpAt("ABC", "xxabc", 5, &be) == 0);
    be = 0x0900;
    CHECK(RStrcasecmpAt("ABC", "xxabc", 5, &be) == 0);
    CHECK(RCompressBoundIf(0, 100) == 0 && RCompressBoundIf(1, 100) == 113);
    uint8_t o[0x200] = {0};
    CHECK(RIfStateTwoRun(o, c0) == 0xffffd591u);
    w32(o, 0x188, 2);
    calls = 0;
    CHECK(RIfStateTwoRun(o, c0) == 0 && calls == 1);
    uint32_t sz = 0, fl = 9;
    CHECK(RPropFlagSize(0x1a, &sz, &fl, f0) == 0 && fl == 1 && sz == 4);
    CHECK(RPropFlagSize(0x1d, &sz, &fl, f0) == 0 && fl == 0);
    sz = 0;
    CHECK(RPropFlagSize(3, &sz, &fl, f0) == 4 && sz == 0);
    uint32_t ob[1] = {1};
    CHECK(RGuardedCall9(ob, 1, f0) == 4 && RGuardedCall9(ob, 0, f0) == 9);
    uint8_t rec[0x40] = {0};
    rdok = 0;
    CHECK(RReadShortField(rec, 2, rdf) == 5 && RReadShortField(rec, 1, rdf) == 0 && rec[0x28] == 0x34);
    rdok = 1;
    CHECK(RReadShortField(rec, 1, rdf) == 2);
    CHECK(RCallReturnFirst(3, 4, rc) == 3 && gv == 7);
    CHECK(RCallOutWord(ow) == 7 && RCallOutShort(os) == 5);
    w32(o, 4, 3);
    w32(o, 0x24, 4);
    RCallWithProduct(o, pf);
    CHECK(gv == 12);
    w32(o, 8, 1);
    RCallWithField8(o, 2, 3, p8);
    CHECK(gv == 6);
    CHECK(RComposeCReturnZero(1, 2, 5, ff, gs) == 0 && gv == 35);
    CHECK(RCallPairReturnZero(8, 9, pc) == 0 && pa == 8 && pb == 9);
    (void)ooo;
    if (!fails) printf("rleaf58 ok\n");
    return fails != 0;
}
