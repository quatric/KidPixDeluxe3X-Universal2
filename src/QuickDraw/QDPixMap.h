// 32-bit pixel maps and CopyBits. A pixel is 0xAARRGGBB (QuickDraw's 32-bit direct pixels, alpha unused by
// the transfer modes). CopyBits stretches by nearest neighbour when the rects differ in size and honours an
// optional mask region (in destination coordinates).
#ifndef QDPIXMAP_H
#define QDPIXMAP_H
#include "QDRegion.h"

typedef struct {
    uint32_t *pixels;
    size_t rowWords; // words per row (QuickDraw's rowBytes / 4)
    QDRect bounds;   // the coordinate system of the map
    bool owned;
} QDPixMap;

enum {
    QDTransparent = 36,
    QDDitherCopy = 64
}; // transparent: source pixels equal to the background (white) are not drawn
enum {
    QDSrcCopy = 0,
    QDSrcOr = 1,
    QDSrcXor = 2,
    QDSrcBic = 3,
    QDNotSrcCopy = 4,
    QDNotSrcOr = 5,
    QDNotSrcXor = 6,
    QDNotSrcBic = 7
};

bool QDNewPixMap(QDPixMap *pm, const QDRect *bounds);
void QDDisposePixMap(QDPixMap *pm);
uint32_t *QDPixelAddr(const QDPixMap *pm, int16_t h, int16_t v); // NULL outside the bounds
void QDFillPixRect(QDPixMap *pm, const QDRect *r, uint32_t color);
// The engine's own transfer mode numbers (the port blit, FUN_00232068 -> FUN_00230c32, looks them up in a 10-entry
// table at 0x296d16) as QuickDraw modes: 0 srcCopy, 1 -> 7, 2 -> 1, 3 -> 2, 4 -> 4, 5 -> 3, 6 -> 5, 7 -> 6, 8 ->
// transparent (36), 9 -> ditherCopy (64).
int QDEngineTransferMode(int engineMode);
void QDCopyBits(const QDPixMap *src, QDPixMap *dst, const QDRect *srcRect, const QDRect *dstRect, int mode,
                const QDRegion *mask);
#endif
