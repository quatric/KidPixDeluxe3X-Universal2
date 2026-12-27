#include "../src/Engine/RLeaf32.h"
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
static uint32_t r32(const uint8_t *o, int off)
{
    uint32_t v;
    memcpy(&v, o + off, 4);
    return v;
}
static int16_t r16(const uint8_t *o, int off)
{
    int16_t v;
    memcpy(&v, o + off, 2);
    return v;
}
static void w32(uint8_t *o, int off, uint32_t v)
{
    memcpy(o + off, &v, 4);
}
static void w16(uint8_t *o, int off, int16_t v)
{
    memcpy(o + off, &v, 2);
}
static uint8_t tb[0x100];
static uint8_t *gt(int id)
{
    return id == 3 ? tb : NULL;
}
static int rel;
static void rl(void *it)
{
    (void)it;
    rel++;
}
static int ap;
static void apf(uint8_t *o, int v)
{
    (void)o;
    ap = v;
}
static int sets[8], sn;
static int items[8];
static void *ig(void *o, int16_t i)
{
    (void)o;
    return (i == 3) ? NULL : &items[i];
}
static void is(void *it, int n, int z)
{
    (void)z;
    sets[sn++] = (int)(((int *)it - items) * 100 + n);
}
static int isz(uint32_t v)
{
    return v != 9;
}
static uint32_t vis(uint32_t v)
{
    return 1u << v;
}
static uint32_t ga(uint32_t h)
{
    return h + 100;
}
static int bc, cc;
static uint32_t lastg;
static void gb(uint32_t g)
{
    lastg = g;
    bc++;
}
static void gc(uint32_t g)
{
    (void)g;
    cc++;
}
static uint32_t f1a, f1b;
static void ft(uint32_t a, uint32_t b)
{
    f1a = a;
    f1b = b;
}
static uint32_t sh;
static void sc(uint32_t h, int a, int b, int c)
{
    sh = h + (uint32_t)(a + b + c);
}
static int c1, c2;
static void cb1(uint8_t *o, uint32_t a, uint32_t f, uint32_t b)
{
    (void)o;
    c1 += (int)(a + f + b);
}
static void cb2(uint8_t *o)
{
    (void)o;
    c2++;
}
static int cl, tl;
static void cf(uint8_t *o)
{
    (void)o;
    cl++;
}
static void tf(void)
{
    tl++;
}
static char mt(uint32_t v, const uint32_t k[2])
{
    return v == k[0] + k[1];
}
static uint32_t mk(uint8_t *o, uint32_t k, uint32_t p)
{
    (void)o;
    return k + p;
}
int main(void)
{
    uint8_t o[0x300] = {0};
    uint32_t v = 0x00050007;
    RStoreLowShort(o, &v);
    CHECK(r16(o, 0x7a) == 7);
    w16(o, 0x180, 3);
    RStoreWordAndMirror(o, 11, gt);
    CHECK(r32(o, 0x1a4) == 11 && r32(tb, 200) == 11);
    w16(o, 0x180, 4);
    RStoreWordAndMirror(o, 12, gt);
    CHECK(r32(tb, 200) == 11 && r32(o, 0x1a4) == 12);
    int q;
    void *slot = &q;
    int16_t sf = 5;
    RReleaseSlotClearShort(&slot, &sf, rl);
    CHECK(rel == 1 && slot == NULL && sf == 0);
    sf = 5;
    RReleaseSlotClearShort(&slot, &sf, rl);
    CHECK(rel == 1 && sf == 5);
    RClampedSet(o, 0x300, apf);
    CHECK(r16(o, 0x28) == 0x100 && ap == 0);
    w16(o, 0x38, 1);
    RClampedSet(o, -0x500, apf);
    CHECK(r16(o, 0x28) == -0x100 && ap == -0x100);
    RClampedSet(o, 5, apf);
    CHECK(ap == 5);
    w16(o, 0x96, -1);
    int16_t pt[2] = {5, 5};
    w16(o, 0x9a, 0);
    w16(o, 0x9e, 10);
    w16(o, 0x9c, 0);
    w16(o, 0xa0, 10);
    CHECK(RPointInBox(o, pt) == 0);
    w16(o, 0x96, 0);
    CHECK(RPointInBox(o, pt) == 1);
    pt[0] = 10;
    CHECK(RPointInBox(o, pt) == 0);
    pt[0] = 5;
    pt[1] = 10;
    CHECK(RPointInBox(o, pt) == 0);
    w16(o, 8, 3);
    w16(o, 10, 4);
    w16(o, 0x14, 9);
    RStoreSizeClear(o, (4u << 16) | 3);
    CHECK(r16(o, 0x14) == 9);
    RStoreSizeClear(o, (6u << 16) | 3);
    CHECK(r16(o, 10) == 6 && r16(o, 0x14) == 0);
    CHECK(RRenumberRange(o, 1, 3, 0, ig, is) == 0 && sn == 2 && sets[0] == 100 + 1 && sets[1] == 200 + 2);
    sn = 0;
    RRenumberRange(o, 5, 6, 10, ig, is);
    CHECK(sn == 2 && sets[0] == 600 + 16 && sets[1] == 500 + 15);
    RListNode s = {0}, n1 = {0}, n2 = {0}, n3 = {0};
    s.next = &n1;
    n1.next = &n2;
    n2.next = &n3;
    n3.next = &s;
    n1.value = 1;
    n2.value = 9;
    n3.value = 3;
    CHECK(ROrOverList(&s, isz, vis) == ((1u << 1) | (1u << 3)));
    w32(o, 0xf8, 4);
    RReleaseTwoSlots(o, ga, gb, gc);
    CHECK(bc == 1 && cc == 1 && lastg == 104 && r32(o, 0xf8) == 0);
    w32(o, 0xf8, 4);
    w32(o, 0xfc, 5);
    RReleaseTwoSlots(o, ga, gb, gc);
    CHECK(bc == 3);
    w32(o, 0x216, 1);
    w32(o, 0x21a, 2);
    w32(o, 0x64, 7);
    RTwoWordCalls(o, ft, sc);
    CHECK(f1a == 1 && f1b == 2 && sh == 7);
    memset(o, 0, sizeof o);
    CHECK(RKindDispatch(o, 1, 2, 0, 3, cb1, cb2) == 0);
    o[0x8a] = 0x80;
    CHECK(RKindDispatch(o, 1, 2, 0, 3, cb1, cb2) == 1 && c2 == 1 && o[0x71] == 0);
    CHECK(RKindDispatch(o, 1, 2, 1, 3, cb1, cb2) == 0);
    o[0x8a] = 0;
    w16(o, 0x6c, 5);
    CHECK(RKindDispatch(o, 1, 1, 4, 3, cb1, cb2) == 1 && c1 == 8 && r16(o, 0x6c) == 0);
    o[0x8a] = 0x80;
    CHECK(RKindDispatch(o, 1, 1, 4, 3, cb1, cb2) == 1 && c2 == 2);
    RCallTailSet(o, cf, tf);
    CHECK(cl == 1 && tl == 1 && r16(o, 0x9a) == 1);
    RListNode a1 = {0}, a2 = {0}, a3 = {0};
    a1.next = &a2;
    a2.next = &a3;
    a1.value = 1;
    a2.value = 5;
    a3.value = 7;
    uint32_t key[2] = {2, 3};
    CHECK(RFindListNode(&a1, &a3, key, mt) == &a2);
    key[0] = 9;
    CHECK(RFindListNode(&a1, &a3, key, mt) == &a3);
    RStoreMade(o, 4, mk);
    CHECK(r32(o, 0x7c) == 0x4c97);
    if (!fails) printf("rleaf32 ok\n");
    return fails != 0;
}
