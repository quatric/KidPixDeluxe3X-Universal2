#include "../src/Engine/RLeaf192.h"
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
static uint32_t opened, closedCfg, ids[4], kinds[4], nctor, vsl, vself;
static uint32_t openf(A8)
{
    w32(a, 0x77);
    opened++;
    return 0;
}
static uint32_t getf(A8)
{
    if (b == 1) return 1;
    if (b == 3) {
        w16(c, 0);
        return 0;
    }
    w16(c, (int16_t)(10 + b));
    return 0;
}
static uint32_t allocf(A8)
{
    return 0x1000 + nctor * 0x100;
}
static uint32_t ctorf(A8)
{
    ids[nctor] = b;
    kinds[nctor] = c;
    nctor++;
    return 0;
}
static uint32_t vc(uint32_t s, uint32_t sl, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    vsl = sl;
    vself = s;
    return vsl == 0x94 ? 1 : 0;
}
static uint32_t closef(A8)
{
    closedCfg = a;
    return 0;
}

static uint32_t cV, inr, nPre, nSet, nClr, nPost, setBits;
static uint32_t vcc(uint32_t s, uint32_t sl, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    vself = s;
    return cV;
}
static uint32_t inf(A8)
{
    return inr;
}
static uint32_t pref(A8)
{
    nPre++;
    return 0;
}
static uint32_t setf(A8)
{
    nSet++;
    setBits = b;
    return 0;
}
static uint32_t clrf(A8)
{
    nClr++;
    return 0;
}
static uint32_t postf(A8)
{
    nPost++;
    return 0;
}

static uint32_t found;
static uint32_t opf(uint32_t o, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g)
{
    if (o == 1) return 0;
    if (o == 2) {
        M[c] = 0;
        return 0;
    }
    if (o == 3) return 0x99;
    if (o == 4) return 0x98;
    if (o == 5) return 0x97;
    if (o == 6) return found ? 0 : 1;
    return 0;
}

int main(void)
{
    RLoadStartSounds(&G, 0x100, 0x200, openf, getf, allocf, ctorf, vc, closef);
    /* entries 0, 2 loaded (1 missing, 3 has id 0) */
    CHECK(nctor == 2 && ids[0] == 10 && kinds[0] == 2 && ids[1] == 12 && kinds[1] == 1 && r32(0x210) == 0x1000 &&
          r32(0x218) == 0x1100 && closedCfg == 0x77 && vsl == 8);
    /* float setter: p at 0x400, vtable word at 0x400 -> 0x500, base offset word at 0x4f4 */
    w32(0x400, 0x500);
    w32(0x500 - 12, 0);
    float old = 1.0f, nw = 2.0f;
    uint32_t nb;
    memcpy(&nb, &nw, 4);
    memcpy(M + 0x400 + 0x104, &old, 4);
    w32(0x400 + 0x1c, 0x61);
    w32(0x400 + 0x20, 0x62);
    M[0x400 + 0xfa] = 0;
    cV = 1;
    RSetFloatWithRange(&G, 0x400, nb, 0, 0x600, vcc, inf, pref, setf, clrf, postf);
    CHECK(nSet == 0 && nClr == 1 && nPost == 0 && memcmp(M + 0x400 + 0x104, &nw, 4) == 0);
    memcpy(M + 0x400 + 0x104, &old, 4);
    M[0x400 + 0xfa] = 1;
    cV = 1;
    inr = 0;
    RSetFloatWithRange(&G, 0x400, nb, 0, 0x600, vcc, inf, pref, setf, clrf, postf);
    CHECK(nPre == 1 && nSet == 1 && setBits == nb && nClr == 2 && nPost == 1);
    memcpy(M + 0x400 + 0x104, &old, 4);
    cV = 0;
    RSetFloatWithRange(&G, 0x400, nb, 0, 0x600, vcc, inf, pref, setf, clrf, postf);
    CHECK(nPre == 1 && nSet == 2 && nPost == 1 && nClr == 3);
    memcpy(M + 0x400 + 0x104, &old, 4);
    inr = 1;
    RSetFloatWithRange(&G, 0x400, nb, 0, 0x600, vcc, inf, pref, setf, clrf, postf);
    CHECK(nSet == 2 && nClr == 3);
    unsigned before = nSet;
    uint32_t same;
    memcpy(&same, &old, 4);
    RSetFloatWithRange(&G, 0x400, nb, 0, 0x600, vcc, inf, pref, setf, clrf, postf);
    CHECK(nSet == before);
    (void)same;
    /* process finder */
    w32(0x700, 0);
    w32(0x704, 0);
    w32(0x718, 5);
    w32(0x71c, 6);
    w32(0x720, 1);
    w32(0x724, 1);
    found = 1;
    CHECK(RFindProcess(&G, 0x700, 0x800, 0x900, opf) == 0 && r32(0x800) == 5 && r32(0x804) == 6);
    return fails != 0 ? 1 : (printf("rleaf192 OK\n"), 0);
}
