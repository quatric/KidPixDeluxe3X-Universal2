#include "../src/Engine/RLeaf138.h"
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
static uint32_t cbN, useRet, useN;
static uint32_t cbf(uint32_t a, uint32_t n, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    cbN = n;
    return n == 99 ? 0 : 0x77;
}
static uint32_t usef(uint32_t a, uint32_t h, uint32_t n, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t hh)
{
    useN = n;
    return useRet;
}
static uint32_t headNode;
static uint32_t headf(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return headNode;
}
static uint32_t ulOld, ulN;
static uint32_t ulf(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    ulOld = a;
    ulN++;
    return 0;
}
static uint32_t insHint, insKey;
static uint32_t insf(uint32_t p, uint32_t hint, uint32_t s, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    insHint = hint;
    insKey = r32(s);
    return 0x5000;
}
static uint32_t alf(uint32_t sz, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return 0x6000;
}
static uint32_t pushed;
static uint32_t pushf(uint32_t a, uint32_t s, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    pushed = r32(s);
    return 0;
}

int main(void)
{
    /* scan: bytes 0 0 5 at 0x100, p1 at 0x80 */
    w32(0x80, 3);
    w32(0x84, 0x100);
    w32(0x88, 0x100);
    w32(0x90, 0);
    w32(0x94, 0);
    M[0x102] = 5;
    useRet = 0;
    CHECK(RFirstNonzeroResolve(&G, 0x80, 0x200, cbf, usef) == 0 && r32(0x200) == 0x77 && cbN == 3 && useN == 3);
    useRet = 4;
    CHECK(RFirstNonzeroResolve(&G, 0x80, 0x200, cbf, usef) == 4);
    CHECK(RFirstNonzeroResolve(&G, 0x80, 0x200, 0, usef) == 2);
    w32(0x94, 9);
    CHECK(RFirstNonzeroResolve(&G, 0x80, 0x200, cbf, usef) == 9);
    w32(0x94, 0);
    M[0x102] = 0;
    CHECK(RFirstNonzeroResolve(&G, 0x80, 0x200, cbf, usef) == 2);
    /* relink: p=0x300 kind 4, node 0x400 kind 6 (next 0x500, prev 0x600) */
    w16(0x338, 4);
    w16(0x438, 6);
    w32(0x410, 0x500);
    w32(0x414, 0x600);
    w32(0x510 + 4, 0);
    w32(0x600 + 0x10, 0);
    headNode = 0x400;
    RRelinkByKind(&G, 0x300, 1, 6, headf, ulf);
    CHECK(ulN == 1 && ulOld == 4 && r32(0x310) == 0x400 && r32(0x314) == 0x600 && r32(0x414) == 0x300 &&
          r32(0x610) == 0x300);
    w16(0x438, 1);
    w32(0x410, 0x500);
    w32(0x414, 0x600);
    w32(0x514, 0);
    RRelinkByKind(&G, 0x300, 1, 1, headf, ulf);
    CHECK(r32(0x314) == 0x400 && r32(0x310) == 0x500 && r32(0x410) == 0x300 && r32(0x514) == 0x300);
    w16(0x338, 1);
    ulN = 0;
    RRelinkByKind(&G, 0x300, 1, 1, headf, ulf);
    CHECK(ulN == 0);
    /* tree: empty -> insert with header hint */
    w32(0x700 + 8, 0);
    w32(0x800, 5);
    w16(0x804, 2);
    CHECK(RTreeFindOrInsert(&G, 0x700, 0x800, 0x900, insf) == 0x5018 && insHint == 0x704 && insKey == 5);
    /* existing equal node */
    w32(0x700 + 8, 0xa00);
    w32(0xa00 + 0x10, 5);
    w16(0xa00 + 0x14, 2);
    w32(0xa00 + 8, 0);
    w32(0xa00 + 0xc, 0);
    insHint = 0;
    CHECK(RTreeFindOrInsert(&G, 0x700, 0x800, 0x900, insf) == 0xa18 && insHint == 0);
    w16(0xa00 + 0x14, 1);
    CHECK(RTreeFindOrInsert(&G, 0x700, 0x800, 0x900, insf) == 0x5018);
    /* id records */
    w32(0xb00 + 8, 0);
    w32(0xb00 + 0x24, 0xc00);
    CHECK(RAddIdRecord(&G, 0xb00, 7, 11, 0x74415458, 0xd00, alf, pushf) == 0);
    CHECK(pushed == 0x6000 && r16(0x6000) == 7 && r16(0x6004) == 11 && r16(0x6002) == 0 && r32(0xb08) == 1 &&
          r16(0xb20) == 1);
    w32(0xc00, 0x6000);
    CHECK(RAddIdRecord(&G, 0xb00, 7, 1, 0x7454484d, 0xd00, alf, pushf) == -1);
    CHECK(RAddIdRecord(&G, 0xb00, 8, 12, 0x7454484d, 0xd00, alf, pushf) == 0 && r16(0x6002) == 12 && r32(0xb08) == 2);
    if (!fails) printf("rleaf138 OK\n");
    return fails != 0;
}
