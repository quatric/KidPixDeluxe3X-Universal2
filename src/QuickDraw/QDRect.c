#include "QDRect.h"

void QDSetRect(QDRect *r, int16_t left, int16_t top, int16_t right, int16_t bottom)
{
    r->left = left;
    r->top = top;
    r->right = right;
    r->bottom = bottom;
}

void QDOffsetRect(QDRect *r, int16_t dh, int16_t dv)
{
    r->left += dh;
    r->right += dh;
    r->top += dv;
    r->bottom += dv;
}

void QDInsetRect(QDRect *r, int16_t dh, int16_t dv)
{
    r->left += dh;
    r->right -= dh;
    r->top += dv;
    r->bottom -= dv;
    if (QDEmptyRect(r)) r->left = r->top = r->right = r->bottom = 0;
}

bool QDEmptyRect(const QDRect *r)
{
    return r->bottom <= r->top || r->right <= r->left;
}

bool QDEqualRect(const QDRect *a, const QDRect *b)
{
    return a->top == b->top && a->left == b->left && a->bottom == b->bottom && a->right == b->right;
}

bool QDSectRect(const QDRect *a, const QDRect *b, QDRect *out)
{
    QDRect r = {a->top > b->top ? a->top : b->top, a->left > b->left ? a->left : b->left,
                a->bottom < b->bottom ? a->bottom : b->bottom, a->right < b->right ? a->right : b->right};
    if (QDEmptyRect(&r)) {
        out->top = out->left = out->bottom = out->right = 0;
        return false;
    }
    *out = r;
    return true;
}

void QDUnionRect(const QDRect *a, const QDRect *b, QDRect *out)
{
    QDRect r = {a->top < b->top ? a->top : b->top, a->left < b->left ? a->left : b->left,
                a->bottom > b->bottom ? a->bottom : b->bottom, a->right > b->right ? a->right : b->right};
    *out = r;
}

bool QDPtInRect(QDPoint p, const QDRect *r)
{
    return p.h >= r->left && p.h < r->right && p.v >= r->top && p.v < r->bottom;
}

void QDPt2Rect(QDPoint a, QDPoint b, QDRect *out)
{
    out->left = a.h < b.h ? a.h : b.h;
    out->right = a.h < b.h ? b.h : a.h;
    out->top = a.v < b.v ? a.v : b.v;
    out->bottom = a.v < b.v ? b.v : a.v;
}

void QDAddPt(QDPoint src, QDPoint *dst)
{
    dst->h += src.h;
    dst->v += src.v;
}
void QDSubPt(QDPoint src, QDPoint *dst)
{
    dst->h -= src.h;
    dst->v -= src.v;
}
bool QDEqualPt(QDPoint a, QDPoint b)
{
    return a.h == b.h && a.v == b.v;
}
