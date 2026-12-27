#include "../src/Engine/RLeaf178.h"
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
static uint8_t M[0x1000];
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
static char log_[256];
static int ndump, nend;
static uint32_t vself, vslot, va, vb, lastN;
static uint32_t vc(uint32_t s, uint32_t sl, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    vself = s;
    vslot = sl;
    va = a;
    vb = b;
    return 0;
}
static void putsf(uint32_t o, const char *t)
{
    strcat(log_, t);
    strcat(log_, "|");
}
static void putn(uint32_t o, uint32_t v)
{
    lastN = v;
}
static uint32_t dumpf(A8)
{
    ndump++;
    return 0;
}
static uint32_t endf(A8)
{
    nend++;
    return 0;
}
static uint32_t calleef(A8)
{
    return a * 10 + b;
}

int main(void)
{
    CHECK(RRecordIndex(20 * 16) == (int32_t)((20u * (uint32_t)-0x33333333u) + 2u));
    CHECK(RRecordIndex(-32) == (int32_t)((uint32_t)-2 * (uint32_t)-0x33333333 + 2u));
    w32(0x100 + 8, 0x300);
    RForwardCorruptedFont(&G, 0x100, 8, 0x42, vc);
    CHECK(vself == 0x300 && vslot == 8 && va == 0x42);
    CHECK(RForwardLowWord(3, 4, calleef) == 34);
    RPrintDumpLine(1, 2, "hi", putsf, dumpf, endf);
    CHECK(strcmp(log_, "hi|") == 0 && ndump == 1 && nend == 1);
    RPrintDumpLine(1, 2, 0, putsf, dumpf, endf);
    CHECK(ndump == 2 && nend == 1);
    log_[0] = 0;
    ndump = 0;
    nend = 0;
    RPrintObjectTag(1, 2, "p", 77, putsf, putn, dumpf, endf);
    CHECK(strcmp(log_, "p|Object tag: |,\tidentifier = |") == 0 && lastN == 77 && ndump == 1 && nend == 1);
    log_[0] = 0;
    RPrintObjectTag(1, 2, 0, 5, putsf, putn, dumpf, endf);
    CHECK(strcmp(log_, "Object tag: |,\tidentifier = |") == 0 && nend == 1);
    CHECK(RCallSlot14(&G, 7, 0x50, vc) == 7 && vself == 0x50 && vslot == 0x14 && va == 7 && vb == 0x50);
    CHECK(RCallSlot14Inner(&G, 7, 0x50, vc) == 7 && vself == 0x5c);
    return fails != 0 ? 1 : (printf("rleaf178 OK\n"), 0);
}
