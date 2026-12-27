#include "../src/Engine/RLeaf8.h"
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
    RBoxShorts b;
    memset(&b, 0, sizeof b);
    b.left = 1;
    b.top2 = 2;
    b.right = 3;
    b.bottom = 4;
    int16_t x, y;
    RGetRightBottom(&b, &x, &y);
    CHECK(x == 1 && y == 3);
    RGetLeftTop(&b, &x, &y);
    CHECK(x == 2 && y == 4);
    uint8_t buf[0x300];
    memset(buf, 0, sizeof buf);
    RStorePair32(buf, 6, 10, 0x11223344, 0x55667788);
    uint32_t t;
    memcpy(&t, buf + 10, 4);
    CHECK(t == 0x55667788);
    uint8_t src[0x40] = {0};
    src[0x38] = 7;
    RCopyShortAndSet(buf, src, 9);
    CHECK(buf[0x1a0] == 7 && buf[0x1a2] == 9);
    buf[0x6a] = 5;
    RLatchShort(buf);
    CHECK(buf[0x20c] == 5 && buf[0x210] == 1);
    uint32_t w[8] = {0};
    RSetWords8c(w, 1, 2);
    CHECK(w[2] == 1 && w[3] == 2);
    RSetWordByte(buf, 0xabcd, 3);
    uint32_t gw;
    uint8_t gb;
    RGetWordByte(buf, &gw, &gb);
    CHECK(gw == 0xabcd && gb == 3);
    RClearByteSetFF(buf);
    CHECK(buf[6] == 0 && buf[8] == 0xff && buf[9] == 0xff);
    w[6] = 9;
    w[7] = 0;
    RResetCursors(w);
    CHECK(w[3] == w[2] && w[7] == 9);
    int16_t p[2];
    RSetShortPair(p, 3, 4);
    CHECK(p[1] == 4);
    RClearShortPair(p);
    CHECK(p[0] == 0);
    uint32_t q[2] = {1, 1};
    RClearWordPair(q);
    CHECK(q[1] == 0);
    RSetWordFlag(q, 5, 0);
    RResetWordFlag(q);
    CHECK(q[0] == 0 && ((uint8_t *)q)[4] == 1);
    CHECK(!RAlphaInfoHasAlpha(0) && RAlphaInfoHasAlpha(1) && RAlphaInfoHasAlpha(4) && !RAlphaInfoHasAlpha(5));
    CHECK(RChunkKeyHash(6, 3) == 5 && RChunkNextFreeAfterClear() == 1);
    CHECK(RCompareIsLess(-5) == 1 && RCompareIsLess(5) == 0 && RCFCompareIsLess(-1) && !RCFCompareIsLess(1));
    void *o;
    CHECK(RFormatterAccepts(&o, &x) && o == &x);
    CHECK(REnabledUnlessUpdating(0) && !REnabledUnlessUpdating(1) && RCheckboxOn(1) && !RCheckboxOn(2));
    if (!fails) printf("rleaf8 ok\n");
    return fails != 0;
}
