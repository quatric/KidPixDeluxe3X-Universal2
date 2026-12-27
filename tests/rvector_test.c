#include "../src/Engine/RVector.h"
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
static uint8_t M[0x20000];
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
static void w8(uint32_t a, uint8_t v)
{
    M[a] = v;
}
static const RGuest70 G = {r32, r16, w32, w16, w8};
static uint32_t next = 0x8000, size_, freed;
static int allocs, frees;
static uint32_t alloc(uint32_t n)
{
    uint32_t p = next;
    next += n * size_ + 16;
    allocs++;
    return p;
}
static void rel(uint32_t p)
{
    freed = p;
    frees++;
}
int main(void)
{
    uint32_t v = 0x1000;
    size_ = RVectorSizeFor(0x00005d4c);
    CHECK(size_ == 4 && RVectorSizeFor(1) == 0 && kRVectorInstanceCount == 77);
    w32(v, 0);
    w32(v + 4, 0);
    w32(v + 8, 0);
    w32(0x2000, 11);
    CHECK(RVectorInsertAux(&G, v, 0, 0x2000, 4, alloc, rel) == 0);
    CHECK(r32(v) != 0 && r32(v + 4) - r32(v) == 4 && r32(v + 8) - r32(v) == 4 && r32(r32(v)) == 11 && allocs == 1 &&
          frees == 0);
    w32(0x2000, 22);
    RVectorInsertAux(&G, v, r32(v), 0x2000, 4, alloc, rel);
    CHECK(r32(v + 4) - r32(v) == 8 && r32(v + 8) - r32(v) == 8 && r32(r32(v)) == 22 && r32(r32(v) + 4) == 11 &&
          allocs == 2 && frees == 1);
    w32(0x2000, 33);
    RVectorInsertAux(&G, v, r32(v) + 8, 0x2000, 4, alloc, rel);
    CHECK(r32(v + 4) - r32(v) == 12 && r32(v + 8) - r32(v) == 16 && r32(r32(v) + 8) == 33);
    w32(0x2000, 44);
    RVectorInsertAux(&G, v, r32(v) + 4, 0x2000, 4, alloc, rel);
    CHECK(r32(v + 4) - r32(v) == 16 && r32(r32(v)) == 22 && r32(r32(v) + 4) == 44 && r32(r32(v) + 8) == 11 &&
          r32(r32(v) + 12) == 33 && allocs == 3);
    /* the value may alias an element that moves */
    RVectorInsertAux(&G, v, r32(v), r32(v) + 4, 4, alloc, rel);
    CHECK(r32(v + 4) - r32(v) == 20 && r32(r32(v)) == 44 && r32(r32(v) + 4) == 22 && r32(r32(v) + 8) == 44);
    /* a 12 byte element */
    size_ = 12;
    w32(v, 0);
    w32(v + 4, 0);
    w32(v + 8, 0);
    w32(0x2100, 1);
    w32(0x2104, 2);
    w32(0x2108, 3);
    RVectorInsertAux(&G, v, 0, 0x2100, 12, alloc, rel);
    w32(0x2100, 4);
    RVectorInsertAux(&G, v, r32(v) + 12, 0x2100, 12, alloc, rel);
    CHECK(r32(v + 4) - r32(v) == 24 && r32(r32(v) + 12) == 4 && r32(r32(v) + 20) == 3 && r32(v + 8) - r32(v) == 24);
    CHECK(RVectorInsertAux(&G, v, 0x4000, 0x2000, 0, alloc, rel) == 1 &&
          RVectorInsertAux(&G, v, 0x4000, 0x2000, 1000, alloc, rel) == 1);
    if (fails) return 1;
    puts("rvector ok");
    return 0;
}
