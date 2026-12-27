#include "../src/Engine/RLeaf9.h"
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
int main(void)
{
    uint8_t o[0x800];
    memset(o, 0, sizeof o);
    RSetShortIfNonZero(o, 0);
    CHECK(o[0x60] == 0);
    RSetShortIfNonZero(o, 7);
    CHECK(o[0x60] == 7);
    RSetShortAtIfObj(NULL, 100, 1);
    RSetShortAtIfObj(o, 100, 5);
    CHECK(o[100] == 5);
    RSetThreeShorts(o, 2, 10, 20);
    CHECK(o[0x3c] == 2 && o[0x3e] == 10 && o[0x40] == 20);
    o[0x5b6] = 1;
    o[0x5b7] = 2;
    o[0x5b8] = 3;
    uint8_t a, b, c;
    RGetThreeBytes(o, &a, &b, &c);
    CHECK(a == 1 && b == 2 && c == 3);
    RInitFlag7c(o);
    CHECK(o[0x7c] == 1);
    uint32_t w[5];
    o[0x14] = 9;
    RCopy3From14(w, o);
    CHECK(w[0] == 9);
    RCopy4From14(w, o);
    CHECK(w[0] == 9);
    o[0x10] = 1;
    RRetainCount(o);
    CHECK(o[0x10] == 2);
    RRetainCount(NULL);
    uint32_t f[0x10];
    memset(f, 0xff, sizeof f);
    RInitFlagsWord(f, 3);
    CHECK(f[0] == 0 && f[0xc] == 0xfffffffcu);
    CHECK(RInitMarker(o) == 0 && o[0x9f] == 0xbf && o[0xa0] == 0xff);
    uint32_t t[3] = {1, 2, 3};
    RCopy3To4(o, t);
    CHECK(o[8] == 2);
    uint32_t d = 0, s = 5;
    RCopyWordIfDst(NULL, &s);
    RCopyWordIfDst(&d, &s);
    CHECK(d == 5);
    uint8_t sb[3] = {1, 0, 7}, db[3] = {0};
    RCopyShortByteIfDst(db, sb);
    CHECK(db[0] == 1 && db[2] == 7);
    uint32_t z[4] = {1, 1, 1, 1};
    RZero3(z);
    CHECK(z[2] == 0 && z[3] == 1);
    RZero4Words(z);
    CHECK(z[3] == 0);
    RSet3(z, 1, 2, 3);
    CHECK(z[2] == 3);
    uint32_t cy[5];
    RSetCycle(cy, 1, 2, 3);
    CHECK(cy[4] == 1 && cy[2] == 2);
    uint16_t sh[2] = {0x0102, 0x0304};
    RSwapShorts(sh, 4);
    CHECK(sh[0] == 0x0201 && sh[1] == 0x0403);
    uint32_t r[2] = {2, 5};
    CHECK(RInHalfOpen(r, 2) && !RInHalfOpen(r, 5) && !RInHalfOpen(r, 1));
    CHECK(RSkipBlanks("a \t b", 1) == 4);
    uint32_t sl = 4;
    CHECK(RSwapWord(&sl, 6) == 4 && sl == 6);
    CHECK(RRecordsBytes(0) == 0 && RRecordsBytes(2) == 0x62);
    uint16_t cur = 0;
    CHECK(RStepBelowLimit(&cur, 2) && !RStepBelowLimit(&cur, 2));
    RSetFourShorts(o, 1, 2, 3, 4);
    CHECK(o[0x17e] == 4);
    if (!fails) printf("rleaf9 ok\n");
    return fails != 0;
}
