#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/Engine/RLeaf.h"
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            exit(1);                                                                                                   \
        }                                                                                                              \
    } while (0)
int main(void)
{
    uint32_t v[4] = {10, 20, 30, 40};
    CHECK(RVecGet32(v, v + 4, 0) == 10 && RVecGet32(v, v + 4, 3) == 40 && RVecGet32(v, v + 4, 4) == 0 &&
          RVecGet32(v, v + 4, -1) == 0);
    uint16_t w[3] = {1, 2, 3};
    CHECK(RVecGet16(w, w + 3, 2) == 3 && RVecGet16(w, w + 3, 3) == 0);
    uint32_t src[6] = {1, 2, 3, 4, 5, 6}, dst[6] = {0};
    CHECK(RCopy12(src, src + 6, dst) == dst + 6 && dst[5] == 6);
    memset(dst, 0, sizeof dst);
    CHECK(RCopy8(src, src + 6, dst) == dst + 6 && dst[4] == 5);
    memset(dst, 0, sizeof dst);
    CHECK(RCopyBack8(src, src + 6, dst + 6) == dst && dst[0] == 1 && dst[5] == 6);
    memset(dst, 0, sizeof dst);
    CHECK(RCopyBack12(src, src + 6, dst + 6) == dst && dst[3] == 4);
    uint8_t b[6] = {1, 2, 3, 4, 5, 6}, bd[6] = {0};
    CHECK(RCopyBack3(b, b + 6, bd + 6) == bd && bd[0] == 1 && bd[5] == 6);
    CHECK(RFixedMul16(0x10000, 0x20000) == 0x20000 && RFixedMul16(0x8000, 0x8000) == 0x4000);
    uint8_t in[3] = {0, 0xff, 0x0f}, out[3];
    RInvertRGB3(in, out);
    CHECK(out[0] == 0xff && out[1] == 0 && out[2] == 0xf0);
    int16_t pt[2] = {5, 5};
    CHECK(RPointInRecord(0, 0, 0, 10, 10, pt) && !RPointInRecord(-1, 0, 0, 10, 10, pt));
    int16_t edge[2] = {10, 5};
    CHECK(!RPointInRecord(0, 0, 0, 10, 10, edge));
    uint16_t sw[4] = {0x1234, 1, 0xff00, 0}, so[4];
    RSwap4x16(sw, so);
    CHECK(so[0] == 0x3412 && so[1] == 0x0100 && so[2] == 0x00ff);
    int ta[3] = {1, 2, 3}, tb[3] = {1, 2, 5};
    CHECK(RCompareTriple(ta, tb) == -2 && RCompareTriple(ta, ta) == 0 && RCompareTriple(ta, NULL) == 0);
    uint32_t k1 = 1, k2 = 3, k3 = 5, key = 3;
    const uint32_t *arr[3] = {&k1, &k2, &k3};
    CHECK(RUpperBound(arr, arr + 3, &key) == arr + 2);
    int16_t o, cl;
    RClampToLimit(10, 15, &o, &cl);
    CHECK(o == 10 && cl == 1);
    RClampToLimit(10, 4, &o, &cl);
    CHECK(o == 4 && cl == 0);
    CHECK(RUnitScale254(0) == 254.0f && RUnitScale254(2) == 508.0f);
    int16_t tens = 1, units = 2;
    RSplitTens(37, &tens, &units);
    CHECK(tens == 4 && units == 9);
    CHECK(RCompareUnsigned(1, 2) == -1 && RCompareUnsigned(2, 2) == 0 && RCompareUnsigned(3, 2) == 1);
    int16_t pairs[4] = {7, 8, 9, 10}, hi, lo;
    RPairAt(pairs, 2, 1, &hi, &lo);
    CHECK(hi == 9 && lo == 10);
    RPairAt(pairs, 2, 2, &hi, &lo);
    CHECK(hi == 0 && lo == 0);
    int h;
    CHECK(RHasHandleForMode(0x1975, &h, NULL) && !RHasHandleForMode(0x1976, &h, NULL) && !RHasHandleForMode(5, &h, &h));
    CHECK(RPickHandle(&h, NULL, 0) == &h && RPickHandle(NULL, &h, 0) == NULL && RPickHandle(NULL, &h, 1) == &h &&
          RPickHandle(&h, &h, 1) == &h);
    int16_t top = 10, bot = 30;
    RRowShift(&top, &bot, 5, 2, 25);
    CHECK(top == 35 && bot == 55);
    uint32_t tbl[6] = {9, 100, 5, 200, 2, 300};
    CHECK(RLookupDescending(tbl, 3, 5, 0) == 200 && RLookupDescending(tbl, 3, 7, 1) == 1 &&
          RLookupDescending(tbl, 3, 1, 2) == 2 && RLookupDescending(tbl, 3, 2, 0) == 300);
    CHECK(RThumbKindFor(0x74424d50) == 0x7454484d && RThumbKindFor(0x74545854) == 0x74415458 && RThumbKindFor(1) == 0);
    char fc[5];
    RFourCCText(0x41424344, 1, fc);
    CHECK(strcmp(fc, "ABCD") == 0);
    RFourCCText(0x41420001, 1, fc);
    CHECK(strcmp(fc, "AB..") == 0);
    RFourCCText(0x00004142, 0, fc);
    CHECK(fc[0] == 'A' && fc[1] == 'B' && fc[2] == 0);
    uint16_t ah, am, a2, a8;
    uint32_t av = (5u << 21) | (77u << 10) | (2u << 8) | 9;
    CHECK(RUnpackAttr(av, &ah, &am, &a2, &a8) == av && ah == 5 && am == 77 && a2 == 2 && a8 == 9);
    CHECK(RLineDistance(0, 1, 0, 2) > 1.41 && RLineDistance(0, 1, 0, 2) < 1.42);
    float sl, ic;
    RLineFromPoints(1, 3, 5, 1, &sl, &ic);
    CHECK(sl == 2.0f && ic == 7.0f);
    CHECK(RDialogKeyCommand(0xd, 0) == 0x574 && RDialogKeyCommand(3, 0) == 0 && RDialogKeyCommand(3, 1) == 0x574 &&
          RDialogKeyCommand(0x1b, 0) == 0x573 && RDialogKeyCommand('a', 1) == 0);
    int16_t box[4] = {0, 0, 10, 10};
    int16_t rr[2][4] = {{1, 2, 3, 4}, {5, 6, 7, 8}};
    RRegionOffset(box, rr, 2, 10, 20);
    CHECK(box[0] == 10 && box[3] == 30 && rr[1][0] == 15 && rr[1][3] == 28);
    uint8_t hd[28];
    for (int i = 0; i < 28; i++)
        hd[i] = (uint8_t)i;
    RSwapHeader28(hd);
    CHECK(hd[0] == 3 && hd[3] == 0 && hd[4] == 7 && hd[8] == 11 && hd[12] == 13 && hd[13] == 12 && hd[16] == 19 &&
          hd[24] == 25 && hd[27] == 26);
    CHECK(RBytesPerSample(0x666c3634, 0) == 8 && RBytesPerSample(0x696e3234, 0) == 3 &&
          RBytesPerSample(0x696e3332, 0) == 4 && RBytesPerSample(7, 16) == 2);
    CHECK(RWalkStart(100, 4, 5, 2) == 100 && RWalkStart(100, -4, 5, 2) == 100 + 4 * -4);
    CHECK(RLowerBound(arr, arr + 3, &key) == arr + 1);
    uint8_t be[6] = {0x12, 0x34, 0xde, 0xad, 0xbe, 0xef};
    uint16_t o2[2], o1;
    uint32_t cons, l;
    int tot = 0;
    CHECK(RReadBE16x2(be, 4, o2, &cons) == 1 && o2[0] == 0x1234 && o2[1] == 0xdead && cons == 4 &&
          !RReadBE16x2(be, 3, o2, &cons));
    uint32_t av2 = 6;
    CHECK(RReadBE16Then32(be, &av2, &o1, &l, &tot) && o1 == 0x1234 && l == 0xdeadbeef && av2 == 0 && tot == 6);
    av2 = 5;
    CHECK(!RReadBE16Then32(be, &av2, &o1, &l, &tot));
    uint8_t b8[8] = {0, 1, 0, 2, 0, 3, 0, 4};
    uint16_t o4[4];
    CHECK(RReadBE16x4(b8, o4) == b8 + 8 && o4[3] == 4);
    CHECK(RRowOfMiddle(20, 40, 10, 5) == 4);
    printf("rleaf ok\n");
    return 0;
}
