#include "../src/Engine/RLeaf110.h"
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
static uint32_t A[32][2], calls, ret;
static uint32_t call(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    if (calls < 32) {
        A[calls][0] = a;
        A[calls][1] = b;
    }
    calls++;
    return ret;
}
static char emitted[64];
static void emit(const char *s)
{
    strcat(emitted, s);
}
static void base(void)
{
    strcat(emitted, "B:");
}
static uint64_t range(uint32_t a, uint32_t b)
{
    return 0x300ull << 32 | 0x100;
}
static uint32_t nxt(uint32_t n)
{
    return n + 0x100;
}
static int fnd(uint32_t a, uint32_t name, int32_t cap1, uint32_t buf, uint32_t lenp, uint32_t outp)
{
    w32(lenp, 3);
    w32(outp, 0xbeef);
    return 0;
}
static int cmpOk(uint32_t k)
{
    return 0;
}
static int rems;
static void rem(uint32_t a, uint32_t b)
{
    rems++;
}
static uint32_t tgt(uint32_t pl)
{
    return pl + 0x20;
}
#define RESET                                                                                                          \
    do {                                                                                                               \
        calls = 0;                                                                                                     \
    } while (0)
int main(void)
{
    w32(0x100 + 8, 0x55);
    w32(0x100, 0x1000);
    RESET;
    RDisposeOwned(&G, 0x100, call, call);
    CHECK(calls == 2 && A[0][0] == 0x55 && A[1][0] == 0x1000 - 0xc);
    w16(0x200 + 0x14, 1);
    w32(0x200 + 0x20, 0x77);
    w32(0x200 + 4, 0x2000);
    w32(0x200, 0x3000);
    RESET;
    RDisposeTwoStrings(&G, 0x200, call, call);
    CHECK(calls == 3 && A[0][0] == 0x77 && A[1][0] == 0x2000 - 0xc && A[2][0] == 0x3000 - 0xc);
    RESET;
    RDisposeStringTable(&G, 0x400, call);
    CHECK(calls == 20 && A[0][0] == 0xfffffff4 && 1);
    w32(0x600, 0x700);
    w32(0x604, 0x740);
    w32(0x700, 0x8000);
    w32(0x720, 0x9000);
    RESET;
    RDisposeElements(&G, 0x600, call, call);
    CHECK(calls == 3 && A[0][0] == 0x8000 - 0xc && A[1][0] == 0x9000 - 0xc && A[2][0] == 0x600);
    w32(0xa00 + 4, 0xa10);
    w32(0xa10, 0xa20);
    w32(0xa20, 0xa04);
    w32(0xa00, 0x5000);
    RESET;
    RFreeRingAndString(&G, 0xa00, call, call);
    CHECK(calls == 3 && A[0][0] == 0xa10 && A[1][0] == 0xa20 && A[2][0] == 0x5000 - 0xc);
    emitted[0] = 0;
    RTagLine("  ", "Define font object tag", emit, base);
    CHECK(strcmp(emitted, "B:  Define font object tag\n") == 0);
    emitted[0] = 0;
    RTagLine(NULL, "x", emit, base);
    CHECK(strcmp(emitted, "B:x") == 0);
    char q[40];
    RFormatQuad(1, 2, 3, 4, q, sizeof q);
    CHECK(strcmp(q, "{1, 2, 3, 4}") == 0);
    w32(0xb00 + 4, 9);
    RESET;
    RDeleteTextureName(&G, 0xb00, call, call);
    CHECK(calls == 2 && A[0][0] == 1 && A[0][1] == 0xb04 && A[1][0] == 0xb00);
    w32(0xb00 + 4, 0);
    RESET;
    RDeleteTextureName(&G, 0xb00, call, call);
    CHECK(calls == 1);
    ret = 0xc00;
    w32(0xc04, 0);
    CHECK(RInitWithAnalizer(&G, 0xb00, 0x77, call) == 0xc00 && r32(0xc04) == 0x77);
    ret = 0;
    CHECK(RInitWithAnalizer(&G, 0xb00, 0x77, call) == 0);
    CHECK(RTreeDistance(1, 2, range, nxt) == 2);
    M[0xd05] = 9;
    CHECK(RFindFontNameTerm(&G, 1, 10, 0xd00, 5, 0xd20, 0xd30, fnd) == 0 && M[0xd03] == 0 && r32(0xd20) == 0xbeef);
    RRemoveObserverIfMatch(1, 2, 5, cmpOk, rem);
    CHECK(rems == 2);
    RRemoveObserverIfMatch(1, 2, 0, cmpOk, rem);
    CHECK(rems == 2);
    w32(0xe00 + 184, 1);
    RESET;
    RRecordingDidFinish(&G, 0xe00, call);
    CHECK(r32(0xe00 + 184) == 3 && calls == 1);
    w32(0xe00 + 184, 7);
    RESET;
    RRecordingDidFinish(&G, 0xe00, call);
    CHECK(calls == 0);
    w32(0xe00 + 184, 0);
    w32(0xe00 + 148, 0x99);
    RESET;
    RFinishRecordIfNeeded(&G, 0xe00, 0x99, call);
    CHECK(calls == 1);
    RFinishRecordIfNeeded(&G, 0xe00, 0x98, call);
    CHECK(calls == 1);
    w32(0xf00 + 8, 0);
    w32(0xf00 + 4, 0x2000);
    ret = 0x3000;
    RESET;
    RSetPlayerDelegate(&G, 0xf00, 0x55, 12, call, call, tgt);
    CHECK(r32(0xf0c) == 0x55 && r32(0xf08) == 0x3000 && r32(0x2020) == 0x3000 && calls == 2);
    RSetPlayerDelegate(&G, 0xf00, 0x56, 16, call, call, tgt);
    CHECK(r32(0xf10) == 0x56 && calls == 2);
    printf(fails ? "FAILED %d\n" : "OK\n", fails);
    return fails != 0;
}
