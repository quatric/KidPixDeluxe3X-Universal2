#include "../src/Engine/RLeaf116.h"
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
static uint32_t log_[16], nlog;
static uint32_t cb(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    if (nlog < 16) log_[nlog] = a;
    nlog++;
    return a + 100;
}
static uint32_t cb2(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return b + 1;
}
static uint32_t ind(uint32_t fn, uint32_t arg)
{
    return fn == 7 ? 3 : fn == 9 ? 5 : 1;
}

int main(void)
{
    /* deque push-back */
    memset(M, 0, sizeof M);
    for (int i = 0; i < 4; i++)
        w32(0x100 + i * 4, 0xa0 + i);
    w32(0x1000 + 0x24, 0x2000);
    w32(0x1000 + 0x18, 0x3000);
    w32(0x2004, 0);
    w32(0x2004 + 4, 0x4000);
    RDequePushBack(&G, 0x1000, 0x100, cb, cb);
    CHECK(r32(0x3000) == 0xa0 && r32(0x3004) == 0xa1 && r32(0x3008) == 0xa2 && r32(0x300c) == 0xa3);
    CHECK(r32(0x2004) == 0x1000 + 100);
    CHECK(r32(0x1000 + 0x24) == 0x2004 && r32(0x1000 + 0x1c) == 0x1000 + 100 &&
          r32(0x1000 + 0x20) == (0x1000 + 100 + 0x200) && r32(0x1000 + 0x18) == 0x1000 + 100);
    nlog = 0;
    w32(0x1000 + 0x18, 0);
    w32(0x1000 + 0x24, 0x2000);
    RDequePushBack(&G, 0x1000, 0x100, cb, cb);
    CHECK(r32(0x1000 + 0x24) == 0x2004);
    /* dispatch */
    nlog = 0;
    w32(0x5008, 0x756d7772);
    RCommandDispatch(&G, 0x6000, 0x5000, 77, cb, cb, cb, cb, cb);
    CHECK(r16(0x6000 + 0xffa6) == 1 && nlog == 2 && log_[0] == 77 && log_[1] == 0);
    nlog = 0;
    w32(0x5008, 0x19e0);
    w16(0x6000 + 0xffa6, 0);
    RCommandDispatch(&G, 0x6000, 0x5000, 77, cb, cb, cb, cb, cb);
    CHECK(nlog == 1 && r16(0x6000 + 0xffa6) == 0);
    nlog = 0;
    w32(0x5008, 0x1234);
    RCommandDispatch(&G, 0x6000, 0x5000, 77, cb, cb, cb, cb, cb);
    CHECK(nlog == 0);
    /* glyph boxes */
    memset(M, 0, sizeof M);
    w32(0x700, 0x800); /* gAddr -> table object */
    w16(0x1000 + 0x40, 1);
    w32(0x800 + 0x104 + 4, 0x900); /* t = word at 0x908 */
    w32(0x908, 0xa00);
    w32(0xa00 + 4 + 4, 0x20); /* entry 1 offset: the first entry's index is the count short itself */
    M[0xa20] = 0x01;
    M[0xa21] = 0x02; /* 0x0102 swapped = 0x0201 */
    M[0xa22] = 0x00;
    M[0xa23] = 0x05;
    w16(0x1000 + 0xde, 1);
    w32(0x1000 + 200, 0x1500);
    w16(0x1000 + 0xe4 - 4, 10);
    w16(0x1000 + 0xe4 - 2, 20);
    w16(0x1000 + 0xe4, 0);
    RGlyphBoxes(&G, 0x1000, 0x700);
    CHECK(r16(0x1500) == 10 && r16(0x1502) == 20 && r16(0x1504) == 0x0102 + 10 && r16(0x1506) == 0x0005 + 20);
    /* equal range: values at pointed words */
    memset(M, 0, sizeof M);
    uint32_t vals[] = {1, 3, 3, 3, 7};
    for (int i = 0; i < 5; i++) {
        w32(0x400 + i * 4, vals[i]);
        w32(0x300 + i * 4, 0x400 + i * 4);
    }
    w32(0x500, 3);
    w32(0x504, 0x500);
    RRange116 r = REqualRange(&G, 0x300, 0x300 + 20, 0x504, cb2, cb2);
    CHECK(r.lo == 0x300 + 8 + 1 &&
          r.hi == 0x300 + 20 + 1); /* mid = third pointer; the partition callbacks return their second argument + 1 */
    w32(0x500, 100);
    r = REqualRange(&G, 0x300, 0x300 + 20, 0x504, cb2, cb2);
    CHECK(r.lo == 0x300 + 20 && r.hi == r.lo);
    w32(0x500, 0);
    r = REqualRange(&G, 0x300, 0x300 + 20, 0x504, cb2, cb2);
    CHECK(r.lo == 0x300 && r.hi == 0x300);
    /* less by short */
    CHECK(RLessByShort(&G, 4, 0, 0, cb2, ind) == 0);
    CHECK(RLessByShort(&G, 4, 0, 8, cb2, ind) == 1);
    CHECK(RLessByShort(&G, 4, 8, 0, cb2, ind) == 0);
    /* even pm: direct(a) = b+1 = 1, call(pm, b) = 1 -> equal */
    CHECK(RLessByShort(&G, 4, 8, 12, cb2, ind) == 0);
    memset(M, 0, sizeof M);
    w32(0x20, 0x40);
    w32(0x24, 0x44); /* word a, word b */
    w32(5 + 0x40 - 1, 7);
    w32(5 + 0x44 - 1, 9); /* pm = 5 (odd) */
    CHECK(RLessByShort(&G, 5, 0x20, 0x24, cb2, ind) == 1);
    printf(fails ? "FAILED %d\n" : "OK\n", fails);
    return fails != 0;
}
