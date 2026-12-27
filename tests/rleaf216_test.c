#include "../src/Engine/RLeaf216.h"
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
static uint8_t M[0x11000];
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
static int nMove, nSet;
static uint32_t lastPt, lastTl, lastBr, lastItem;
static uint32_t recf(A8)
{
    return a + 0x400;
}
static uint32_t movef(A8)
{
    nMove++;
    lastItem = a;
    lastPt = r32(b);
    return 0;
}
static uint32_t setf(A8)
{
    nSet++;
    lastTl = r32(b);
    lastBr = r32(b + 4);
    return 0;
}
static uint32_t pk(int x, int y)
{
    return (uint16_t)x | ((uint32_t)(uint16_t)y << 16);
}
static uint32_t acceptRet = 1, uRet = 1;
static uint32_t vc2(uint32_t s, uint32_t slot, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    if (slot == 0) return acceptRet;
    if (slot == 0x1c) return 5;
    if (slot == 0x48) return uRet;
    return 0;
}
static uint64_t dur(uint32_t h)
{
    return h == 5 ? 55 : 0;
}
static uint64_t msz(uint32_t h)
{
    return h == 9 ? 99 : 0;
}
int main(void)
{
    uint32_t self = 0x100;
    w32(self + 0x248, 0x200);
    w32(self + 0x24c, 0x20c);
    for (int i = 0; i < 3; i++) {
        uint32_t it = 0x1000 + i * 0x800;
        w32(0x200 + i * 4, it);
        w32(it + 0x98, 0x3000 + i * 0x200);
        w32(it + 0xa0, pk(10, 20));
        w32(it + 0xa4, pk(50, 60));
        w32(it + 0xa8, pk(100, 200));
    }
    /* slots: entries for items 1 (first = 1, count 1): slot at 0x300: (30, 40) */
    w16(0x300, 30);
    w16(0x302, 40);
    RLayoutSlotItems(&G, self, 0x300, 1, 1, 0x500, 0x510, recf, movef, setf);
    /* item 0 and 2 go out of range: records 0xffff/0, rect to the origin; they move by -10,-20 */
    CHECK(r16(0x1000 + 0x400 + 0x20c) == -1 && r16(0x1000 + 0x400 + 0x216) == 0 && r16(0x3000 + 0xca) == -1);
    CHECK(r16(0x1800 + 0x400 + 0x20c) == 0 && r16(0x1800 + 0x400 + 0x216) == 1 && r16(0x3200 + 0xca) == 0x97 &&
          r16(0x3200 + 0xdc) == 0x97);
    CHECK(nMove == 3 && nSet == 3);
    /* item 2 last: out of range -> point (100 - 10, 200 - 20), bounds (0,0)-(40-0... width shifts) */
    CHECK(lastItem == 0x2000 && lastPt == pk(90, 180) && lastTl == 0 && lastBr == pk(50 + 0 - 10, 60 + 0 - 20));
    /* item 1 in range: dx = 30 - 10 = 20, dy = 40 - 20 = 20 */
    nMove = nSet = 0;
    RLayoutSlotItems(&G, self, 0x300, 1, 1, 0x500, 0x510, recf, movef, setf);
    CHECK(nMove == 3);
    /* no change: an item already at its target does not call back */
    w32(0x1000 + 0x800 + 0xa0, pk(30, 40));
    w32(0x1000 + 0x800 + 0xa4, pk(70, 80));
    w32(0x1000 + 0x800 + 0xa8, pk(5, 6));
    w32(0x1000 + 0xa0, 0);
    w32(0x1000 + 0xa4, pk(40, 40));
    w32(0x1000 + 0xa8, pk(1, 1));
    w32(0x2000 + 0xa0, 0);
    w32(0x2000 + 0xa4, pk(40, 40));
    w32(0x2000 + 0xa8, pk(1, 1));
    nMove = nSet = 0;
    RLayoutSlotItems(&G, self, 0x300, 1, 1, 0x500, 0x510, recf, movef, setf);
    CHECK(nMove == 0 && nSet == 0);
    {
        uint32_t o = 0x2800, own = 0x2900;
        acceptRet = 1;
        uRet = 1;
        w32(o + 8, 0x74535741);
        CHECK(RClassifyMediaObject(&G, own, o, 0x2a00, vc2, dur, msz) == 7 && r32(0x2a00) == 55 && r32(0x2a04) == 0);
        uRet = 2;
        CHECK(RClassifyMediaObject(&G, own, o, 0, vc2, dur, msz) == 1);
        acceptRet = 0;
        CHECK(RClassifyMediaObject(&G, own, o, 0, vc2, dur, msz) == 0);
        acceptRet = 1;
        w32(o + 8, 0x74545854);
        w32(o + 0x48, 0x600);
        w16(0x600 + 0xfa48, 0);
        w32(0x600 + 0xfa68, 17);
        w32(0x600 + 0xfa6c, 18);
        uRet = 1;
        CHECK(RClassifyMediaObject(&G, own, o, 0x2a00, vc2, dur, msz) == 2 + 1 && r32(0x2a00) == 17 &&
              r32(0x2a04) == 18);
        w32(o + 0x48, 0);
        CHECK(RClassifyMediaObject(&G, own, o, 0x2a00, vc2, dur, msz) == 0);
        w32(o + 8, 0x744d4f56);
        w32(o + 0x40, 9);
        uRet = 0;
        CHECK(RClassifyMediaObject(&G, own, o, 0x2a00, vc2, dur, msz) == 5 && r32(0x2a00) == 99);
        w32(o + 8, 0x1234);
        CHECK(RClassifyMediaObject(&G, own, o, 0, vc2, dur, msz) == 0 &&
              RClassifyMediaObject(&G, own, 0, 0, vc2, dur, msz) == 0);
    }
    return fails != 0 ? 1 : (printf("rleaf216 OK\n"), 0);
}
