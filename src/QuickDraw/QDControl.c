#include "QDControl.h"
#include <stdlib.h>
#include <string.h>

struct QDControl {
    QDControlList *list;
    QDRect bounds;
    char title[64];
    bool visible;
    int hilite;
    int32_t value, min, max;
    int procID;
    void *refCon;
    QDControl *next; // the control below this one
};

struct QDControlList {
    QDControl *top;
};

QDControlList *QDNewControlList(void)
{
    return calloc(1, sizeof(QDControlList));
}

void QDDisposeControl(QDControl *c)
{
    for (QDControl **p = &c->list->top; *p; p = &(*p)->next)
        if (*p == c) {
            *p = c->next;
            break;
        }
    free(c);
}

void QDDisposeControlList(QDControlList *list)
{
    while (list->top)
        QDDisposeControl(list->top);
    free(list);
}

QDControl *QDNewControl(QDControlList *list, const QDRect *bounds, const char *title, bool visible, int32_t value,
                        int32_t min, int32_t max, int procID, void *refCon)
{
    QDControl *c = calloc(1, sizeof *c);
    c->list = list;
    c->bounds = *bounds;
    c->visible = visible;
    c->min = min;
    c->max = max;
    c->procID = procID;
    c->refCon = refCon;
    strncpy(c->title, title ? title : "", sizeof c->title - 1);
    c->value = value < min ? min : value > max ? max : value;
    c->next = list->top;
    list->top = c;
    return c;
}

void QDSetControlValue(QDControl *c, int32_t v)
{
    c->value = v < c->min ? c->min : v > c->max ? c->max : v;
}
int32_t QDGetControlValue(const QDControl *c)
{
    return c->value;
}

void QDSetControlRange(QDControl *c, int32_t min, int32_t max)
{
    c->min = min;
    c->max = max;
    QDSetControlValue(c, c->value);
}

void QDHiliteControl(QDControl *c, int part)
{
    c->hilite = part;
}
void QDShowControl(QDControl *c)
{
    c->visible = true;
}
void QDHideControl(QDControl *c)
{
    c->visible = false;
}
void *QDGetControlRefCon(const QDControl *c)
{
    return c->refCon;
}

void QDSetControlBounds(QDControl *c, const QDRect *bounds)
{
    c->bounds = *bounds;
}
void QDGetControlBounds(const QDControl *c, QDRect *bounds)
{
    *bounds = c->bounds;
}

int QDTestControl(const QDControl *c, QDPoint p)
{
    if (!c->visible || c->hilite == 255 || !QDPtInRect(p, &c->bounds)) return QDNoPart;
    switch (c->procID & ~8) { // bit 8 is useWFont in the original
    case QDScrollBar: {
        int16_t top = c->bounds.top, bottom = c->bounds.bottom, h = bottom - top;
        if (p.v < top + QDScrollArrow) return QDInUpButton;
        if (p.v >= bottom - QDScrollArrow) return QDInDownButton;
        // the thumb sits in the track in proportion to the value
        int16_t track = h - 2 * QDScrollArrow - QDScrollArrow; // track length minus the thumb
        int32_t span = c->max - c->min;
        int16_t thumbTop = (int16_t)(top + QDScrollArrow + (span ? (int64_t)track * (c->value - c->min) / span : 0));
        if (p.v < thumbTop) return QDInPageUp;
        if (p.v >= thumbTop + QDScrollArrow) return QDInPageDown;
        return QDInThumb;
    }
    default:
        return (c->procID & ~8) == QDCheckBox || (c->procID & ~8) == QDRadioButton ? QDInCheckBox : QDInButton;
    }
}

int QDFindControl(QDControlList *list, QDPoint where, QDControl **found)
{
    if (found) *found = NULL;
    for (QDControl *c = list->top; c; c = c->next) {
        int part = QDTestControl(c, where);
        if (part) {
            if (found) *found = c;
            return part;
        }
    }
    return QDNoPart;
}

bool QDClickControl(QDControlList *list, QDControl *c, int part, int32_t page)
{
    int32_t before = c->value;
    switch (part) {
    case QDInCheckBox:
        if ((c->procID & ~8) == QDCheckBox)
            QDSetControlValue(c, c->value ? 0 : 1);
        else if ((c->procID & ~8) == QDRadioButton) {
            for (QDControl *o = list->top; o; o = o->next)
                if ((o->procID & ~8) == QDRadioButton) o->value = 0;
            QDSetControlValue(c, 1);
        }
        break;
    case QDInUpButton:
        QDSetControlValue(c, c->value - 1);
        break;
    case QDInDownButton:
        QDSetControlValue(c, c->value + 1);
        break;
    case QDInPageUp:
        QDSetControlValue(c, c->value - page);
        break;
    case QDInPageDown:
        QDSetControlValue(c, c->value + page);
        break;
    default:
        break;
    }
    return c->value != before;
}
