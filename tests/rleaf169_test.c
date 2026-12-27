#include "../src/Engine/RLeaf169.h"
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
static void wb(uint32_t a, uint8_t v)
{
    M[a] = v;
}
static const RGuest70 G = {r32, r16, w32, w16, wb};
#define A8 uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h
static uint32_t hit = 1, lkArgs[3], attArgs[3], rel, dis, ap[3], layArgs[3];
static uint32_t getf(A8)
{
    return 0x100;
}
static uint32_t lookf(A8)
{
    lkArgs[0] = a;
    lkArgs[1] = b;
    lkArgs[2] = c;
    if (hit) w32(d, 0x500);
    return 0;
}
static uint32_t makef(A8)
{
    return a + b;
}
static uint32_t wrapf(A8)
{
    return a + 1;
}
static uint32_t attf(A8)
{
    attArgs[0] = a;
    attArgs[1] = b;
    attArgs[2] = c;
    return 0;
}
static uint32_t relf(A8)
{
    rel = a;
    return 0;
}
static uint32_t disf(A8)
{
    dis = a;
    return 0;
}
static uint64_t layf(uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    layArgs[0] = a;
    layArgs[1] = b;
    layArgs[2] = c;
    return 0x0000000700000009ull;
}
static uint32_t apf(A8)
{
    ap[0] = a;
    ap[1] = b;
    ap[2] = c;
    return 0;
}
static uint32_t selfv = 77, waitc, failed = 0xffff, waited;
static uint32_t selff(A8)
{
    return selfv;
}
static uint32_t eqf(A8)
{
    return a == b;
}
static uint32_t twf(A8)
{
    waited = r32(0x600 + 8);
    return waitc;
}
static uint32_t failf(A8)
{
    failed = a;
    return 0;
}

int main(void)
{
    w32(0x100 + 8, 0x40);
    w32(0x300 + 8, 0x1000);
    w32(0x300 + 0xc, 0x2222);
    w16(0x300 + 0x10, -2);
    w32(0x300 + 0x14, 0x7000);
    w32(0x300 + 0x18, 0x11112222);
    w32(0x500 + 0x20, 0x00040002);
    w32(0x500 + 0x24, 0x00080005);
    RRefreshItemAttach(&G, 0x300, 0x700, getf, lookf, makef, wrapf, attf, relf, disf, layf, apf);
    CHECK(lkArgs[0] == 0x40 && lkArgs[1] == 0x2222 && lkArgs[2] == 0xfffffffe);
    CHECK(r32(0x300 + 0x14) == 0x1000 + 0x500 + 1);
    CHECK(r32(0x300 + 0x18) == ((6u << 16) | 3u) && attArgs[2] == 0x7000 && rel == 0x7000 && dis == 0x7000);
    CHECK(layArgs[0] == 0x00040002 && layArgs[2] == 0x11112222 && ap[0] == 0x500 && ap[1] == 9 && ap[2] == 7);
    CHECK(r32(0x704) == 0);
    hit = 0;
    ap[0] = 0;
    RRefreshItemAttach(&G, 0x300, 0x700, getf, lookf, makef, wrapf, attf, relf, disf, layf, apf);
    CHECK(ap[0] == 0);
    /* condition wait */
    w32(0x600 + 8, 77);
    waitc = 0x3c;
    CHECK(RCondTimedWait(&G, 0x600, 2500000000u, 0, 0x680, selff, eqf, twf, failf) == 1);
    CHECK(r32(0x680) == 2 && r32(0x684) == 500000000 && waited == 0 && r32(0x600 + 8) == 77);
    waitc = 0;
    CHECK(RCondTimedWait(&G, 0x600, 5, 0, 0x680, selff, eqf, twf, failf) == 0 && r32(0x680) == 0 && r32(0x684) == 5);
    waitc = 22;
    CHECK(RCondTimedWait(&G, 0x600, 5, 0, 0x680, selff, eqf, twf, failf) == 0 && failed == 22);
    w32(0x600 + 8, 1);
    RCondTimedWait(&G, 0x600, 5, 0, 0x680, selff, eqf, twf, failf);
    CHECK(failed == 1);
    return fails != 0 ? 1 : (printf("rleaf169 OK\n"), 0);
}
