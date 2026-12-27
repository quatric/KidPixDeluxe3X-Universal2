#include "../src/Engine/RLeaf120.h"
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
static uint32_t L[64], A2[64], nL, failAt;
static uint32_t cb(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    if (nL < 64) {
        L[nL] = a;
        A2[nL] = b;
    }
    return nL++ == failAt ? 1 : 0;
}
static uint32_t put(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    if (nL < 64) {
        L[nL] = b;
        A2[nL] = r32(c);
    }
    return nL++ == failAt ? 1 : 0;
}
static uint16_t sw(uint16_t u)
{
    return (uint16_t)((u << 8) | (u >> 8));
}

int main(void)
{
    /* swap out: 1 record; list A at 0x20 (count 2, pairs), list B at 0x40 (count 1) */
    memset(M, 0, sizeof M);
    w16(0x100, 0);
    w16(0x102, 1); /* header: count in short 1 */
    w16(0x100 + 4 + 4, 0x20);
    w16(0x100 + 4 + 6, 0x40);
    uint16_t av[] = {2, 0x0102, 0x0304, 0x0506, 0x0708}, bv[] = {1, 0x1112, 0x1314};
    for (int i = 0; i < 5; i++)
        w16(0x120 + i * 2, av[i]);
    for (int i = 0; i < 3; i++)
        w16(0x140 + i * 2, bv[i]);
    nL = 0;
    failAt = 99;
    RSwapRecordTableOut(&G, 0x100, cb);
    CHECK((uint16_t)r16(0x120) == sw(2) && (uint16_t)r16(0x122) == sw(0x0102) && (uint16_t)r16(0x126) == sw(0x0506) &&
          (uint16_t)r16(0x128) == sw(0x0708));
    CHECK((uint16_t)r16(0x140) == sw(1) && (uint16_t)r16(0x142) == sw(0x1112) && (uint16_t)r16(0x144) == sw(0x1314));
    CHECK((uint16_t)r16(0x102) == sw(1) && nL == 1 && L[0] == 0x104);
    /* swap in is the inverse on the swapped data */
    nL = 0;
    RSwapRecordTableIn(&G, 0x100, cb);
    CHECK((uint16_t)r16(0x120) == 2 && (uint16_t)r16(0x122) == 0x0102 && (uint16_t)r16(0x128) == 0x0708 &&
          (uint16_t)r16(0x140) == 1 && (uint16_t)r16(0x102) == 1 && L[0] == 0x104);
    /* records A: one record then terminator */
    memset(M, 0, sizeof M);
    wb(0x200, 1);
    w16(0x202, 7);
    w16(0x204, 8);
    w32(0x300 + 8, 3);
    w32(0x300 + 12, 5); /* 29 bits */
    nL = 0;
    failAt = 99;
    CHECK(RPutRecordsA(&G, 0x300, 0x200, 2, 0x400, put, cb, cb) == 0);
    /* puts: 1 (rec byte 1), 2 (7), 2 (8), put8 (cb), put20, then terminator: put 1 (0) */
    CHECK(nL == 6 && L[0] == 1 && A2[0] == 1 && L[1] == 2 && A2[1] == 7 && L[2] == 2 && A2[2] == 8 && L[3] == 0x300 &&
          A2[3] == 0x200 + 8 && A2[4] == 0x200 + 0x20 && L[5] == 1 && A2[5] == 0);
    CHECK(r32(0x300 + 8) == 4 && r32(0x300 + 12) == 0 && r32(0x300 + 4) == 0);
    nL = 0;
    failAt = 1;
    w32(0x300 + 4, 77);
    CHECK(RPutRecordsA(&G, 0x300, 0x200, 2, 0x400, put, cb, cb) == 77 && nL == 2);
    /* records B */
    memset(M, 0, sizeof M);
    w16(0x500, 1);
    w16(0x502, 9);
    w32(0x600 + 8, 100);
    w32(0x600 + 4, 5);
    nL = 0;
    failAt = 99;
    CHECK(RPutRecordsB(&G, 0x600, 0x500, 0x700, put, cb) == 0);
    CHECK(nL == 7 && L[0] == 2 && L[1] == 2 && A2[1] == 9 && L[2] == 0x600 && A2[2] == 0x504 && L[3] == 4 &&
          L[4] == 2 && L[5] == 2 && L[6] == 0x600);
    CHECK(A2[3] == 0 && r32(0x600 + 8) == 100 && r32(0x600 + 12) == 0 && r32(0x600 + 4) == 0);
    printf(fails ? "FAILED %d\n" : "OK\n", fails);
    return fails != 0;
}
