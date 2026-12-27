#include <stdio.h>
#include <stdlib.h>
#include "../src/Engine/RFillGeom.h"
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            exit(1);                                                                                                   \
        }                                                                                                              \
    } while (0)
int main(void)
{
    RFillRect t = {0, 0, 40, 20};
    RFillRect r = RFillCentre(t, (100u << 16) | 200);
    CHECK(r.left == 180 && r.right == 220 && r.top == 90 && r.bottom == 110);
    RFillRect odd = {0, 0, 5, 3};
    r = RFillCentre(odd, (10u << 16) | 10);
    CHECK(r.left == 8 && r.right == 13 && r.top == 9 && r.bottom == 12);
    int16_t h, v;
    RFillSplitPoint(0xfffe0003u, &h, &v);
    CHECK(h == 3 && v == -2 && RFillRecordSize == 888);
    RGradientStop in[3] = {{1, 2}, {3, 4}, {5, 6}}, out[8];
    int16_t last = 0;
    CHECK(RGradientCopyStops(in, 3, out, &last) == 3 && last == 2 && out[2].a == 5 && out[1].b == 4);
    CHECK(RGradientCopyStops(in, 9, out, &last) == 0);
    RFillRect p = {10, 20, 30, 40}, q = {15, 25, 35, 45};
    RFillOriginShift(&p, &q);
    CHECK(p.left == 0 && p.top == 0 && p.right == 20 && q.left == 5 && q.bottom == 25);
    RFillRect m = {0, 0, 10, 10};
    RRectMoveBy(&m, (7u << 16) | 5, 2, 3);
    CHECK(m.left == 3 && m.right == 13 && m.top == 4 && m.bottom == 14);
    int16_t d[3];
    RParticleDefaults(d);
    CHECK(d[0] == 5 && d[1] == 10 && d[2] == 50);
    float fx, fy;
    int16_t ph, pv;
    RParticleSetPosition(0xfff90004u, &fx, &fy, &ph, &pv);
    CHECK(fx == 4.0f && ph == 4 && pv == -7);
    RCrossRect cv, ch;
    RCrosshairRects(10, 20, 30, 60, &cv, &ch);
    CHECK(cv.x == 10 && cv.h == 20 && cv.w == 0.5f && ch.y == 20 && ch.w == 40 && ch.h == 0.5f);
    RRingCursor rc;
    CHECK(!RRingCursorGeom(0, 0, 5, 5, &rc) && RRingCursorGeom(0, 0, 20, 10, &rc));
    CHECK(rc.cx == 11 && rc.cy == 6 && rc.outerR == 10 && rc.innerR > 9.29f && rc.innerR < 9.31f);
    int16_t ch2, cv2;
    RToolCentre(-3, 4, 8, 9, &ch2, &cv2);
    CHECK(ch2 == 2 && cv2 == 6);
    uint32_t dl = 100;
    CHECK(!RRepeatGate(100, &dl, 30) && RRepeatGate(101, &dl, 30) && dl == 130 && RTreeRecordSize == 0xdd8);
    uint32_t lastPt = (5u << 16) | 5;
    CHECK(RMoveFilter(0, 3, &lastPt, (5u << 16) | 5) == RMoveDot);
    CHECK(RMoveFilter(1, 3, &lastPt, (5u << 16) | 5) == RMoveIgnore);
    CHECK(RMoveFilter(1, 3, &lastPt, (6u << 16) | 7) == RMoveIgnore && lastPt == ((5u << 16) | 5));
    CHECK(RMoveFilter(1, 3, &lastPt, (5u << 16) | 9) == RMoveSegment && lastPt == ((5u << 16) | 9));
    CHECK(RMoveFilter(0, 3, &lastPt, (1u << 16) | 1) == RMoveSegment);
    int16_t cs[4];
    RStoreCorners(0x00020001u, 0x00040003u, cs);
    CHECK(cs[0] == 3 && cs[1] == 4 && cs[2] == 1 && cs[3] == 2);
    RFillRect tr = {0, 0, 10, 6}, vw = {5, 8, 105, 68}, sc = {0, 0, 640, 480};
    RFillRect prv = RToolPreviewRect(tr, vw, sc);
    CHECK(prv.left == -7 && prv.top == 1 - 60 + 3 && prv.right == (105 + 640 - 1 - 5) - 5 && prv.bottom == 480 + 2 + 3);
    CHECK(RToolFlagSet(1) && !RToolFlagSet(0));
    RFillRect fr = {0, 0, 400, 600}, scr = {0, 0, 100, 100};
    RFillRect g1 = RGridCellFit(fr, 1, scr); /* cell 100 x 100: already square, nothing to trim */
    CHECK(g1.left == 0 && g1.right == 100 && g1.top == 0 && g1.bottom == 100);
    RFillRect g8 = RGridCellFit(fr, 8, scr);
    CHECK(g8.left == 300 && g8.top == 100 && g8.right == 400 && g8.bottom == 200);
    RFillRect g24 = RGridCellFit(fr, 24, scr);
    CHECK(g24.left == 300 && g24.top == 500);
    RFillRect wide = {0, 0, 400, 300}, sq = {0, 0, 10, 20}; /* cell 100 x 50 into a 10 x 20 screen */
    RFillRect gw = RGridCellFit(wide, 2, sq);
    CHECK(gw.left == 100 + 37 && gw.right == 200 - 37 + 0 - 0 + 0 && gw.top == 0 && gw.bottom == 50);
    printf("rfillgeom ok\n");
    return 0;
}
