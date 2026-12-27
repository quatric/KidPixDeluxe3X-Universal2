#include "../src/Engine/RLeaf123.h"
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
static uint32_t hookRet, hitRet, nhook, nhit;
static uint32_t hook(uint32_t fn, uint32_t a, uint32_t b)
{
    nhook++;
    return hookRet;
}
static uint32_t hit(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    nhit++;
    return hitRet;
}
static uint32_t nextAlloc = 0x8000;
static uint32_t alloc(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    uint32_t r = nextAlloc;
    nextAlloc += 0x100;
    return r;
}
static float midy(float x, float y, float w, float h)
{
    return y + h / 2;
}
static float midx(float x, float y, float w, float h)
{
    return x + w / 2;
}
static void wf(uint32_t a, float f)
{
    memcpy(M + a, &f, 4);
}
static float rf(uint32_t a)
{
    float f;
    memcpy(&f, M + a, 4);
    return f;
}

static void win(uint32_t w, uint32_t next, uint32_t flags, int l, int t, int r, int b)
{
    w32(w + 0x10, next);
    w32(w + 0x5c, flags);
    w16(w + 0xa0, l);
    w16(w + 0xa2, t);
    w16(w + 0xa4, r);
    w16(w + 0xa6, b);
}

int main(void)
{
    memset(M, 0, sizeof M);
    w32(0x100 + 0x10, 0x200); /* root list head */
    win(0x200, 0x300, 1, 0, 0, 10, 10);
    win(0x300, 0, 1, 20, 20, 40, 40);
    uint32_t pt = (uint32_t)(25 & 0xffff) | ((uint32_t)30 << 16);
    CHECK(RFindWindowAt(&G, pt, 1, 0, 0, 0, 0x100, hook, hit) == 0x300);
    pt = (uint32_t)(5 & 0xffff) | ((uint32_t)5 << 16);
    CHECK(RFindWindowAt(&G, pt, 1, 0, 0, 0, 0x100, hook, hit) == 0x200);
    CHECK(RFindWindowAt(&G, (uint32_t)(50 & 0xffff) | (50u << 16), 1, 0, 0, 0, 0x100, hook, hit) == 0);
    w32(0x200 + 0x5c, 0); /* flags 0 and mask2 0: skipped */
    CHECK(RFindWindowAt(&G, pt, 0, 0, 0, 0, 0x100, hook, hit) == 0);
    w32(0x200 + 0x5c, 1);
    /* flag 0x100 excludes */
    w32(0x200 + 0x5c, 0x101);
    CHECK(RFindWindowAt(&G, pt, 1, 0, 0, 0, 0x100, hook, hit) == 0);
    w32(0x200 + 0x5c, 1);
    /* mask tests */
    CHECK(RFindWindowAt(&G, pt, 1, 1, 1, 0, 0x100, hook, hit) == 0x200);
    CHECK(RFindWindowAt(&G, pt, 1, 1, 1, 1, 0x100, hook, hit) == 0);
    CHECK(RFindWindowAt(&G, pt, 1, 1, 0, 1, 0x100, hook, hit) == 0x200);
    /* byte c1 set: asks hit */
    wb(0x200 + 0xc1, 1);
    hitRet = 0;
    nhit = 0;
    CHECK(RFindWindowAt(&G, pt, 1, 0, 0, 0, 0x100, hook, hit) == 0 && nhit == 1);
    hitRet = 1;
    CHECK(RFindWindowAt(&G, pt, 1, 0, 0, 0, 0x100, hook, hit) == 0x200);
    /* hook word */
    w32(0x200 + 0x34, 0x999);
    hookRet = 0;
    nhook = 0;
    CHECK(RFindWindowAt(&G, pt, 1, 0, 0, 0, 0x100, hook, hit) == 0 && nhook == 1);
    hookRet = 1;
    CHECK(RFindWindowAt(&G, pt, 1, 0, 0, 0, 0x100, hook, hit) == 0x200);
    /* init state */
    memset(M, 0, sizeof M);
    w32(0x500, 0x600);
    w32(0x504, 77);
    w32(0x600 - 0xc, 0x40); /* other: base 0x600, its offset word -0xc = 0x40 */
    wf(0x700, 10);
    wf(0x704, 20);
    wf(0x708, 4);
    wf(0x70c, 6);
    RInitStreamState(&G, 0x800, 0x500, 3.0f, 9, 0x700, alloc, midy, midx);
    CHECK(r32(0x800) == 0x600 && r32(0x800 + 0x40) == 77);
    CHECK(rf(0x800 + 16) == 3.0f && rf(0x800 + 20) == 9.0f && M[0x800 + 28] == 9 && r32(0x800 + 24) == 0);
    CHECK(r32(0x800 + 4) == 0x8000 && r32(0x800 + 8) == 0x8100 && r32(0x800 + 12) == 0x8200);
    CHECK(rf(0x8100) == 10 && rf(0x8104) == 20 && rf(0x8108) == 4 && rf(0x810c) == 6);
    CHECK(rf(0x8200) == 12.0f && rf(0x8204) == 23.0f);
    printf(fails ? "FAILED %d\n" : "OK\n", fails);
    return fails != 0;
}
