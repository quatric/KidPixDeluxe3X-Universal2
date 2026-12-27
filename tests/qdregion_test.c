#include <stdio.h>
#include "../src/QuickDraw/QDRegion.h"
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
    QDRegion *a = QDNewRgn(), *b = QDNewRgn(), *o = QDNewRgn();
    QDRect ra = {0, 0, 10, 10}, rb = {5, 5, 15, 15}, bounds;
    QDRectRgn(a, &ra);
    QDRectRgn(b, &rb);
    CHECK(QDRgnArea(a) == 100 && !QDEmptyRgn(a));
    QDSectRgn(a, b, o);
    QDGetRgnBounds(o, &bounds);
    CHECK(QDRgnArea(o) == 25 && bounds.top == 5 && bounds.left == 5 && bounds.bottom == 10 && bounds.right == 10);
    QDUnionRgn(a, b, o);
    CHECK(QDRgnArea(o) == 175 && QDPtInRgn((QDPoint){12, 12}, o) && !QDPtInRgn((QDPoint){12, 2}, o));
    QDDiffRgn(a, b, o);
    CHECK(QDRgnArea(o) == 75 && QDPtInRgn((QDPoint){1, 1}, o) && !QDPtInRgn((QDPoint){7, 7}, o));
    QDXorRgn(a, b, o);
    CHECK(QDRgnArea(o) == 150);
    QDSectRgn(a, a, a); // in place
    CHECK(QDRgnArea(a) == 100 && QDRgnRectCount(a) == 1);
    QDRect hole = {2, 2, 8, 8};
    QDRegion *h = QDNewRgn();
    QDRectRgn(h, &hole);
    QDDiffRgn(a, h, o); // a ring: 100 - 36
    CHECK(QDRgnArea(o) == 64 && !QDPtInRgn((QDPoint){4, 4}, o) && QDPtInRgn((QDPoint){0, 0}, o));
    QDRegion *back = QDNewRgn();
    QDUnionRgn(o, h, back);
    CHECK(QDEqualRgn(back, a) && QDRgnRectCount(back) == 1); // merged back to one rectangle
    QDOffsetRgn(back, 3, -3);
    QDGetRgnBounds(back, &bounds);
    CHECK(bounds.left == 3 && bounds.top == -3 && bounds.right == 13 && bounds.bottom == 7);
    QDRect far = {50, 50, 60, 60};
    CHECK(!QDRectInRgn(&far, a) && QDRectInRgn(&rb, a));
    QDSetEmptyRgn(a);
    CHECK(QDEmptyRgn(a) && QDRgnArea(a) == 0);
    QDDisposeRgn(a);
    QDDisposeRgn(b);
    QDDisposeRgn(o);
    QDDisposeRgn(h);
    QDDisposeRgn(back);
    printf(fails ? "%d failures\n" : "all passed\n", fails);
    return fails != 0;
}
