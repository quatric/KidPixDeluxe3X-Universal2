#include "../src/Engine/RLeaf71.h"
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
static uint32_t ga, gb, gc;
static void c1(uint32_t h)
{
    ga = h;
}
static void c1b(uint32_t h)
{
    gb = h;
}
static void cp(uint32_t d, uint32_t s, uint32_t n)
{
    ga = d;
    gb = s;
    gc = n;
}
static uint32_t rd(uint32_t i, uint32_t d)
{
    (void)i;
    (void)d;
    return 0;
}
static uint32_t rdbad(uint32_t i, uint32_t d)
{
    (void)i;
    (void)d;
    return 1;
}
static uint32_t fl(void)
{
    return 99;
}
static uint32_t mk(uint32_t o, uint32_t a, uint32_t b)
{
    (void)o;
    return a + b;
}
static uint32_t al(void)
{
    return 0x9000;
}
static int bs(uint32_t o)
{
    return (int)o != 0;
}
static int sb(uint32_t f)
{
    return f != 0;
}
static void rf(uint32_t *d)
{
    cn += (int)d[0];
}
int main(void)
{
    uint32_t o = 0x1000;
    w32(o + 0x14, 0x2000);
    w32(0x2000 + 0x54, 5);
    w32(o + 0x20, 6);
    RSwapHeld(&G, o, c1, c1b);
    CHECK(ga == 5 && gb == 6 && r32(0x2000 + 0x54) == 6 && r32(o + 0x20) == 5);
    w32(o + 0x20, 6);
    w32(0x2000 + 0x54, 6);
    ga = 0;
    RSwapHeld(&G, o, c1, c1b);
    CHECK(ga == 0);
    w32(o + 4, 0x3000);
    w32(o + 0xc, 8);
    w8(o + 0x218, 1);
    RSyncFromOwner(&G, o, cp, c0);
    CHECK(M[o + 0x218] == 0 && r32(o + 0x2c) == 8 && ga == o + 0x34 && gb == 0x3034 && gc == 8 && cn == 1);
    w32(o + 4, 0);
    RSyncFromOwner(&G, o, cp, c0);
    CHECK(cn == 1);
    w32(o + 8, 0x4000);
    w32(0x4000 + 0x48, o);
    RLinkOwner(&G, o, 0, c0);
    CHECK(r32(0x4000 + 0x48) == 0 && cn == 2);
    w32(0x4000 + 0x48, 7);
    RLinkOwner(&G, o, 0, c0);
    CHECK(r32(0x4000 + 0x48) == 7);
    w32(o + 0x14, 1);
    RLinkOwner(&G, o, 0x5000, c0);
    CHECK(r32(0x5000 + 0x48) == o);
    w32(o + 0x14, 0);
    w32(0x6000 + 0x48, 0);
    RLinkOwner(&G, o, 0x6000, c0);
    CHECK(r32(0x6000 + 0x48) == 0);
    w32(0x4000 + 0x44, 0x7000);
    w16(0x4000 + 0x32, 11);
    CHECK(RPushOwnerChain(&G, o, 1, rd, fl) == 0 && r16(o + 0x2c) == 11 && r32(o + 0x14) == 0x7000 &&
          r32(0x7000 + 0x18) == o && r32(0x4000 + 0x44) == o);
    CHECK(RPushOwnerChain(&G, o, 1, rdbad, fl) == 99);
    w32(0x4000 + 0x44, 0);
    RPushOwnerChain(&G, o, 1, rd, fl);
    CHECK(r32(o + 0x14) == 0 && r32(0x4000 + 0x44) == o);
    w32(o + 0x20, 0xa000);
    w32(0xa000 + 4, 1);
    w32(0xa000 + 0x18, 1);
    w32(0xa000 + 0x10, 3);
    w32(0xa000 + 0x14, 4);
    CHECK(RRefreshRecord(&G, o, mk) == 7 && r32(o + 0x20) == 7);
    w32(o + 0x20, 0xa000);
    w32(0xa000 + 0x18, 0);
    CHECK(RRefreshRecord(&G, o, mk) == 0xa000);
    w32(o + 0x20, 0);
    CHECK(RRefreshRecord(&G, o, mk) == 0);
    w32(o + 0x70, 0);
    RAppendNode(&G, o, 1, 2, al);
    CHECK(r32(o + 0x6c) == 0x9000 && r32(o + 0x70) == 0x9000 && r32(0x9000) == 1 && r32(0x9008) == 2 &&
          r32(0x9004) == 0);
    w32(0x9000 + 4, 0);
    w32(o + 0x70, 0x9000);
    RAppendNode(&G, o, 3, 4, al);
    CHECK(r32(0x9004) == 0x9000);
    w32(o + 0x5c, (uint32_t)-2);
    w32(o + 0x60, 3);
    int before = cn;
    RIncRefAtZero(&G, o, c0, c0);
    CHECK(cn == before && r32(o + 0x5c) == (uint32_t)-1);
    RIncRefAtZero(&G, o, c0, c0);
    CHECK(cn == before + 1 && r32(o + 0x5c) == 0);
    w32(o + 100, 0);
    w32(o + 0x6c, 5);
    w32(o + 0x74, 0);
    CHECK(RInstallDefaults3(&G, o, bs, 10, 11, 12) == 1 && r32(o + 100) == 10 && r32(o + 0x6c) == 5 &&
          r32(o + 0x74) == 12);
    CHECK(RInstallDefaults3(&G, 0, bs, 1, 1, 1) == 0);
    w32(o + 0x70, 0);
    CHECK(RInstallDefault1(&G, o, bs, sb, 33) == 1 && r32(o + 0x70) == 33);
    CHECK(RInstallDefault1(&G, o, bs, sb, 44) == 1 && r32(o + 0x70) == 33);
    CHECK(RInstallDefault1(&G, 0, bs, sb, 1) == 0);
    CHECK(RForeignPid(-1, 5) == 0 && RForeignPid(0, 5) == 0 && RForeignPid(1, 5) == 1 && RForeignPid(5, 5) == 0 &&
          RForeignPid(6, 5) == 1 && RForeignPid(-2, 5) == 1);
    uint32_t src[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10}, dst[11] = {0};
    cn = 0;
    RCopyRecord10(dst, src, 0, rf);
    CHECK(dst[9] == 10 && cn == 1 && dst[10] == 0);
    RCopyRecord10(dst, src, 4, rf);
    CHECK(dst[10] == 4 && cn == 3);
    uint8_t sp[0x20];
    memset(sp, 0xff, sizeof sp);
    cn = 0;
    RInitSpan(sp, 1, 0x40, c0);
    uint32_t v;
    memcpy(&v, sp + 0x1c, 4);
    CHECK(v == 0x40 && sp[0] == 0 && sp[0x14] == 0 && sp[0x10] == 0xff && cn == 1);
    RInitSpan(sp, 0, 1, c0);
    CHECK(cn == 1);
    if (!fails) printf("rleaf71 ok\n");
    return fails != 0;
}
