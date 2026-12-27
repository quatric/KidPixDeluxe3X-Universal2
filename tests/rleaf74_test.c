#include "../src/Engine/RLeaf74.h"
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
static void w8(uint32_t a, uint8_t v)
{
    M[a] = v;
}
static const RGuest70 G = {r32, r16, w32, w16, w8};
static int cn;
static void c0(void)
{
    cn++;
}
static uint32_t ga, gb, gc, gd;
static int gi, gj;
static void rs(uint32_t f)
{
    ga = f;
}
static void rd(uint32_t o)
{
    gb = o;
}
static void nf(uint32_t o, int k)
{
    gc = o;
    gi = k;
}
static void c4(int a, int b, int c, int d)
{
    gi = a + b + c + d;
}
static uint32_t fnd(uint32_t o, uint32_t i)
{
    (void)o;
    return i;
}
static uint32_t cf(uint32_t o, uint32_t i, int16_t s)
{
    return o + i + (uint32_t)s;
}
static void p2(uint32_t o, uint32_t i)
{
    ga = o + i;
}
static uint64_t gw(uint32_t o)
{
    (void)o;
    return 0x1122334455667788ull;
}
static void cfa(uint32_t o, int i, uint32_t a, uint32_t b)
{
    ga = o;
    gi = i;
    gb = a;
    gc = b;
}
static uint32_t nm(uint32_t o, uint32_t i)
{
    return o + i;
}
static void ps(uint32_t a, uint32_t b, uint32_t u, uint32_t p, int k, int z)
{
    ga = a;
    gb = b;
    gc = u;
    gd = p;
    gi = k;
    gj = z;
}
static void pr(uint32_t o, uint32_t w, uint32_t p, uint32_t f)
{
    ga = o;
    gb = w;
    gc = p;
    gd = f;
}
static uint32_t nx(uint32_t o, uint32_t i, uint32_t p)
{
    return o + i + p;
}
static void in(uint32_t f, uint32_t i)
{
    ga = f;
    gb = i;
}
static void c6(int a, int b, uint32_t c, uint32_t d, int e, int f)
{
    gi = a + b + e + f;
    ga = c;
    gb = d;
}
int main(void)
{
    uint32_t o = 0x1000;
    w32(o + 0xcc, 0x2000);
    w16(0x2000 + 0x78, 5);
    w16(0x2000 + 0x7a, 6);
    RCopyShortsFromLink(&G, o, c0);
    CHECK(r16(o + 0xea) == 5 && r16(o + 0xde) == 6 && cn == 1);
    w32(0x3000 + 0x20, 1);
    w32(0x3000 + 0x24, 2);
    w32(0x3000 + 0x60, 3);
    RCopyPairFrom(&G, o, 0x3000, c0);
    CHECK(r32(o + 0x108) == 1 && r32(o + 0x10c) == 2 && r32(o + 0x144) == 1 && r32(o + 0x148) == 2 &&
          r32(o + 0x140) == 3 && cn == 2);
    w32(o + 0x248, 0x100);
    w32(o + 0x24c, 0x118);
    w16(o + 0xb96, 1);
    RResetListView(&G, o, rs, rd, nf);
    CHECK(r16(o + 0xb96) == 0 && ga == o + 0x248 && r16(o + 0x68) == 6 && gb == o && gc == o && gi == 7);
    CHECK(RSetFlagAndPost(&G, o, c4) == 0 && r16(o + 0x228) == 1 && gi == 0x21);
    RMarkFound(&G, o, 0x4000, fnd);
    CHECK(r16(0x4000 + 0x14a) == 1);
    w16(o + 0x14a, 3);
    CHECK(RCallWithFlagShort(&G, o, 1, cf) == o + 1 + 3);
    RCallPair2(1, 2, p2, c0);
    CHECK(ga == 3 && cn == 3);
    RStoreWide(&G, o, gw, c0);
    CHECK(r32(o + 0x144) == 0x55667788 && r32(o + 0x148) == 0x11223344 && cn == 4);
    RCallWithFieldAddrs(o, -2, cfa);
    CHECK(ga == o && gi == -2 && gb == o + 0x54 && gc == o + 0x72);
    w32(o + 8, 5);
    w32(o + 4, 6);
    RPostNamed(&G, o, 1, 9, nm, ps);
    CHECK(ga == 5 && gb == 6 && gc == o + 1 && gd == 9 && gi == 0x802 && gj == 0);
    w32(o + 0x20, 0x77);
    CHECK(RPrepThenNext(&G, o, 1, 2, pr, nx) == o + 3 && ga == o && gb == 0x77 && gc == 2 && gd == o + 0x1a0);
    RInitSubAndLink(&G, o, 8, in);
    CHECK(ga == o + 0x30 && gb == 8 && r32(o + 0x268) == o + 0x30);
    w16(o + 0x15c, 4);
    w32(o + 0x100, 6);
    w32(0x6000, 0); /* block = 2<<3 = 16 */
    w32(0x6004, 0);
    uint32_t addr = 0x6004;
    w32(0x6040, 0xdead);
    RAlignedWordLookup(&G, o, addr);
    {
        uint32_t block = 16, u = (block * (uint32_t)-2 & addr) + block, w = 6, q = (u / w) % block;
        uint32_t a = (u - q * w) & ~3u;
        CHECK(r32(addr) == r32(a));
    }
    w16(o + 0xe0, 3);
    w16(o + 0xe2, 4);
    w32(o + 200, 0x11);
    w32(0x2000 + 0xb0, 0x22);
    RCallWithOwnerFields(&G, o, c6);
    CHECK(gi == 3 + 4 + 9 && ga == 0x11 && gb == 0x22);
    if (!fails) printf("rleaf74 ok\n");
    return fails != 0;
}
