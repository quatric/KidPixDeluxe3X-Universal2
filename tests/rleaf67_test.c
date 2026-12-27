#include "../src/Engine/RLeaf67.h"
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
static uint32_t ra, rb;
static int rn;
static void rel(uint32_t b, uint32_t a)
{
    rb = b;
    ra = a;
    rn++;
}
static uint32_t cw;
static void cws(uint32_t w, uint8_t *o)
{
    (void)o;
    cw = w;
}
static int pn;
static void prep(const uint8_t *o)
{
    (void)o;
    pn++;
}
static uint32_t rdm(uint32_t a)
{
    return a * 2;
}
static uint32_t c9(void)
{
    return 9;
}
static uint32_t gt(void)
{
    return 5;
}
static uint32_t ng, nw;
static void nt(uint32_t g, uint32_t w, const uint32_t *p)
{
    ng = g;
    nw = w;
    (void)p;
}
static uint32_t cb(uint32_t w)
{
    return w + 1;
}
static int en, lv, rr;
static void e(void)
{
    en++;
}
static void l(void)
{
    lv++;
}
static void run(void *a)
{
    rr += *(int *)a;
}
int main(void)
{
    RRef67 *r = malloc(sizeof *r);
    r->a = 1;
    r->b = 2;
    r->count = 2;
    RDropRef67(r, rel);
    CHECK(rn == 0);
    r = malloc(sizeof *r);
    r->a = 1;
    r->b = 2;
    r->count = 1;
    RDropRef67(r, rel);
    CHECK(rn == 1 && rb == 2 && ra == 1);
    RDropRef67(NULL, rel);
    uint8_t o[0x300];
    memset(o, 0xff, sizeof o);
    uint32_t w = 6;
    memcpy(o + 0xc, &w, 4);
    RCallWithSelf(o, cws);
    CHECK(cw == 6);
    memset(o + 0xc, 0, 4);
    cw = 0;
    RCallWithSelf(o, cws);
    CHECK(cw == 0);
    RZeroColorFields(o);
    CHECK(o[0] == 0 && o[0x100] == 0 && o[0x105] == 0 && o[0x108] == 0 && o[0x10b] == 0 && o[0x10c] == 0xff);
    uint32_t b = 0x100, en2 = 0x100 + 0x18 * 3;
    memcpy(o + 0x48, &b, 4);
    memcpy(o + 0x4c, &en2, 4);
    CHECK(RRecCount24(o, prep) == 3 && pn == 1);
    CHECK(RRecWordAt(o, 1, prep, rdm) == (0x100 + 0x18 + 4) * 2 && RRecWordAt(o, 3, prep, rdm) == 0);
    CHECK(RRecCallAt(o, 2, prep, c9) == 9 && RRecCallAt(o, 4, prep, c9) == 0);
    char d[0x40] = "keep";
    RCopyShortName(d, "abc");
    CHECK(strcmp(d, "abc") == 0);
    RCopyShortName(d, "0123456789012345678901234567890");
    CHECK(strcmp(d, "abc") == 0);
    uint8_t buf[8] = {1, 2, 3, 4, 5, 6, 7, 8};
    const uint8_t *bp = buf;
    int off = 2;
    uint8_t dst[4] = {0};
    CHECK(RMoveFromOffset(1, 3, dst, &bp, &off) == 0 && dst[0] == 4 && dst[2] == 6);
    dst[0] = 0;
    RMoveFromOffset(0, 0, dst, &bp, &off);
    CHECK(dst[0] == 0);
    uint32_t pt[2] = {11, 22}, v;
    memset(o, 0, 0x60);
    w = 3;
    memcpy(o + 0x40, &w, 4);
    RStorePairNotify(o, pt, 0x40, gt, nt);
    memcpy(&v, o + 0x20, 4);
    CHECK(v == 11 && ng == 5 && nw == 3);
    memcpy(&v, o + 0x24, 4);
    CHECK(v == 22);
    nw = 0;
    RStorePairNotify(o, pt, 0x3c, gt, nt);
    CHECK(nw == 0);
    CHECK(RCallIfWord40(o, cb) == 4);
    memset(o + 0x40, 0, 4);
    CHECK(RCallIfWord40(o, cb) == 0);
    int arg = 7;
    memset(o, 0, 0x60);
    RGuardedRun67(o, &arg, e, l, run);
    CHECK(en == 1 && lv == 1 && rr == 7);
    int16_t s = 1;
    memcpy(o + 0x24, &s, 2);
    RGuardedRun67(o, &arg, e, l, run);
    CHECK(en == 1 && lv == 1 && rr == 14);
    if (!fails) printf("rleaf67 ok\n");
    return fails != 0;
}
