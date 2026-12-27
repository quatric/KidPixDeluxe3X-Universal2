#include "../src/Engine/RLeaf152.h"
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
static uint32_t allocf(A8)
{
    return 0x2000;
}
static uint32_t regd[2], nreg;
static uint32_t regf(A8)
{
    regd[0] = a;
    regd[1] = r32(b);
    nreg++;
    return 0;
}
static uint32_t calls[4][3], nc, objCountAtCall, objVtAtCall;
static uint32_t vc(uint32_t self, uint32_t slot, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    calls[nc][0] = self;
    calls[nc][1] = slot;
    calls[nc][2] = a;
    nc++;
    if (slot == 0x10) {
        objCountAtCall = r32(0x2004);
        objVtAtCall = r32(0x2000);
    }
    return 0;
}
static uint32_t clean;
static uint32_t cl(A8)
{
    clean = a;
    return 0;
}

int main(void)
{
    w32(0x40, 0); /* current guard slot */
    w32(0x100 + 0xc, 0x300);
    w32(0x300 + 8, 0x500);
    CHECK(RInvokeWithParam(&G, 0x11, 0x100, 0x33, 8, 0xa1, 0xa2, 0x40, 0x800, allocf, regf, vc, cl) == 0x11);
    CHECK(nreg == 1 && regd[0] == 0x800 && regd[1] == 0x2000 && r32(0x40) == 0x800 && r32(0x80c) == 0);
    CHECK(nc == 1 && calls[0][0] == 0x500 && calls[0][1] == 0x10 && calls[0][2] == 0x11 && objCountAtCall == 2 &&
          objVtAtCall == 0xa2 && r32(0x2008) == 0x33);
    CHECK(r32(0x2004) == 1 && clean == 0x800);
    w32(0x2004, 0);
    nc = 0;
    w32(0x2004, 0);
    RInvokeWithParam(&G, 0x11, 0x100, 0x33, 8, 0xa1, 0xa2, 0x40, 0x800, allocf, regf, vc, cl);
    CHECK(nc == 1);
    return fails != 0 ? 1 : (printf("rleaf152 OK\n"), 0);
}
