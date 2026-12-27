#include "../src/Engine/RLeaf39.h"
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
static char lt(uint32_t a, uint32_t b)
{
    return a < b;
}
static int depthSeen, introCalls, insCalls;
static void intro(uint32_t *f, uint32_t *l, int d, void *c)
{
    (void)f;
    (void)l;
    (void)c;
    depthSeen = d;
    introCalls++;
}
static void ins(uint32_t *f, uint32_t *l, void *c)
{
    (void)c;
    insCalls++;
    for (uint32_t *p = f + 1; p < l; p++) {
        uint32_t v = *p;
        uint32_t *q = p;
        while (q > f && v < q[-1]) {
            *q = q[-1];
            q--;
        }
        *q = v;
    }
}
static uint32_t *al(RWVec *d, size_t n, const uint32_t *b, const uint32_t *e)
{
    (void)d;
    uint32_t *r = malloc(n * 4);
    memcpy(r, b, (size_t)(e - b) * 4);
    return r;
}
static int rel;
static void rl(uint32_t *b)
{
    free(b);
    rel++;
}
static uint32_t an(uint32_t a, uint32_t b, int z)
{
    return a + b + (uint32_t)z;
}
static int cc, fc, dc;
static void ct(uint8_t *s, uint32_t a)
{
    (void)s;
    cc = (int)a;
}
static uint32_t fu;
static void fl(uint32_t c, uint32_t d, uint32_t u, uint8_t *s)
{
    (void)s;
    fc = (int)(c + d);
    fu = u;
}
static void dt(uint8_t *s)
{
    (void)s;
    dc++;
}
static uint32_t gx, gy;
static char gc;
static void cl(uint32_t p1, const uint32_t *a, const uint32_t *b, uint32_t p4, uint32_t p5, char c)
{
    (void)p1;
    (void)p4;
    (void)p5;
    gx = *a;
    gy = *b;
    gc = c;
}
static uint32_t rw1, rw2;
static char rwc;
static void rc(uint32_t a, uint32_t b, char c)
{
    rw1 = a;
    rw2 = b;
    rwc = c;
}
static int ca, cb;
static void fa(void)
{
    ca++;
}
static void fb(void)
{
    cb++;
}
int main(void)
{
    uint32_t arr[4] = {3, 1, 2, 0};
    RSortWordsDriver(arr, arr, lt, intro, ins);
    CHECK(introCalls == 0);
    RSortWordsDriver(arr, arr + 4, lt, intro, ins);
    CHECK(depthSeen == 4 && introCalls == 1 && insCalls == 1 && arr[0] == 0 && arr[3] == 3);
    uint32_t big[20];
    for (int i = 0; i < 20; i++)
        big[i] = (uint32_t)(20 - i);
    insCalls = 0;
    RSortWordsDriver(big, big + 20, lt, intro, ins);
    CHECK(insCalls == 1 && depthSeen == 8);
    for (int i = 0; i < 16; i++)
        CHECK(big[i] <= big[i + 1] || i >= 15);
    uint32_t sb[3] = {1, 2, 3}, db0[8] = {9, 9, 9, 9, 9, 9, 9, 9};
    RWVec src = {sb, sb + 3, sb + 3}, dst = {db0, db0 + 1, db0 + 8};
    CHECK(RVectorAssignWords(&dst, &src, al, rl) == &dst && dst.end == dst.begin + 3 && dst.begin[0] == 1 &&
          dst.begin[1] == 2 && dst.begin[2] == 3);
    uint32_t *mb = malloc(8);
    mb[0] = 7;
    mb[1] = 7;
    RWVec small = {mb, mb + 1, mb + 2};
    RVectorAssignWords(&small, &src, al, rl);
    CHECK(rel == 1 && small.end == small.begin + 3 && small.begin[2] == 3);
    free(small.begin);
    RWVec same = {sb, sb + 3, sb + 3};
    RVectorAssignWords(&same, &same, al, rl);
    CHECK(same.end == sb + 3);
    CHECK(RAllocFill(1, 2, 3, 4, an, ct, fl, dt) == 3 && cc == 1 && fc == 7 && fu == 3 && dc == 1);
    uint32_t p2 = 10, p3 = 20;
    CHECK(RSwapPairCall(5, &p2, &p3, 0, 0, cl) == 5 && gx == 10 && gy == 20 && gc == 10);
    uint8_t o[16] = {0};
    uint32_t w1 = 0x101, w2 = 8;
    memcpy(o + 4, &w1, 4);
    memcpy(o + 8, &w2, 4);
    RCallWithRangeWords(o, rc);
    CHECK(rw1 == 0x101 && rw2 == 8 && rwc == 1);
    uint8_t a[0x100] = {0}, b[0x100] = {0};
    uint32_t va = 3, vb = 5;
    memcpy(a + 0x94, &va, 4);
    memcpy(b + 0x78, &vb, 4);
    CHECK(RWordLessAt(a, 0x94, b, 0x78) == 1 && RWordLessAt(b, 0x78, a, 0x94) == 0);
    RChooseSlot(0, fa, fb);
    RChooseSlot(1, fa, fb);
    RChooseSlot(2, fa, fb);
    CHECK(ca == 1 && cb == 1);
    if (!fails) printf("rleaf39 ok\n");
    return fails != 0;
}
