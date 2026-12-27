#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/Engine/RLeaf5.h"
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            exit(1);                                                                                                   \
        }                                                                                                              \
    } while (0)
static int checks[8], lastItem, lastOn;
static void chk(void *c, int item, int on)
{
    (void)c;
    lastItem = item;
    lastOn = on;
    checks[item & 7] += on ? 1 : -1;
}
static int16_t pickF(void *c, const int16_t pt[2])
{
    (void)c;
    return pt[1];
}
static int16_t keepF(void *c, int16_t cur)
{
    (void)c;
    return (int16_t)(cur + 100);
}
static uint32_t postedCode;
static int16_t postedArg;
static char fwd;
static void post(void *c, uint32_t code, int16_t arg)
{
    (void)c;
    postedCode = code;
    postedArg = arg;
}
static void forward(void *c, char k)
{
    (void)c;
    fwd = k;
}
static int nz(void *c, void *item)
{
    (void)c;
    return *(int *)item;
}
static int destroyed;
static void destroyIt(RRefItem *i)
{
    (void)i;
    destroyed++;
}

int main(void)
{
    /* fill: a 6x4 grid with a wall; the region is bounded by 1s */
    uint32_t g[24] = {0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 1, 0, 1, 1, 1, 0, 1, 0, 0, 0, 1, 0, 1, 0};
    RScanFill(g, 6, 4, 0, 0, 0, 7);
    CHECK(g[0] == 7 && g[1] == 7 && g[6] == 7 && g[7] == 7 && g[2] == 1 && g[3] == 0 && g[18] == 0);
    RScanFill(g, 6, 4, 3, 0, 0, 5); /* the right region incl. column 3 down and column 5 */
    CHECK(g[3] == 5 && g[5] == 5 && g[9] == 5 && g[15] == 5 && g[23] == 5 && g[4] == 5 && g[10] == 1);
    RScanFill(g, 6, 4, 0, 3, 0, 9); /* lower left cells are walled in (row 2 cols 0..2 are 1) */
    CHECK(g[18] == 9 && g[19] == 9 && g[12] == 1);
    uint32_t same[4] = {1, 1, 1, 1};
    RScanFill(same, 2, 2, 0, 0, 1, 1);
    CHECK(same[0] == 1);
    RScanFill(same, 2, 2, 5, 0, 1, 2);
    RScanFill(same, 2, 2, -1, 0, 1, 2);
    CHECK(same[0] == 1);

    int sel = 0;
    CHECK(RMenuSelect(&sel, 2, 4, chk, NULL) == 0 && sel == 2 && lastItem == 3 && lastOn == 1);
    CHECK(RMenuSelect(&sel, 4, 4, chk, NULL) == 1 && RMenuSelect(&sel, -2, 4, chk, NULL) == 1 && sel == 2);
    CHECK(RMenuSelect(&sel, -1, 4, chk, NULL) == 0 && sel == -1 && lastItem == 0);

    RRect16 area = {0, 0, 10, 10};
    int16_t in[2] = {5, 8}, out[2] = {50, 8};
    int r;
    CHECK(RPickInArea(&area, in, 3, pickF, keepF, NULL, &r) == 1 && r == 8);
    RPickInArea(&area, out, 3, pickF, keepF, NULL, &r);
    CHECK(r == 103);

    int16_t s[3] = {4, 5, 6}, marker = 0;
    RClearShorts(s, 3, &marker);
    CHECK(s[2] == 0 && marker == -1);
    CHECK(RKeyOrEscape(0x1b, post, 7, forward, NULL) == 1 && postedCode == 0xd80 && postedArg == 7);
    RKeyOrEscape('a', post, 7, forward, NULL);
    CHECK(fwd == 'a');
    int z0 = 0, z1 = 0, z2 = 4;
    void *its[3] = {&z0, &z1, &z2};
    CHECK(RFirstNonZero(its, 3, nz, NULL) == 4 && RFirstNonZero(its, 2, nz, NULL) == 0);
    RRefItem a = {0, 2}, b = {0, 1};
    RRefItem *ri[2] = {&a, &b};
    CHECK(RReleaseAll(ri, 2, destroyIt) == 0 && destroyed == 1 && a.refs == 1);
    int16_t k1 = 1, k2 = 2;
    CHECK(RLessByKey(&k1, &k2) && !RLessByKey(&k2, &k1) && !RLessByKey(NULL, &k2));
    int32_t d1 = 0;
    int16_t d2 = 0;
    CHECK(RCaptureDefaults(1, &d1, &d2) == 1 && d1 == 10 && d2 == 1000 && RCaptureDefaults(0, &d1, &d2) == 0);
    int16_t inner = 3;
    CHECK(RIsActive(1, NULL) == 1 && RIsActive(0, &inner) == 1 && RIsActive(0, NULL) == 0);
    uint8_t zb[3] = {0, 0, 0}, nb[3] = {0, 4, 0};
    CHECK(RAllZeroOrSelected(zb, 3, 1) == 1 && RAllZeroOrSelected(nb, 3, 2) == 4 && RAllZeroOrSelected(nb, 3, 1) == 0);
    int32_t sa = 0, sb = 0;
    RStoreRanges(&sa, &sb, 2);
    RStoreRanges(&sa, &sb, 5);
    RStoreRanges(&sa, &sb, 9);
    CHECK(sa == 2 && sb == 5);
    CHECK(RPenSize(0, 5) == 5 && RPenSize(0x80, 1) == 1 && RPenSize(9, 5) == 9 && RPenSize(0x7f, 5) == 0x7f);

    RDNode head, n1 = {0, 0, 10, 20, 0}, n2 = {0, 0, 11, 30, 0}, n3 = {0, 0, 12, 40, 0};
    head.next = &n1;
    n1.next = &n2;
    n2.next = &n3;
    n3.next = &head;
    CHECK(RDListNthW1(&head, 2) == 30 && RDListNthW1(&head, 4) == 0 && RDListFindW1(&head, 40) == &n3 &&
          RDListFindW1(&head, 5) == NULL);
    CHECK(RDListNth(&head, 1) == &n1 && RDListNth(&head, 4) == NULL);
    int16_t out3[4] = {0}, cnt = -1, bias[2] = {0, 100};
    RDListCopyShorts(&head, out3, 2, &cnt, 0, NULL);
    CHECK(cnt == 2 && out3[1] == 11);
    RDListCopyShorts(&head, out3, 4, &cnt, 1, bias);
    CHECK(cnt == 3 && out3[2] == 112);
    RDListCopyShorts(&head, NULL, 4, &cnt, 0, NULL);
    CHECK(cnt == 3);
    RSlideRec src = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11}, dst;
    memset(&dst, 0, sizeof dst);
    RSlideRecCopy(&dst, &src, 0);
    CHECK(dst.a == 1 && dst.e == 6 && dst.i == 0);
    RSlideRecCopy(&dst, &src, 1);
    CHECK(dst.i == 9 && dst.j == 10 && dst.k == 11);
    {
        RFloatTuple ft;
        RFloatTupleSet(&ft, 1, 2, 3, 4);
        CHECK(ft.b == 2 && ft.n == 3);
        RFloatTuple fc;
        RFloatTupleCopy(&fc, &ft);
        CHECK(fc.c == 4);
        RFloatTupleDefault(&fc);
        CHECK(fc.a == 0 && fc.b == 1 && fc.c == 1 && fc.n == 1);
        uint8_t src[4] = {1, 2, 3, 0xaa}, dst[4];
        RColorCopyMasked(dst, src);
        CHECK(dst[3] == 0x2a && dst[0] == 1);
        src[3] = 0xff;
        RColorCopyMasked(dst, src);
        CHECK(dst[3] == 0xff);
        RShortQuad q;
        RShortQuadSet(&q, 1, 2, 3, 9);
        CHECK(q.d == 0 && q.tag == 9 && q.c == 3);
        RPrioNode *head = NULL, p1, p2, p3;
        int v1, v2, v3;
        RPrioInsert(&head, &p1, &v1, 5);
        RPrioInsert(&head, &p2, &v2, 1);
        RPrioInsert(&head, &p3, &v3, 5);
        CHECK(head == &p2 && p2.next == &p3 && p3.next == &p1 && p1.next == NULL);
        uint32_t store[2] = {0, 0}, val = 7;
        RVec4 vec = {store, store, store + 2};
        RVec4Push(&vec, &val, NULL);
        CHECK(store[0] == 7 && vec.end == store + 1);
        val = 8;
        RVec4Push(&vec, &val, NULL);
        CHECK(store[1] == 8 && vec.end == store + 2);
        CHECK(strcmp(RStringOrEmpty(NULL), "") == 0 && strcmp(RStringOrEmpty("a"), "a") == 0);
        int16_t slot = 3;
        CHECK(RExchangeShort(&slot, 4) == 3 && slot == 4);
    }
    {
        void *slot = NULL;
        void *a1 = RLazyZeroed(&slot, 32);
        CHECK(a1 && ((uint8_t *)a1)[31] == 0 && RLazyZeroed(&slot, 32) == a1);
        free(a1);
        uint8_t rec[0x418];
        memset(rec, 0xaa, sizeof rec);
        RInitSettingsRecord(rec, "Name");
        CHECK(((int16_t *)rec)[0] == 1 && ((int16_t *)rec)[1] == 0 && ((int16_t *)rec)[5] == 1 &&
              strcmp((char *)rec + 0x14, "Name") == 0 && rec[0x214] == 0 && rec[0x413] == 0 && rec[0x414] == 0 &&
              rec[0x417] == 0);
        RRect16 scr = {0, 0, 600, 800}, win = {0, 0, 300, 400}, o;
        RInsetWindow(&o, &scr, &win);
        CHECK(o.top == -290 && o.bottom == 890 && o.left == -390 && o.right == 1190);
        RInsetWindow10(&o, &scr, &win);
        CHECK(o.top == -280 && o.bottom == 880);
        RInsetWindowFlip(&o, &scr, &win, 0);
        CHECK(o.left == -380 && o.right == 1180 && o.top == -290);
        RInsetWindowFlip(&o, &scr, &win, 1);
        CHECK(o.left == (400 + -390 - 10) - 0);
        CHECK(RClampToolKind(3) == 3 && RClampToolKind(6) == 6 && RClampToolKind(7) == 7 && RClampToolKind(2) == 7 &&
              RClampToolKind(9) == 7);
        int16_t fl[3] = {0, 0, 0};
        RSetFlagAt(fl, 3, 1);
        RSetFlagAt(fl, 3, 3);
        RSetFlagAt(fl, 3, -1);
        CHECK(fl[1] == 1 && RCountNonZero(fl, 3) == 1);
        const char strs[] = "ab\0cd\0ef";
        CHECK(RSkipStrings(strs, 2) == strs + 6 && RSkipStrings(strs, 0) == strs);
        uint8_t col[4] = {1, 2, 3, 4};
        CHECK(RColorByte(col, 3) == 4 && RColorByte(col, 1) == 2 && RColorByte(NULL, 3) == 0);
        CHECK(RSpanLimitSigned(10, 4, 20) == 6 && RSpanLimitSigned(30, 4, 20) == 20 &&
              RSpanLimitSigned(4, 10, 20) == 20);
    }
    printf("rleaf5 ok\n");
    return 0;
}
