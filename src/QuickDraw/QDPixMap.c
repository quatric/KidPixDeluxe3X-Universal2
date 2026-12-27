#include "QDPixMap.h"
#include <stdlib.h>

bool QDNewPixMap(QDPixMap *pm, const QDRect *bounds)
{
    if (QDEmptyRect(bounds)) return false;
    size_t w = (size_t)(bounds->right - bounds->left), h = (size_t)(bounds->bottom - bounds->top);
    pm->pixels = calloc(w * h, sizeof(uint32_t));
    if (!pm->pixels) return false;
    pm->rowWords = w;
    pm->bounds = *bounds;
    pm->owned = true;
    return true;
}

void QDDisposePixMap(QDPixMap *pm)
{
    if (pm->owned) free(pm->pixels);
    pm->pixels = NULL;
    pm->owned = false;
}

uint32_t *QDPixelAddr(const QDPixMap *pm, int16_t h, int16_t v)
{
    if (!QDPtInRect((QDPoint){v, h}, &pm->bounds)) return NULL;
    return pm->pixels + (size_t)(v - pm->bounds.top) * pm->rowWords + (size_t)(h - pm->bounds.left);
}

void QDFillPixRect(QDPixMap *pm, const QDRect *r, uint32_t color)
{
    QDRect c;
    if (!QDSectRect(r, &pm->bounds, &c)) return;
    for (int v = c.top; v < c.bottom; v++)
        for (int h = c.left; h < c.right; h++)
            *QDPixelAddr(pm, h, v) = color;
}

int QDEngineTransferMode(int engineMode)
{
    static const int table[10] = {0, 7, 1, 2, 4, 3, 5, 6, QDTransparent, QDDitherCopy};
    return engineMode >= 0 && engineMode < 10 ? table[engineMode] : QDSrcCopy;
}

static uint32_t transfer(uint32_t s, uint32_t d, int mode)
{
    if (mode == QDTransparent) return (s & 0x00ffffff) == 0x00ffffff ? d : s;
    if (mode == QDDitherCopy) return s;
    mode &= 7;
    if (mode >= QDNotSrcCopy) s = ~s;
    switch (mode & 3) {
    case 0:
        return s;
    case 1:
        return s | d;
    case 2:
        return s ^ d;
    default:
        return d & ~s;
    }
}

void QDCopyBits(const QDPixMap *src, QDPixMap *dst, const QDRect *srcRect, const QDRect *dstRect, int mode,
                const QDRegion *mask)
{
    if (QDEmptyRect(srcRect) || QDEmptyRect(dstRect)) return;
    int sw = srcRect->right - srcRect->left, sh = srcRect->bottom - srcRect->top;
    int dw = dstRect->right - dstRect->left, dh = dstRect->bottom - dstRect->top;
    QDRect visible;
    if (!QDSectRect(dstRect, &dst->bounds, &visible)) return;
    // Copy through a snapshot of the source rows when both maps share pixels (overlapping blits).
    size_t count = (size_t)sw * sh;
    uint32_t *snap = malloc(count * sizeof(uint32_t));
    if (!snap) return;
    for (int y = 0; y < sh; y++)
        for (int x = 0; x < sw; x++) {
            uint32_t *p = QDPixelAddr(src, srcRect->left + x, srcRect->top + y);
            snap[(size_t)y * sw + x] = p ? *p : 0;
        }
    for (int v = visible.top; v < visible.bottom; v++) {
        int sy = (int)(((long)(v - dstRect->top) * sh) / dh);
        for (int h = visible.left; h < visible.right; h++) {
            if (mask && !QDPtInRgn((QDPoint){(int16_t)v, (int16_t)h}, mask)) continue;
            int sx = (int)(((long)(h - dstRect->left) * sw) / dw);
            uint32_t *d = QDPixelAddr(dst, h, v);
            *d = transfer(snap[(size_t)sy * sw + sx], *d, mode);
        }
    }
    free(snap);
}
