#include "../src/Engine/RLeaf128.h"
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
static uint8_t M[0x10000];
static uint32_t r32(uint32_t a)
{
    uint32_t v;
    memcpy(&v, M + a, 4);
    return v;
}
static int16_t r16(uint32_t a)
{
    int16_t v;
    memcpy(&v, M + a, 2);
    return v;
}
static void w32(uint32_t a, uint32_t v)
{
    memcpy(M + a, &v, 4);
}
static void w16(uint32_t a, int16_t v)
{
    memcpy(M + a, &v, 2);
}
static void wb(uint32_t a, uint8_t v)
{
    M[a] = v;
}
static const RGuest70 G = {r32, r16, w32, w16, wb};
static char sels[64][48];
static uint32_t lr[64], la[64], lb[64], n;
static uint32_t items[3] = {0x41, 0x42, 0x43}, itemCat[3] = {0xa, 0xb, 0}, nextItem, existsRet = 1;
static uint32_t msg(uint32_t r, const char *sel, uint32_t a, uint32_t b)
{
    if (n < 64) {
        strcpy(sels[n], sel);
        lr[n] = r;
        la[n] = a;
        lb[n] = b;
    }
    n++;
    if (!strcmp(sel, "nextObject")) return nextItem < 3 ? items[nextItem++] : 0;
    if (!strcmp(sel, "categoryName")) {
        for (int i = 0; i < 3; i++)
            if (items[i] == r) return itemCat[i];
        return 0;
    }
    if (!strcmp(sel, "isEqualToString:"))
        return r == a || (r == 0x77 && a == 0x78); /* the name 0x77 equals otherFrames 0x78 */
    return 0x50 + n;
}
static uint32_t m3a, m3flag;
static uint32_t msg3(uint32_t r, const char *sel, uint32_t a, uint32_t b, uint32_t c)
{
    wb(b, 1);
    return existsRet;
}
static uint32_t fmtv[5];
static uint32_t fmt(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    fmtv[0] = a;
    fmtv[1] = b;
    fmtv[2] = c;
    fmtv[3] = d;
    fmtv[4] = e;
    return 0x66;
}
static uint32_t asserted, line_;
static void af(uint32_t self, uint32_t line)
{
    asserted++;
    line_ = line;
}
static uint32_t one(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return 0x30 + a;
}
static uint32_t minus1(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return (uint32_t)-1;
}
static uint32_t five(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return 5;
}
static uint32_t thrown;
static uint32_t thr(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    thrown = a;
    return 0;
}

int main(void)
{
    /* frames with category 0xa: only item 1 added */
    n = 0;
    nextItem = 0;
    uint32_t arr = RFramesWithCategory(&G, 0x100, 0xa, 0x20, 0x78, msg);
    uint32_t adds = 0, addedRecv = 0;
    for (uint32_t i = 0; i < n; i++)
        if (!strcmp(sels[i], "addObject:")) {
            adds++;
            addedRecv = la[i];
        }
    CHECK(adds == 1 && addedRecv == 0x41 && arr == 0x50 + 1);
    /* the name equals otherFrames: items without a category are added too (0x43), plus none with equal category */
    n = 0;
    nextItem = 0;
    adds = 0;
    RFramesWithCategory(&G, 0x100, 0x77, 0x20, 0x78, msg);
    for (uint32_t i = 0; i < n; i++)
        if (!strcmp(sels[i], "addObject:")) {
            adds++;
            addedRecv = la[i];
        }
    CHECK(adds == 1 && addedRecv == 0x43);
    /* chunk file lookup */
    memset(M, 0, sizeof M);
    n = 0;
    w32(0x200 + 4, 0x300);
    uint32_t r = RChunkFileLookup(&G, 0x200, 0x41424344, 9, 0x800, 0x30, 0x31, fmt, msg, msg3);
    CHECK(fmtv[0] == 9 && fmtv[1] == 0x41 && fmtv[2] == 0x42 && fmtv[3] == 0x43 && fmtv[4] == 0x44);
    CHECK(r != 0 && !strcmp(sels[n - 1], "autorelease") && !strcmp(sels[n - 2], "initWithURL:isDirectory:") &&
          lb[n - 2] == 1);
    existsRet = 0;
    CHECK(RChunkFileLookup(&G, 0x200, 0x41424344, 9, 0x800, 0x30, 0x31, fmt, msg, msg3) == 0);
    /* xml begin */
    memset(M, 0, sizeof M);
    n = 0;
    asserted = 0;
    thrown = 0;
    RBeginXmlDocument(&G, 0x400, 0x60, af, one, one, five, five, thr, msg);
    CHECK(asserted == 0 && thrown == 0 && r32(0x400 + 4) == 0x30 && r32(0x400 + 8) == 0x30 + 0x30 &&
          r32(0x400 + 12) == 5);
    RBeginXmlDocument(&G, 0x400, 0x60, af, one, one, five, five, thr, msg);
    CHECK(asserted == 1 && line_ == 0x4d);
    memset(M, 0, sizeof M);
    thrown = 0;
    RBeginXmlDocument(&G, 0x400, 0x60, af, one, one, five, minus1, thr, msg);
    CHECK(thrown != 0 && r32(0x400 + 12) == 0);
    memset(M, 0, sizeof M);
    thrown = 0;
    RBeginXmlDocument(&G, 0x400, 0x60, af, one, one, minus1, five, thr, msg);
    CHECK(thrown != 0);
    printf(fails ? "FAILED %d\n" : "OK\n", fails);
    return fails != 0;
}
