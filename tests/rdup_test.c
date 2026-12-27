#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/Engine/RDup.h"
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            exit(1);                                                                                                   \
        }                                                                                                              \
    } while (0)
static int freed;
static RTreeNode *order[8];
static void fr(RTreeNode *n)
{
    order[freed++] = n;
}
static int baseNo(void *c)
{
    (void)c;
    return 0;
}
static int baseYes(void *c)
{
    (void)c;
    return 1;
}
static int erased, swzSeen, gridCells, popCount;
static intptr_t gridLast;
static void eraseIt(RListNode *h, RListNode *n)
{
    (void)h;
    (void)n;
    erased++;
}
static void hookSwz(void *c)
{
    (void)c;
    swzSeen++;
}
static void gridCell(void *c, RGridCursor *cur)
{
    (void)c;
    gridCells++;
    gridLast = cur->b;
}
static void popFn(void *c, int b, int e)
{
    (void)c;
    (void)b;
    (void)e;
    popCount++;
}
int main(void)
{
    CHECK(kRDupCount == 278);
    int cnt[40] = {0};
    for (unsigned i = 0; i < kRDupCount; i++)
        cnt[kRDupTable[i].kind]++;
    CHECK(cnt[RDUP_VEC4_PUSH] == 43 && cnt[RDUP_ADD16] == 23 && cnt[RDUP_TREE_ERASE] == 19 &&
          cnt[RDUP_PEN_SIZE_1] == 16 && cnt[RDUP_NODE_ASSIGN] == 14);
    RTreeNode a = {0}, b = {0}, c = {0}, d = {0};
    a.right = &b;
    a.left = &c;
    b.left = &d;
    RTreeErase(&a, fr);
    CHECK(freed == 4 && order[0] == &b && order[1] == &d && order[2] == &a && order[3] == &c);
    RTreeErase(NULL, fr);
    CHECK(freed == 4);
    uint32_t o[3] = {1, 2, 3};
    CHECK(RField4(o) == 2);
    uint8_t buf[32];
    CHECK(RAdd16(buf) == buf + 16);
    uint32_t node[3] = {0, 0, 0};
    CHECK(RNodeAssign(node, 9) == node && node[2] == 9 && RNodeAssign(NULL, 9) == NULL);
    RMapHeader m;
    memset(&m, 0xff, sizeof m);
    RMapInit(&m);
    CHECK(m.root == 0 && m.size0 == 0 && m.leftmost == &m.root && m.rightmost == &m.root && m.aux == 0);
    {
        uint32_t w[4] = {1, 2, 3, 4};
        CHECK(RField8(w) == 3 && RField12(w) == 4 && RDeref(w) == 1);
        uint8_t b[0x50];
        memset(b, 0, sizeof b);
        b[0x48] = 7;
        CHECK(RShort48(b) == 7);
        CHECK(RWordDistance(b + 16, b) == 4);
        const void *p1 = b, *p2 = b + 1;
        CHECK(RIterNe(&p1, &p2) && !RIterEq(&p1, &p2) && RIterEq(&p1, &p1));
        uint32_t q[6] = {0};
        q[2] = 9;
        RCopy8To12(q);
        CHECK(q[3] == 9);
        RSet14(q, 5);
        CHECK(q[5] == 5);
        RKeyNode hdr = {0}, n10 = {0}, n20 = {0}, n30 = {0};
        n20.key = 20;
        n10.key = 10;
        n30.key = 30;
        n20.left = &n10;
        n20.right = &n30;
        hdr.parent = &n20;
        CHECK(RTreeLowerBound(&hdr, 20) == &n20 && RTreeLowerBound(&hdr, 11) == &n20 &&
              RTreeLowerBound(&hdr, 31) == &hdr);
        CHECK(RTreeUpperBound(&hdr, 20) == &n30 && RTreeUpperBound(&hdr, 5) == &n10 &&
              RTreeUpperBound(&hdr, 30) == &hdr);
        CHECK(RTreeFind(&hdr, 30) == &n30 && RTreeFind(&hdr, 25) == &hdr);
        CHECK(RKindOf("mfxButton", "mfxButton", baseNo, NULL) == 1 && RKindOf("a", "b", baseNo, NULL) == 0 &&
              RKindOf("a", "b", baseYes, NULL) == 1);
        RListNode lh, l1 = {0, 0, 5}, l2 = {0, 0, 6}, l3 = {0, 0, 5};
        lh.next = &l1;
        l1.next = &l2;
        l2.next = &l3;
        l3.next = &lh;
        uint32_t key5 = 5;
        erased = 0;
        RListRemoveAll(&lh, &key5, eraseIt);
        CHECK(erased == 2);
        uint8_t blk[12] = {0};
        uint32_t px = 0x11223344;
        swzSeen = 0;
        RColorSwizzle(&px, blk, hookSwz, blk);
        CHECK(swzSeen == 1 && blk[0] == 0x33 && blk[2] == 0x11 &&
              px == (0x11u << 24 | 0x22u << 16 | 0x33u << 8 | 0xff) && blk[1] == 0x22);
        RGridCursor cur;
        gridCells = 0;
        gridLast = 0;
        RGridDrive(&cur, 100, 200, 16, 32, 2, 3, gridCell, NULL);
        CHECK(gridCells == 6 && gridLast == 232 + 8);
        popCount = 0;
        RSortHeap(0, 16, popFn, NULL);
        CHECK(popCount == 3);
        popCount = 0;
        RSortHeap(0, 4, popFn, NULL);
        CHECK(popCount == 0);
    }
    printf("rdup ok\n");
    return 0;
}
