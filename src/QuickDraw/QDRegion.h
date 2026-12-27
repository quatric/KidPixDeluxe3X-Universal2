// QuickDraw regions as a set of disjoint rectangles. Union, intersection, difference and xor are computed on
// the grid of distinct edge coordinates of both operands, so results are exact for any rectangle sets.
#ifndef QDREGION_H
#define QDREGION_H
#include "QDRect.h"
#include <stddef.h>

typedef struct QDRegion QDRegion;

QDRegion *QDNewRgn(void);
void QDDisposeRgn(QDRegion *r);
void QDSetEmptyRgn(QDRegion *r);
void QDRectRgn(QDRegion *r, const QDRect *rect);
void QDCopyRgn(const QDRegion *src, QDRegion *dst);
void QDOffsetRgn(QDRegion *r, int16_t dh, int16_t dv);
void QDUnionRgn(const QDRegion *a, const QDRegion *b, QDRegion *out);
void QDSectRgn(const QDRegion *a, const QDRegion *b, QDRegion *out);
void QDDiffRgn(const QDRegion *a, const QDRegion *b, QDRegion *out);
void QDXorRgn(const QDRegion *a, const QDRegion *b, QDRegion *out);
bool QDEmptyRgn(const QDRegion *r);
bool QDEqualRgn(const QDRegion *a, const QDRegion *b);
bool QDPtInRgn(QDPoint p, const QDRegion *r);
bool QDRectInRgn(const QDRect *rect, const QDRegion *r); // true when the rect shares a pixel with the region
void QDGetRgnBounds(const QDRegion *r, QDRect *bounds);
size_t QDRgnRectCount(const QDRegion *r);
long QDRgnArea(const QDRegion *r);
#endif
