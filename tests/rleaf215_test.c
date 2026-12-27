#include "../src/Engine/RLeaf215.h"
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
static uint8_t M[0x8000];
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
static uint32_t nextBuf = 0x6000, ndel, nde, lenErr;
static uint32_t allocf(A8)
{
    uint32_t r = nextBuf;
    nextBuf += 0x400;
    return r;
}
static uint32_t movef(A8)
{
    uint32_t n = b - a;
    memmove(M + c, M + a, n);
    return c + n;
}
static uint32_t backf(A8)
{
    uint32_t n = b - a;
    memmove(M + (c - n), M + a, n);
    return c - n;
}
static uint32_t assignf(A8)
{
    memmove(M + c, M + a, b - a);
    return 0;
}
static uint32_t destf(A8)
{
    nde++;
    return 0;
}
static uint32_t delf(A8)
{
    ndel++;
    return 0;
}
static uint32_t lef(A8)
{
    lenErr++;
    return 0;
}
static void pstr(uint32_t at, const char *s)
{
    M[at] = (uint8_t)strlen(s);
    memcpy(M + at + 1, s, strlen(s));
}
int main(void)
{
    pstr(0x100, "ab\\cd\\ef");
    RSplitBackslashString(&G, 0x100, 0x200, 0x300);
    CHECK(!strcmp((char *)M + 0x100, "ab") && !strcmp((char *)M + 0x200, "cd") && !strcmp((char *)M + 0x300, "ef"));
    pstr(0x100, "ab\\cd");
    RSplitBackslashString(&G, 0x100, 0x200, 0x300);
    CHECK(M[0x100] == 0 && !strcmp((char *)M + 0x200, "ab") && !strcmp((char *)M + 0x300, "cd"));
    pstr(0x100, "abcd");
    RSplitBackslashString(&G, 0x100, 0x200, 0x300);
    CHECK(M[0x100] == 4 && M[0x101] == 'a');
    /* vector of 4 words at 0x1000, capacity 8 */
    uint32_t vec = 0x40;
    w32(vec, 0x1000);
    w32(vec + 4, 0x1010);
    w32(vec + 8, 0x1020);
    for (int i = 0; i < 4; i++)
        w32(0x1000 + i * 4, i + 1);
    w32(0x1100, 10);
    w32(0x1104, 11);
    RObjVectorRangeInsert(&G, vec, 0x1008, 0x1100, 0x1108, allocf, movef, movef, backf, assignf, destf, delf, lef);
    uint32_t e1[] = {1, 2, 10, 11, 3, 4};
    for (int i = 0; i < 6; i++)
        CHECK(r32(0x1000 + i * 4) == e1[i]);
    CHECK(r32(vec + 4) == 0x1018 && ndel == 0);
    w32(0x1120, 7);
    w32(0x1124, 8);
    w32(0x1128, 9);
    RObjVectorRangeInsert(&G, vec, 0x1004, 0x1120, 0x112c, allocf, movef, movef, backf, assignf, destf, delf, lef);
    uint32_t nb = r32(vec);
    uint32_t e2[] = {1, 7, 8, 9, 2, 10, 11, 3, 4};
    CHECK(nb == 0x6000 && ndel == 1 && nde == 6);
    for (int i = 0; i < 9; i++)
        CHECK(r32(nb + i * 4) == e2[i]);
    CHECK(r32(vec + 4) == nb + 36 && r32(vec + 8) == nb + 12 * 4);
    uint32_t before = r32(vec + 4);
    RObjVectorRangeInsert(&G, vec, nb, 0x1120, 0x1120, allocf, movef, movef, backf, assignf, destf, delf, lef);
    CHECK(r32(vec + 4) == before);
    /* a longer range than the tail: head shifts, surplus appended */
    w32(vec + 4, nb + 8);
    w32(vec + 8, nb + 48);
    RObjVectorRangeInsert(&G, vec, nb + 4, 0x1120, 0x112c, allocf, movef, movef, backf, assignf, destf, delf, lef);
    CHECK(r32(nb) == 1 && r32(nb + 4) == 7 && r32(nb + 8) == 8 && r32(nb + 12) == 9 && r32(nb + 16) == 7 &&
          r32(vec + 4) == nb + 20);
    return fails != 0 ? 1 : (printf("rleaf215 OK\n"), 0);
}
