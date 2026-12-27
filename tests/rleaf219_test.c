#include "../src/Engine/RLeaf219.h"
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
static uint32_t lastSub, lastFn, ok, freed, nAlloc, nextAlloc = 0x1800, slotAddr = 0x1f00, nSlot, runs, flagsAt;
static uint32_t vcall(A8)
{
    lastSub = a;
    lastFn = b;
    return 77;
}
static uint32_t alloc_(A8)
{
    nAlloc++;
    return nextAlloc;
}
static uint32_t fsurl(A8)
{
    return ok;
}
static uint32_t slot(A8)
{
    nSlot++;
    return slotAddr;
}
static uint32_t rel(A8)
{
    freed = a;
    return 0;
}
static uint32_t maxsz(A8)
{
    return a == 1 ? 0 : 10;
}
static uint32_t fsstr(A8)
{
    return ok;
}
static char lg[200];
static uint32_t stopR(A8)
{
    strcat(lg, "stop,");
    return 0;
}
static uint32_t startR(A8)
{
    strcat(lg, "start,");
    return 0;
}
static uint32_t recTo(A8)
{
    strcat(lg, c == 2 ? "rec2," : "rec?,");
    w32(flagsAt, r32(flagsAt) | 1);
    return 0;
}
static uint32_t spin(A8)
{
    strcat(lg, "spin,");
    if (++runs == 3) w32(flagsAt, (r32(flagsAt) & ~3u) | 2);
    return 0;
}
static uint32_t dur(A8)
{
    w32(a, 1234);
    strcat(lg, "dur,");
    return 0;
}
static uint32_t deleg(A8)
{
    strcat(lg, "deleg,");
    return 0;
}
int main(void)
{
    /* vtable at 0x100 -> word at 0x100 - 12 = 0x40; sub = (0x40 - 0xd) + base + 0x20 */
    w32(0x200, 0x100);
    w32(0x100 - 12, 0x40);
    uint32_t sub = (0x40 - 0xd) + 0x300 + 0x20;
    w32(sub, 0x500);
    w32(0x500 + 0x94, 0x9999);
    CHECK(RPlayerVirtualQuery(&G, 0x200, 0x300, vcall) == 77 && lastSub == sub && lastFn == 0x9999);
    ok = 1;
    w32(slotAddr, 0);
    RStoreUrlPath(&G, 0x400, 0x410, alloc_, fsurl, slot, rel);
    CHECK(r32(slotAddr) == 0x1800 && freed == 0);
    ok = 0;
    w32(slotAddr, 0);
    nSlot = 0;
    RStoreUrlPath(&G, 0x400, 0x410, alloc_, fsurl, slot, rel);
    CHECK(r32(slotAddr) == 0 && freed == 0x1800 && nSlot == 0);
    ok = 1;
    nAlloc = 0;
    RStoreStringPath(&G, 0x400, 0, maxsz, alloc_, fsstr, slot, rel);
    RStoreStringPath(&G, 0x400, 1, maxsz, alloc_, fsstr, slot, rel);
    CHECK(nAlloc == 0);
    RStoreStringPath(&G, 0x400, 5, maxsz, alloc_, fsstr, slot, rel);
    CHECK(nAlloc == 1 && r32(slotAddr) == 0x1800);
    ok = 0;
    freed = 0;
    w32(slotAddr, 0);
    RStoreStringPath(&G, 0x400, 5, maxsz, alloc_, fsstr, slot, rel);
    CHECK(freed == 0x1800 && r32(slotAddr) == 0);
    flagsAt = 0x600;
    w32(flagsAt, 8 | 0x10);
    RCaptureStopOps ops = {stopR, startR, recTo, spin, dur, deleg};
    CHECK(RCaptureStop(&G, flagsAt, 1, 2, 0x700, &ops) == 0x700);
    CHECK(!strcmp(lg, "stop,rec2,spin,spin,spin,start,dur,deleg,"));
    CHECK(r32(0x700) == 1234 && r32(flagsAt) == (2 | 0x10));
    return fails != 0 ? 1 : (printf("rleaf219 OK\n"), 0);
}
