#include "../src/Engine/RLeaf56.h"
#include <stdio.h>
#include <stdlib.h>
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
static uint32_t mk(uint32_t h)
{
    return h + 1;
}
static uint32_t rel;
static void rl(uint32_t h)
{
    rel = h;
}
static void *al(size_t n)
{
    return malloc(n);
}
static uint32_t d1, d2;
static void dl(uint32_t a, uint32_t b)
{
    d1 = a;
    d2 = b;
}
static uint32_t fh;
static int fa, fb;
static void fn(uint32_t h, int a, int b)
{
    fh = h;
    fa = a;
    fb = b;
}
static int calls;
static void c0(void)
{
    calls++;
}
static void c1(int v)
{
    calls += 10 + v;
}
static uint32_t run(void)
{
    return 9;
}
static int zero(void)
{
    return 0;
}
static int nz(void)
{
    return 1;
}
static uint32_t mk0(void)
{
    return 77;
}
static int dels;
static void dd(void *p)
{
    (void)p;
    dels++;
}
static uint32_t dh;
static void dh1(uint32_t h)
{
    dh = h;
}
int main(void)
{
    static uint8_t o[0x10000];
    memset(o, 0, sizeof o);
    CHECK(RLazyWord8(o, mk) == 0);
    w32(o, 4, 5);
    CHECK(RLazyWord8(o, mk) == 6 && r32(o, 8) == 6);
    RReleaseWhenWord8(o, rl);
    CHECK(rel == 5 && r32(o, 8) == 0);
    uint8_t *z = RAllocZeroed(8, al);
    CHECK(z && z[7] == 0);
    free(z);
    CHECK(RTableBytes(o) == 0);
    w16(o, 0xe, 2);
    CHECK(RTableBytes(o) == 0x62);
    w32(o, 0xf0, 0xffffffff);
    RDeleteListsIf(o, dl);
    CHECK(d1 == 0);
    w32(o, 0xf0, 3);
    w32(o, 0xf4, 4);
    RDeleteListsIf(o, dl);
    CHECK(d1 == 3 && d2 == 4 && r32(o, 0xf0) == 0xffffffff);
    uint32_t sl = 8;
    RReleaseSlotBoth(&sl, fn);
    CHECK(fh == 8 && fa == 1 && fb == 1 && sl == 0);
    w16(o, 0xfa48, 2);
    o[0x48] = 1;
    o[0x4a] = 2;
    uint16_t cnt = 0;
    uint8_t *dup = RDupShortsAt(o, &cnt, al);
    CHECK(cnt == 2 && dup[0] == 1 && dup[2] == 2);
    free(dup);
    uint8_t blk[0x20];
    memset(blk, 0, sizeof blk);
    w32(blk, 0x18, 100);
    w32(blk, 0x1c, (uint32_t)-4);
    w16(blk, 2, 10);
    w16(blk, 6, 7);
    uint32_t out;
    RRowStart(blk, &out);
    CHECK(out == 100 - 16);
    w32(blk, 0x1c, 4);
    RRowStart(blk, &out);
    CHECK(out == 100);
    w32(o, 8, 0x1e);
    RSetModeFloatBits(o, c0);
    CHECK(r32(o, 0xf4) == 0x3ecccccd && o[0x30] == 2);
    w32(o, 8, 0);
    RSetModeFloatBits(o, c0);
    CHECK(r32(o, 0xf4) == 0x40400000);
    CHECK(RParseTrueText(1, "x") == -1 && RParseTrueText(0, "true") == 1 && RParseTrueText(0, "True_2") == 2 &&
          RParseTrueText(0, "no") == 0);
    CHECK(RFoundWord48(NULL) == 0);
    w32(o, 0x48, 5);
    CHECK(RFoundWord48(o) == 5);
    memset(o, 0, 0x200);
    CHECK(RGuardedRunOr1(o, run) == 1);
    w32(o, 4, 1);
    CHECK(RGuardedRunOr1(o, run) == 9);
    calls = 0;
    CHECK(RCallIfWord174(o, c0) == 0 && calls == 0);
    w32(o, 0x174, 1);
    RCallIfWord174(o, c0);
    CHECK(calls == 1);
    RCallIfShortD2(o, c1);
    CHECK(calls == 1);
    w16(o, 0xd2, 1);
    RCallIfShortD2(o, c1);
    CHECK(calls == 11);
    RCallIfShort5b4(o, c0);
    CHECK(calls == 11);
    w16(o, 0x5b4, 1);
    RCallIfShort5b4(o, c0);
    CHECK(calls == 12);
    RSecondIfFirstZero(nz, c0);
    CHECK(calls == 12);
    RSecondIfFirstZero(zero, c0);
    CHECK(calls == 13);
    CHECK(RLazyCreate1c(o, 0, mk0) == 0 && RLazyCreate1c(o, 1, mk0) == 77 && RLazyCreate1c(o, 1, mk0) == 77);
    int x;
    RDeleteIfSet(NULL, dd);
    CHECK(dels == 0);
    RDeleteIfSet(&x, dd);
    CHECK(dels == 1);
    w32(o, 0x2c, 6);
    RDeleteAndClear2c(o, dh1);
    CHECK(dh == 6 && r32(o, 0x2c) == 0);
    if (!fails) printf("rleaf56 ok\n");
    return fails != 0;
}
