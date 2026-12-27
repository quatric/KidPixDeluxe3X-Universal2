#include <stdio.h>
#include "../src/QuickDraw/QDPixMap.h"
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
    QDRect b = {0, 0, 8, 8}, r;
    QDPixMap a, d;
    CHECK(QDNewPixMap(&a, &b) && QDNewPixMap(&d, &b));
    QDSetRect(&r, 0, 0, 4, 4);
    QDFillPixRect(&a, &r, 0xff112233);
    CHECK(*QDPixelAddr(&a, 3, 3) == 0xff112233 && *QDPixelAddr(&a, 4, 4) == 0 && QDPixelAddr(&a, 9, 9) == NULL);
    // srcCopy, 1:1
    QDRect dr;
    QDSetRect(&dr, 4, 4, 8, 8);
    QDCopyBits(&a, &d, &r, &dr, QDSrcCopy, NULL);
    CHECK(*QDPixelAddr(&d, 4, 4) == 0xff112233 && *QDPixelAddr(&d, 7, 7) == 0xff112233 && *QDPixelAddr(&d, 3, 3) == 0);
    // stretch 4x4 -> 8x8
    QDRect all = {0, 0, 8, 8};
    QDFillPixRect(&d, &all, 0);
    QDCopyBits(&a, &d, &r, &all, QDSrcCopy, NULL);
    CHECK(*QDPixelAddr(&d, 7, 7) == 0xff112233 && *QDPixelAddr(&d, 0, 0) == 0xff112233);
    // modes
    QDFillPixRect(&d, &all, 0x00ff00ff);
    QDCopyBits(&a, &d, &r, &r, QDSrcXor, NULL);
    CHECK(*QDPixelAddr(&d, 0, 0) == (0x00ff00ffu ^ 0xff112233u));
    QDFillPixRect(&d, &all, 0xffffffff);
    QDCopyBits(&a, &d, &r, &r, QDSrcBic, NULL);
    CHECK(*QDPixelAddr(&d, 0, 0) == (0xffffffffu & ~0xff112233u));
    QDFillPixRect(&d, &all, 0);
    QDCopyBits(&a, &d, &r, &r, QDNotSrcCopy, NULL);
    CHECK(*QDPixelAddr(&d, 0, 0) == ~0xff112233u);
    // the engine's mode 8 is QuickDraw's transparent: source pixels equal to white are left alone
    CHECK(QDEngineTransferMode(8) == QDTransparent && QDEngineTransferMode(0) == QDSrcCopy &&
          QDEngineTransferMode(2) == QDSrcOr);
    QDFillPixRect(&d, &all, 0x00ff00ff);
    QDCopyBits(&a, &d, &r, &r, QDEngineTransferMode(8), NULL);
    CHECK(*QDPixelAddr(&d, 0, 0) == 0xff112233u);
    QDFillPixRect(&a, &r, 0xffffffff);
    QDFillPixRect(&d, &all, 0x00ff00ff);
    QDCopyBits(&a, &d, &r, &r, QDEngineTransferMode(8), NULL);
    CHECK(*QDPixelAddr(&d, 0, 0) == 0x00ff00ffu);
    QDFillPixRect(&a, &r, 0xff112233);
    // mask region: only one column is written
    QDRegion *m = QDNewRgn();
    QDRect col = {0, 1, 4, 2};
    QDRectRgn(m, &col);
    QDFillPixRect(&d, &all, 0);
    QDCopyBits(&a, &d, &r, &r, QDSrcCopy, m);
    CHECK(*QDPixelAddr(&d, 1, 2) == 0xff112233 && *QDPixelAddr(&d, 0, 2) == 0 && *QDPixelAddr(&d, 2, 2) == 0);
    // overlapping blit within one map moves the content intact
    QDRect s2 = {0, 0, 4, 4}, d2 = {0, 2, 4, 6};
    QDCopyBits(&a, &a, &s2, &d2, QDSrcCopy, NULL);
    CHECK(*QDPixelAddr(&a, 5, 3) == 0xff112233 && *QDPixelAddr(&a, 2, 0) == 0xff112233);
    // a destination partly outside the map is clipped
    QDRect off = {6, 6, 10, 10};
    QDCopyBits(&a, &d, &r, &off, QDSrcCopy, NULL);
    CHECK(*QDPixelAddr(&d, 7, 7) == 0xff112233);
    QDDisposeRgn(m);
    QDDisposePixMap(&a);
    QDDisposePixMap(&d);
    printf(fails ? "%d failures\n" : "all passed\n", fails);
    return fails != 0;
}
