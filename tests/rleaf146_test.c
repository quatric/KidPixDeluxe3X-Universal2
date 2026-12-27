#include "../src/Engine/RLeaf146.h"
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
static double get1(uint32_t p)
{
    return p == 5 ? 1.5 : -9;
}
static double get2(uint32_t a, uint32_t b)
{
    return a + b * 0.5;
}
static uint32_t sp;
static float sf;
static uint32_t sx;
static void setf(uint32_t p, float f, uint32_t extra)
{
    sp = p;
    sf = f;
    sx = extra;
}
static uint32_t vcres, vslot;
static uint32_t vc(uint32_t self, uint32_t slot, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    vslot = slot;
    return vcres;
}
static int afters;
static void after(void)
{
    afters++;
}
static uint32_t ap[8][3];
static float apf;
static int na;
static void applyf(uint32_t a, uint32_t b, uint32_t n, float f)
{
    ap[na][0] = a;
    ap[na][1] = b;
    ap[na][2] = n;
    apf = f;
    na++;
}
static double nowf(void)
{
    return 100.0;
}
static double tfire, tint;
static uint32_t tcb, tinfo, talloc;
static uint32_t create(uint32_t alloc, double fire, double interval, uint32_t flags, uint32_t order, uint32_t callback,
                       uint32_t info)
{
    talloc = alloc;
    tfire = fire;
    tint = interval;
    tcb = callback;
    tinfo = info;
    return 0x4444;
}
static uint32_t createNull(uint32_t alloc, double fire, double interval, uint32_t flags, uint32_t order,
                           uint32_t callback, uint32_t info)
{
    return 0;
}
static uint32_t cur(void)
{
    return 0x99;
}
static uint32_t addv[3];
static uint32_t addf(A8)
{
    addv[0] = a;
    addv[1] = b;
    addv[2] = c;
    return 0;
}

int main(void)
{
    RForwardFloat(5, get1, setf);
    CHECK(sp == 5 && sf == 1.5f && sx == 0);
    RForwardFloatExtra(5, 7, get1, setf);
    CHECK(sx == 7);
    float v = 2.25f;
    memcpy(M + 0x300 + 0x5c, &v, 4);
    w32(0x100 + 0x11c, 0x300);
    CHECK(RFloatOrFn(&G, 0x100, get1) == 2.25);
    wb(0x100 + 0xfc, 1);
    CHECK(RFloatOrFn(&G, 0x100, get1) == -9);
    /* first use start */
    w32(0x200, 0x400);
    w32(0x400 - 12, 0x10);
    w32(0x200 + 0x20, 5);
    w32(0x200 + 0x18, 0x66);
    vcres = 0;
    RFirstUseStart(&G, 0x200, vc, get1, setf, after);
    CHECK(afters == 0 && M[0x230] == 0 && vslot == 0x88);
    vcres = 1;
    RFirstUseStart(&G, 0x200, vc, get1, setf, after);
    CHECK(afters == 1 && M[0x230] == 1 && sp == 0x66 && sf == 1.5f);
    RFirstUseStart(&G, 0x200, vc, get1, setf, after);
    CHECK(afters == 1);
    /* scale records: one triple n=2, size 16 (m=2), pointer 0x800 */
    w32(0x600, 1);
    w32(0x604, 2);
    w32(0x608, 16);
    w32(0x60c, 0x800);
    RScaleRecords(&G, 0x600, 4, 2, get2, applyf);
    CHECK(na == 2 && ap[0][0] == 0x800 && ap[0][1] == 0x810 && ap[1][0] == 0x808 && ap[1][1] == 0x818 &&
          ap[0][2] == 2 && apf == 5.0f);
    /* timers */
    w32(0x700 + 0x24, 0);
    w32(0x740, 0x1234);
    RArmDelayTimer(&G, 0x700, 0xcb, 0x740, 0x780, nowf, create, cur, addf);
    CHECK(tfire == 101.4 && tint == 0 && tcb == 0xcb && tinfo == 0x780 && r32(0x700 + 0x24) == 0x4444 &&
          r32(0x784) == 0x700 && addv[0] == 0x99 && addv[1] == 0x4444 && addv[2] == 0x1234);
    tfire = 0;
    RArmDelayTimer(&G, 0x700, 0xcb, 0x740, 0x780, nowf, create, cur, addf);
    CHECK(tfire == 0);
    w32(0x7c0, 0x55);
    CHECK(RArmFrameTimer(&G, 0x700, 0xa1, 0xb1, 0xcb, 0x7c0, 0x740, 0x780, nowf, create, cur, addf) == 0);
    CHECK(talloc == 0x55 && tfire == 100.0 && tint == 0.005 && r32(0x700 + 0x44) == 0x4444 && r32(0x788) == 0xa1 &&
          r32(0x78c) == 0xb1);
    w32(0x700 + 0x44, 0);
    CHECK(RArmFrameTimer(&G, 0x700, 0xa1, 0xb1, 0xcb, 0x7c0, 0x740, 0x780, nowf, createNull, cur, addf) == 1 &&
          r32(0x700 + 0x44) == 0);
    if (!fails) printf("rleaf146 OK\n");
    return fails != 0;
}
