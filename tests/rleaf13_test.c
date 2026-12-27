#include "../src/Engine/RLeaf13.h"
#include <stdio.h>
#include <string.h>
static int fails, erased, rel, called, inited, copied;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
static void er(RMapHeader *m, void *root)
{
    (void)m;
    (void)root;
    erased++;
}
static void cp(void *d, const void *s)
{
    memcpy(d, s, 16);
    copied++;
}
static int fb(void)
{
    return 7;
}
static void rl(void *p)
{
    (void)p;
    rel++;
}
static void cn(uint8_t *at, uintptr_t *v)
{
    (void)at;
    called += (int)*v;
}
static void in(uint8_t *o)
{
    (void)o;
    inited++;
}
static void in32(uint32_t *o)
{
    (void)o;
    inited++;
}
static void ch(uint8_t *o, uint8_t *e)
{
    (void)o;
    (void)e;
    called++;
}
int main(void)
{
    RMapHeader m = {0};
    m.root = &m;
    m.count = 5;
    RMapClear(&m, er);
    CHECK(erased == 1 && m.leftmost == &m.header && m.rightmost == &m.header && !m.root && !m.count);
    uint8_t src[32], dst[32] = {0};
    for (int i = 0; i < 32; i++)
        src[i] = (uint8_t)i;
    CHECK(RCopyRecords16(src, src + 32, dst, cp) == dst + 32 && copied == 2 && dst[31] == 31);
    memset(dst, 0, 32);
    copied = 0;
    CHECK(RCopyRecords16Backward(src, src + 32, dst + 32, cp) == dst && dst[16] == 16);
    CHECK(RCharClassOr4Wide(',', fb) == 4 && RCharClassOr4Wide('x', fb) == 7);
    uint8_t node[8] = {0};
    node[4] = 9;
    CHECK(RWord4OfFound(node) == 9 && RWord4OfFound(NULL) == 0);
    uint8_t rec[0x30] = {0};
    rec[0x28] = 3;
    CHECK(RSwapWord28(rec, 6) == 3 && rec[0x28] == 6);
    int a = 0, b = 0;
    RCopyIfSrc(&a, NULL, cp);
    CHECK(copied == 2);
    uint8_t s16[16] = {0}, d16[16];
    RCopyIfSrc(d16, s16, cp);
    CHECK(copied == 3);
    (void)a;
    (void)b;
    uint8_t obj[0x200] = {0};
    void *p1 = (void *)1, *p2 = (void *)2;
    memcpy(obj + 0x48, &p1, sizeof p1);
    RReplaceReleasing(obj, p1, rl);
    CHECK(rel == 0);
    RReplaceReleasing(obj, p2, rl);
    CHECK(rel == 1);
    void *got;
    memcpy(&got, obj + 0x48, sizeof got);
    CHECK(got == p2);
    RCallIfNonNull(obj, 0, cn);
    CHECK(called == 0);
    RCallIfNonNull(obj, 4, cn);
    CHECK(called == 4);
    obj[0x124] = 5;
    RClearTwoThenInit(obj, in);
    CHECK(obj[0x124] == 0 && inited == 1);
    uint32_t w[4] = {1, 1, 1, 1};
    RClearHeaderThenInit(w, in32);
    CHECK(w[2] == 0 && inited == 2);
    obj[0x28] = 1;
    RInitThenClear203da0(obj, in);
    CHECK(obj[0x28] == 0 && inited == 3);
    uint32_t out = 0;
    uint8_t flag = 0;
    CHECK(RSpecialKind(0x15, 0, &out, &flag, fb) == 0 && out == 4 && flag == 1);
    CHECK(RSpecialKind(0x15, 1, &out, &flag, fb) == 7);
    uint8_t elem[0x40] = {0};
    uint8_t *ep = elem;
    memcpy(obj + 0x18c, &ep, sizeof ep);
    called = 0;
    elem[0x2c] = 4;
    RResetChain(obj, in, ch);
    CHECK(called == 1 && elem[0x2c] == 0 && inited == 4);
    if (!fails) printf("rleaf13 ok\n");
    return fails != 0;
}
