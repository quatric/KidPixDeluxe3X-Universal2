#include "../src/Engine/RLeaf184.h"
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
static uint32_t intv = 7, haveChunk, comp = 1, nset, nlock, nunlock;
static uint32_t msgf(uint32_t r, const char *s, uint32_t a, uint32_t b)
{
    if (!strcmp(s, "intValue")) return intv;
    if (!strcmp(s, "lock")) nlock++;
    if (!strcmp(s, "unlock")) nunlock++;
    if (!strcmp(s, "chunkForIdentifier:")) return haveChunk;
    if (!strcmp(s, "isComposite")) return comp;
    if (!strcmp(s, "setChunk:forIdentifier:")) nset++;
    return 0;
}
static uint64_t typef(uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    return 0x0000000500000009ull;
}
static uint32_t cot[3];
static uint32_t cotf(A8)
{
    cot[0] = b;
    cot[1] = c;
    cot[2] = d;
    return 0x66;
}
static uint32_t objv = 0x50, castN, enterN, leaveN, lay[2], vslots[4], nvs;
static uint32_t gof(A8)
{
    return objv;
}
static uint32_t castf(A8)
{
    castN++;
    return 0x51;
}
static uint32_t ginf(A8)
{
    return 0x900;
}
static uint32_t lookf(A8)
{
    w32(d, 0xa00);
    return 0;
}
static uint32_t entf(A8)
{
    enterN = a;
    return 0;
}
static uint32_t layf(A8)
{
    lay[0] = b;
    lay[1] = c;
    return 0;
}
static uint32_t lvf(A8)
{
    leaveN = a;
    return 0;
}
static uint32_t vc(uint32_t s, uint32_t sl, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    vslots[nvs++] = sl;
    return sl == 0x30 ? 7 : (sl == 8 ? 1 : 0);
}
static uint32_t tryv;
static double setv = -1;
static uint32_t finN;
static uint32_t tryf(uint32_t p, double v, uint32_t f)
{
    return tryv;
}
static void setf(uint32_t p, double v)
{
    setv = v;
}
static uint32_t finf(A8)
{
    finN++;
    return 0;
}

int main(void)
{
    w32(0x100 + 16, 0x200);
    w32(0x100 + 24, 0x210);
    w32(0x100 + 32, 0x220);
    CHECK(RCompositeChunkFor(&G, 0x100, 0x30, msgf, typef, cotf) == 0x66 && nset == 1 && cot[0] == 9 && cot[1] == 5 &&
          cot[2] == 0x30 && nlock == 1 && nunlock == 1);
    comp = 0;
    CHECK(RCompositeChunkFor(&G, 0x100, 0x30, msgf, typef, cotf) == 0x66 && nset == 1);
    haveChunk = 0x44;
    CHECK(RCompositeChunkFor(&G, 0x100, 0x30, msgf, typef, cotf) == 0x44);
    intv = 0x10000;
    nlock = 0;
    CHECK(RCompositeChunkFor(&G, 0x100, 0x30, msgf, typef, cotf) == 0 && nlock == 0);
    /* window swap */
    w32(0x300 + 8, 5);
    w16(0x300 + 0xc, 3);
    w32(0x300 + 0xe, 1);
    w32(0x300 + 0x12, 2);
    w16(0x300 + 0x16, 4);
    w32(0xa00 + 0x20, 70);
    w32(0xa00 + 0x24, 80);
    RSwapWindowState(&G, 0x300, 0x380, gof, castf, ginf, lookf, entf, layf, lvf, vc);
    CHECK(enterN == 0x51 && leaveN == 0x51 && lay[0] == 1 && lay[1] == 2 && r32(0x30e) == 70 && r32(0x312) == 80 &&
          r16(0x316) == 7 && r16(0xa00 + 0x3a) == 0);
    w32(0x300 + 8, 0);
    enterN = 0;
    RSwapWindowState(&G, 0x300, 0x380, gof, castf, ginf, lookf, entf, layf, lvf, vc);
    CHECK(enterN == 0);
    /* clamped position */
    tryv = 0;
    RSetClampedPosition(&G, 0x400, 12345.7, vc, tryf, setf, finf);
    CHECK(setv == 12336.0 && finN == 1);
    RSetClampedPosition(&G, 0x400, -5, vc, tryf, setf, finf);
    CHECK(setv == 0);
    RSetClampedPosition(&G, 0x400, 9e12, vc, tryf, setf, finf);
    CHECK(setv == 4294967280.0);
    setv = -1;
    tryv = 1;
    RSetClampedPosition(&G, 0x400, 5, vc, tryf, setf, finf);
    CHECK(setv == -1 && finN == 4);
    /* audio format */
    w16(0x500, 1);
    w16(0x502, 2);
    w32(0x504, 44100);
    RFillAudioFormat(&G, 0x500, 16, 0x600, 1);
    double rate;
    memcpy(&rate, M + 0x600, 8);
    CHECK(rate == 44100.0 && r32(0x608) == 0x6c70636d && r32(0x60c) == 6 && r32(0x61c) == 2 && r32(0x620) == 16 &&
          r32(0x618) == 4 && r32(0x610) == 4 && r32(0x614) == 1);
    w16(0x500, 3);
    RFillAudioFormat(&G, 0x500, 8, 0x600, 0);
    CHECK(r32(0x608) == 3 && r32(0x60c) == 0 && r32(0x618) == 2);
    return fails != 0 ? 1 : (printf("rleaf184 OK\n"), 0);
}
