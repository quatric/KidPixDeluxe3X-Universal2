#include "../src/Engine/RLeaf11.h"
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
int main(void)
{
    CHECK(RBelowLimit(5, 10, 2, 0, 0) && !RBelowLimit(8, 10, 2, 0, 0));
    uint8_t owner[0x60] = {0};
    uint32_t w[16];
    memset(w, 1, sizeof w);
    owner[0x54] = 9;
    CHECK(RClearTen(owner, w) == 0 && w[9] == 0 && w[10] == 0x01010101u && owner[0x54] == 0);
    uint32_t s4[4] = {1, 2, 3, 4}, d4[4];
    RCopy4Via(s4, d4);
    CHECK(d4[3] == 4);
    uint8_t src[24], dst[24] = {0};
    for (int i = 0; i < 24; i++)
        src[i] = (uint8_t)i;
    CHECK(RCopyBackward8(src, src + 24, dst + 24) == dst && dst[0] == 0 && dst[4] == 4 && dst[6] == 0 && dst[8] == 8);
    uint8_t s52[104], d52[104];
    for (int i = 0; i < 104; i++)
        s52[i] = (uint8_t)i;
    CHECK(RCopyBackward52(s52, s52 + 104, d52 + 104) == d52 && d52[103] == 103);
    RInitBlockA(w, 5);
    CHECK(w[0] == 5 && w[7] == 1 && w[1] == 0);
    RInitBlockB(w, 6, 7);
    CHECK(w[0xe] == 2 && w[2] == 6 && w[3] == 7 && w[7] == 0);
    uint32_t cs[8] = {1, 2, 3, 4, 5, 6, 7, 8}, cd[8] = {0};
    RCopyWordsIfDst(NULL, cs, 5);
    RCopyWordsIfDst(cd, cs, 6);
    CHECK(cd[5] == 6 && cd[6] == 0);
    uint32_t c16s[16], c16d[16];
    for (int i = 0; i < 16; i++)
        c16s[i] = i;
    RCopy16(c16d, c16s);
    CHECK(c16d[15] == 15);
    uint16_t sh[4] = {0x0102, 0x0304, 0x0506, 0x0708};
    RSwap4Shorts(sh);
    CHECK(sh[3] == 0x0807);
    uint8_t o[0x400] = {0};
    RSetThreeIfNonZero(o, 1, 0, 3);
    CHECK(o[0x18] == 1 && o[0x1c] == 0 && o[0x28] == 3);
    RClearThreeIfFlag(o, 1, 0, 0);
    CHECK(o[0x18] == 0 && o[0x28] == 3);
    uint8_t obj[0x200] = {0};
    void *slot = NULL;
    RAttachObject(&slot, obj, 1);
    CHECK(slot == obj && obj[0x148] == 1);
    RAttachObject(&slot, obj, 0);
    CHECK(slot == NULL && obj[0x148] == 0);
    RAttachObject(&slot, NULL, 1);
    uint8_t tab[0x20] = {0};
    tab[0xf] = 2;
    tab[0x13] = 5;
    tab[0x17] = 6;
    uint32_t dl = 1;
    CHECK(RAddToBEWords(&dl, tab) == 0 && tab[0x13] == 6 && tab[0x17] == 7);
    RListHeader lh;
    RInitListHeader(&lh);
    CHECK(lh.end1 == &lh.f3 && lh.end2 == &lh.f3);
    uint32_t r1[10];
    memset(r1, 0xff, sizeof r1);
    RClearRecord1dbe5a(r1);
    CHECK((r1[0] & 0xf) == 0 && r1[9] == 0);
    uint32_t r2[13];
    memset(r2, 0xff, sizeof r2);
    RClearRecord2543c0(r2);
    CHECK(r2[0] == 0 && r2[12] == 0);
    RLNode a, b, c, h;
    h.next = &a;
    a.next = &b;
    b.next = &c;
    c.next = &h;
    CHECK(RListNth(&h, 0) == &a && RListNth(&h, 2) == &c && RListNth(&h, 3) == &h);
    uint32_t sc[2] = {0x01000000u, 0x02000000u}, sd[2];
    CHECK(RSwapCopy2(sc, sd, 8) == 8 && sd[0] == 1 && sd[1] == 2 && RSwapCopy2(sc, sd, 7) == 0 &&
          RSwapCopy2(NULL, sd, 8) == 0);
    CHECK(RSwapCopy2b(sc, 8, sd) == 1 && RSwapCopy2b(sc, 4, sd) == 0);
    RByteStream st = {100, 10, 0, 0, 1, 0};
    CHECK(RStreamSeek(&st, 20) == 2 && RStreamSeek(&st, 1) == 2);
    RByteStream s2 = {100, 10, 0, 0, 1, 0};
    int32_t pos;
    CHECK(RStreamSeek(&s2, 5) == 0 && s2.cursor == 105 && RStreamTell(&s2, &pos) == 0 && pos == 5);
    int out;
    CHECK(RBoolToOut(1, &out) == 0 && out == 1 && RBoolToOut(2, &out) == -1 && RBoolToOut(0, NULL) == -1);
    RRangeNode head, n1;
    head.next = &n1;
    n1.next = &head;
    n1.start = 5;
    n1.length = 5;
    CHECK(RRangeNodeAt(&head, 7) == (RRangeNode *)((uint8_t *)&n1 + 8) && RRangeNodeAt(&head, 20) == NULL);
    uint32_t bp[13] = {0}, p1[6] = {1, 2, 3, 4, 5, 6}, p2[4] = {7, 8, 9, 10};
    bp[12] = 0xff;
    RBuildParts(bp, 3, 4, p1, p2);
    CHECK(bp[0] == 3 && bp[7] == 6 && bp[11] == 10 && bp[12] == 0xff - 3 + 3);
    RBuildParts(bp, 3, 4, NULL, NULL);
    CHECK(bp[12] == 0xfc);
    uint8_t seg[] = {0xff, 0xff, 0xd8, 0xff, 0xd9};
    uint32_t cur = 0;
    RSkipToEndMarker(seg, &cur);
    CHECK(cur == 0);
    CHECK(RIsDelimiter(' ') && RIsDelimiter('}') && !RIsDelimiter('a'));
    uint8_t buf[0x28];
    RRecVec v = {buf, 0, 2};
    uint32_t rec[5] = {1, 2, 3, 4, 5};
    CHECK(RRecVecAppend(&v, rec) == 0 && RRecVecAppend(&v, rec) == 0 && RRecVecAppend(&v, rec) == 2 && v.count == 2);
    uint8_t m[8] = {0}, mp[0x14] = {0};
    mp[0xc] = 9;
    mp[0x10] = 8;
    uint32_t x[2];
    m[8 - 8] = 0;
    uint8_t mo[0x10] = {0};
    mo[8] = 0x56;
    mo[9] = 0x4f;
    mo[10] = 0x4d;
    mo[11] = 0x74;
    RMediaExtent(mo, mp, NULL, NULL, x);
    CHECK(x[0] == 9 && x[1] == 8);
    RMediaExtent(mo, NULL, NULL, NULL, x);
    CHECK(x[0] == 0);
    (void)m;
    if (!fails) printf("rleaf11 ok\n");
    return fails != 0;
}
