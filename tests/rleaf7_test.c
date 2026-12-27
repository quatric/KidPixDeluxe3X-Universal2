#include "../src/Engine/RLeaf7.h"
#include <stdio.h>
static int fails, calls;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
static void cb(void *p)
{
    calls += *(int *)p;
}
int main(void)
{
    int a = 1, b = 2;
    void *v[2] = {&a, &b};
    RForEachPtr(v, v + 2, cb);
    CHECK(calls == 3);
    int16_t blk[0x40] = {0};
    blk[0x7c / 2] = 9;
    CHECK(RSubShort7c(blk) == 9 && RSubShort7c(NULL) == 0);
    uint32_t w[9] = {1, 1, 1, 1, 1, 1, 1, 1, 1};
    RInitCounter9(w);
    CHECK(w[0] == 0 && w[6] == 0 && w[7] == 1 && w[8] == 4);
    RZero4(w);
    CHECK(w[3] == 0);
    RDirRec d = {0};
    RSetDirection(&d, 1, 10, 20);
    CHECK(d.a == 10 && d.b == 20 && d.flag == 0 && d.dir == 1);
    RSetDirection(&d, -1, 10, 20);
    CHECK(d.a == 20 && d.b == 10 && d.flag == 0x10);
    int16_t ps;
    CHECK(RPenFromSetting(0, &ps) == 1 && ps == 3);
    RPenFromSetting(200, &ps);
    CHECK(ps == 3);
    RPenFromSetting(50, &ps);
    CHECK(ps == 50);
    RIdNode n2 = {0, 5}, n1 = {&n2, 4};
    CHECK(RFindIdInChain(&n1, 5) == &n2 && RFindIdInChain(&n1, 9) == NULL);
    int16_t bounds[4] = {0, 0, 100, 100}, hts[0x81] = {0, 10, 10, 10}, ids[0x80];
    for (int i = 0; i < 0x80; i++)
        ids[i] = -1;
    ids[0] = 0;
    ids[1] = 1;
    ids[2] = 2;
    CHECK(RGridRowFor(-1, 5, bounds, hts, ids, 0) == -1);
    CHECK(RGridRowFor(5, 5, bounds, hts, ids, 0) == 1);
    if (!fails) printf("rleaf7 ok\n");
    return fails != 0;
}
