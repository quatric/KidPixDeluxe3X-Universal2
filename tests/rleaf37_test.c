#include "../src/Engine/RLeaf37.h"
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
static int dn, rl;
static void ds(uint8_t *i)
{
    (void)i;
    dn++;
}
static void rf(uint8_t *b)
{
    (void)b;
    rl++;
}
static int er[4], ne, dall;
static void *nx(void *n)
{
    return (uint8_t *)n + 1;
}
static void ef(RTreeHdr *t, void *n)
{
    (void)t;
    er[ne++] = (int)(intptr_t)n;
}
static void da(RTreeHdr *t, void *r)
{
    (void)t;
    (void)r;
    dall++;
}
static int nleft;
static char nxt(uint8_t **f, uint8_t **l)
{
    (void)f;
    (void)l;
    return nleft-- > 0;
}
static int copied;
static void co(uint8_t *d, const uint8_t *s)
{
    (void)d;
    copied += s[0];
}
static int mypid = 100;
static int gp(void)
{
    return mypid;
}
static int an, cn;
static void af(uint8_t *a, int f)
{
    (void)a;
    an += f;
}
static int bf(void)
{
    return 3;
}
static void cf(uint32_t h)
{
    cn += (int)h;
}
static int pre, rel;
static void pf(RLNode **c, RLNode **f, const void *t)
{
    (void)c;
    (void)f;
    (void)t;
    pre++;
}
static void rlf(RLNode *n)
{
    (void)n;
    rel++;
}
static void *al(size_t n)
{
    static uint8_t b[64];
    (void)n;
    return b;
}
static int ci;
static void ct(void *o, uint32_t a, uint32_t b)
{
    (void)o;
    ci = (int)(a + b);
}
static short in(void *o, uint32_t c)
{
    (void)o;
    return (short)c;
}
static int ds2;
static void dsf(void *o)
{
    (void)o;
    ds2++;
}
int main(void)
{
    uint8_t buf[48];
    RVecSE2 v = {buf, buf + 36};
    RDestroyItemsFree(&v, 0xc, ds, rf);
    CHECK(dn == 3 && rl == 1);
    RVecSE2 e = {NULL, NULL};
    RDestroyItemsFree(&e, 0xc, ds, rf);
    CHECK(rl == 1);
    RTreeHdr t = {{0}, (void *)100, (void *)50, (void *)10, (void *)90, 5};
    RTreeEraseRangeReset(&t, (void *)10, (void *)100, nx, ef, da);
    CHECK(dall == 1 && t.leftmost == (void *)100 && t.root == NULL && t.rightmost == (void *)100 && t.count == 0 &&
          ne == 0);
    t.leftmost = (void *)10;
    RTreeEraseRangeReset(&t, (void *)10, (void *)12, nx, ef, da);
    CHECK(ne == 2 && er[0] == 10 && er[1] == 11);
    uint8_t s[16] = {1, 2}, d[16];
    nleft = 2;
    CHECK(RCopyRangeBy(s, s + 8, d, 4, nxt, co) == d + 8 && copied == 1 + 0);
    CHECK(RIsOtherPid(0, gp) == 0 && RIsOtherPid(-1, gp) == 0 && RIsOtherPid(100, gp) == 0 && RIsOtherPid(7, gp) == 1);
    uint8_t o[0x100] = {0};
    uint32_t h = 5;
    memcpy(o + 0xa4, &h, 4);
    RShowHook(o, 1, 0xa4, af, bf, cf);
    CHECK(an == 1 && cn == 5);
    RShowHook(o, 0, 0xa4, af, bf, cf);
    CHECK(cn == 5);
    RLNode hd, n1, n2;
    hd.next = &n1;
    n1.next = &n2;
    n2.next = &hd;
    RCircularListClear(&hd, pf, NULL, rlf);
    CHECK(pre == 1 && rel == 2 && hd.next == &hd && hd.prev == &hd);
    CHECK(RCreateInit(8, 1, 2, 0, al, ct, in, dsf) != NULL && ci == 3 && ds2 == 0);
    CHECK(RCreateInit(8, 1, 2, 1, al, ct, in, dsf) == NULL && ds2 == 1);
    if (!fails) printf("rleaf37 ok\n");
    return fails != 0;
}
