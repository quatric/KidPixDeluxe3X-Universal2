#include "../src/Engine/RLeaf36.h"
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
static int gk1, gk2;
static void fi(float *l, int a, int k1, int k2, int z)
{
    (void)a;
    (void)z;
    gk1 = k1;
    gk2 = k2;
    l[0] = 2.5f;
}
static int cvn;
static void fc(void *o, float *l)
{
    (void)o;
    (void)l;
    cvn++;
}
static uint32_t fw(uint32_t a, uint32_t b)
{
    return a * 10 + b;
}
static char lt(uint32_t s, uint32_t f)
{
    return s < f;
}
static int cleared, erased[4], ne;
static RTreeNode *nx(RTreeNode *n)
{
    return n->right;
}
static void er(void *t, RTreeNode *n)
{
    (void)t;
    erased[ne++] = (int)(intptr_t)n->unused;
}
static void clr(void *t)
{
    (void)t;
    cleared++;
}
static int freed[8], nf;
static void fn(RTreeNode *n)
{
    freed[nf++] = (int)(intptr_t)n->unused;
}
static int inited;
static void *al(size_t n)
{
    static uint8_t blk[512];
    (void)n;
    return blk;
}
static void ini(void *o, uint32_t i)
{
    (void)o;
    inited = (int)i;
}
static int vc, st;
static void vcf(void *o)
{
    (void)o;
    vc++;
}
static void stf(uint32_t i, void *o)
{
    (void)o;
    st = (int)i;
}
static uint32_t fb(void)
{
    return 55;
}
static int lastLeft;
static uint8_t *mk(uint8_t *t, uint32_t k)
{
    (void)t;
    static uint8_t n[8];
    n[0] = (uint8_t)k;
    return n;
}
static void rb(int l, uint8_t *n)
{
    (void)n;
    lastLeft = l;
}
static int lk, dn, rl;
static void lkf(void *a, int x, int y, int z, char *f)
{
    (void)a;
    (void)x;
    (void)z;
    lk = y;
    *f = (char)(y == 50000000);
}
static void dnf(uint32_t o, uint32_t a)
{
    dn = (int)(o + a);
}
static void rlf(void *a)
{
    (void)a;
    rl++;
}
int main(void)
{
    CHECK(RFloatViaPair(NULL, 0xe, 2, fi, fc) == 2.5f && gk1 == 0xe && gk2 == 2 && cvn == 1);
    CHECK(RForwardWide(3, 4, fw) == 34);
    uint32_t a[3] = {1, 4, 6}, b[3] = {2, 3, 9}, out[8] = {0};
    uint32_t *e = RMergeWords(a, a + 3, b, b + 3, out, lt);
    CHECK(e == out + 6 && out[0] == 1 && out[1] == 2 && out[2] == 3 && out[3] == 4 && out[4] == 6 && out[5] == 9);
    RTreeNode n3 = {0, (void *)3, 0, 0}, n2 = {0, (void *)2, 0, &n3}, n1 = {0, (void *)1, 0, &n2}, hd = {0};
    RTreeEraseRange(NULL, &n1, &n3, &n1, &hd, nx, er, clr);
    CHECK(ne == 2 && erased[0] == 1 && erased[1] == 2 && cleared == 0);
    RTreeEraseRange(NULL, &n1, &hd, &n1, &hd, nx, er, clr);
    CHECK(cleared == 1);
    RTreeNode r2 = {0, (void *)22, 0, 0}, r1 = {0, (void *)11, &r2, 0}, root = {0, (void *)1, 0, &r1};
    RTreeNode lroot = {0, (void *)7, &root, 0};
    RTreeFreeNodes(&lroot, fn);
    CHECK(nf == 4 && freed[0] == 7 && freed[1] == 11 && freed[2] == 22 && freed[3] == 1);
    uint8_t par[8] = {0};
    int16_t m1 = -1;
    memcpy(par + 2, &m1, 2);
    uint32_t inst = 5;
    memcpy(par + 4, &inst, 4);
    CHECK(ROpenComponent(par, 0x130, al, ini, vcf, stf, fb) == 0 && inited == 5 && vc == 1 && st == 5);
    m1 = 3;
    memcpy(par + 2, &m1, 2);
    CHECK(ROpenComponent(par, 0x130, al, ini, vcf, stf, fb) == 55);
    uint8_t tree[0x40] = {0};
    RTreeInsertNode(tree, 0, 0, 10, 5, mk, rb);
    CHECK(lastLeft == 1 && tree[0x14] == 1);
    RTreeInsertNode(tree, 0, 0, 3, 5, mk, rb);
    CHECK(lastLeft == 0 && tree[0x14] == 2);
    RTreeInsertNode(tree, 1, 0, 3, 5, mk, rb);
    CHECK(lastLeft == 1);
    RTreeInsertNode(tree, 0, 1, 3, 5, mk, rb);
    CHECK(lastLeft == 1 && tree[0x14] == 4);
    uint8_t buf[16];
    CHECK(RRangeCheck(buf, buf + 16, 3, 2) == 0 && RRangeCheck(buf, buf + 16, 4, 2) == -1 &&
          RRangeCheck(buf, buf + 4, 1, 1) == 0 && RRangeCheck(buf, buf + 4, 2, 1) == -1);
    RLockedCall(buf, 3, 4, lkf, dnf, rlf);
    CHECK(lk == 50000000 && dn == 7 && rl == 1);
    if (!fails) printf("rleaf36 ok\n");
    return fails != 0;
}
