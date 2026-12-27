#include "../src/Engine/RLeaf30.h"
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
static uint32_t r32(const uint8_t *o, int off)
{
    uint32_t v;
    memcpy(&v, o + off, 4);
    return v;
}
static void w32(uint8_t *o, int off, uint32_t v)
{
    memcpy(o + off, &v, 4);
}
static void w16(uint8_t *o, int off, int16_t v)
{
    memcpy(o + off, &v, 2);
}
static char yes(const uint8_t *a)
{
    (void)a;
    return 1;
}
static char no(const uint8_t *a)
{
    (void)a;
    return 0;
}
static void *got[3];
static void rng(void **v, void *b, void *e)
{
    got[0] = v;
    got[1] = b;
    got[2] = e;
}
static int gr, cn;
static void grow(RVecNC *v, const uint8_t *i)
{
    (void)v;
    (void)i;
    gr++;
}
static void con(RVecNC *v, uint8_t *a, const uint8_t *i)
{
    (void)v;
    (void)a;
    cn += i[0];
}
static uint32_t rel;
static void rl(uint8_t *o, uint32_t h)
{
    (void)o;
    rel = h;
}
static int en;
static void ef(void *ctx, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    en += (int)((uintptr_t)ctx + a + b + c + d + e);
}
static int fo, so;
static void f1(uint8_t *o)
{
    (void)o;
    fo++;
}
static void f2(uint8_t *o)
{
    (void)o;
    so++;
}
static void h1(void) {}
static unsigned char tc(void)
{
    return 1;
}
static unsigned char fc(void)
{
    return 0;
}
static int cl;
static void cf(void)
{
    cl++;
}
static int cl2;
static void cf2(void)
{
    cl2++;
}
static int bs, af;
static void bse(void *o, int v)
{
    (void)o;
    bs += v;
}
static void aft(void)
{
    af++;
}
static int on;
static void se(uint8_t *o, int v)
{
    (void)o;
    on = v;
}
static short cbf(int a, int b, int c, uint32_t arg)
{
    (void)a;
    (void)b;
    (void)c;
    return (short)arg;
}
static int fb;
static void fbk(uint8_t *o)
{
    (void)o;
    fb++;
}
static uint32_t qv;
static uint32_t qy(uint8_t *o, uint32_t s)
{
    (void)o;
    qv = s;
    return 5;
}
static int ac;
static short ay(uint8_t *o, int f, uint32_t first)
{
    (void)o;
    ac += f + (int)first;
    return (short)(f ? 0 : 4);
}
int main(void)
{
    uint8_t o[0x300] = {0};
    CHECK(RAllChecksPass(o, yes, no) == 0);
    o[0x218] = 1;
    CHECK(RAllChecksPass(o, yes, no) == 1 && RAllChecksPass(o, yes, yes) == 0 && RAllChecksPass(o, no, no) == 0);
    int a, b;
    void *vec[2] = {&a, &b};
    RCallWithRange(vec, rng);
    CHECK(got[0] == vec && got[1] == &a && got[2] == &b);
    uint8_t buf[0x40], it[0x18] = {4};
    RVecNC v = {buf, buf, buf + 0x18};
    RPushBackNoCheck(&v, 0x18, it, grow, con);
    CHECK(v.end == buf + 0x18 && cn == 4);
    RPushBackNoCheck(&v, 0x18, it, grow, con);
    CHECK(gr == 1);
    o[0x18] = 1;
    w32(o, 0x14, 9);
    RReleaseOwnedHandle(o, rl);
    CHECK(rel == 9 && r32(o, 0x14) == 0);
    rel = 0;
    RReleaseOwnedHandle(o, rl);
    CHECK(rel == 0);
    RCallEntry ents[2] = {{ef, (void *)1}, {ef, (void *)2}};
    CHECK(RRunCallEntries(ents, ents + 2, 1, 1, 1, 1, 1) == 0 && en == (1 + 5) + (2 + 5));
    memset(o, 0, sizeof o);
    w32(o, 0x60, 0xff);
    RTeardownClearBit(o, f1, f2);
    CHECK(fo == 1 && so == 1 && r32(o, 0x60) == 0xfd);
    w32(o, 0x5c, 0xffffffff);
    RTeardownClearBit(o, f1, f2);
    CHECK(fo == 1);
    void (*slot)(void) = NULL;
    CHECK(RSetDefaultHandler(&slot, h1) == 1 && slot == h1);
    void (*s2)(void) = cf;
    RSetDefaultHandler(&s2, h1);
    CHECK(s2 == cf);
    CHECK(RNotCall(tc) == 0 && RNotCall(fc) == 1);
    CHECK(RCallIfZero(0, cf) == 0 && cl == 1);
    RCallIfZero(1, cf);
    CHECK(cl == 1);
    RChooseCall(1, cf, cf2);
    CHECK(cl == 2 && cl2 == 0);
    RChooseCall(2, cf, cf2);
    CHECK(cl2 == 1);
    RBaseThenIf(o, 0, bse, aft);
    CHECK(af == 0);
    RBaseThenIf(o, 3, bse, aft);
    CHECK(af == 1 && bs == 3);
    o[0x124] = 1;
    RSetModeWord(o, 1, se);
    CHECK(on == 1 && r32(o, 0x14c) == 1);
    RSetModeWord(o, 2, se);
    CHECK(r32(o, 0x14c) == 2);
    RSetModeWord(o, 0, se);
    CHECK(on == 0 && r32(o, 0x128) == 0 && r32(o, 0x14c) == 2);
    RSetModeWord(o, 5, se);
    CHECK(r32(o, 0x14c) == 2);
    memset(o, 0, sizeof o);
    w16(o, 0x62 + 4, 30);
    w16(o, 0x60 + 4, 12);
    CHECK(RPairWidth(o, 2) == 18);
    w32(o, 0x18, 33);
    CHECK(RPrepThenWord(o, f1) == 33);
    RCheckCallbackFlag(o, NULL, 1, fbk);
    CHECK(o[0x119] == 0 && o[0x118] == 1 && fb == 1);
    o[0x118] = 0;
    RCheckCallbackFlag(o, cbf, 1, fbk);
    CHECK(o[0x119] == 1 && o[0x118] == 0 && fb == 1);
    RCheckCallbackFlag(o, cbf, 0, fbk);
    CHECK(o[0x119] == 0 && fb == 2);
    int cc = 0;
    (void)cc;
    RCallThenTail(o, (void (*)(void *))f1, cf);
    CHECK(cl == 3);
    memset(o, 0, sizeof o);
    RToggleShortState(o, 0, 0x00010002, qy, ay, cf);
    CHECK(qv == 0x00020001 && ac == 0);
    RToggleShortState(o, 1, 0, qy, ay, cf);
    CHECK(ac == 6 && cl == 4);
    w16(o, 0x22, 3);
    RToggleShortState(o, 1, 0, qy, ay, cf);
    CHECK(ac == 6);
    RToggleShortState(o, 0, 0, qy, ay, cf);
    CHECK(ac == 6 + 5 && o[0x22] == 4);
    if (!fails) printf("rleaf30 ok\n");
    return fails != 0;
}
