#include "../src/Engine/RLeaf24.h"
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
static uint8_t dstb[0x100];
static uint8_t *gt(int id)
{
    (void)id;
    return dstb;
}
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
static int nt, ch;
static void ntf(void)
{
    nt++;
}
static void chd(uint32_t h, const int16_t p[2])
{
    (void)p;
    ch += (int)h;
}
static int log_[8], nl;
static void h1(uint32_t o)
{
    log_[nl++] = (int)o;
}
static void s2(uint32_t c, int a, int b)
{
    log_[nl++] = (int)c * 100 + a * 10 + b;
}
static void a2(uint32_t c, int z)
{
    log_[nl++] = (int)c + z;
}
static void cf(void)
{
    log_[nl++] = 999;
}
static uint8_t tb[0x200];
static uint8_t *getT(int id)
{
    (void)id;
    return tb;
}
static uint8_t items[4][0x200];
static int fst(void)
{
    return 1;
}
static uint8_t *itm(int i)
{
    return items[i];
}
static int on, off;
static void fon(void)
{
    on++;
}
static void foff(void)
{
    off++;
}
static void lk(uint32_t h, int a, int b)
{
    log_[nl++] = (int)h + a + b;
}
static void ul(uint32_t h, int a)
{
    log_[nl++] = (int)h + a;
}
static int tl;
static void tail(void)
{
    tl++;
}
static uint32_t eachw[4];
static int ne, tg = -1;
static void each(uint8_t *o, uint32_t w)
{
    (void)o;
    eachw[ne++] = w;
}
static void tgf(uint8_t *o, int v)
{
    (void)o;
    tg = v;
}
static void rl(uint32_t s)
{
    log_[nl++] = (int)s;
}
static uint32_t cv(uint32_t s)
{
    return s + 1;
}
static int dropped = -1, refr;
static void dp(int i)
{
    dropped = i;
}
static void rf(uint32_t h)
{
    refr += (int)h;
}
int main(void)
{
    uint32_t d[2];
    RInflatedRectInto(RPackShorts(100, 50), RPackShorts(300, 200), d);
    CHECK(d[0] == RPackShorts(100 - 0xb, 50 - 0x10) && d[1] == RPackShorts(300 + 0xb, 200 + 0x10));
    uint8_t src[0x200] = {0};
    w32(src, 0x150, RPackShorts(10, 20));
    w32(src, 0x154, RPackShorts(30, 40));
    RInflateToResolved(src, 0xa0, gt);
    CHECK(r32(dstb, 0xa0) == 0 && r32(dstb, 0xa4) == 0);
    w16(src, 0x180, 2);
    RInflateToResolved(src, 0xb8, gt);
    CHECK(r32(dstb, 0xb8) == RPackShorts(10 - 0xb, 20 - 0x10) && r32(dstb, 0xbc) == RPackShorts(41, 56));
    RInflateToResolved(NULL, 0xa0, gt);
    uint8_t o[0xc00] = {0}, owner[0x200] = {0};
    w16(o, 0xa0, 10);
    w16(o, 0xa2, 20);
    w16(o, 0xa4, 30);
    w16(o, 0xa6, 40);
    w16(o, 0xa8, 5);
    w16(o, 0xaa, 6);
    w32(o, 0x78, 3);
    w32(o, 0x98, 1);
    int16_t pos[2] = {8, 10};
    RMoveByDelta(o, pos, owner, chd, ntf);
    CHECK(r16(o, 0xa0) == 13 && r16(o, 0xa4) == 33 && r16(o, 0xa2) == 24 && r16(o, 0xa6) == 44 && r16(o, 0xac) == 1 &&
          r16(o, 0xa8) == 8 && ch == 3 && nt == 1 && r16(owner, 0x1a8) == 8 && r16(owner, 0x1ac) == 1);
    uint32_t rc[2] = {7, 9};
    RSetRectNotify(o, rc, ntf);
    CHECK(r32(o, 0xa0) == 7 && r32(o, 0xa4) == 9 && nt == 2);
    w16(o, 0x82, 1);
    RHidePanel(o, 4, h1, s2);
    CHECK(nl == 2 && log_[0] == 4 && log_[1] == 3 * 100 + 10 && r16(o, 0x82) == 0 && r16(o, 0x7c) == -1);
    RHidePanel(o, 4, h1, s2);
    CHECK(nl == 2);
    nl = 0;
    RShowPanel(o, 6, 1, a2, h1, cf);
    CHECK(nl == 3 && log_[0] == 3 && log_[1] == 6 && log_[2] == 999 && r16(o, 0x82) == 1);
    RShowPanel(o, 6, 1, a2, h1, cf);
    CHECK(nl == 3);
    w16(o, 0x74, 2);
    RStoreAndForward(o, 77, 1, getT, ntf);
    CHECK(r32(o, 0xb0) == 77 && r32(tb, 200) == 77 && nt == 3);
    w16(o, 0x6a, 2);
    w16(items[1], 0x14a, 5);
    RSetAllFlags(o, 1, fst, itm);
    CHECK(r16(items[1], 0x14a) == 1 && r16(items[2], 0x14a) == 1 && r16(items[3], 0x14a) == 0);
    RSetAllFlags(o, 0, fst, itm);
    CHECK(r16(items[1], 0x14a) == 0);
    RToggleHandle(o, 1, fon, foff);
    CHECK(on == 0 && off == 0);
    w32(o, 0xa00, 1);
    RToggleHandle(o, 1, fon, foff);
    RToggleHandle(o, 0, fon, foff);
    CHECK(on == 1 && off == 1);
    nl = 0;
    w32(o, 0xb50, 5);
    RModeLocked(o, lk, tail);
    CHECK(r16(o, 0xb94) == 0x47b7 && log_[0] == 6 && tl == 1);
    RModeUnlocked(o, ul, tail);
    CHECK(r16(o, 0xb94) == 0x47b4 && log_[1] == 5 && tl == 2);
    w32(o, 0x9f0, 1);
    w32(o, 0x9f4, 2);
    w32(o, 0x9f8, 3);
    RForThreeWords(o, 0, each, tgf);
    CHECK(ne == 0);
    w16(o, 0xb4e, 1);
    RForThreeWords(o, 0, each, tgf);
    CHECK(ne == 3 && eachw[2] == 3 && tg == 1);
    w16(o, 0xb94, 0);
    ne = 0;
    RForThreeWords(o, 1, each, tgf);
    CHECK(ne == 0);
    w16(o, 0xb94, 0x47b4);
    RForThreeWords(o, 1, each, tgf);
    CHECK(ne == 3 && tg == 0);
    uint8_t rec[0x1c];
    memset(rec, 0xaa, sizeof rec);
    RInitCountRecord(rec);
    CHECK(r16(rec, 8) == 1 && r16(rec, 0xe) == 1 && rec[0] == 0 && rec[0x1b] == 0 && rec[0x12] == 0);
    nl = 0;
    w32(o, 0xb8, 4);
    RReplaceRetained(o, 20, rl, cv);
    CHECK(log_[0] == 4 && r32(o, 0xb8) == 21);
    uint32_t arr[3] = {1, 2, 3};
    RReplaceWordAt(arr, arr + 3, 1, 9, 5, dp, rf);
    CHECK(arr[1] == 9 && dropped == 1 && refr == 5);
    dropped = -1;
    RReplaceWordAt(arr, arr + 3, 3, 9, 5, dp, rf);
    CHECK(dropped == -1);
    if (!fails) printf("rleaf24 ok\n");
    return fails != 0;
}
