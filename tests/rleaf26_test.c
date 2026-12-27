#include "../src/Engine/RLeaf26.h"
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
static int acts;
static char tst(void *s)
{
    (void)s;
    return 1;
}
static void act(void *s)
{
    (void)s;
    acts++;
}
static int bs, rels;
static void bse(void *o)
{
    (void)o;
    bs++;
}
static void rlp(void *i)
{
    (void)i;
    rels++;
}
static uint32_t setv;
static int setn;
static void sb(uint32_t h, uint8_t v)
{
    setv = h * 100 + v;
    setn++;
}
static int nleft;
static char nx(uint8_t **f, uint8_t **l)
{
    (void)f;
    (void)l;
    return nleft-- > 0;
}
static int copied;
static void cp(uint8_t *d, const uint8_t *s)
{
    (void)d;
    copied += s[0];
}
static int baseR;
static int bse2(void)
{
    return baseR;
}
static int cl(int z, uint32_t t)
{
    (void)z;
    return t == 0x3fd00000 ? 5 : 0;
}
static int ncb, lastCode;
static void cb(void *o, const uint16_t *c, void *a)
{
    (void)o;
    (void)a;
    ncb++;
    lastCode = *c;
}
static int st(void *o)
{
    (void)o;
    return 0;
}
static int stf(void *o)
{
    (void)o;
    return 1;
}
static void stp(void)
{
    ncb += 10;
}
static uint32_t pr[2];
static void cwp(const uint8_t *o, void *p, const uint32_t pair[2])
{
    (void)o;
    (void)p;
    pr[0] = pair[0];
    pr[1] = pair[1];
}
static int16_t parse(const uint8_t *p)
{
    return (int16_t)(p[0] * 10 + p[1]);
}
static int sw, si;
static void swd(uint8_t *a)
{
    (void)a;
    sw++;
}
static void swi(uint8_t *a)
{
    (void)a;
    si++;
}
static int dn;
static int chk(const uint8_t *o, void *p, uint32_t w, int z)
{
    (void)o;
    (void)p;
    (void)w;
    return z;
}
static void dd(void *p, uint32_t a, uint32_t b)
{
    (void)p;
    dn = (int)(a * 10 + b);
}
int main(void)
{
    uint8_t o[0x200] = {0};
    uint32_t w = 3;
    memcpy(o + 0x18, &w, 4);
    CHECK(RSubTestAct(o, o, tst, act) == 1 && acts == 1);
    memset(o + 0x18, 0, 4);
    CHECK(RSubTestAct(o, o, tst, act) == 0);
    int q;
    void *slot = &q;
    RBaseThenReleaseSlot(o, &slot, bse, rlp);
    CHECK(bs == 1 && rels == 1 && slot == NULL);
    RBaseThenReleaseSlot(o, &slot, bse, rlp);
    CHECK(rels == 1);
    uint32_t h = 4;
    memcpy(o + 0x1c, &h, 4);
    RSetByteIfChanged(o, 7, sb);
    CHECK(setv == 407 && o[0xfb] == 7);
    RSetByteIfChanged(o, 7, sb);
    CHECK(setn == 1);
    uint32_t m = 2;
    memcpy(o + 0x10, &m, 4);
    CHECK(RModeToState(o) == 3);
    m = 0;
    memcpy(o + 0x10, &m, 4);
    CHECK(RModeToState(o) == 1);
    m = 5;
    memcpy(o + 0x10, &m, 4);
    CHECK(RModeToState(o) == 0);
    uint8_t src[0x24] = {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2}, dst[0x30];
    nleft = 2;
    CHECK(RCopyItems12(src, src + 0x18, dst, nx, cp) == dst + 0x18 && copied == 1 + 2);
    baseR = 7;
    CHECK(RRetryResult(bse2, cl) == 7);
    baseR = 0;
    CHECK(RRetryResult(bse2, cl) == 5);
    baseR = -0x2692;
    CHECK(RRetryResult(bse2, cl) == 5);
    RCallbackSlot s = {0};
    uint32_t err = 33;
    CHECK(RStartWithCallback(&s, o, cb, o, st, &err) == 0 && ncb == 1 && lastCode == 4 && s.active == 1);
    err = 33;
    CHECK(RStartWithCallback(&s, o, cb, o, stf, &err) == 33 && s.active == 0);
    ncb = 0;
    s.done = 5;
    RFinishWithCallback(&s, o, stp);
    CHECK(ncb == 11 && lastCode == 3 && s.done == 0 && s.active == 1);
    uint32_t a = 1, b = 2;
    memcpy(o + 0x5c, &a, 4);
    memcpy(o + 0x60, &b, 4);
    RCallWithWordPair(o, o, cwp);
    CHECK(pr[0] == 1 && pr[1] == 2);
    int pos;
    CHECK(RParseUntilBackslash("AB\\CD", 5, &pos, parse) == 2 * 10 + 'A' && pos == 2);
    CHECK(RParseUntilBackslash("AB", 2, &pos, parse) == 2 * 10 + 'A' && pos == 2);
    uint8_t rec[0x40] = {0x12, 0x34, 0x56, 0x78};
    rec[0xe] = 0;
    rec[0xf] = 2;
    RByteSwapRecord(rec, swd, swi);
    CHECK(rec[0] == 0x78 && rec[3] == 0x12 && sw == 1 && si == 2 && rec[0xe] == 2);
    RPendNode n2 = {NULL, 0, 6}, n1 = {&n2, 1, 6};
    CHECK(RClaimPending(&n1, 6, 9) == &n2.key && n2.state == 9 && n1.state == 1 && RClaimPending(&n1, 6, 3) == NULL);
    uint32_t aa = 4, bb = 5;
    memcpy(o + 0x18, &aa, 4);
    memcpy(o + 0x14, &bb, 4);
    RCheckThenDone(o, o, chk, dd);
    CHECK(dn == 45);
    if (!fails) printf("rleaf26 ok\n");
    return fails != 0;
}
