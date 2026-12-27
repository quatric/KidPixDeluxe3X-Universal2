#include "QDPicture.h"
#include <stdlib.h>
#include <string.h>

enum { OpColor, OpPenSize, OpLine, OpPaintRect, OpFrameRect, OpPaintOval, OpPaintPoly, OpText, OpCopyBits };

typedef struct {
    uint8_t op;
    uint32_t color;
    QDRect rect; // also holds line endpoints (top, left = from; bottom, right = to) and pen size
    QDPoint *points;
    size_t count;
    char *text, *font; // OpText
    double size;
    QDPixMap pixels; // OpCopyBits: the copied source pixels, rect is the destination, color the mode
    QDRect srcRect;
} PicOp;

struct QDPicture {
    QDRect frame;
    PicOp *ops;
    size_t count, capacity;
    bool open;
};

QDPicture *QDOpenPicture(const QDRect *frame)
{
    QDPicture *p = calloc(1, sizeof *p);
    p->frame = *frame;
    p->open = true;
    return p;
}

static PicOp *add(QDPicture *p, uint8_t op)
{
    if (!p->open) return NULL;
    if (p->count == p->capacity) {
        p->capacity = p->capacity ? p->capacity * 2 : 16;
        p->ops = realloc(p->ops, p->capacity * sizeof(PicOp));
    }
    PicOp *o = &p->ops[p->count++];
    memset(o, 0, sizeof *o);
    o->op = op;
    return o;
}

void QDPicForeColor(QDPicture *p, uint32_t c)
{
    PicOp *o = add(p, OpColor);
    if (o) o->color = c;
}
void QDPicPenSize(QDPicture *p, int16_t h, int16_t v)
{
    PicOp *o = add(p, OpPenSize);
    if (o) {
        o->rect.left = h;
        o->rect.top = v;
    }
}
void QDPicLine(QDPicture *p, QDPoint a, QDPoint b)
{
    PicOp *o = add(p, OpLine);
    if (o) o->rect = (QDRect){a.v, a.h, b.v, b.h};
}
void QDPicPaintRect(QDPicture *p, const QDRect *r)
{
    PicOp *o = add(p, OpPaintRect);
    if (o) o->rect = *r;
}
void QDPicFrameRect(QDPicture *p, const QDRect *r)
{
    PicOp *o = add(p, OpFrameRect);
    if (o) o->rect = *r;
}
void QDPicPaintOval(QDPicture *p, const QDRect *r)
{
    PicOp *o = add(p, OpPaintOval);
    if (o) o->rect = *r;
}

void QDPicPaintPoly(QDPicture *p, const QDPoint *pts, size_t n)
{
    PicOp *o = add(p, OpPaintPoly);
    if (!o) return;
    o->points = malloc(n * sizeof(QDPoint));
    memcpy(o->points, pts, n * sizeof(QDPoint));
    o->count = n;
}

void QDPicDrawString(QDPicture *p, QDPoint at, const char *text, const char *font, double size)
{
    PicOp *o = add(p, OpText);
    if (!o) return;
    o->rect.left = at.h;
    o->rect.top = at.v;
    o->text = strdup(text);
    o->font = strdup(font);
    o->size = size;
}

void QDPicCopyBits(QDPicture *p, const QDPixMap *src, const QDRect *srcRect, const QDRect *dstRect, int mode)
{
    QDRect copyBounds;
    if (!p->open || !QDSectRect(srcRect, &src->bounds, &copyBounds)) return;
    PicOp *o = add(p, OpCopyBits);
    QDNewPixMap(&o->pixels, &copyBounds);
    QDCopyBits(src, &o->pixels, &copyBounds, &copyBounds, QDSrcCopy, NULL);
    o->srcRect = copyBounds;
    o->rect = *dstRect;
    o->color = (uint32_t)mode;
}

void QDClosePicture(QDPicture *p)
{
    p->open = false;
}
void QDGetPictureFrame(const QDPicture *p, QDRect *f)
{
    *f = p->frame;
}
size_t QDPictureOpCount(const QDPicture *p)
{
    return p->count;
}

void QDKillPicture(QDPicture *p)
{
    for (size_t i = 0; i < p->count; i++) {
        free(p->ops[i].points);
        free(p->ops[i].text);
        free(p->ops[i].font);
        QDDisposePixMap(&p->ops[i].pixels);
    }
    free(p->ops);
    free(p);
}

static int mapH(const QDPicture *p, const QDRect *d, int h)
{
    int fw = p->frame.right - p->frame.left;
    return d->left + (int)(((long)(h - p->frame.left) * (d->right - d->left)) / (fw ? fw : 1));
}

static int mapV(const QDPicture *p, const QDRect *d, int v)
{
    int fh = p->frame.bottom - p->frame.top;
    return d->top + (int)(((long)(v - p->frame.top) * (d->bottom - d->top)) / (fh ? fh : 1));
}

void QDDrawPicture(const QDPicture *p, QDGrafPort *port, const QDRect *d)
{
    QDGrafPort saved = *port; // the picture changes colour and pen size; the caller's state is restored
    for (size_t i = 0; i < p->count; i++) {
        const PicOp *o = &p->ops[i];
        QDRect r = {(int16_t)mapV(p, d, o->rect.top), (int16_t)mapH(p, d, o->rect.left),
                    (int16_t)mapV(p, d, o->rect.bottom), (int16_t)mapH(p, d, o->rect.right)};
        switch (o->op) {
        case OpColor:
            port->foreColor = o->color;
            break;
        case OpPenSize:
            QDPenSize(port, o->rect.left, o->rect.top);
            break;
        case OpLine:
            QDMoveTo(port, r.left, r.top);
            QDLineTo(port, r.right, r.bottom);
            break;
        case OpPaintRect:
            QDPaintRect(port, &r);
            break;
        case OpFrameRect:
            QDFrameRect(port, &r);
            break;
        case OpPaintOval:
            QDPaintOval(port, &r);
            break;
        case OpText:
            QDTextFont(o->font);
            QDTextSize(o->size * (d->bottom - d->top) / (double)(p->frame.bottom - p->frame.top));
            QDMoveTo(port, r.left, r.top);
            QDDrawString(port, o->text);
            break;
        case OpCopyBits:
            QDCopyBits(&o->pixels, port->pixMap, &o->srcRect, &r, (int)o->color, port->clip);
            break;
        case OpPaintPoly: {
            QDPoint *mapped = malloc(o->count * sizeof(QDPoint));
            for (size_t k = 0; k < o->count; k++)
                mapped[k] = (QDPoint){(int16_t)mapV(p, d, o->points[k].v), (int16_t)mapH(p, d, o->points[k].h)};
            QDPaintPoly(port, mapped, o->count);
            free(mapped);
            break;
        }
        }
    }
    *port = saved;
}
