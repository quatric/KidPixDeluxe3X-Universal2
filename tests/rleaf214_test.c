#include "../src/Engine/RLeaf214.h"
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
static uint8_t M[0x4000];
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
#define A8 uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h
static uint32_t derefMap[4];
static uint32_t derefg(A8)
{
    return a == 7 ? 0x1000 : a == 0x77 ? 0x2000 : 0;
}
static uint32_t lastErr = 99;
static void seterr(uint32_t c)
{
    lastErr = c;
}
static char lg[400];
static uint32_t cbf(A8)
{
    char t[40];
    snprintf(t, sizeof t, "(%u,%u)", a, c);
    strcat(lg, t);
    return 0;
}
static uint32_t xl(A8)
{
    w32(c, 0xaaaa);
    return 0;
}
int main(void)
{
    /* map record at 0x1000: magic, name table handle word +0x20 = 0x77 -> 0x2000 */
    w32(0x1000, 0x524d4150);
    w32(0x1000 + 0x20, 0x77);
    /* table: u16[0] = 0x40 (string base), u16[1] = 1 group; group offset u16[4] = 0x20; names offset u16[5] = 0x30 */
    w16(0x2000, 0x40);
    w16(0x2002, 1);
    w16(0x2000 + 8, 0x20);
    w16(0x2000 + 10, 0x30);
    w32(0x2000 + 4, 0x1234); /* word at (g * 4 + 2) * 2 = 4 */
    /* group at 0x2020: count 2, pairs (value, id): (11, 5), (22, 9) */
    w16(0x2020, 2);
    w16(0x2022, 11);
    w16(0x2024, 5);
    w16(0x2026, 22);
    w16(0x2028, 9);
    /* names at 0x2030: count 1, entry (strOffset 0x10, id 9) */
    w16(0x2030, 1);
    w16(0x2032, 0x10);
    w16(0x2034, 9);
    strcpy((char *)M + 0x2000 + 0x10 + 0x40, "Hello");
    uint32_t a = 0, b = 0;
    char nm[32];
    (void)nm;
    CHECK(RResourceNameLookup(&G, 9, 7, 0x500, 0x510, 0x520, 0, derefg, seterr) == 0 && lastErr == 0);
    CHECK(r32(0x500) == 0x1234 && r16(0x510) == 22 && strcmp((char *)M + 0x520, "Hello") == 0 && M[0x520 + 0x1f] == 0);
    memset(M + 0x520, 0x55, 32);
    CHECK(RResourceNameLookup(&G, 5, 7, 0, 0x510, 0x520, 0, derefg, seterr) == 0 && r16(0x510) == 11 && M[0x520] == 0 &&
          M[0x521] == 0x55);
    CHECK(RResourceNameLookup(&G, 6, 7, 0, 0, 0, 0, derefg, seterr) == 0x28a3 && lastErr == 0x28a3);
    CHECK(RResourceNameLookup(&G, 5, 0, 0, 0, 0, 0, derefg, seterr) == 0x28d5);
    M[0x1000 + 5 * 0x1e + 0x3d] = 0x80;
    CHECK(RResourceNameLookup(&G, 5, 7, 0, 0, 0, 0x80, derefg, seterr) == 0x28d5);
    (void)a;
    (void)b;
    (void)derefMap;
    /* descriptors: one node, kind 1, count 4: tags 3 (xlat), 1, 0, 2, entries 12 bytes apart, from +16 */
    uint32_t list = 0x300, node = 0x400;
    w32(list + 8, node);
    w32(node, 0);
    w32(node + 8, 1);
    w32(node + 12, 4);
    w16(node + 16, 3);
    w32(node + 20, 5);
    w16(node + 28, 1);
    w16(node + 40, 0);
    w16(node + 52, 2);
    RWalkDescriptors(&G, 1, cbf, list, 9, 0x600, xl);
    CHECK(strcmp(lg, "(1,1)(3,3)(2,1)(2,1)") == 0);
    /* first entry not a tag 3: (1, value address, 1), then tag 3 later with translation */
    lg[0] = 0;
    w16(node + 16, 1);
    w16(node + 28, 3);
    RWalkDescriptors(&G, 1, cbf, list, 9, 0x600, xl);
    CHECK(strcmp(lg, "(1,1)(3,3)(2,1)") == 0);
    return fails != 0 ? 1 : (printf("rleaf214 OK\n"), 0);
}
