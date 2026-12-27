#include <stdio.h>
#include "../src/QuickDraw/QDGrafPort.h"
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
static uint32_t px(QDPixMap *pm, int h, int v)
{
    return *QDPixelAddr(pm, (int16_t)h, (int16_t)v);
}
int main(void)
{
    QDRect b = {0, 0, 40, 40}, r;
    QDPixMap pm;
    QDGrafPort port;
    QDNewPixMap(&pm, &b);
    QDOpenPort(&port, &pm);
    QDEraseRect(&port, &b);
    CHECK(px(&pm, 5, 5) == 0xffffffff);
    // a horizontal and a diagonal line, 1x1 pen, ends included
    port.foreColor = 0xffff0000;
    QDMoveTo(&port, 2, 3);
    QDLineTo(&port, 10, 3);
    CHECK(px(&pm, 2, 3) == 0xffff0000 && px(&pm, 10, 3) == 0xffff0000 && px(&pm, 11, 3) == 0xffffffff &&
          port.penLoc.h == 10);
    QDMoveTo(&port, 0, 10);
    QDLineTo(&port, 9, 19);
    CHECK(px(&pm, 4, 14) == 0xffff0000 && px(&pm, 9, 19) == 0xffff0000 && px(&pm, 5, 14) == 0xffffffff);
    // thick pen hangs right and down from the point
    QDPenSize(&port, 3, 2);
    QDMoveTo(&port, 20, 20);
    QDLineTo(&port, 20, 20);
    CHECK(px(&pm, 22, 21) == 0xffff0000 && px(&pm, 23, 20) == 0xffffffff && px(&pm, 20, 22) == 0xffffffff);
    // frame is inside the rect; paint covers it; invert twice restores
    QDPenSize(&port, 1, 1);
    port.foreColor = 0xff0000ff;
    QDSetRect(&r, 25, 25, 35, 35);
    QDFrameRect(&port, &r);
    CHECK(px(&pm, 25, 25) == 0xff0000ff && px(&pm, 34, 34) == 0xff0000ff && px(&pm, 30, 30) == 0xffffffff &&
          px(&pm, 35, 35) == 0xffffffff);
    QDInvertRect(&port, &r);
    QDInvertRect(&port, &r);
    CHECK(px(&pm, 25, 25) == 0xff0000ff && px(&pm, 30, 30) == 0xffffffff);
    // clip region confines drawing
    QDRegion *clip = QDNewRgn();
    QDRect cr;
    QDSetRect(&cr, 0, 0, 40, 5);
    QDRectRgn(clip, &cr);
    QDSetPortClip(&port, clip);
    QDSetRect(&r, 0, 0, 40, 40);
    port.foreColor = 0xff00ff00;
    QDPaintRect(&port, &r);
    CHECK(px(&pm, 20, 2) == 0xff00ff00 && px(&pm, 20, 6) != 0xff00ff00);
    QDSetPortClip(&port, NULL);
    QDDisposeRgn(clip);
    // ovals: centre in, corner out; frame leaves the middle
    QDEraseRect(&port, &b);
    port.foreColor = 0xff000000;
    QDSetRect(&r, 0, 0, 20, 20);
    QDPaintOval(&port, &r);
    CHECK(px(&pm, 10, 10) == 0xff000000 && px(&pm, 0, 0) == 0xffffffff && px(&pm, 10, 0) == 0xff000000);
    QDEraseRect(&port, &b);
    QDFrameOval(&port, &r);
    CHECK(px(&pm, 10, 10) == 0xffffffff && px(&pm, 10, 0) == 0xff000000 && px(&pm, 0, 10) == 0xff000000);
    // xor pen
    port.penMode = QDSrcXor;
    port.foreColor = 0x00ffffff;
    QDEraseRect(&port, &b);
    QDSetRect(&r, 1, 1, 3, 3);
    QDPaintRect(&port, &r);
    CHECK(px(&pm, 1, 1) == (0xffffffffu ^ 0x00ffffffu));
    QDDisposePixMap(&pm);
    printf(fails ? "%d failures\n" : "all passed\n", fails);
    return fails != 0;
}
