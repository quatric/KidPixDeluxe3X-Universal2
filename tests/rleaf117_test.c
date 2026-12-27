#include "../src/Engine/RLeaf117.h"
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
static void w8(uint32_t a, uint8_t v)
{
    M[a] = v;
}
static const RGuest70 G = {r32, r16, w32, w16, w8};
static uint32_t L[32], nL;
static uint32_t cb(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    if (nL < 32) L[nL] = a;
    nL++;
    return a + 7;
}
static float sc(uint32_t a, uint32_t b)
{
    return (float)(a + b);
}
static uint32_t ops[16][3];
static float opf;
static int nops;
static void op(uint32_t at, uint32_t end, uint32_t count, float s)
{
    if (nops < 16) {
        ops[nops][0] = at;
        ops[nops][1] = end;
        ops[nops][2] = count;
    }
    opf = s;
    nops++;
}
static float vf;
static float val(uint32_t a)
{
    return vf;
}
static uint32_t vcn, vcslot;
static uint32_t vc(uint32_t self, uint32_t slot, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    vcn++;
    vcslot = slot;
    return 0;
}
static float setv;
static int nset;
static void setf(uint32_t o, float f)
{
    setv = f;
    nset++;
}
static double tv[3];
static uint32_t tdata, tctx;
static int tn;
static void vtx(uint32_t ctx, double x, double y, double z, uint32_t data)
{
    tv[0] = x;
    tv[1] = y;
    tv[2] = z;
    tdata = data;
    tctx = ctx;
    tn++;
}

int main(void)
{
    /* run loops: two records */
    memset(M, 0, sizeof M);
    w32(0x100, 2);
    w32(0x104, 2);
    w32(0x108, 16);
    w32(0x10c, 0x400); /* count 2, 16 bytes at 0x400 */
    w32(0x110, 1);
    w32(0x114, 0);
    w32(0x118, 0x500); /* no bytes: skipped */
    RForEachRun(&G, 0x100, 3, 4, 3, sc, op);
    CHECK(nops == 2 && ops[0][0] == 0x400 && ops[0][1] == 0x400 + 16 && ops[0][2] == 2 && ops[1][0] == 0x408 &&
          ops[1][1] == 0x400 + 24 && opf == 7.0f);
    nops = 0;
    RForEachRun(&G, 0x100, 1, 1, 1, sc, op);
    CHECK(nops == 2 && ops[0][1] == 0x400 + 16 && ops[1][0] == 0x402 && ops[1][1] == 0x400 + 18);
    /* scaled limit */
    memset(M, 0, sizeof M);
    nL = 0;
    vf = 5.9f;
    M[0x1000 + 0xfa] = 1;
    M[0x1000 + 0xfb] = 0;
    w32(0x1000 + 0x1c, 0x20);
    w32(0x1000 + 0x100, 100);
    RApplyScaledLimit(&G, 0x1000, cb, val, cb);
    CHECK(nL == 2 && L[0] == 0x20 && L[1] == 0x20);
    vf = -3.0f;
    nL = 0;
    M[0x1000 + 0xfb] = 1;
    RApplyScaledLimit(&G, 0x1000, cb, val, cb);
    CHECK(nL == 1);
    nL = 0;
    M[0x1000 + 0xfa] = 0;
    RApplyScaledLimit(&G, 0x1000, cb, val, cb);
    CHECK(nL == 0);
    /* refresh scale */
    memset(M, 0, sizeof M);
    vcn = nset = 0;
    w32(0x2000 + 0x128, 0x3000);
    w32(0x2000 + 300, 9);
    w32(0x3000 + 20, 4);
    vf = 2.0f;
    {
        float f = 1.0f;
        memcpy(M + 0x3004, &f, 4);
    }
    nL = 0;
    CHECK(RRefreshScale(&G, 0x2000, 0x2100, 1, 2, 3, vc, sc, setf, cb) == 0);
    CHECK(r32(0x3000 + 20) == 9 && vcn == 1 && vcslot == 0x10 && nset == 1 && nL == 1 && L[0] == 0x3000);
    nL = nset = 0;
    vcn = 0;
    CHECK(RRefreshScale(&G, 0x2000, 0x2100, 1, 2, 3, vc, sc, setf, cb) ==
          0); /* same word, scale(p,0) differs from 1.0 still */
    CHECK(vcn == 0 && nL == 1);
    M[0x2100] = 0x10;
    nL = 0;
    RRefreshScale(&G, 0x2000, 0x2100, 1, 2, 3, vc, sc, setf, cb);
    CHECK(nL == 0);
    /* scaled push */
    memset(M, 0, sizeof M);
    {
        double d = 4.0;
        memcpy(M + 0x908, &d, 8);
    }
    w32(0x1000 + 0x3c, 11);
    w32(0x1000 + 0x40, 22);
    w32(0x1000 + 0x24, 0x4000);
    w32(0x1000 + 0x2c, 0x5000);
    nL = 0;
    uint32_t bk(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h);
    RPushScaledEntry(&G, 0x1000, 2.5, 0x6000, (RCall8)bk, cb);
    {
        double d;
        memcpy(&d, M + 0x4008, 8);
        CHECK(d == 10.0);
    }
    CHECK(r32(0x4000) == 11 && r32(0x4004) == 22 && r32(0x1000 + 0x24) == 0x4010 && nL == 0);
    w32(0x1000 + 0x24, 0x5000 - 0x10);
    RPushScaledEntry(&G, 0x1000, 0.5, 0x6000, (RCall8)bk, cb);
    CHECK(nL == 1 && L[0] == 0x1000 + 0xc && r32(0x6000) == 11 && r32(0x6004) == 22);
    {
        double d;
        memcpy(&d, M + 0x6008, 8);
        CHECK(d == 2.0);
    }
    CHECK(r32(0x1000 + 0x24) == 0x5000 - 0x10);
    w32(0x1000 + 0x24, 0);
    RPushScaledEntry(&G, 0x1000, 1.0, 0x6000, (RCall8)bk, cb);
    CHECK(r32(0x1000 + 0x24) == 0x10);
    /* tessellation */
    memset(M, 0, sizeof M);
    w32(0x700, 0x800);
    w32(0x800 + 0x2c, 0x77);
    w32(0x900, (uint32_t)-5);
    w32(0x904, 9);
    nL = 0;
    RTessEdge(&G, 1, 0x900, 0x700, cb, vtx, cb);
    CHECK(tn == 1 && tv[0] == -5.0 && tv[1] == 9.0 && tv[2] == 0.0 && tdata == 0x900 && tctx == 0x77);
    RTessEdge(&G, 4, 0x900, 0x700, cb, vtx, cb);
    RTessEdge(&G, 5, 0x900, 0x700, cb, vtx, cb);
    RTessEdge(&G, 3, 0x900, 0x700, cb, vtx, cb);
    CHECK(nL == 2 && L[0] == 0x77 && L[1] == 0x77 && tn == 1);
    printf(fails ? "FAILED %d\n" : "OK\n", fails);
    return fails != 0;
}
uint32_t bk(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    (void)b;
    return 0x900;
}
