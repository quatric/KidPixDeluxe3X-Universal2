#include "../src/Engine/RLeaf186.h"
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
static uint8_t M[0x2000];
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
static uint32_t ops[16], nops, slots[4], ns, pct;
static uint32_t vc(uint32_t s, uint32_t sl, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    slots[ns++] = sl;
    return 0;
}
static uint32_t opf(uint32_t o, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g)
{
    ops[nops++] = o;
    if (o == 1) return 0x500;
    if (o == 3) return 0x600 + a;
    if (o == 6) pct = b;
    return 0;
}
static uint32_t fromx(double d)
{
    return (uint32_t)(d * 65536.0);
}

int main(void)
{
    w32(0x100, 0);
    CHECK(RImportProgressProc(&G, 0x100, 0, 0, vc, opf, fromx) == 0 && r32(0x100) == 0x500);
    /* import: alloc, construct, localized, set title, release, then show */
    CHECK(nops == 5 && ops[0] == 1 && ops[1] == 2 && ops[2] == 3 && ops[3] == 4 && ops[4] == 5 && slots[0] == 0x54);
    nops = 0;
    M[0x500 + 0x54] = 1;
    CHECK(RImportProgressProc(&G, 0x100, 1, 0.5, vc, opf, fromx) == 1 && pct == 50);
    M[0x500 + 0x54] = 0;
    CHECK(RImportProgressProc(&G, 0x100, 1, 1.0, vc, opf, fromx) == 0 && pct == 100);
    ns = 0;
    CHECK(RImportProgressProc(&G, 0x100, 2, 0, vc, opf, fromx) == 0 && slots[0] == 4 && r32(0x100) == 0);
    CHECK(RImportProgressProc(&G, 0x100, 1, 1.0, vc, opf, fromx) == 0);
    /* export */
    w32(0x200, 0);
    nops = 0;
    ns = 0;
    RExportProgressProc(&G, 0x200, 0, 0, 0, 0, vc, opf, fromx);
    /* export: release comes after the show */
    CHECK(r32(0x200) == 0x500 && nops == 5 && ops[3] == 4 && ops[4] == 5 && slots[0] == 0x54);
    uint32_t n = nops;
    RExportProgressProc(&G, 0x200, 0, 0, 0, 0, vc, opf, fromx);
    CHECK(nops == n);
    M[0x500 + 0x54] = 1;
    CHECK(RExportProgressProc(&G, 0x200, 1, 1, 0.25, 0, vc, opf, fromx) == 1 && pct == 25);
    n = nops;
    CHECK(RExportProgressProc(&G, 0x200, 0, 1, 0.25, 0, vc, opf, fromx) == 0 && nops == n);
    w32(0x500 + 0x50, 77);
    RExportProgressProc(&G, 0x200, 0, 5, 0, 0x300, vc, opf, fromx);
    CHECK(r32(0x300) == 77);
    ns = 0;
    RExportProgressProc(&G, 0x200, 0, 4, 0, 0, vc, opf, fromx);
    CHECK(slots[0] == 4 && r32(0x200) == 0);
    return fails != 0 ? 1 : (printf("rleaf186 OK\n"), 0);
}
