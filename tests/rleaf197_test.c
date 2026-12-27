#include "../src/Engine/RLeaf197.h"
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
static uint32_t nextBuf = 0x4000, ndel, lenErr;
static uint32_t allocf(A8)
{
    uint32_t r = nextBuf;
    nextBuf += 0x400;
    return r;
}
/* uninitialized copy forward / copy backward over 4-byte elements */
static uint32_t copyf(A8)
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
static void setv(uint32_t at, const uint32_t *v, int n)
{
    for (int i = 0; i < n; i++)
        w32(at + i * 4, v[i]);
}
static int eq(uint32_t at, const uint32_t *v, int n)
{
    for (int i = 0; i < n; i++)
        if (r32(at + i * 4) != v[i]) return 0;
    return 1;
}

int main(void)
{
    uint32_t vec = 0x100;
    uint32_t base[] = {1, 2, 3, 4};
    /* capacity 8: begin 0x200, end 0x210, cap end 0x220 */
    setv(0x200, base, 4);
    w32(vec, 0x200);
    w32(vec + 4, 0x210);
    w32(vec + 8, 0x220);
    uint32_t ins[] = {10, 11};
    setv(0x300, ins, 2);
    /* short range (cnt 2 < after 2? after = 2 from pos index 2 -> equal -> long path) */
    RVectorRangeInsert(&G, vec, 0x208, 0x300, 0x308, allocf, copyf, backf, delf, lef);
    uint32_t e1[] = {1, 2, 10, 11, 3, 4};
    CHECK(eq(0x200, e1, 6) && r32(vec + 4) == 0x218 && ndel == 0);
    /* insert at the front with a shorter range (cnt 1 < after 6) */
    uint32_t one[] = {99};
    setv(0x320, one, 1);
    RVectorRangeInsert(&G, vec, 0x200, 0x320, 0x324, allocf, copyf, backf, delf, lef);
    uint32_t e2[] = {99, 1, 2, 10, 11, 3, 4};
    CHECK(eq(0x200, e2, 7) && r32(vec + 4) == 0x21c);
    /* range of 3 into the remaining space of 1: reallocation */
    uint32_t three[] = {7, 8, 9};
    setv(0x340, three, 3);
    RVectorRangeInsert(&G, vec, 0x204, 0x340, 0x34c, allocf, copyf, backf, delf, lef);
    uint32_t e3[] = {99, 7, 8, 9, 1, 2, 10, 11, 3, 4};
    uint32_t nb = r32(vec);
    CHECK(nb == 0x4000 && eq(nb, e3, 10) && r32(vec + 4) == nb + 40 && r32(vec + 8) == nb + (7 + 7) * 4 && ndel == 1);
    /* empty range does nothing */
    uint32_t before = r32(vec + 4);
    RVectorRangeInsert(&G, vec, nb, 0x340, 0x340, allocf, copyf, backf, delf, lef);
    CHECK(r32(vec + 4) == before);
    /* too long a range reports a length error */
    w32(vec + 8, nb + 40);
    RVectorRangeInsert(&G, vec, nb, 0x340, 0x344, allocf, copyf, backf, delf, lef);
    CHECK(lenErr == 0);
    return fails != 0 ? 1 : (printf("rleaf197 OK\n"), 0);
}
