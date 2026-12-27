#include <stdio.h>
#include "../src/QuickDraw/QDText.h"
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
    QDRect b;
    QDSetRect(&b, 0, 0, 120, 60);
    QDPixMap pm;
    QDGrafPort port;
    QDNewPixMap(&pm, &b);
    QDOpenPort(&port, &pm);
    QDEraseRect(&port, &b);
    QDTextSize(24);
    CHECK(QDStringWidth("MM") > QDStringWidth("M") && QDStringWidth("") == 0);
    CHECK(QDFontAscent() > 10 && QDFontDescent() > 2);
    { // the face: bold is wider than plain, the underline bit alone does not change the glyphs, the face resets to
      // plain
        int plain = QDStringWidth("Kid Pix");
        QDTextFace(1);
        CHECK(QDTextGetFace() == 1 && QDStringWidth("Kid Pix") > plain);
        QDTextFace(4);
        CHECK(QDStringWidth("Kid Pix") == plain);
        QDTextFace(0xff);
        CHECK(QDTextGetFace() == 7);
        QDTextFace(0);
        CHECK(QDStringWidth("Kid Pix") == plain);
    }
    QDMoveTo(&port, 10, 40);
    QDDrawString(&port, "Kid");
    int ink = 0, above = 0, below = 0, left = 0;
    for (int v = 0; v < 60; v++)
        for (int h = 0; h < 120; h++)
            if (*QDPixelAddr(&pm, h, v) == 0xff000000) {
                ink++;
                if (v > 41 + QDFontDescent()) below++;
                if (v < 40 - QDFontAscent() - 1) above++;
                if (h < 9) left++;
            }
    CHECK(ink > 40 && above == 0 && below == 0 && left == 0);
    CHECK(port.penLoc.h > 10 + 20 && port.penLoc.v == 40); // the pen moved past the text, same baseline
    // a clip region hides the text
    QDRegion *clip = QDNewRgn();
    QDRect c;
    QDSetRect(&c, 0, 0, 5, 5);
    QDRectRgn(clip, &c);
    QDEraseRect(&port, &b);
    QDSetPortClip(&port, clip);
    QDMoveTo(&port, 10, 40);
    QDDrawString(&port, "Kid");
    int clipped = 0;
    for (int v = 0; v < 60; v++)
        for (int h = 0; h < 120; h++)
            clipped += *QDPixelAddr(&pm, h, v) == 0xff000000;
    CHECK(clipped == 0);
    QDDisposeRgn(clip);
    QDDisposePixMap(&pm);
    printf(fails ? "%d failures\n" : "all passed\n", fails);
    return fails != 0;
}
