#include "../src/Engine/RLeaf201.h"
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
static uint32_t pathRet = 0x99;
static char lg[300];
static uint32_t msgf(uint32_t r, const char *s, uint32_t a, uint32_t b)
{
    strcat(lg, s);
    strcat(lg, ",");
    if (!strcmp(s, "pathForImageResource:")) return pathRet;
    if (!strcmp(s, "initWithContentsOfFile:")) return 0x1234;
    return 0x42;
}
static uint32_t fb(float f)
{
    uint32_t v;
    memcpy(&v, &f, 4);
    return v;
}
static void sizef(uint32_t img, uint32_t *w, uint32_t *h)
{
    *w = fb(60.0f);
    *h = fb(20.0f);
}
static int nSet, nInst, nFail;
static uint32_t lastProp, lastLine;
static uint32_t setf(A8)
{
    nSet++;
    lastProp = c;
    return 0;
}
static uint32_t tgtf(A8)
{
    return 0x777;
}
static uint32_t instf(A8)
{
    nInst++;
    return (a == 0x777 && c == 6 && e == 5) ? 0 : 1;
}
static void failf(uint32_t line, const char *e)
{
    nFail++;
    lastLine = line;
}
int main(void)
{
    CHECK(RProgressIndicatorInit(&G, 0, 1, 2, 3, msgf, sizef) == 0);
    CHECK(RProgressIndicatorInit(&G, 0x100, 1, 2, 3, msgf, sizef) == 0x100);
    CHECK(r32(0x154) == 0x1234 && r32(0x158) == fb(60.0f) && r32(0x15c) == fb(20.0f) && r32(0x164) == 3);
    pathRet = 0;
    RProgressIndicatorInit(&G, 0x200, 1, 2, 3, msgf, sizef);
    CHECK(r32(0x254) == 0);
    RInstallEditKeyFilter(&G, 5, 0xabcd, 0x11, 0x22, 7, 0x500, 4, 0x33, 8, 9, 0x600, 0x700, 0x800, setf, tgtf, instf,
                          failf);
    CHECK(nSet == 2 && nInst == 1 && nFail == 0 && lastProp == 0x454b4664);
    CHECK(r32(0x600) == 5 && r32(0x604) == 0xabcd && r32(0x60c) == 0x3322 && r32(0x618) == 9 && r32(0x614) == 8);
    RInstallEditKeyFilter(&G, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x600, 0x700, 0x800, setf, tgtf, instf, failf);
    CHECK(nFail == 1 && lastLine == 0x1e8 && nSet == 3);
    return fails != 0 ? 1 : (printf("rleaf201 OK\n"), 0);
}
