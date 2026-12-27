#include "../src/Engine/RLeaf16.h"
#include <stdio.h>
#include <string.h>
static int fails, nb, nrel, nalert, nact, nlook, ninit;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
static char lastPath[200];
static int ld(uint32_t f, const char *p, intptr_t a)
{
    strncpy(lastPath, p, 199);
    return (int)(f == 0x802020 ? a + 0x10000 : 0);
}
static void bs(void)
{
    nb++;
}
static void rl(uint8_t *at, uint32_t arg)
{
    (void)at;
    (void)arg;
    nrel++;
}
static void al(const char *m, int k, int f, int a, int b, int c)
{
    (void)m;
    (void)k;
    (void)f;
    (void)a;
    (void)b;
    (void)c;
    nalert++;
}
static void ac(uint8_t *o, uint8_t *at, int a, int b)
{
    (void)o;
    (void)at;
    (void)a;
    (void)b;
    nact++;
}
static void rl2(void *o, void *a)
{
    (void)o;
    (void)a;
    nrel++;
}
static void cb(uint8_t *d, const uint8_t *s)
{
    (void)d;
    (void)s;
    nb++;
}
static int lk(uint8_t *at, int key, int flag)
{
    (void)at;
    (void)flag;
    nlook++;
    return key;
}
static char ts(uint8_t *at)
{
    (void)at;
    return 1;
}
static void ac2(uint8_t *a, uint8_t *b)
{
    (void)a;
    (void)b;
    nact++;
}
static void in(uint8_t *at)
{
    (void)at;
    ninit++;
}
int main(void)
{
    CHECK(RLoadCarbonKit(ld, 5, 0) == 5 && !strncmp(lastPath, "@executable_path", 16));
    CHECK(RLoadCarbonKit(ld, 5, 1) == 5 && !strncmp(lastPath, "xecutable_path", 14));
    CHECK(RCallThenZero(bs) == 0 && nb == 1);
    uint8_t o[0x300] = {0};
    o[0x26c] = 5;
    RResetPair(o, rl);
    CHECK(nrel == 2 && o[0x26c] == 0);
    uint32_t s1 = 0, s2 = 0;
    RInitPairOffsets(o, rl, &s1, &s2);
    CHECK(nrel == 4 && s1 == 0x30 && s2 == 0x14c);
    CHECK(RLandscapeCheck(0, al) == 1 && nalert == 1 && RLandscapeCheck(1, al) == 0 && nalert == 1);
    RStoreHalves(o, 0x00030004u, bs);
    CHECK(o[0x120] == 4 && o[0x122] == 3);
    uint32_t a[10] = {0};
    a[1] = 3;
    a[9] = 8;
    a[0] = 0;
    nb = 0;
    RGrowIfNeeded(a, 5, bs);
    CHECK(nb == 1);
    a[1] = 10;
    RGrowIfNeeded(a, 2, bs);
    CHECK(nb == 1);
    RActOnCode2(o, 2, 0, ac);
    CHECK(nact == 1);
    RActOnCode2(o, 2, 1, ac);
    RActOnCode2(o, 3, 0, ac);
    CHECK(nact == 1);
    nrel = 0;
    CHECK(RReleaseIfSet(NULL, NULL, rl2) == 0 && nrel == 0 && RReleaseIfSet(o, NULL, rl2) == 0 && nrel == 1);
    uint8_t d[0x20] = {0}, s[0x20];
    memset(s, 7, sizeof s);
    nb = 0;
    RCopyPairRecord(d, s, cb, cb);
    CHECK(nb == 2 && d[8] == 7 && d[7] == 0);
    uint32_t hd[2] = {0, 0};
    RInitCircularHead(hd, bs);
    CHECK(hd[0] == (uint32_t)(uintptr_t)hd);
    o[0x56] = 9;
    nb = 0;
    RClearShortThen2(o, bs, bs);
    CHECK(nb == 2 && o[0x56] == 0);
    nlook = 0;
    RLookupEither(o, 0, lk);
    CHECK(nlook == 2);
    nlook = 0;
    RLookupEither(o, 1, lk);
    CHECK(nlook == 1);
    nact = 0;
    RActIfTested(o, ts, ac2);
    CHECK(nact == 1);
    uint32_t w8 = 0, wc = 0;
    CHECK(RInitSelfList(o, in, &w8, &wc) == 0 && ninit == 1 && w8 == 8);
    o[0x11a] = 1;
    RClearTwoUnaligned(o, bs);
    CHECK(o[0x11a] == 0);
    uint8_t rec[0x60] = {0};
    CHECK(RStoreLookupResult(rec, 0) == 1 && RStoreLookupResult(rec, 3) == 0 && rec[0x50] == 3);
    if (!fails) printf("rleaf16 ok\n");
    return fails != 0;
}
