#include "../src/Engine/RLeaf22.h"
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
static int cn;
static int fc(void)
{
    cn++;
    return 7;
}
static int nf;
static uint32_t seen[4];
static void fn(uint32_t h, int a, int b)
{
    seen[nf++] = h + (uint32_t)a * 100 + (uint32_t)b * 1000;
}
static uint32_t qw;
static void qt(uint32_t w)
{
    qw = w;
}
static int bse(void)
{
    return 55;
}
static uint32_t bse32(void)
{
    return 66;
}
static int nn;
static void nt(void *c, int a, int b)
{
    (void)c;
    nn = a + b;
}
static int acts;
static void *gt(void)
{
    return (void *)1;
}
static short ck(void *o)
{
    (void)o;
    return 1;
}
static void ac(void *o)
{
    (void)o;
    acts++;
}
static int ev, lv;
static void en(void)
{
    ev++;
}
static void lve(void)
{
    lv++;
}
static uint32_t sv;
static void st(uint32_t c, int16_t v)
{
    (void)c;
    sv = (uint32_t)v;
}
static short gv(uint32_t c)
{
    (void)c;
    return 9;
}
static short cnt0(void *s, int32_t *n)
{
    (void)s;
    *n = 5;
    return 0;
}
static short cnt1(void *s, int32_t *n)
{
    (void)s;
    (void)n;
    return 3;
}
static int32_t gm(uint32_t c)
{
    (void)c;
    return 10;
}
static int32_t mx, val = 1;
static void sm(uint32_t c, int32_t v)
{
    (void)c;
    mx = v;
}
static void sval(uint32_t c, int32_t v)
{
    (void)c;
    val = v;
}
static RRect16 rr;
static int rect, emp;
static void rg(RRect16 r)
{
    rr = r;
    rect++;
}
static void eg(void)
{
    emp++;
}
int main(void)
{
    uint8_t o[0x100] = {0};
    CHECK(RGuardedHandleCall(0, fc) == -50 && cn == 0 && RGuardedHandleCall(3, fc) == 7 && cn == 1);
    uint32_t h = 4;
    memcpy(o + 0x4c, &h, 4);
    h = 6;
    memcpy(o + 0x54, &h, 4);
    RFnOnThreeHandles(o, fn);
    CHECK(nf == 2 && seen[0] == 1104 && seen[1] == 1106);
    h = 99;
    memcpy(o + 0x10, &h, 4);
    CHECK(RCloseEvent(o, 1, bse, qt) == 55 && qw == 0);
    CHECK(RCloseEvent(o, 0x636c6f73, bse, qt) == 0 && qw == 99 && o[0x38] == 3);
    CHECK(RDialogResultEvent(o, 0x6f6b2020, qt) == 0 && o[0x38] == 1);
    CHECK(RDialogResultEvent(o, 0x6e6f7421, qt) == 0 && o[0x38] == 2);
    CHECK(RDialogResultEvent(o, 5, qt) == -10898);
    CHECK(RBaseThenNotifyChild(&nn, bse32, nt) == 66 && nn == -5);
    CHECK(RCheckedAct(gt, ck, ac) == 0 && acts == 1);
    h = 3;
    memcpy(o + 0x44, &h, 4);
    RSetControlValueCached(o, 8, en, lve, st, gv);
    CHECK(sv == 8 && ev == 1 && lv == 1);
    int32_t c;
    memcpy(&c, o + 0x50, 4);
    CHECK(c == 9);
    RSetControlValueCached(o, 9, en, lve, st, gv);
    CHECK(ev == 1);
    CHECK(RAddToMaximum(o, 0, cnt0, gm, sm) == 0 && mx == 15);
    mx = 0;
    CHECK(RAddToMaximum(o, 0, cnt1, gm, sm) == 3 && mx == 0);
    CHECK(RResetMaximum(o, 0, cnt0, sm, sval) == 0 && mx == 5 && val == 0);
    memcpy(&c, o + 0x50, 4);
    CHECK(c == 0);
    int16_t s[4] = {100, 200, 300, 400};
    memcpy(o + 0x14, s, 8);
    for (int off = 0x58; off <= 0x78; off += 4) {
        uint32_t one = 1;
        memcpy(o + off, &one, 4);
    }
    CHECK(RPartRegion(o, 0x23, bse32, rg, eg) == 0 && rect == 1 && rr.top == 130 && rr.left == 257 &&
          rr.bottom == 251 && rr.right == 345);
    CHECK(RPartRegion(o, 5, bse32, rg, eg) == 66);
    memset(o + 0x64, 0, 4);
    CHECK(RPartRegion(o, 0x23, bse32, rg, eg) == 66);
    uint32_t one = 1;
    memcpy(o + 0x64, &one, 4);
    s[0] = 400;
    memcpy(o + 0x14, s, 8);
    RPartRegion(o, 0x23, bse32, rg, eg);
    CHECK(emp == 1);
    if (!fails) printf("rleaf22 ok\n");
    return fails != 0;
}
