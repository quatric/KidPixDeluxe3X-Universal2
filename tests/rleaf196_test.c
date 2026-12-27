#include "../src/Engine/RLeaf196.h"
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
static uint32_t slotLog[8], nsl, slotRet[8], v18n;
static uint32_t vc(uint32_t s, uint32_t sl, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    slotLog[nsl++] = sl;
    if (sl == 0x18) return v18n-- > 0 ? 1 : 0;
    return slotRet[sl & 7];
}
static uint32_t chkN = 99;
static uint32_t chkf(A8)
{
    chkN--;
    return chkN == 0 ? 1 : 0;
}
static uint32_t cbr = 7, cbn;
static uint32_t cbf(A8)
{
    cbn++;
    return cbr;
}
static uint32_t wcalls, wstop = 3, adv[2];
static uint32_t wf(A8)
{
    return ++wcalls == wstop;
}
static uint32_t advf(A8)
{
    adv[0] = b;
    adv[1] = c;
    return 0;
}
static uint32_t hookN;
static uint32_t hkf(A8)
{
    hookN++;
    return 0;
}

int main(void)
{
    uint32_t p = 0x100, ev = 0x200, out = 0x300;
    w16(p + 0x26, 1);
    slotRet[0] = 5;
    CHECK(RDispatchEventKind(&G, p, ev, out, 0x400, vc, chkf, cbf) == 5 && slotLog[0] == 0x28);
    w16(p + 0x26, 0);
    w32(ev, 0);
    CHECK(RDispatchEventKind(&G, p, ev, out, 0x400, vc, chkf, cbf) == 0 && r16(out) == 1);
    w32(ev, 2);
    nsl = 0;
    slotRet[0] = 9;
    CHECK(RDispatchEventKind(&G, p, ev, out, 0x400, vc, chkf, cbf) == 9 && slotLog[0] == 0x20);
    w32(ev, 9);
    CHECK(RDispatchEventKind(&G, p, ev, out, 0x400, vc, chkf, cbf) == 1);
    w32(ev, 3);
    w16(ev + 8, 0);
    w16(p + 0x24, 0);
    w16(out, 5);
    CHECK(RDispatchEventKind(&G, p, ev, out, 0x400, vc, chkf, cbf) == 0 && r16(out) == 0);
    w16(p + 0x24, 1);
    w16(out, 5);
    RDispatchEventKind(&G, p, ev, out, 0x400, vc, chkf, cbf);
    CHECK(r16(out) == 5);
    /* list: one item with id 7, flag set, slot 0x14 value 33 */
    w16(ev + 8, 7);
    w32(p + 0x10, 0x500);
    w32(0x500, p + 0x10);
    w32(0x508, 0x600);
    w16(0x600, 7);
    w16(0x600 + 0x16, 1);
    w16(0x600 + 0x14, 33);
    w32(0x400, 0x9999);
    chkN = 2;
    v18n = 5;
    nsl = 0;
    CHECK(RDispatchEventKind(&G, p, ev, out, 0x400, vc, chkf, cbf) == 1 && nsl == 1);
    chkN = 99;
    v18n = 0;
    nsl = 0;
    CHECK(RDispatchEventKind(&G, p, ev, out, 0x400, vc, chkf, cbf) == 0);
    w16(0x600 + 0x16, 0);
    w32(p + 0x20, 1);
    CHECK(RDispatchEventKind(&G, p, ev, out, 0x400, vc, chkf, cbf) == 7 && cbn == 1 && r16(out) == 0);
    w16(ev + 8, 8);
    w16(out, 3);
    cbn = 0;
    w32(p + 0x20, 0);
    CHECK(RDispatchEventKind(&G, p, ev, out, 0x400, vc, chkf, cbf) == 0 && r16(out) == 0 && cbn == 0);
    /* pump */
    w32(0x700 + 100, 1);
    w32(0x700 + 0x108, 0x800);
    w32(0x800, 0x900);
    w32(0x804, 100);
    M[0x700 + 0xd9] = 1;
    w32(0x700 + 0x170, 64);
    w32(0x700 + 0x80, 4);
    w32(0x700 + 0x84, 44100);
    double zero = 0;
    memcpy(M + 0x700 + 0x24, &zero, 8);
    RPumpSamples(&G, 0x700, 5, 0xa00, hkf, wf, advf);
    double tot;
    memcpy(&tot, M + 0x700 + 0x24, 8);
    CHECK(wcalls == 3 && tot == 32.0 && hookN == 1 && adv[0] == 64 && r32(0x700 + 0x10c) == 0x800 &&
          r32(0x700 + 0x110) == 0x900 && r32(0xa00 + 0x10) == 16 && r32(0xa00 + 4) == 44100);
    wcalls = 0;
    wstop = 99;
    M[0x700 + 0xd9] = 0;
    RPumpSamples(&G, 0x700, 5, 0xa00, hkf, wf, advf);
    CHECK(wcalls == 0);
    return fails != 0 ? 1 : (printf("rleaf196 OK\n"), 0);
}
