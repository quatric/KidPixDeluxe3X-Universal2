#include "../src/Engine/RLeaf28.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
static int chk;
static int ck(uint8_t *o)
{
    (void)o;
    return chk;
}
static uint32_t cl(void)
{
    return 55;
}
static uint32_t ra[5];
static void cl6(const uint8_t *o, uint32_t a, uint32_t b, uint32_t c, uint32_t d, int z)
{
    (void)o;
    ra[0] = a;
    ra[1] = b;
    ra[2] = c;
    ra[3] = d;
    ra[4] = (uint32_t)z;
}
static int alt;
static void al(void)
{
    alt++;
}
static short cr(uint32_t h)
{
    return h != 0;
}
static uint32_t tag;
static const uint32_t *rv(uint32_t h)
{
    (void)h;
    return &tag;
}
static int left;
static char sl(int one, int16_t cell[2])
{
    (void)one;
    (void)cell;
    return left-- > 0;
}
static int cmpf(const uint8_t *n, const uint8_t *t, unsigned l)
{
    return memcmp(n, t, l);
}
static int called;
static void cal(void)
{
    called++;
}
int main(void)
{
    uint8_t o[0x100] = {0};
    int16_t cur = 3;
    memcpy(o + 0x14, &cur, 2);
    chk = 0;
    CHECK(RTrySetShort(o, 5, ck) == 1 && o[0x14] == 5);
    chk = 1;
    CHECK(RTrySetShort(o, 9, ck) == 0 && o[0x14] == 5);
    CHECK(RTrySetShort(o, 5, ck) == 1);
    uint32_t w = 7;
    memcpy(o + 0x1c, &w, 4);
    CHECK(RSelectedOrWord(o, cl) == 7);
    o[0x20] = 1;
    CHECK(RSelectedOrWord(o, cl) == 55);
    uint32_t d44 = 9;
    memcpy(o + 0x44, &d44, 4);
    RDefaultThirdArg(o, 1, 2, 0, 4, cl6);
    CHECK(ra[2] == 9 && ra[4] == 0 && ra[0] == 1);
    RDefaultThirdArg(o, 1, 2, 3, 4, cl6);
    CHECK(ra[2] == 3);
    uint32_t pair[2] = {0, 5}, none[2] = {0, 0};
    const uint32_t *pp = pair, *pn = none, *pz = NULL;
    CHECK(RHandleHasWord(&pp) == 1 && RHandleHasWord(&pn) == 0 && RHandleHasWord(&pz) == 0);
    RBufRec b = {malloc(4), 4, 4};
    RFreeBufUnlessAlt(&b, 1, al);
    CHECK(alt == 1 && b.data != NULL);
    RFreeBufUnlessAlt(&b, 0, al);
    CHECK(b.data == NULL && b.cap == 0 && b.len == 0);
    RFreeBufUnlessAlt(&b, 0, al);
    tag = 0x52474e20;
    CHECK(RIsRegionTag(1, cr, rv) == 1);
    tag = 0x72676e52;
    CHECK(RIsRegionTag(1, cr, rv) == 1);
    tag = 5;
    CHECK(RIsRegionTag(1, cr, rv) == 0 && RIsRegionTag(0, cr, rv) == 0);
    left = 3;
    CHECK(RCountSelected(sl) == 3);
    uint8_t tb[64] = {0};
    int16_t cnt = 2;
    memcpy(tb + 8, &cnt, 2);
    uint32_t v1 = 11, v2 = 22;
    memcpy(tb + 10, &v1, 4);
    tb[14] = 3;
    memcpy(tb + 15, "abc", 3); /* next entry at 10 + ((3 + 6) & ~1) = 18 */
    memcpy(tb + 18, &v2, 4);
    tb[22] = 2;
    memcpy(tb + 23, "xy", 2);
    uint32_t out = 0;
    CHECK(RFindPackedEntry(tb, (const uint8_t *)"xy", 0, &out, cmpf) == 0 && out == 22);
    CHECK(RFindPackedEntry(tb, (const uint8_t *)"abc", 3, &out, cmpf) == 0 && out == 11);
    CHECK(RFindPackedEntry(tb, (const uint8_t *)"zz", 0, &out, cmpf) == 0x29d5);
    CHECK(RFindPackedEntry(tb, (const uint8_t *)"xy", 3, &out, cmpf) == 0x29d5);
    o[0xf9] = 0;
    RIfByteSet(o, cal);
    CHECK(called == 0);
    o[0xf9] = 1;
    RIfByteSet(o, cal);
    CHECK(called == 1);
    RIfWordSet(o, cal);
    CHECK(called == 1);
    uint32_t w4 = 1;
    memcpy(o + 4, &w4, 4);
    RIfWordSet(o, cal);
    CHECK(called == 2);
    if (!fails) printf("rleaf28 ok\n");
    return fails != 0;
}
