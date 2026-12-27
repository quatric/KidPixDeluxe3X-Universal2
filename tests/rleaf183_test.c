#include "../src/Engine/RLeaf183.h"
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
#define A8 uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h
static uint32_t eqTop[2], eqEl[2], lastSlot, nv, openv = 1;
static uint32_t msgf(uint32_t r, const char *s, uint32_t a, uint32_t b)
{
    if (!strcmp(s, "topElementName")) return 0x11;
    if (!strcmp(s, "isEqualToString:")) return r == 0x11 ? eqTop[a] : eqEl[a];
    return 0;
}
static uint32_t vc(uint32_t s, uint32_t sl, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    nv++;
    lastSlot = sl;
    if (sl == 0x18) return openv;
    if (sl == 0xb8) return 0x00500010;
    if (sl == 0xd4) return 5;
    if (sl == 0xd8) return 2;
    return 0;
}
static uint32_t rep = 99, readP[3];
static uint32_t readf(A8)
{
    readP[0] = a;
    readP[1] = b;
    readP[2] = c;
    return 0;
}
static uint32_t repf(A8)
{
    rep = a;
    return 0;
}
static uint32_t applied[6], na, pt;
static uint32_t applyf(A8)
{
    applied[na++] = a;
    pt = r32(b);
    return 0;
}

int main(void)
{
    w32(0x100 + 8, 0x300);
    eqTop[0] = 1;
    eqEl[1] = 1;
    RAnimStartElement(&G, 0x100, 8, 0x22, msgf, vc);
    CHECK(lastSlot == 0x2c);
    eqEl[1] = 0;
    eqEl[0] = 1;
    lastSlot = 0;
    RAnimStartElement(&G, 0x100, 8, 0x22, msgf, vc);
    CHECK(lastSlot == 0x30);
    eqEl[0] = 0;
    lastSlot = 0;
    RAnimStartElement(&G, 0x100, 8, 0x22, msgf, vc);
    CHECK(lastSlot == 0);
    uint64_t r = RGuardedRecordRead(0x500, 7, 8, vc, readf, repf);
    CHECK(r == (((uint64_t)8 << 32) | 7) && rep == 0 && readP[2] == 0x504);
    openv = 0;
    CHECK(RGuardedRecordRead(0x500, 7, 8, vc, readf, repf) == ~0ull && rep == 0x286f);
    w32(0x600 + 0x98, 0x70);
    w32(0x600 + 0xa0, 0x71);
    w32(0x600 + 0xac, 0x72);
    RUpdateSixSlots(&G, 0x600, 0x700, vc, applyf);
    CHECK(na == 3 && applied[2] == 0x72 && pt == 0x00500010);
    w16(0x600 + 0x124, 1);
    na = 0;
    RUpdateSixSlots(&G, 0x600, 0x700, vc, applyf);
    /* 16 - ((80 - 16) / 10 - 2) = 12 */
    CHECK(na == 3 && (pt & 0xffff) == 12 && (pt >> 16) == 0x50);
    return fails != 0 ? 1 : (printf("rleaf183 OK\n"), 0);
}
