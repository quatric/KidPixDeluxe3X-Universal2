#include "../src/Engine/RLeaf47.h"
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
static uint8_t pool[64];
static uint8_t *al(size_t n)
{
    (void)n;
    return pool;
}
static uint32_t fb(void)
{
    return 9;
}
int main(void)
{
    RVec47 v = {pool, pool, pool};
    RVecInitAlloc16(&v, 0, al);
    CHECK(v.begin == NULL && v.cap == NULL);
    RVecInitAlloc16(&v, 3, al);
    CHECK(v.begin == pool && v.end == pool && v.cap == pool + 48);
    uint32_t t[7] = {2, 0, 4, 5, 8, 1, 1};
    CHECK(RFillBufferSizes(t, 100) == 1 && t[1] == 50 && t[4] == 8);
    uint32_t u[4] = {1, 0, 0, 5};
    CHECK(RFillBufferSizes(u, 10) == 0);
    uint8_t o[0x1b0] = {0};
    uint32_t in = 77, out = 0;
    CHECK(RSetProp1a(o, 0x1a, &in, fb) == 0 && RGetProp1a(o, 0x1a, &out, fb) == 0 && out == 77);
    CHECK(RSetProp1a(o, 0x1d, &in, fb) == 0xffffd58f && RSetProp1a(o, 3, &in, fb) == 9 &&
          RGetProp1a(o, 3, &out, fb) == 9);
    CHECK(RGetPropFa01(o, 0xfa01, 1, &out, fb) == 0xffffd58b && out == 0);
    o[0x1a4] = 5;
    CHECK(RGetPropFa01(o, 0xfa01, 1, &out, fb) == 0 && out == 5 && RGetPropFa01(o, 0xfa01, 2, &out, fb) == 9);
    uint32_t a[7] = {2, 3, 0, 0, 2, 0, 0}, b[4] = {1, 1, 0, 0};
    uint32_t r = RAdjustTableOffsets(fb, a, b, 2);
    CHECK(r == 9 && a[3] == 24 && a[6] == 16 && b[3] == 8);
    if (!fails) printf("rleaf47 ok\n");
    return fails != 0;
}
