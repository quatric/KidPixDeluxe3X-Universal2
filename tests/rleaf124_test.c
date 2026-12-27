#include "../src/Engine/RLeaf124.h"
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
static uint32_t L[64], V[64], nL, failAt, stateRet;
static uint32_t put(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    if (nL < 64) {
        L[nL] = b;
        V[nL] = r32(c);
    }
    return nL++ == failAt ? 1 : 0;
}
static uint32_t cb(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    if (nL < 64) L[nL] = a;
    nL++;
    return 0x1234;
}
static uint32_t state(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return stateRet;
}
static uint32_t cap[4];
static uint32_t grab(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    cap[0] = a;
    cap[1] = b;
    cap[2] = c;
    cap[3] = d;
    return 0xfffe0007u;
}

int main(void)
{
    memset(M, 0, sizeof M);
    for (int i = 0; i < 15; i++) {
        M[0x100 + i * 2] = i + 1;
        M[0x100 + i * 2 + 1] = 0xa0 + i;
    }
    int16_t r = RSwapHeaderCall(&G, 5, 0x100, 0x200, 6, 7, 8, grab);
    CHECK(r == 7 && cap[0] == 5 && cap[1] == 0x200 && cap[2] == 6 && cap[3] == 7);
    CHECK((uint16_t)r16(0x200) == 0x01a0 && (uint16_t)r16(0x200 + 22) == (uint16_t)(0x0cab) && r16(0x200 + 24) == 0);
    CHECK((uint16_t)r16(0x200 + 26) == (uint16_t)((0xa0 + 12) | ((13) << 8)) &&
          (uint16_t)r16(0x200 + 28) == (uint16_t)((0xa0 + 14) | (15 << 8)));
    /* enable edge */
    memset(M, 0, sizeof M);
    w32(0x300 + 0x128, 1);
    stateRet = 0;
    nL = 0;
    RSyncEnableEdge(&G, 0x300, 0, state, cb, cb, cb, cb); /* on, not wanted: a, b */
    CHECK(nL == 2 && L[0] == 0x408 && M[0x300 + 0x124] == 0);
    nL = 0;
    wb(0x300 + 0x124, 0);
    RSyncEnableEdge(&G, 0x300, 1, state, cb, cb, cb, cb); /* on, wanted = 0 ^ 1 = 1: same */
    CHECK(nL == 0);
    stateRet = 1;
    nL = 0;
    RSyncEnableEdge(&G, 0x300, 1, state, cb, cb, cb, cb); /* off, wanted 1: c, d */
    CHECK(nL == 2 && M[0x300 + 0x124] == 1);
    nL = 0;
    RSyncEnableEdge(&G, 0, 0, state, cb, cb, cb, cb);
    CHECK(nL == 0);
    /* flagged record: flags 7, two entries */
    memset(M, 0, sizeof M);
    wb(0x500 + 10, 7);
    wb(0x500 + 11, 2);
    w32(0x500, 0x11111111);
    w32(0x504, 0x22222222);
    w16(0x508, 0x3333);
    w32(0x500 + 12, 0xaaaa);
    w32(0x500 + 16, 100);
    w32(0x500 + 20, (uint32_t)-40);
    w32(0x500 + 24, 0xbbbb);
    w32(0x500 + 28, 6);
    w32(0x500 + 32, 8);
    w32(0x600 + 4, 9);
    nL = 0;
    failAt = 99;
    CHECK(RPutFlaggedRecord(&G, 0x600, 0x500, 0x700, put) == 0 && r32(0x600 + 4) == 0);
    CHECK(nL == 3 + 1 + 6 && L[0] == 1 && V[0] == 7 && L[1] == 4 && V[1] == 0x11111111 && V[2] == 0x22222222 &&
          L[3] == 2 && (V[3] & 0xffff) == 0x3333);
    CHECK(V[4] == 0xaaaa && L[5] == 2 && (V[5] & 0xffff) == 50 && (V[6] & 0xffff) == (uint16_t)-20 && V[7] == 0xbbbb &&
          (V[8] & 0xffff) == 3 && (V[9] & 0xffff) == 4);
    nL = 0;
    failAt = 5;
    w32(0x600 + 4, 9);
    CHECK(RPutFlaggedRecord(&G, 0x600, 0x500, 0x700, put) == 9 && nL == 6);
    printf(fails ? "FAILED %d\n" : "OK\n", fails);
    return fails != 0;
}
