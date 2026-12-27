#include <stdio.h>
#include "../src/QuickDraw/QDPicture.h"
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
    QDRect frame;
    QDSetRect(&frame, 0, 0, 10, 10);
    QDPicture *pic = QDOpenPicture(&frame);
    QDRect box;
    QDSetRect(&box, 2, 2, 6, 6);
    QDPicForeColor(pic, 0xffff0000);
    QDPicPaintRect(pic, &box);
    QDPicForeColor(pic, 0xff0000ff);
    QDPicLine(pic, (QDPoint){8, 0}, (QDPoint){8, 9}); // a vertical line at v = 8
    QDClosePicture(pic);
    QDPicPaintRect(pic, &box); // ignored: the picture is closed
    CHECK(QDPictureOpCount(pic) == 4);
    QDRect world;
    QDSetRect(&world, 0, 0, 40, 40);
    QDGWorld *w = QDNewGWorld(&world);
    QDEraseRect(&w->port, &world);
    w->port.foreColor = 0xff00ff00; // the caller's colour must survive DrawPicture
    QDRect same = {0, 0, 10, 10};
    QDDrawPicture(pic, &w->port, &same);
    CHECK(px(w, 3, 3) == 0xffff0000 && px(w, 7, 3) == 0xffffffff && px(w, 5, 8) == 0xff0000ff);
    CHECK(w->port.foreColor == 0xff00ff00 && w->port.penH == 1);
    // scaled 3x into a different place: the red box covers 6..18 at the new origin
    QDEraseRect(&w->port, &world);
    QDRect big;
    QDSetRect(&big, 10, 10, 40, 40);
    QDDrawPicture(pic, &w->port, &big);
    CHECK(px(w, 10 + 7, 10 + 7) == 0xffff0000 && px(w, 10 + 5, 10 + 5) == 0xffffffff &&
          px(w, 10 + 19, 10 + 7) == 0xffffffff);
    CHECK(px(w, 20, 10 + 24) == 0xff0000ff); // the line at v = 8 became v = 24
    // polygons and ovals replay too
    QDPicture *p2 = QDOpenPicture(&frame);
    QDPoint tri[3] = {{0, 0}, {10, 0}, {0, 10}};
    QDPicForeColor(p2, 0xff112233);
    QDPicPaintPoly(p2, tri, 3);
    QDRect all;
    QDSetRect(&all, 0, 0, 10, 10);
    QDPicPaintOval(p2, &all);
    QDClosePicture(p2);
    QDEraseRect(&w->port, &world);
    QDDrawPicture(p2, &w->port, &same);
    CHECK(px(w, 1, 1) == 0xff112233 && px(w, 5, 5) == 0xff112233 && px(w, 9, 9) == 0xffffffff);
    // CopyBits keeps its own copy of the pixels, so later changes to the source do not alter the picture
    QDGWorld *srcw = QDNewGWorld(&frame);
    QDFillPixRect(QDGetGWorldPixMap(srcw), &frame, 0xff445566);
    QDPicture *p3 = QDOpenPicture(&frame);
    QDPicCopyBits(p3, QDGetGWorldPixMap(srcw), &frame, &frame, QDSrcCopy);
    QDPicDrawString(p3, (QDPoint){9, 0}, "MM", "Helvetica", 9);
    QDClosePicture(p3);
    QDFillPixRect(QDGetGWorldPixMap(srcw), &frame, 0);
    QDEraseRect(&w->port, &world);
    w->port.foreColor = 0xff000000;
    QDDrawPicture(p3, &w->port, &same);
    int blue = 0;
    for (int v = 0; v < 10; v++)
        for (int h = 0; h < 10; h++)
            blue += px(w, h, v) == 0xff445566;
    int dark = 0;
    for (int v = 0; v < 10; v++)
        for (int h = 0; h < 10; h++)
            dark += px(w, h, v) == 0xff000000;
    CHECK(blue > 50 && dark > 5);
    QDKillPicture(p3);
    QDDisposeGWorld(srcw);
    QDKillPicture(pic);
    QDKillPicture(p2);
    QDDisposeGWorld(w);
    printf(fails ? "%d failures\n" : "all passed\n", fails);
    return fails != 0;
}
