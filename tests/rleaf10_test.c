#include "../src/Engine/RLeaf10.h"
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
    CHECK(RIsStreamKind(0x74535741u) && RIsStreamKind(0x74334441u) && !RIsStreamKind(1));
    int x = 0;
    CHECK(RSameOrEqualAt4(&x, &x, 1, 2) && RSameOrEqualAt4(&x, 0, 3, 3) && !RSameOrEqualAt4(&x, 0, 3, 4));
    CHECK(RCmp3(1, 2) == -1 && RCmp3(2, 2) == 0 && RCmp3(3, 2) == 1);
    uint16_t a16 = 0x0201, b16 = 0x0102;
    CHECK(RCmp3Swap16(&a16, &b16) == 0);
    uint32_t a32 = 0x04030201u, b32 = 0x01020304u;
    CHECK(RCmp3Swap32(&a32, &b32) == 0);
    uint8_t o[0x20] = {0};
    o[0x14] = 6;
    CHECK(RWord14OrZero(o) == 6 && RWord14OrZero(0) == 0);
    uint32_t w[16];
    memset(w, 1, sizeof w);
    RZeroWords(w, 10);
    CHECK(w[9] == 0 && w[10] != 0);
    uint32_t v = 7;
    CHECK(RFillWords(w, 3, &v) == w + 3 && w[2] == 7);
    float f[6] = {1, 1, 2, 2, 3, 3};
    RScaleStrided(f, 6, 2.f, 2);
    CHECK(f[0] == 2 && f[1] == 1 && f[4] == 6);
    CHECK(RFloatToFixed(1.0f) == 65536 && RFloatToFixed(1e10f) == 0x7fffffff);
    int16_t s = 0;
    CHECK(RTakeZero(&s) == 1);
    s = 4;
    CHECK(RTakeZero(&s) == 0 && s == 0);
    RCNode h, n1, n2;
    h.next = &n1;
    n1.next = &n2;
    n2.next = &h;
    n1.value = 3;
    n2.value = 5;
    uint32_t key = 5;
    RCNode *r;
    CHECK(RCircularFind(&h, &key, &r) && r == &n2);
    key = 9;
    CHECK(!RCircularFind(&h, &key, &r) && r == &h);
    uint32_t t[6];
    RInitTreeHeader(t);
    CHECK(t[5] == 0 && t[3] == (uint32_t)(uintptr_t)(t + 1));
    uint32_t d3[3] = {0}, s3[3] = {1, 2, 3};
    RCopy3IfDst(d3, s3);
    CHECK(d3[2] == 3);
    RCopy3IfDst(0, s3);
    uint32_t d2[2] = {0};
    RCopy2IfDst(d2, s3);
    CHECK(d2[1] == 2);
    CHECK(RTagDirection(0xff) == -1 && RTagDirection(0x80) == 0 && RTagDirection(0x10) == 1 &&
          RTagDirection(0x01) == 2);
    int32_t cnt = 2;
    uint8_t buf[8], *cur = buf;
    CHECK(RCountdownAdvance(&cnt, &cur) && cur == buf + 2 && !RCountdownAdvance(&cnt, &cur) && cur == buf + 2);
    uint8_t da[0x40] = {0}, sa[0x40];
    memset(sa, 3, sizeof sa);
    RCopyFields28(da, sa);
    CHECK(da[0x34] == 3 && da[0x31] == 0);
    uint32_t p1 = 1, p2 = 2;
    RSetPtrsIfNonNull(&p1, &p2, 0, 9);
    CHECK(p1 == 1 && p2 == 9);
    RChain4 c3 = {0, 0}, c2 = {0, &c3}, c1 = {0, &c2};
    CHECK(RChainContains(&c1, &c3) && !RChainContains(&c1, &c1));
    uint32_t by = 1, bi = 3;
    RAlignBitPos(&by, &bi, 16);
    CHECK(by == 2 && bi == 0);
    CHECK(RLineStart("ab\ncd", 4) == 3 && RLineStart("abc", 2) == 0);
    uint8_t rec[0x10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14};
    RSwapRecordA(rec);
    CHECK(rec[0] == 4 && rec[4] == 6 && rec[6] == 8);
    RSwapRecordB(rec);
    CHECK(rec[0] == 1 && rec[0xc] == 14);
    if (!fails) printf("rleaf10 ok\n");
    return fails != 0;
}
