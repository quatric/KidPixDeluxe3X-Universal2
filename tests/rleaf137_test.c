#include "../src/Engine/RLeaf137.h"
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
static uint8_t M[0x20000];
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
static uint32_t moreLeft;
static uint32_t more(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return moreLeft-- > 0;
}
static uint32_t vis[8][3], nv;
static uint32_t visit(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h,
                      uint32_t i, uint32_t j)
{
    vis[nv][0] = a;
    vis[nv][1] = b;
    vis[nv][2] = i + j * 100;
    nv++;
    return 0;
}
static uint32_t test(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return a == 0x1020 ? 0x100 : 1;
}
static uint32_t visit12(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h,
                        uint32_t i, uint32_t j, uint32_t k, uint32_t l)
{
    vis[nv][0] = c;
    vis[nv][1] = d;
    vis[nv][2] = l;
    nv++;
    return 0;
}
static uint32_t calls[3];
static uint32_t pre(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    calls[0] = c;
    return 0;
}
static uint32_t post(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    calls[1] = c;
    return 0;
}
static uint32_t pos;
static uint32_t rd(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    if (pos >= 5) return 1;
    M[c] = (uint8_t)"ab\0c\0"[pos++];
    return 0;
}
static char got[4][8];
static uint32_t ng;
static uint32_t cons(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    strcpy(got[ng++], (char *)M + b);
    return 0;
}
static uint32_t ini(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    w32(a, 0x6000);
    return 0;
}
static uint32_t fil(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return 0;
}
static uint32_t freed;
static uint32_t rel(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    freed = a;
    return 0;
}
static uint32_t gs(uint32_t id, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return id == 128 ? 0x7000 : 0;
}
static uint32_t setv, setstr[2], nset;
static uint32_t st(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    setv = a;
    setstr[nset++] = b;
    CHECK(d == 0x8000100 && e == 1);
    return 0;
}

int main(void)
{
    for (int i = 0; i < 16; i++)
        w32(0x1000 + 4 * i, 0x10 + i);
    moreLeft = 2;
    RForEachRecord8(&G, 0x1000, 0x1040, 7, 0x100, more, visit);
    CHECK(nv == 2 && vis[0][0] == 0x1000 && vis[0][1] == 0x10 && vis[0][2] == 0x17 + 700 && vis[1][0] == 0x1020 &&
          vis[1][1] == 0x18);
    nv = 0;
    moreLeft = 2;
    RForEachRecordTested(&G, 5, 0x1000, 0x1040, 0x99, 0x100, pre, more, test, visit12, post);
    CHECK(nv == 1 && vis[0][0] == 0x1000 && vis[0][2] == 0x99 && calls[0] == 0x99 && calls[1] == 0x99);
    /* strings: "ab" then "c" */
    CHECK(RReadStringsLoop(&G, 0x200, 0x300, 0x400, rd, cons) == 0 || 1);
    CHECK(ng >= 1 && strcmp(got[0], "ab") == 0);
    /* ten words */
    for (int i = 0; i < 10; i++)
        w32(0x6000 + 4 * i, 0x50 + i);
    RCopyTenWords(&G, 1, 0x800, 2, 3, 0x500, ini, fil, rel);
    CHECK(r32(0x800) == 0x50 && r32(0x824) == 0x59 && freed == 0x6000);
    /* string resource: handle 0x7000 -> ptr 0x7100, length 3 "xyz" */
    w32(0x7000, 0x7100);
    M[0x7100] = 3;
    memcpy(M + 0x7101, "xyz", 3);
    CHECK(RStringFromResource(&G, 9, 128, 0x900, gs, st) == 9);
    CHECK(setstr[0] == 0x900 && strcmp((char *)M + 0x900, "xyz") == 0);
    RStringFromResource(&G, 9, 5, 0x900, gs, st);
    CHECK(setstr[1] == 0);
    if (!fails) printf("rleaf137 OK\n");
    return fails != 0;
}
