#include "../src/Engine/RLeaf151.h"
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
static uint8_t M[0x5000];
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
static uint32_t copyf(A8)
{
    w32(a, r32(b));
    return 0;
}
static uint32_t dropf(A8)
{
    return 0;
}
static uint32_t lessf(A8)
{
    return r32(a) < r32(b);
}
/* list a: head 0x100 -> 0x110 (1) -> 0x120 (5) -> head; list b: head 0x200 -> 0x210 (2) -> 0x220 (3) -> 0x230 (9) ->
 * head; the merge moves nodes by relinking a's next pointers */
static uint32_t order[16], no;
static uint32_t movef(A8)
{
    order[no++] = b;
    return 0;
}
static uint64_t lowerf(uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    return c != 8 ? (uint64_t)0x500 | ((uint64_t)0x500 << 32) : (uint64_t)0x600 | ((uint64_t)0x608 << 32);
}
static uint32_t nal;
static uint32_t allocf(A8)
{
    return nal ? 0x3000 : 0;
}
static uint32_t insHint, insNode;
static uint32_t insf(A8)
{
    insHint = b;
    insNode = r32(c);
    return 0;
}

int main(void)
{
    w32(0x100, 0x110);
    w32(0x110, 0x120);
    w32(0x120, 0x100);
    w32(0x118, 1);
    w32(0x128, 5);
    w32(0x200, 0x210);
    w32(0x210, 0x220);
    w32(0x220, 0x230);
    w32(0x230, 0x200);
    w32(0x218, 2);
    w32(0x228, 3);
    w32(0x238, 9);
    RMergeSortedLists(&G, 0x100, 0x200, 0x800, copyf, dropf, lessf, movef);
    /* a=1 vs b=2: no; a=5 vs b=2: move 0x210; a=5 vs b=3: move 0x220 (next saved), a=5 vs 9: no; a ends: remaining b
     * 0x230 moved to head */
    CHECK(no == 3 && order[0] == 0x210 && order[1] == 0x220 && order[2] == 0x230);
    no = 0;
    RMergeSortedLists(&G, 0x100, 0x100, 0x800, copyf, dropf, lessf, movef);
    CHECK(no == 0);
    /* find or create */
    w32(0x300, 0xaabbccdd);
    w16(0x304, 0x11);
    memcpy(M + 0x306, "abcdef", 6);
    w32(0x400, 0x500);
    w32(0x404, 0x504);
    nal = 1;
    CHECK(RFindOrCreateNode(&G, 0x77, 0x300, 0x400, 0x800, lowerf, allocf, insf) == 0x3000);
    CHECK(r32(0x3000) == 0xaabbccdd && r32(0x3004) == 0xaabbccdd && r16(0x3008) == 0x11 &&
          memcmp(M + 0x300a, "abcdef", 6) == 0 && r32(0x3010) == 0x77 && r32(0x3014) == 0 && insHint == 0x500 &&
          insNode == 0x3000);
    nal = 0;
    insNode = 0;
    CHECK(RFindOrCreateNode(&G, 0x77, 0x300, 0x400, 0x800, lowerf, allocf, insf) == 0 && insNode == 0);
    w32(0x300, 8);
    w32(0x600, 0x4242);
    CHECK(RFindOrCreateNode(&G, 0x77, 0x300, 0x400, 0x800, lowerf, allocf, insf) == 0x4242);
    if (!fails) printf("rleaf151 OK\n");
    return fails != 0;
}
