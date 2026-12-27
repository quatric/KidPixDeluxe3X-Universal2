// Rect and Point calls of QuickDraw, with the original semantics (Rect = top, left, bottom, right in 16 bits;
// an empty rect has bottom <= top or right <= left). Prefixed QD so they coexist with the system's own.
#ifndef QDRECT_H
#define QDRECT_H
#include <stdbool.h>
#include <stdint.h>

typedef struct {
    int16_t v, h;
} QDPoint;
typedef struct {
    int16_t top, left, bottom, right;
} QDRect;

void QDSetRect(QDRect *r, int16_t left, int16_t top, int16_t right, int16_t bottom);
void QDOffsetRect(QDRect *r, int16_t dh, int16_t dv);
void QDInsetRect(QDRect *r, int16_t dh, int16_t dv);
bool QDSectRect(const QDRect *a, const QDRect *b, QDRect *out); // false (and out = 0) when they do not overlap
void QDUnionRect(const QDRect *a, const QDRect *b, QDRect *out);
bool QDEmptyRect(const QDRect *r);
bool QDEqualRect(const QDRect *a, const QDRect *b);
bool QDPtInRect(QDPoint p, const QDRect *r);
void QDPt2Rect(QDPoint a, QDPoint b, QDRect *out);
void QDAddPt(QDPoint src, QDPoint *dst);
void QDSubPt(QDPoint src, QDPoint *dst);
bool QDEqualPt(QDPoint a, QDPoint b);
#endif
