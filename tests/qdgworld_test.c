#include <stdio.h>
#include "../src/QuickDraw/QDGWorld.h"
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
static uint32_t px(QDGWorld *w, int h, int v)
{
    return *QDPixelAddr(QDGetGWorldPixMap(w), (int16_t)h, (int16_t)v);
}
int main(void)
{
    QDRect b;
    QDSetRect(&b, 0, 0, 30, 30);
    QDRect empty = {0, 0, 0, 0};
    CHECK(QDNewGWorld(&empty) == NULL);
    QDGWorld *w = QDNewGWorld(&b);
    CHECK(w && px(w, 5, 5) == 0);
    QDEraseRect(&w->port, &b);
    w->port.foreColor = 0xffff0000;
    // triangle (0,0) (20,0) (0,20): inside at (3,3), outside at (15,15)
    QDPoint tri[3] = {{0, 0}, {0, 20}, {20, 0}}; // {v, h}
    QDPaintPoly(&w->port, tri, 3);
    CHECK(px(w, 3, 3) == 0xffff0000 && px(w, 15, 15) == 0xffffffff && px(w, 18, 0) == 0xffff0000);
    // a concave L keeps its notch empty
    QDEraseRect(&w->port, &b);
    QDPoint concave[6] = {{0, 0}, {10, 0}, {10, 10}, {4, 10}, {4, 4}, {0, 4}}; // v,h: an L, wide at the bottom
    QDPaintPoly(&w->port, concave, 6);
    CHECK(px(w, 2, 2) == 0xffff0000 && px(w, 8, 8) == 0xffff0000 && px(w, 8, 2) == 0xffffffff);
    // round rect: the corner pixel is out, the middle of an edge is in
    QDEraseRect(&w->port, &b);
    QDSetRect(&b, 0, 0, 30, 30);
    QDRect rr;
    QDSetRect(&rr, 2, 2, 22, 22);
    QDPaintRoundRect(&w->port, &rr, 10, 10);
    CHECK(px(w, 2, 2) == 0xffffffff && px(w, 12, 2) == 0xffff0000 && px(w, 12, 12) == 0xffff0000);
    // updating the bounds keeps pixels where the old and new overlap
    QDRect bigger;
    QDSetRect(&bigger, 0, 0, 50, 50);
    QDUpdateGWorld(w, &bigger);
    CHECK(px(w, 12, 12) == 0xffff0000 && px(w, 40, 40) == 0 && w->port.pixMap == &w->pixMap);
    QDDisposeGWorld(w);
    printf(fails ? "%d failures\n" : "all passed\n", fails);
    return fails != 0;
}
