#include "../src/Engine/RLeaf122.h"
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
static uint32_t L[64], B[64], C[64], nL, failAt;
static uint32_t put(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    if (nL < 64) {
        L[nL] = b;
        B[nL] = c ? r32(c) & 0xffff : 0;
        C[nL] = c;
    }
    return nL++ == failAt ? 1 : 0;
}
static uint32_t rec(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    if (nL < 64) {
        L[nL] = b;
        B[nL] = c;
    }
    nL++;
    return 0;
}
static float half(uint32_t a, uint32_t b)
{
    return 0.5f;
}
static double got[16];
static int ngot;
static void mm(const double m[16])
{
    memcpy(got, m, sizeof got);
    ngot++;
}

int main(void)
{
    /* byte scale: one record, stride 2, length 8 bytes (two lanes of 4 each), data at 0x300 */
    memset(M, 0, sizeof M);
    w32(0x100, 1);
    w32(0x104, 2);
    w32(0x108, 8);
    w32(0x10c, 0x300);
    /* wait: length is the span in bytes along the lane: data + len + lane end; lane steps stride per element, four
     * elements per pass -> len must be 4 * stride = 8 */
    for (int i = 0; i < 16; i++)
        M[0x300 + i] = (uint8_t)(int8_t)(i % 2 ? -20 : 10 + i);
    RScaleBytes(&G, 0x100, 1, 2, half);
    CHECK((int8_t)M[0x300] == 5 && (int8_t)M[0x302] == 6 && (int8_t)M[0x304] == 7 && (int8_t)M[0x306] == 8);
    CHECK((int8_t)M[0x301] == -10 && (int8_t)M[0x303] == -10 && (int8_t)M[0x307] == -10);
    CHECK((int8_t)M[0x308] == (int8_t)(10 + 8)); /* beyond the span untouched */
    /* records C */
    memset(M, 0, sizeof M);
    w16(0x200, 2);
    w16(0x202, 7);
    w16(0x204, 8);
    w16(0x206, 9);
    w16(0x208, 10);
    w16(0x20a, 11);
    nL = 0;
    failAt = 99;
    w32(0x400 + 4, 55);
    CHECK(RPutRecordsC(&G, 0x400, 0x200, 3, 0x500, put, put, rec) == 55);
    /* count in one unit; per entry put 2 units, then rec(p, entry + 2 bytes, 2 < n) */
    CHECK(nL == 5 && L[0] == 1 && B[0] == 2 && L[1] == 2 && B[1] == 7 && L[2] == 0x204 && B[2] == 1);
    nL = 0;
    failAt = 1;
    RPutRecordsC(&G, 0x400, 0x200, 3, 0x500, put, put, rec);
    CHECK(nL == 2);
    /* big count: 0xff and then the short */
    nL = 0;
    failAt = 99;
    w16(0x200, 0x100);
    RPutRecordsC(&G, 0x400, 0x200, 1, 0x500, put, put, rec);
    CHECK(L[0] == 1 && B[0] == 0xff && L[1] == 2 && B[1] == 0x100);
    nL = 0;
    RPutRecordsC(&G, 0x400, 0, 1, 0x500, put, put, rec);
    CHECK(nL == 1 && L[0] == 8);
    /* matrices */
    RMultAffine(1.5f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, mm);
    CHECK(ngot == 1 && got[0] == 1.5 && got[1] == 2 && got[4] == 3 && got[5] == 4 && got[10] == 1 && got[12] == 5 &&
          got[13] == 6 && got[15] == 1 && got[2] == 0 && got[11] == 0);
    RMultAffineFixed(65536, 32768, 0, 131072, 7, 8, mm);
    CHECK(got[0] == 1.0 && got[1] == 0.5 && got[4] == 0 && got[5] == 2.0 && got[12] == 7 && got[13] == 8 &&
          got[15] == 1);
    printf(fails ? "FAILED %d\n" : "OK\n", fails);
    return fails != 0;
}
