#include "../src/Engine/RLeaf48.h"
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
static uint32_t relh, reth;
static void rl(uint32_t h, int v)
{
    relh = h + (uint32_t)v;
}
static void rt(uint32_t h, int v)
{
    reth = h + (uint32_t)v;
}
static uint32_t added;
static void ad(uint32_t h, uint32_t w)
{
    added = h + w;
}
static int calls;
static void c0(void)
{
    calls++;
}
static uint32_t f1(void)
{
    return 4;
}
static uint32_t s2(uint32_t v, uint32_t p)
{
    return v * 10 + p;
}
static int fail_at = -1, idx;
static int stp(int one, uint8_t *b)
{
    (void)one;
    (void)b;
    return idx++ == fail_at;
}
int main(void)
{
    uint8_t o[0x170] = {0};
    double d = 1.5;
    memcpy(o + 8, &d, 8);
    RAddDoubleAt8(o, 2.0);
    memcpy(&d, o + 8, 8);
    CHECK(d == 3.5);
    w32(o, 0x18, 7);
    w32(o, 0x1c, 5);
    CHECK(RMaxWordOrField(o) == 5);
    w32(o, 0x1c, 0);
    CHECK(RMaxWordOrField(o) == 7);
    w32(o, 0x6c, 3);
    RSetRetained6c(o, 9, rl, rt);
    CHECK(relh == 3 && reth == 10);
    RSetRetained6c(o, 0, rl, rt);
    CHECK(relh == 9 && reth == 10);
    int32_t e = 0;
    CHECK(RStoreErr(&e, 5) == 5 && e == 5);
    uint32_t w = 0;
    CHECK(RGuardedAdd(1, &w, ad) == 0x284e);
    w = 4;
    CHECK(RGuardedAdd(0, &w, ad) == 0x284e && RGuardedAdd(2, &w, ad) == 0 && added == 6);
    RClearFlag16c(o, c0, c0);
    CHECK(calls == 0);
    o[0x16c] = 1;
    RClearFlag16c(o, c0, c0);
    CHECK(calls == 2 && o[0x16c] == 0);
    CHECK(RComposeWith(3, f1, s2) == 43);
    RChain48 a = {0, NULL}, b = {0, &a}, c = {0, &b};
    CHECK(RLastAfter(&c) == &a && RLastAfter(&a) == NULL && RLastAfter(&b) == &a);
    uint8_t px[4];
    CHECK(RStepFourBytes(px, 0, stp) == 0 && px[3] == 0xff);
    idx = 0;
    fail_at = 1;
    CHECK(RStepFourBytes(px, 1, stp) == 1);
    idx = 0;
    fail_at = 3;
    CHECK(RStepFourBytes(px, 1, stp) == 1);
    idx = 0;
    fail_at = -1;
    CHECK(RStepFourBytes(px, 1, stp) == 0);
    if (!fails) printf("rleaf48 ok\n");
    return fails != 0;
}
