#include "../src/Engine/RLeaf51.h"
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
static void w16(uint8_t *o, int off, int16_t v)
{
    memcpy(o + off, &v, 2);
}
static void w32(uint8_t *o, int off, uint32_t v)
{
    memcpy(o + off, &v, 4);
}
static int16_t sc(int32_t v, uint32_t f)
{
    return (int16_t)(v * (int32_t)f / 0x10000);
}
static int rc;
static int32_t rdf(uint32_t bits, int32_t *out)
{
    rc++;
    *out = bits == 5 ? 3 : (rc == 2 ? 4 : 1);
    return 0;
}
static int32_t call7(void)
{
    return 7;
}
static uint32_t cl(void)
{
    return 7;
}
int main(void)
{
    RNode51 a = {{0}, (RNode51 *)1}, b = {{0}, (RNode51 *)1}, c = {{0}, NULL};
    RHead51 h = {{0}, NULL};
    RAppendLinked(&h, &a);
    CHECK(h.head == &a && a.next == NULL);
    RAppendLinked(&h, &b);
    CHECK(a.next == &b && b.next == NULL);
    RAppendLinked(&h, &c);
    CHECK(b.next == &c);
    uint8_t blk[0x70] = {0};
    w16(blk, 0x24, 10);
    w16(blk, 0x26, 20);
    w16(blk, 0x28, 100);
    w16(blk, 0x2a, 200);
    int16_t pt[2] = {15, 30};
    RMapPointScaled(blk, pt, sc);
    CHECK(pt[0] == 105 && pt[1] == 210);
    w16(blk, 0x56, 1);
    w32(blk, 0x5c, 0x20000);
    pt[0] = 15;
    pt[1] = 30;
    RMapPointScaled(blk, pt, sc);
    CHECK(pt[0] == 110 && pt[1] == 210);
    int32_t st = 0, q[4] = {0};
    CHECK(RReadSignedQuad(&st, rdf, q) == 0 && q[0] == -4 && q[2] == 1 && q[1] == 1 && q[3] == 1);
    int16_t blkm[8] = {1, -0x27, 2, 3, -0x28, 5, 6, 7};
    uint32_t sp = 0;
    CHECK(RMarkerSpan(blkm, 0, &sp) == 0 && sp == 8);
    sp = 0;
    CHECK(RMarkerSpan(blkm, 5, &sp) == 5 && sp == 0);
    int32_t e = 0;
    CHECK(RNullErr(0, &e) == 9 && RNullErr(1, &e) == 0x28d5);
    uint32_t ee = 5;
    CHECK(RCallOrErr(NULL, &ee, cl) == 0x27a7 && ee == 0x27a7 && RCallOrErr(blk, &ee, cl) == 7 && ee == 0);
    ee = 0;
    CHECK(RCallOrErrBool(NULL, &ee, cl) == 0 && ee == 0x27a7 && RCallOrErrBool(blk, &ee, cl) == 1);
    (void)call7;
    if (!fails) printf("rleaf51 ok\n");
    return fails != 0;
}
