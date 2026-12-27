#include "QDRegion.h"
#include <stdlib.h>
#include <string.h>

struct QDRegion {
    QDRect *rects;
    size_t count, capacity;
};

static void push(QDRegion *r, QDRect rc)
{
    if (r->count == r->capacity) {
        r->capacity = r->capacity ? r->capacity * 2 : 8;
        r->rects = realloc(r->rects, r->capacity * sizeof(QDRect));
    }
    r->rects[r->count++] = rc;
}

QDRegion *QDNewRgn(void)
{
    return calloc(1, sizeof(QDRegion));
}
void QDDisposeRgn(QDRegion *r)
{
    if (r) {
        free(r->rects);
        free(r);
    }
}
void QDSetEmptyRgn(QDRegion *r)
{
    r->count = 0;
}

void QDRectRgn(QDRegion *r, const QDRect *rect)
{
    r->count = 0;
    if (!QDEmptyRect(rect)) push(r, *rect);
}

void QDCopyRgn(const QDRegion *src, QDRegion *dst)
{
    if (src == dst) return;
    dst->count = 0;
    for (size_t i = 0; i < src->count; i++)
        push(dst, src->rects[i]);
}

void QDOffsetRgn(QDRegion *r, int16_t dh, int16_t dv)
{
    for (size_t i = 0; i < r->count; i++)
        QDOffsetRect(&r->rects[i], dh, dv);
}

static int cmp16(const void *a, const void *b)
{
    return *(const int16_t *)a - *(const int16_t *)b;
}

static bool covered(const QDRegion *r, int y, int x)
{
    for (size_t i = 0; i < r->count; i++)
        if (y >= r->rects[i].top && y < r->rects[i].bottom && x >= r->rects[i].left && x < r->rects[i].right)
            return true;
    return false;
}

// op: 0 union, 1 intersection, 2 difference, 3 xor
static void combine(const QDRegion *a, const QDRegion *b, QDRegion *out, int op)
{
    size_t n = (a->count + b->count) * 2;
    int16_t *ys = malloc((n + 1) * sizeof(int16_t)), *xs = malloc((n + 1) * sizeof(int16_t));
    size_t ny = 0, nx = 0;
    const QDRegion *both[2] = {a, b};
    for (int k = 0; k < 2; k++)
        for (size_t i = 0; i < both[k]->count; i++) {
            ys[ny++] = both[k]->rects[i].top;
            ys[ny++] = both[k]->rects[i].bottom;
            xs[nx++] = both[k]->rects[i].left;
            xs[nx++] = both[k]->rects[i].right;
        }
    qsort(ys, ny, sizeof(int16_t), cmp16);
    qsort(xs, nx, sizeof(int16_t), cmp16);
    QDRegion tmp = {0, 0, 0};
    for (size_t j = 0; j + 1 < ny; j++) {
        if (ys[j] == ys[j + 1]) continue;
        QDRect run = {ys[j], 0, ys[j + 1], 0};
        bool open = false;
        for (size_t i = 0; i + 1 <= nx; i++) {
            bool in = false;
            if (i + 1 < nx && xs[i] != xs[i + 1]) {
                bool ia = covered(a, ys[j], xs[i]), ib = covered(b, ys[j], xs[i]);
                in = op == 0 ? (ia || ib) : op == 1 ? (ia && ib) : op == 2 ? (ia && !ib) : (ia != ib);
            } else if (i + 1 < nx) {
                continue; // zero-width column: leave the current run as it is
            }
            if (in && !open) {
                run.left = xs[i];
                open = true;
            } else if (!in && open) {
                run.right = xs[i];
                push(&tmp, run);
                open = false;
            }
        }
    }
    // Merge vertically adjacent rectangles with identical horizontal extent.
    out->count = 0;
    for (size_t i = 0; i < tmp.count; i++) {
        bool merged = false;
        for (size_t k = 0; k < out->count; k++)
            if (out->rects[k].left == tmp.rects[i].left && out->rects[k].right == tmp.rects[i].right &&
                out->rects[k].bottom == tmp.rects[i].top) {
                out->rects[k].bottom = tmp.rects[i].bottom;
                merged = true;
                break;
            }
        if (!merged) push(out, tmp.rects[i]);
    }
    free(tmp.rects);
    free(ys);
    free(xs);
}

static void combineSafe(const QDRegion *a, const QDRegion *b, QDRegion *out, int op)
{
    if (out == a || out == b) {
        QDRegion *t = QDNewRgn();
        combine(a, b, t, op);
        QDCopyRgn(t, out);
        QDDisposeRgn(t);
    } else {
        combine(a, b, out, op);
    }
}

void QDUnionRgn(const QDRegion *a, const QDRegion *b, QDRegion *out)
{
    combineSafe(a, b, out, 0);
}
void QDSectRgn(const QDRegion *a, const QDRegion *b, QDRegion *out)
{
    combineSafe(a, b, out, 1);
}
void QDDiffRgn(const QDRegion *a, const QDRegion *b, QDRegion *out)
{
    combineSafe(a, b, out, 2);
}
void QDXorRgn(const QDRegion *a, const QDRegion *b, QDRegion *out)
{
    combineSafe(a, b, out, 3);
}

bool QDEmptyRgn(const QDRegion *r)
{
    return r->count == 0;
}
size_t QDRgnRectCount(const QDRegion *r)
{
    return r->count;
}

long QDRgnArea(const QDRegion *r)
{
    long total = 0;
    for (size_t i = 0; i < r->count; i++)
        total += (long)(r->rects[i].right - r->rects[i].left) * (r->rects[i].bottom - r->rects[i].top);
    return total;
}

bool QDEqualRgn(const QDRegion *a, const QDRegion *b)
{
    QDRegion *d = QDNewRgn();
    combine(a, b, d, 3);
    bool same = d->count == 0;
    QDDisposeRgn(d);
    return same;
}

bool QDPtInRgn(QDPoint p, const QDRegion *r)
{
    return covered(r, p.v, p.h);
}

bool QDRectInRgn(const QDRect *rect, const QDRegion *r)
{
    QDRect o;
    for (size_t i = 0; i < r->count; i++)
        if (QDSectRect(rect, &r->rects[i], &o)) return true;
    return false;
}

void QDGetRgnBounds(const QDRegion *r, QDRect *bounds)
{
    if (!r->count) {
        memset(bounds, 0, sizeof(*bounds));
        return;
    }
    *bounds = r->rects[0];
    for (size_t i = 1; i < r->count; i++)
        QDUnionRect(bounds, &r->rects[i], bounds);
}
