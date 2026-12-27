#include "QDWindow.h"
#include <stdlib.h>
#include <string.h>

struct QDWindow {
    QDRect content;
    char title[64];
    bool visible, goAway;
    void *refCon;
    QDRegion *update;
    QDWindow *behind; // the next window toward the back
};

static QDWindow *front;

QDWindow *QDNewWindow(const QDRect *content, const char *title, bool visible, bool hasGoAway, void *refCon)
{
    QDWindow *w = calloc(1, sizeof *w);
    w->content = *content;
    w->visible = visible;
    w->goAway = hasGoAway;
    w->refCon = refCon;
    strncpy(w->title, title ? title : "", sizeof w->title - 1);
    w->update = QDNewRgn();
    w->behind = front;
    front = w; // new windows start in front
    if (visible) QDInvalRect(w, content);
    return w;
}

static void unlink_(QDWindow *w)
{
    for (QDWindow **p = &front; *p; p = &(*p)->behind)
        if (*p == w) {
            *p = w->behind;
            break;
        }
    w->behind = NULL;
}

void QDDisposeWindow(QDWindow *w)
{
    unlink_(w);
    QDDisposeRgn(w->update);
    free(w);
}

QDWindow *QDFrontWindow(void)
{
    for (QDWindow *w = front; w; w = w->behind)
        if (w->visible) return w;
    return NULL;
}

QDWindow *QDNextWindow(const QDWindow *w)
{
    return w->behind;
}
bool QDIsWindowVisible(const QDWindow *w)
{
    return w->visible;
}
void *QDGetWRefCon(const QDWindow *w)
{
    return w->refCon;
}
void QDGetWindowContent(const QDWindow *w, QDRect *out)
{
    *out = w->content;
}
QDRegion *QDWindowUpdateRgn(QDWindow *w)
{
    return w->update;
}
void QDEndUpdate(QDWindow *w)
{
    QDSetEmptyRgn(w->update);
}

void QDInvalRect(QDWindow *w, const QDRect *r)
{
    QDRegion *add = QDNewRgn();
    QDRectRgn(add, r);
    QDRegion *own = QDNewRgn();
    QDRectRgn(own, &w->content);
    QDSectRgn(add, own, add);
    QDUnionRgn(w->update, add, w->update);
    QDDisposeRgn(add);
    QDDisposeRgn(own);
}

static void toFront(QDWindow *w)
{
    unlink_(w);
    w->behind = front;
    front = w;
}

// Windows that were covered by w become dirty where w's old position overlapped them.
static void invalidateBelow(QDWindow *w, const QDRect *area)
{
    for (QDWindow *o = w->behind; o; o = o->behind) {
        QDRect hit;
        if (o->visible && QDSectRect(area, &o->content, &hit)) QDInvalRect(o, &hit);
    }
}

void QDSelectWindow(QDWindow *w)
{
    if (front == w) return;
    toFront(w);
    // What w now covers does not matter; what it newly shows is itself, which needs a full redraw.
    if (w->visible) QDInvalRect(w, &w->content);
}

void QDShowWindow(QDWindow *w)
{
    w->visible = true;
    toFront(w);
    QDInvalRect(w, &w->content);
}

void QDHideWindow(QDWindow *w)
{
    if (!w->visible) return;
    w->visible = false;
    invalidateBelow(w, &w->content);
}

void QDSendBehind(QDWindow *w, QDWindow *behind)
{
    unlink_(w);
    if (!behind) {
        QDWindow **p = &front;
        while (*p)
            p = &(*p)->behind;
        *p = w;
    } else {
        w->behind = behind->behind;
        behind->behind = w;
    }
    if (w->visible) invalidateBelow(w, &w->content);
}

void QDMoveWindow(QDWindow *w, int16_t h, int16_t v)
{
    QDRect old = w->content;
    w->content.right += h - w->content.left;
    w->content.bottom += v - w->content.top;
    w->content.left = h;
    w->content.top = v;
    QDOffsetRgn(w->update, (int16_t)(h - old.left), (int16_t)(v - old.top));
    if (w->visible) invalidateBelow(w, &old);
}

int QDFindWindow(QDPoint p, QDWindow **found)
{
    if (found) *found = NULL;
    for (QDWindow *w = front; w; w = w->behind) {
        if (!w->visible) continue;
        QDRect bar = {(int16_t)(w->content.top - QDTitleBarHeight), w->content.left, w->content.top, w->content.right};
        if (QDPtInRect(p, &w->content)) {
            if (found) *found = w;
            return QDInContent;
        }
        if (QDPtInRect(p, &bar)) {
            if (found) *found = w;
            if (w->goAway && p.h < w->content.left + QDGoAwayWidth) return QDInGoAway;
            return QDInDrag;
        }
    }
    return QDInDesk;
}
