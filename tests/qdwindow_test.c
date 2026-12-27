#include <stdio.h>
#include "../src/QuickDraw/QDWindow.h"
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
    QDRect ra, rb;
    QDSetRect(&ra, 100, 100, 300, 300);
    QDSetRect(&rb, 200, 200, 400, 400);
    int tagA = 1, tagB = 2;
    QDWindow *a = QDNewWindow(&ra, "A", true, true, &tagA), *b = QDNewWindow(&rb, "B", true, false, &tagB), *hit;
    CHECK(QDFrontWindow() == b && QDNextWindow(b) == a && *(int *)QDGetWRefCon(a) == 1);
    // content hit tests prefer the front window; the title bar belongs to its window
    CHECK(QDFindWindow((QDPoint){250, 250}, &hit) == QDInContent && hit == b);
    CHECK(QDFindWindow((QDPoint){150, 150}, &hit) == QDInContent && hit == a);
    CHECK(QDFindWindow((QDPoint){90, 110}, &hit) == QDInGoAway &&
          hit == a); // v 90 is in A's title bar, near its left edge
    CHECK(QDFindWindow((QDPoint){90, 250}, &hit) == QDInDrag && hit == a);
    CHECK(QDFindWindow((QDPoint){50, 50}, &hit) == QDInDesk && hit == NULL);
    // a new window is fully dirty; EndUpdate clears it
    CHECK(QDRgnArea(QDWindowUpdateRgn(a)) == 200 * 200);
    QDEndUpdate(a);
    QDEndUpdate(b);
    CHECK(QDEmptyRgn(QDWindowUpdateRgn(a)));
    // moving the front window dirties the part of A it used to cover
    QDMoveWindow(b, 600, 200);
    CHECK(QDRgnArea(QDWindowUpdateRgn(a)) == 100 * 100 && QDEmptyRgn(QDWindowUpdateRgn(b)));
    QDRect got;
    QDGetWindowContent(b, &got);
    CHECK(got.left == 600 && got.top == 200 && got.right == 800 && got.bottom == 400);
    // selecting A brings it to the front; hiding it uncovers B
    QDEndUpdate(a);
    QDSelectWindow(a);
    CHECK(QDFrontWindow() == a && QDNextWindow(a) == b);
    QDMoveWindow(b, 250, 250);
    QDEndUpdate(a);
    QDEndUpdate(b);
    QDHideWindow(a);
    CHECK(QDFrontWindow() == b && !QDIsWindowVisible(a) &&
          QDRgnArea(QDWindowUpdateRgn(b)) == 50 * 50); // the corner of B that A used to cover
    QDShowWindow(a);
    CHECK(QDFrontWindow() == a);
    QDSendBehind(a, NULL);
    CHECK(QDFrontWindow() == b && QDNextWindow(b) == a && QDNextWindow(a) == NULL);
    QDDisposeWindow(a);
    QDDisposeWindow(b);
    CHECK(QDFrontWindow() == NULL);
    printf(fails ? "%d failures\n" : "all passed\n", fails);
    return fails != 0;
}
