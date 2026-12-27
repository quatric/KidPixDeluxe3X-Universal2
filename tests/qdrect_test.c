#include <stdio.h>
#include "../src/QuickDraw/QDRect.h"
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
    QDRect a, b, o;
    QDSetRect(&a, 10, 20, 50, 60);
    CHECK(a.left == 10 && a.top == 20 && a.right == 50 && a.bottom == 60);
    QDSetRect(&b, 40, 50, 90, 90);
    CHECK(QDSectRect(&a, &b, &o) && o.left == 40 && o.top == 50 && o.right == 50 && o.bottom == 60);
    QDSetRect(&b, 50, 20, 90, 60); // touching edges do not overlap
    CHECK(!QDSectRect(&a, &b, &o) && QDEmptyRect(&o));
    QDUnionRect(&a, &b, &o);
    CHECK(o.left == 10 && o.right == 90 && o.top == 20 && o.bottom == 60);
    QDPoint p = {30, 10};
    CHECK(QDPtInRect(p, &a) && !QDPtInRect((QDPoint){20, 50}, &a)); // right and bottom edges are outside
    QDOffsetRect(&a, 5, -5);
    CHECK(a.left == 15 && a.top == 15 && a.right == 55 && a.bottom == 55);
    QDInsetRect(&a, 30, 0);
    CHECK(QDEmptyRect(&a) && a.left == 0 && a.right == 0);
    QDPt2Rect((QDPoint){9, 3}, (QDPoint){1, 8}, &o);
    CHECK(o.left == 3 && o.right == 8 && o.top == 1 && o.bottom == 9);
    QDPoint q = {1, 2};
    QDAddPt((QDPoint){3, 4}, &q);
    CHECK(q.v == 4 && q.h == 6);
    QDSubPt((QDPoint){3, 4}, &q);
    CHECK(QDEqualPt(q, (QDPoint){1, 2}));
    printf(fails ? "%d failures\n" : "all passed\n", fails);
    return fails != 0;
}
