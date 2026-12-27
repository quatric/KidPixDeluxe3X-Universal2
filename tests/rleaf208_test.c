#include "../src/Engine/RLeaf208.h"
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
/* entry e (0x1000 + 0x40 k) has a record at e + 0x20 */
static uint32_t recf(A8)
{
    return a + 0x20;
}
static uint32_t matchf(A8)
{
    return a == b;
}
static int nDel, nInv, nDes, nA4;
static uint32_t invLo;
static uint32_t delf(A8)
{
    nDel++;
    return 0;
}
static uint32_t erasef(A8)
{
    uint32_t end = r32(a + 4);
    memmove(M + b, M + b + 4, end - b - 4);
    w32(a + 4, end - 4);
    return 0;
}
static uint32_t invf(A8)
{
    nInv++;
    invLo = b;
    return 0;
}
static uint32_t vcf(uint32_t s, uint32_t slot, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    if (slot == 4) nDes++;
    if (slot == 0xa4) nA4++;
    return 0;
}
int main(void)
{
    uint32_t self = 0x2000;
    w32(self + 0x248, 0x2400);
    w32(self + 0x24c, 0x240c);
    for (int k = 0; k < 3; k++) {
        w32(0x2400 + 4 * k, 0x3000 + 0x40 * k);
        w32(0x3000 + 0x40 * k + 0x20 + 0x200, 100 + k);
    }
    w16(self + 0x6a, 2);
    w32(self + 0x254, 0x77);
    w32(self + 0x258 + 8, 30u | (40u << 16));
    w16(self + 0x232, 2);
    w16(self + 0x6f2, 5);
    CHECK(RRemoveEntryByKey(&G, self, 777, recf, matchf, delf, erasef, invf, vcf) == 0 && nDel == 0);
    /* remove key 101 (index 1): result is the key of the next entry (102), selection moves down */
    CHECK(RRemoveEntryByKey(&G, self, 101, recf, matchf, delf, erasef, invf, vcf) == 102);
    CHECK(nDel == 1 && nDes == 1 && nA4 == 1 && nInv == 1 && r16(self + 0x68) == 2 && r32(0x2404) == 0x3080);
    CHECK(invLo == ((30 + 0x14) | ((40 + 0x1e) << 16)));
    CHECK(r16(self + 0x232) == 1 && r16(self + 0x6f2) == 4);
    /* remove the last (key 102): result is the previous entry's key (100); selected entry 1 is gone */
    CHECK(RRemoveEntryByKey(&G, self, 102, recf, matchf, delf, erasef, invf, vcf) == 100);
    CHECK(r16(self + 0x232) == -1 && r16(self + 0x6f2) == -1 && r16(self + 0x68) == 1);
    /* the only entry: result 0 */
    CHECK(RRemoveEntryByKey(&G, self, 100, recf, matchf, delf, erasef, invf, vcf) == 0 && r16(self + 0x68) == 0);
    return fails != 0 ? 1 : (printf("rleaf208 OK\n"), 0);
}
