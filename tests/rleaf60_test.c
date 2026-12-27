#include "../src/Engine/RLeaf60.h"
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
static int calls;
static void c0(void)
{
    calls++;
}
static int ers;
static void er(uint32_t *at)
{
    (void)at;
    ers++;
}
static char lt(const uint32_t *a, const uint32_t *b)
{
    return *a < *b;
}
static void cp(uint8_t *d, const uint8_t *s)
{
    memcpy(d, s, 0x18);
}
static int eh;
static void en(uint16_t *e)
{
    eh++;
    e[0] = (uint16_t)(e[0] + 1);
}
int main(void)
{
    uint32_t w = 0;
    RDigitReduceGuarded(0, &w, 5, c0);
    CHECK(calls == 0);
    RDigitReduceGuarded(1, &w, 12345, c0);
    CHECK(w == 12 && calls == 1);
    uint8_t base[16] = {0, 0, 0, 2, 0, 0, 0, 0};
    uint32_t pos = 1;
    RSkipPairEntries(base, &pos);
    CHECK(pos == 1 + 3 + 2 * base[3]);
    uint32_t arr[3] = {5, 6, 7}, cur = 6;
    RRemoveWordClear(arr, arr + 3, 6, &cur, er);
    CHECK(ers == 1 && cur == 0);
    cur = 9;
    RRemoveWordClear(arr, arr + 3, 7, &cur, er);
    CHECK(cur == 9);
    RRemoveWordClear(arr, arr + 3, 99, &cur, er);
    CHECK(ers == 2);
    RRemoveWordClear(arr, arr + 3, 5, NULL, er);
    CHECK(ers == 3);
    int16_t e0[3] = {1, 10, 20}, e1[3] = {2, 30, 40};
    int16_t *items[2] = {e0, e1};
    int16_t a, b, dirty = 0;
    CHECK(RGetEntry3(items, 2, 2, &a, &b) == 0 && a == 30 && b == 40 && RGetEntry3(items, 2, 9, &a, &b) == -1);
    CHECK(RSetEntry3(items, 2, 1, 0, 5, &dirty) == 0 && e0[1] == 10 && e0[2] == 5 && dirty == 1 &&
          RSetEntry3(items, 2, 9, 1, 1, &dirty) == -1);
    uint32_t p[6] = {5, 1, 7, 3, 9, 2};
    uint32_t *s = RPartitionWords(p, p + 6, 5, lt);
    CHECK(s >= p && s <= p + 6);
    CHECK(s > p);
    RBufDesc d[2];
    uint8_t b0[4] = {1, 1, 1, 1}, b1[4] = {2, 2, 2, 2};
    d[0] = (RBufDesc){1, 4, b0};
    d[1] = (RBufDesc){1, 0, b1};
    RSilenceFill(d, 2, 0);
    CHECK(b0[0] == 0x80 && b1[0] == 2);
    RSilenceFill(d, 2, 1);
    CHECK(b0[0] == 0);
    memset(b0, 1, 4);
    RSilenceFillScaled(d, 1, 0, 2, 2);
    CHECK(b0[3] == 0x80);
    RSilenceFillScaled(d, 1, 0, 0, 2);
    char str[] = "HeLLo";
    CHECK(strcmp(RToLowerInPlace(str), "hello") == 0);
    CHECK(RFindBackslash("ab\\c", 4) == 2 && RFindBackslash("abc", 3) == 3);
    uint8_t tab[0x24 * 3] = {0};
    uint32_t nx = 2;
    memcpy(tab + 4 + 1 * 0x24, &nx, 4);
    nx = 0xffffffffu;
    memcpy(tab + 4 + 2 * 0x24, &nx, 4);
    CHECK(RChainDepth36(tab, 1) == 2 && RChainDepth36(tab, 0xffffffffu) == 0 && RChainDepth36(tab, 0) == 0);
    uint8_t src[0x30], dst[0x30];
    for (int i = 0; i < 0x30; i++)
        src[i] = (uint8_t)i;
    CHECK(RCopyBackward24(src, src + 0x30, dst + 0x30, cp) == dst && dst[0x2f] == 0x2f);
    uint8_t blk[16] = {0};
    CHECK(RAllocThenCopy(blk, src, src + 16, 8) == blk && blk[9] == 9 && RAllocThenCopy(NULL, src, src, 8) == NULL);
    uint16_t h[2 + 15 * 2] = {0x0100, 0x0200};
    RSwapHeaderEntries(h, en, 1);
    CHECK(h[0] == 1 && h[1] == 2 && eh == 2);
    uint16_t g[2 + 15 * 2] = {1, 2};
    eh = 0;
    RSwapHeaderEntries(g, en, 0);
    CHECK(eh == 2 && g[1] == 0x0200 && g[0] == 0x0100);
    if (!fails) printf("rleaf60 ok\n");
    return fails != 0;
}
