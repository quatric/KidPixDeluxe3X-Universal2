#include "../src/Engine/RLeaf127.h"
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
static void wb(uint32_t a, uint8_t v)
{
    M[a] = v;
}
static const RGuest70 G = {r32, r16, w32, w16, wb};
static char sels[32][48];
static uint32_t lr[32], la[32], n, asserted, assertLine;
static uint32_t eq1, eq2, validate = 1, subDelegate, haveEntry;
static uint32_t msg(uint32_t r, const char *sel, uint32_t a, uint32_t b)
{
    if (n < 32) {
        strcpy(sels[n], sel);
        lr[n] = r;
        la[n] = a;
    }
    n++;
    if (!strcmp(sel, "subParserDelegate")) return subDelegate;
    if (!strcmp(sel, "validateReadingURL:")) return validate;
    if (!strcmp(sel, "isEqualToString:")) return a == 1 ? eq1 : eq2;
    if (!strcmp(sel, "objectForKey:")) return haveEntry;
    if (!strcmp(sel, "fileExistsAtPath:")) return 0;
    return 0x50 + n;
}
static uint32_t m3n, m3a, m3b, m3c;
static uint32_t msg3(uint32_t r, const char *sel, uint32_t a, uint32_t b, uint32_t c)
{
    m3n++;
    m3a = r;
    m3b = a;
    m3c = b;
    return 0;
}
static void af(uint32_t self, uint32_t line)
{
    asserted++;
    assertLine = line;
}
static uint32_t sup(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return a ? 0x900 : 0;
}
static uint32_t relobj;
static uint32_t rel(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    relobj = a;
    return 0;
}
static uint32_t mk1(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return 1;
}
static uint32_t mk0(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return 0;
}
static uint32_t fnc, fna;
static uint32_t bfn(uint32_t fn, uint32_t arg)
{
    fnc++;
    fna = arg;
    return fn;
}

int main(void)
{
    memset(M, 0, sizeof M);
    haveEntry = 0x99;
    w32(0x100 + 4, 0x200);
    CHECK(RLookupChunk(&G, 0x100, 7, 9, 0x20, af, msg) != 0 && asserted == 0);
    CHECK(!strcmp(sels[0], "alloc") && !strcmp(sels[1], "initWithType:identifier:") && la[1] == 7 &&
          !strcmp(sels[2], "autorelease") && !strcmp(sels[3], "objectForKey:") && lr[3] == 0x200);
    n = 0;
    RLookupChunk(&G, 0x100, 7, 0, 0x20, af, msg);
    CHECK(asserted == 1 && assertLine == 0xf0);
    /* reading chunk */
    asserted = 0;
    n = 0;
    wb(0x100 + 8, 1);
    CHECK(REnumerateReadingChunk(&G, 0x100, 0, af, msg) == 0 && n == 0);
    REnumerateReadingChunk(&G, 0x100, 0x55, af, msg);
    CHECK(!strcmp(sels[1], "enumerateChunksAtURL:processor:") && la[1] == 0x200 && asserted == 0);
    wb(0x100 + 8, 0);
    REnumerateReadingChunk(&G, 0x100, 0, af, msg);
    CHECK(asserted == 1 && assertLine == 0x88);
    /* init reading / writing */
    memset(M, 0, sizeof M);
    n = 0;
    CHECK(RInitDirectoryReading(&G, 1, 0x70, sup, rel, msg) == 0x900 && (r32(0x900 + 8) & 1) == 1 &&
          r32(0x900 + 4) != 0);
    validate = 0;
    relobj = 0;
    CHECK(RInitDirectoryReading(&G, 1, 0x70, sup, rel, msg) == 0 && relobj == 0x900);
    CHECK(RInitDirectoryReading(&G, 0, 0x70, sup, rel, msg) == 0);
    memset(M, 0, sizeof M);
    relobj = 0;
    CHECK(RInitDirectoryWriting(&G, 1, 0x70, 0x30, sup, rel, mk1, msg) == 0x900 && (r32(0x900 + 8) & 2) == 2);
    CHECK(RInitDirectoryWriting(&G, 1, 0x70, 0x30, sup, rel, mk0, msg) == 0);
    /* sub parser init */
    memset(M, 0, sizeof M);
    asserted = 0;
    n = 0;
    relobj = 0;
    CHECK(RInitSubParser(&G, 0x100, 0x11, 0x12, 0x13, 0x14, 0x40, af, rel, msg) != 0 && asserted == 0);
    CHECK(r32(0x100 + 0) == 0);
    n = 0;
    uint32_t objv = 0x50 + 1; /* [self init] returns 0x50 + n with n = 1 */
    RInitSubParser(&G, 0x100, 0x11, 0x12, 0x13, 0x14, 0x40, af, rel, msg);
    CHECK(r32(objv + 8) == 0x14 && r32(objv + 0x18) == 0x11);
    asserted = 0;
    relobj = 0;
    n = 0;
    CHECK(RInitSubParser(&G, 0x100, 0, 0x12, 0x13, 0x14, 0x40, af, rel, msg) == 0 && relobj == objv);
    RInitSubParser(&G, 0x100, 0x11, 0, 0x13, 0x14, 0x40, af, rel, msg);
    CHECK(asserted == 1 && assertLine == 0x2b);
    /* sub parser ended: equals name1 -> dictionary ensured */
    asserted = 0;
    n = 0;
    eq1 = 1;
    eq2 = 0;
    subDelegate = 0x60;
    haveEntry = 0;
    m3n = 0;
    fnc = 0;
    RSubParserEnded(&G, 0x100, 0x60, 0x70, 1, 1, 2, 0x80, af, bfn, msg, msg3);
    CHECK(asserted == 0 && m3n == 1 && !strcmp(sels[n - 2], "setDelegate:") &&
          !strcmp(sels[n - 1], "setSubParserDelegate:") && fnc == 0);
    haveEntry = 1;
    m3n = 0;
    RSubParserEnded(&G, 0x100, 0x60, 0x70, 1, 1, 2, 0x80, af, bfn, msg, msg3);
    CHECK(m3n == 0);
    /* name2: builder function */
    eq1 = 0;
    eq2 = 1;
    w32(0x100 + 4, 0xa00);
    w32(0xa00, 0xb00);
    w32(0xb00 + 40, 0xc00);
    RSubParserEnded(&G, 0x100, 0x60, 0x70, 1, 1, 2, 0x80, af, bfn, msg, msg3);
    CHECK(fnc == 1 && fna == 0xa00);
    subDelegate = 0x61;
    asserted = 0;
    RSubParserEnded(&G, 0x100, 0x60, 0x70, 1, 1, 2, 0x80, af, bfn, msg, msg3);
    CHECK(asserted == 1 && assertLine == 0x18b);
    printf(fails ? "FAILED %d\n" : "OK\n", fails);
    return fails != 0;
}
