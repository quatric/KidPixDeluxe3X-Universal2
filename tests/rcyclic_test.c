// RRandom (FUN_00164128, FUN_00018659) and RCyclic (the CyclicBitmap tool's state).
#include <stdio.h>
#include <math.h>
#include "../src/Engine/RRandom.h"
#include "../src/Engine/RCyclic.h"
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
static long fixedSource(void)
{
    return 0x3fffffff;
}
int main(void)
{
    float store[4] = {0.9f, 0.5f, 0.0f, 0.25f};
    RRandomPool p;
    RRandomPoolInit(&p, store, 4);
    CHECK(RRandomNext(&p) == 0.25f && RRandomNext(&p) == 0.0f); // popped from the end
    CHECK(RRandomRange(&p, 10, 20) == 15 && p.count == 1);      // 0.5 * 10 + 0.5 = 5.5 -> 5, + 10
    CHECK(RRandomRange(&p, 3, 3) == 3 && p.count == 0);         // an empty range, the last stored number (0.9) used
    p.source = fixedSource;
    float r = RRandomNext(&p);
    CHECK(fabsf(r - 0.5f) < 1e-6f);
    float lowest[1] = {0.0f}, highest[1] = {0.999999f};
    RRandomPool q;
    RRandomPoolInit(&q, lowest, 1);
    CHECK(RRandomRange(&q, 1, 6) == 1);
    RRandomPoolInit(&q, highest, 1);
    CHECK(RRandomRange(&q, 1, 6) == 6);
    float half[1] = {0.09f};
    RRandomPoolInit(&q, half, 1);
    CHECK(RRandomRange(&q, 1, 6) == 1); // 0.45 + 0.5 = 0.95 -> 0: the ends are half as likely
    float edge[1] = {0.1f};
    RRandomPoolInit(&q, edge, 1);
    CHECK(RRandomRange(&q, 1, 6) == 2); // 0.5 + 0.5 = 1.0 -> 1

    short ids[14] = {5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18};
    CHECK(RSetIndexOf(ids, 5) == 0 && RSetIndexOf(ids, 18) == 13 && RSetIndexOf(ids, 99) == -1 &&
          RSetIndexOf(ids, 0) == -1);
    RCyclic c;
    RCyclicInit(&c);
    CHECK(c.frame == 1 && c.set == -1 && c.last == 0);
    c.setId = 9;
    RCyclicChooseSet(&c, ids);
    CHECK(c.set == 4);
    CHECK(RCyclicBitmapId(&c, 100) == 100 && c.loadedId == 100);
    RCyclicRemember(&c);
    CHECK(c.last == 100);
    CHECK(RCyclicBitmapId(&c, 3) == 103);
    c.loadedId = 0;
    RCyclicRemember(&c);
    CHECK(c.last == 100); // no id loaded: kept
    float st[1] = {0.5f};
    RRandomPool rp;
    RRandomPoolInit(&rp, st, 1);
    RCyclicAfterStamp(&c, 9, &rp);
    CHECK(c.frame == 5); // random 1 to 8: (7 * .5 + .5) = 4 + 1
    float sz[2];
    RCyclicSize(0x2c01, 0x9001, 0.5f, 2.0f, sz);
    CHECK(sz[0] == 0x012c * 0.5f && sz[1] == 0x0190 * 2.0f);
    printf(fails ? "%d failed\n" : "all passed\n", fails);
    return fails != 0;
}
