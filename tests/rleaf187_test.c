#include "../src/Engine/RLeaf187.h"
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
static uint32_t log_[64], nl, vsl[8], nv, winv = 0xa00, objv = 0x50, queryv, applied;
static uint32_t vc(uint32_t s, uint32_t sl, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    vsl[nv++] = sl;
    return sl == 0x30 ? 9 : 0;
}
static uint32_t opf(uint32_t o, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g)
{
    log_[nl++] = o;
    if (o == 1) return 0x900;
    if (o == 2) {
        w32(d, winv);
        return 0;
    }
    if (o == 3) return objv;
    if (o == 4) return 0x600;
    if (o == 7) return 0x42;
    if (o == 9) applied = a;
    if (o == 11) return queryv;
    return 0;
}
int main(void)
{
    w32(0x900 + 8, 0x910);
    w32(0x100 + 8, 0x20);
    w16(0x100 + 0xc, 3);
    w16(0x100 + 0xe, 4);
    w32(0x100 + 0x10, 3);
    w16(0x100 + 0x14, 7);
    w32(0x600 + 0x88, 0x700);
    w32(0x700 + 0x5c, 0x710);
    w32(0x710 + 0x58, 0x720);
    w32(0x720 + 0xfc, 0xa00);
    w32(0xa00 + 0x20, 11);
    w32(0xa00 + 0x24, 12);
    RFlipWindowRecord(&G, 0x100, 0x180, vc, opf);
    CHECK(r16(0x10e) == 0x42 && r32(0x110) == 2 && applied == 0x720 && r16(0x114) == 9 && r16(0xa3a) == 0 &&
          vsl[1] == 0x2c && log_[nl - 1] == 10);
    RFlipWindowRecord(&G, 0x100, 0x180, vc, opf);
    CHECK(r32(0x110) == 3);
    w32(0x110, 5);
    RFlipWindowRecord(&G, 0x100, 0x180, vc, opf);
    CHECK(r32(0x110) == 5);
    winv = 0;
    nl = 0;
    RFlipWindowRecord(&G, 0x100, 0x180, vc, opf);
    CHECK(nl == 2);
    /* state flip */
    winv = 0xa00;
    w32(0x300 + 8, 0x910);
    w32(0x910 + 0x2a6, 0);
    w16(0xa00 + 0x34, 0);
    nl = 0;
    nv = 0;
    queryv = 1;
    RFlipWindowState(&G, 0x300, 0x380, vc, opf);
    CHECK(log_[nl - 1] == 16 && vsl[0] == 0x40);
    int has12 = 0, has13 = 0;
    for (uint32_t i = 0; i < nl; i++) {
        has12 |= log_[i] == 12;
        has13 |= log_[i] == 13;
    }
    CHECK(has12 && has13);
    w16(0xa00 + 0x34, 5);
    nl = 0;
    nv = 0;
    RFlipWindowState(&G, 0x300, 0x380, vc, opf);
    CHECK(vsl[0] == 0x44 && vsl[1] == 0x2c);
    int has14 = 0;
    for (uint32_t i = 0; i < nl; i++)
        has14 |= log_[i] == 14;
    CHECK(has14);
    winv = 0;
    nl = 0;
    RFlipWindowState(&G, 0x300, 0x380, vc, opf);
    CHECK(log_[nl - 1] == 16);
    return fails != 0 ? 1 : (printf("rleaf187 OK\n"), 0);
}
