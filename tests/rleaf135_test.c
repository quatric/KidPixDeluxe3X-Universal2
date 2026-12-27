#include "../src/Engine/RLeaf135.h"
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
static uint32_t L[64], B[64], C[64], nL;
static uint32_t cb(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    if (nL < 64) {
        L[nL] = a;
        B[nL] = b;
        C[nL] = c;
    }
    nL++;
    return a == 0 ? 0 : 0;
}
static uint32_t seen[8], nseen, stopAt;
static uint32_t entryCb(uint32_t entry, uint32_t arg)
{
    seen[nseen++] = entry;
    return nseen == stopAt;
}
static uint32_t openf(uint32_t p, uint32_t l20, uint32_t l24, uint32_t d, uint32_t e, uint32_t f, uint32_t g,
                      uint32_t h)
{
    w32(l20, 0x4444);
    w32(l24, 0x3000);
    return 0;
}
static uint32_t errp(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return 0x7000;
}
static uint32_t vcn, vslot[8], va[8], vb[8], vc_[8];
static uint32_t vc(uint32_t self, uint32_t slot, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    if (vcn < 8) {
        vslot[vcn] = slot;
        va[vcn] = b;
        vb[vcn] = c;
    }
    vcn++;
    return 0;
}
static uint32_t one(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return 10;
}
static uint32_t lim(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return 100;
}

int main(void)
{
    memset(M, 0, sizeof M);
    w32(0x100, 0x400);
    w32(0x104, 100); /* srcp, lenp: src at 0x400, 100 bytes */
    w32(0x500, 100); /* length word for lenp = 0x500 */
    w32(0x104, 0);
    for (int i = 0; i < 100; i++)
        M[0x400 + i] = (uint8_t)(i + 1);
    w32(0x100, 0x400);
    uint32_t r = RBuildAiffHeader(&G, 0x100, 0x500, 0x1000, 1000, 16, 2, 8000);
    CHECK(r == 0);
    CHECK(r32(0x1000) == 0x4d524f46 && r32(0x1008) == 0x46464941 && r32(0x100c) == 0x4d4d4f43 &&
          r32(0x1010) == 0x12000000);
    CHECK((uint16_t)r16(0x1014) == 0x0200 && (uint16_t)r16(0x101a) == 0x1000);
    CHECK(r32(0x1016) == 0x19000000); /* frames = 100 / 2 / 2 = 25 */
    CHECK(r32(0x101c) == 0x444e5353 && r32(0x1020) == 0x6c000000 && M[0x102c] == 1 && M[0x102c + 99] == 100);
    /* total = 0x92 = 146 -> swapped 0x92000000 */
    CHECK(r32(0x1004) == 0x92000000);
    r = RBuildAiffHeader(&G, 0x100, 0x500, 0x1000, 10, 16, 2, 8000);
    CHECK(r == 8);
    memset(M + 0x1000, 0, 0x100);
    r = RBuildAiffHeader(&G, 0x100, 0x500, 0x1000, 1000, 16, 2, 0x2711 + 5);
    CHECK(r == 0 && r32(0x101c) == 0x44ac0c40 && r32(0x1026) == 0x444e5353);
    /* table search: records (key at +4, list offset short at +8): keys 3, 5, 9 (count 3) */
    memset(M, 0, sizeof M);
    w16(0x3002, 3);
    w32(0x3004, 3);
    w16(0x3008, 0x80);
    w32(0x300c, 5);
    w16(0x3010, 0x90);
    w32(0x3014, 9);
    w16(0x3018, 0xa0);
    w16(0x3000 + 0x90, 2); /* list of two four-byte entries */
    nL = 0;
    nseen = 0;
    stopAt = 99;
    CHECK(RSearchTable(&G, 0x11, 5, entryCb, 7, 0x800, openf, cb, errp) == 0);
    CHECK(nseen == 2 && seen[0] == 0x3000 + 0x90 + 2 && seen[1] == 0x3000 + 0x90 + 6);
    CHECK(nL == 1 && L[0] == 0x11 && B[0] == 0x4444 && r32(0x7000) == 0);
    nseen = 0;
    stopAt = 1;
    RSearchTable(&G, 0x11, 5, entryCb, 7, 0x800, openf, cb, errp);
    CHECK(nseen == 1);
    nseen = 0;
    stopAt = 99;
    RSearchTable(&G, 0x11, 4, entryCb, 7, 0x800, openf, cb, errp);
    CHECK(nseen == 0);
    CHECK(RSearchTable(&G, 0, 5, entryCb, 7, 0x800, openf, cb, errp) == 9 && r32(0x7000) == 9);
    /* control switch */
    memset(M, 0, sizeof M);
    w32(0x200 + 0x54, 7);
    w32(0x200 + 0x40, 0x99);
    w32(0x100 + 0x64, 0);
    w32(0x100 + 0x2c, 1);
    vcn = 0;
    nL = 0;
    RControlStateSwitch(&G, 0x100, 0x200, cb, one, lim, cb, cb, vc);
    /* s = 11, b = min(100, 11 + 0x17 = 34) = 34, state 1 disable; first = 11 */
    CHECK(vcn == 3 && vslot[0] == 0x24 && va[0] == 1 && vslot[1] == 0x1c && va[1] == 11 && vslot[2] == 0x20 &&
          va[2] == 34);
    w32(0x200 + 0x54, 5);
    vcn = 0;
    RControlStateSwitch(&G, 0x100, 0x200, cb, one, lim, cb, cb, vc);
    CHECK(va[0] == 2 && va[2] == 16); /* enabled: bound 11 + 5, state 2 - (word == 0) */
    w32(0x100 + 0x2c, 0);
    vcn = 0;
    RControlStateSwitch(&G, 0x100, 0x200, cb, one, lim, cb, cb, vc);
    CHECK(va[0] == 1);
    printf(fails ? "FAILED %d\n" : "OK\n", fails);
    return fails != 0;
}
