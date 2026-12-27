#include "../src/Engine/RLeaf61.h"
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
static int grown;
static void gr(RVec61 *v, uint8_t *p, const uint16_t *i)
{
    (void)v;
    (void)p;
    (void)i;
    grown++;
}
static uint32_t ch;
static uint32_t cl(uint32_t h, const int16_t *pt)
{
    ch = h;
    return (uint32_t)pt[0];
}
static uint32_t pm;
static void po(uint32_t m)
{
    pm = m;
}
static uint32_t c7(void)
{
    return 7;
}
int main(void)
{
    uint8_t buf[8];
    RVec61 v = {buf, buf, buf + 4};
    uint16_t it = 0x1234;
    CHECK(RInsertShortAt(&v, buf, &it, gr) == buf && v.end == buf + 2 && buf[1] == 0x12 && grown == 0);
    CHECK(RInsertShortAt(&v, buf, &it, gr) == buf && grown == 1);
    CHECK(RInsertShortAt(&v, buf + 2, &it, gr) == buf + 2 && v.end == buf + 4 && grown == 1);
    CHECK(RInsertShortAt(&v, buf + 4, &it, gr) == buf + 4 && grown == 2);
    int32_t g[6] = {1, 2, 1, 2, 1, 2};
    RGridReplace(g, 3, 2, 9, 1, 1);
    CHECK(g[0] == 9 && g[1] == 2 && g[2] == 9 && g[5] == 2);
    RGridReplace(g, 3, 2, 5, 0, 0);
    CHECK(g[1] == 5 && g[5] == 5);
    uint8_t o[0x200] = {0};
    int16_t l = 0, t = 0, r = 10, b = 10;
    memcpy(o + 0x150, &l, 2);
    memcpy(o + 0x152, &t, 2);
    memcpy(o + 0x154, &r, 2);
    memcpy(o + 0x156, &b, 2);
    int16_t in[2] = {5, 5}, out[2] = {10, 5}, out2[2] = {5, 10};
    CHECK(RPointInRectOrHandle(o, in, cl) == 1 && RPointInRectOrHandle(o, out, cl) == 0 &&
          RPointInRectOrHandle(o, out2, cl) == 0);
    uint32_t h = 3;
    memcpy(o + 0x14c, &h, 4);
    CHECK(RPointInRectOrHandle(o, in, cl) == 5 && ch == 3);
    CHECK(RKeyToPost('\r', po) == 1 && pm == 0x4a40 && RKeyToPost(0x1b, po) == 1 && pm == 0x4a3f);
    pm = 0;
    RKeyToPost('x', po);
    CHECK(pm == 0);
    CHECK(RBoundedCall(0, 2, c7) == 7 && RBoundedCall(2, 2, c7) == 0 && RBoundedCall(-1, 2, c7) == 0);
    if (!fails) printf("rleaf61 ok\n");
    return fails != 0;
}
