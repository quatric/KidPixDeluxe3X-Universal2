#include "QDGWorld.h"
#include <math.h>
#include <stdlib.h>

QDGWorld *QDNewGWorld(const QDRect *bounds)
{
    QDGWorld *w = calloc(1, sizeof(QDGWorld));
    if (!w) return NULL;
    if (!QDNewPixMap(&w->pixMap, bounds)) {
        free(w);
        return NULL;
    }
    QDOpenPort(&w->port, &w->pixMap);
    return w;
}

void QDDisposeGWorld(QDGWorld *w)
{
    if (!w) return;
    QDDisposePixMap(&w->pixMap);
    free(w);
}

QDPixMap *QDGetGWorldPixMap(QDGWorld *w)
{
    return &w->pixMap;
}

void QDUpdateGWorld(QDGWorld *w, const QDRect *newBounds)
{
    QDPixMap fresh;
    if (!QDNewPixMap(&fresh, newBounds)) return;
    QDRect common;
    if (QDSectRect(&w->pixMap.bounds, newBounds, &common))
        QDCopyBits(&w->pixMap, &fresh, &common, &common, QDSrcCopy, NULL);
    QDDisposePixMap(&w->pixMap);
    w->pixMap = fresh;
    w->port.pixMap = &w->pixMap;
}

static int cmpd(const void *a, const void *b)
{
    double x = *(const double *)a, y = *(const double *)b;
    return x < y ? -1 : x > y;
}

void QDPaintPoly(QDGrafPort *port, const QDPoint *pts, size_t n)
{
    if (n < 3) return;
    int16_t top = pts[0].v, bottom = pts[0].v;
    for (size_t i = 1; i < n; i++) {
        if (pts[i].v < top) top = pts[i].v;
        if (pts[i].v > bottom) bottom = pts[i].v;
    }
    double *xs = malloc(n * sizeof(double));
    for (int v = top; v < bottom; v++) {
        size_t k = 0;
        double y = v + 0.5;
        for (size_t i = 0; i < n; i++) {
            QDPoint a = pts[i], b = pts[(i + 1) % n];
            if ((a.v <= y && b.v > y) || (b.v <= y && a.v > y))
                xs[k++] = a.h + (y - a.v) * (b.h - a.h) / (double)(b.v - a.v);
        }
        qsort(xs, k, sizeof(double), cmpd);
        for (size_t i = 0; i + 1 < k; i += 2) {
            QDRect run = {(int16_t)v, (int16_t)lround(xs[i]), (int16_t)(v + 1), (int16_t)lround(xs[i + 1])};
            QDPaintRect(port, &run);
        }
    }
    free(xs);
}

void QDFramePoly(QDGrafPort *port, const QDPoint *pts, size_t n)
{
    if (n < 2) return;
    QDMoveTo(port, pts[0].h, pts[0].v);
    for (size_t i = 1; i < n; i++)
        QDLineTo(port, pts[i].h, pts[i].v);
    QDLineTo(port, pts[0].h, pts[0].v);
}

void QDPaintRoundRect(QDGrafPort *port, const QDRect *r, int16_t ow, int16_t oh)
{
    double rx = ow / 2.0, ry = oh / 2.0;
    for (int v = r->top; v < r->bottom; v++)
        for (int h = r->left; h < r->right; h++) {
            double cx = h + 0.5, cy = v + 0.5, dx = 0, dy = 0;
            if (cx < r->left + rx)
                dx = (r->left + rx - cx) / rx;
            else if (cx > r->right - rx)
                dx = (cx - (r->right - rx)) / rx;
            if (cy < r->top + ry)
                dy = (r->top + ry - cy) / ry;
            else if (cy > r->bottom - ry)
                dy = (cy - (r->bottom - ry)) / ry;
            if (dx * dx + dy * dy <= 1.0) {
                QDRect one = {(int16_t)v, (int16_t)h, (int16_t)(v + 1), (int16_t)(h + 1)};
                QDPaintRect(port, &one);
            }
        }
}
