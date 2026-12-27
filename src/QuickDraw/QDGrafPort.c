#include "QDGrafPort.h"
#include <math.h>
#include <stdlib.h>

void QDOpenPort(QDGrafPort *port, QDPixMap *pm)
{
    port->pixMap = pm;
    port->clip = NULL;
    port->foreColor = 0xff000000;
    port->backColor = 0xffffffff;
    port->penLoc = (QDPoint){0, 0};
    port->penH = port->penV = 1;
    port->penMode = QDSrcCopy;
}

void QDSetPortClip(QDGrafPort *port, QDRegion *clip)
{
    port->clip = clip;
}
void QDPenSize(QDGrafPort *port, int16_t h, int16_t v)
{
    port->penH = h;
    port->penV = v;
}
void QDMoveTo(QDGrafPort *port, int16_t h, int16_t v)
{
    port->penLoc = (QDPoint){v, h};
}

static void plot(QDGrafPort *port, int h, int v, uint32_t color, int mode, bool invert)
{
    if (port->clip && !QDPtInRgn((QDPoint){(int16_t)v, (int16_t)h}, port->clip)) return;
    uint32_t *p = QDPixelAddr(port->pixMap, (int16_t)h, (int16_t)v);
    if (!p) return;
    if (invert) {
        *p = (~*p & 0x00ffffff) | (*p & 0xff000000);
        return;
    }
    switch (mode & 3) {
    case QDSrcCopy:
        *p = color;
        break;
    case QDSrcOr:
        *p |= color;
        break;
    case QDSrcXor:
        *p ^= color;
        break;
    default:
        *p &= ~color;
        break;
    }
}

static void fillRect(QDGrafPort *port, const QDRect *r, uint32_t color, int mode, bool invert)
{
    for (int v = r->top; v < r->bottom; v++)
        for (int h = r->left; h < r->right; h++)
            plot(port, h, v, color, mode, invert);
}

void QDLineTo(QDGrafPort *port, int16_t h1, int16_t v1)
{
    int h0 = port->penLoc.h, v0 = port->penLoc.v;
    int dh = abs(h1 - h0), dv = -abs(v1 - v0), sh = h0 < h1 ? 1 : -1, sv = v0 < v1 ? 1 : -1, err = dh + dv;
    for (;;) {
        QDRect pen = {(int16_t)v0, (int16_t)h0, (int16_t)(v0 + port->penV), (int16_t)(h0 + port->penH)};
        fillRect(port, &pen, port->foreColor, port->penMode, false);
        if (h0 == h1 && v0 == v1) break;
        int e2 = 2 * err;
        if (e2 >= dv) {
            err += dv;
            h0 += sh;
        }
        if (e2 <= dh) {
            err += dh;
            v0 += sv;
        }
    }
    port->penLoc = (QDPoint){v1, h1};
}

void QDPaintRect(QDGrafPort *port, const QDRect *r)
{
    fillRect(port, r, port->foreColor, port->penMode, false);
}
void QDEraseRect(QDGrafPort *port, const QDRect *r)
{
    fillRect(port, r, port->backColor, QDSrcCopy, false);
}
void QDInvertRect(QDGrafPort *port, const QDRect *r)
{
    fillRect(port, r, 0, QDSrcCopy, true);
}

void QDFrameRect(QDGrafPort *port, const QDRect *r)
{
    // The frame lies inside the rect and is penH wide on the left and right and penV high on top and bottom.
    QDRect inner = *r;
    QDInsetRect(&inner, port->penH, port->penV);
    QDRegion *outer = QDNewRgn(), *hole = QDNewRgn();
    QDRectRgn(outer, r);
    QDRectRgn(hole, &inner);
    QDDiffRgn(outer, hole, outer);
    QDRect b;
    QDGetRgnBounds(outer, &b);
    for (int v = b.top; v < b.bottom; v++)
        for (int h = b.left; h < b.right; h++)
            if (QDPtInRgn((QDPoint){(int16_t)v, (int16_t)h}, outer))
                plot(port, h, v, port->foreColor, port->penMode, false);
    QDDisposeRgn(outer);
    QDDisposeRgn(hole);
}

// A pixel (centre h + .5, v + .5) is in the oval when it lies inside the inscribed ellipse.
static bool inOval(const QDRect *r, int h, int v)
{
    double rx = (r->right - r->left) / 2.0, ry = (r->bottom - r->top) / 2.0;
    double dx = (h + 0.5 - (r->left + rx)) / rx, dy = (v + 0.5 - (r->top + ry)) / ry;
    return dx * dx + dy * dy <= 1.0;
}

static void ovalFill(QDGrafPort *port, const QDRect *r, uint32_t color, int mode)
{
    if (QDEmptyRect(r)) return;
    for (int v = r->top; v < r->bottom; v++)
        for (int h = r->left; h < r->right; h++)
            if (inOval(r, h, v)) plot(port, h, v, color, mode, false);
}

void QDPaintOval(QDGrafPort *port, const QDRect *r)
{
    ovalFill(port, r, port->foreColor, port->penMode);
}
void QDEraseOval(QDGrafPort *port, const QDRect *r)
{
    ovalFill(port, r, port->backColor, QDSrcCopy);
}

void QDFrameOval(QDGrafPort *port, const QDRect *r)
{
    QDRect inner = *r;
    QDInsetRect(&inner, port->penH, port->penV);
    for (int v = r->top; v < r->bottom; v++)
        for (int h = r->left; h < r->right; h++)
            if (inOval(r, h, v) && (QDEmptyRect(&inner) || !inOval(&inner, h, v)))
                plot(port, h, v, port->foreColor, port->penMode, false);
}
