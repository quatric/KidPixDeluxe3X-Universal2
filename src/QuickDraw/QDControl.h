// Control Manager core: controls (push button, checkbox, radio button, scroll bar) with value, range,
// highlight and visibility, kept in a list per owner; hit testing returns the Control Manager's part codes.
#ifndef QDCONTROL_H
#define QDCONTROL_H
#include "QDRect.h"
#include <stddef.h>

typedef struct QDControl QDControl;
typedef struct QDControlList QDControlList;
enum { QDPushButton = 0, QDCheckBox = 1, QDRadioButton = 2, QDScrollBar = 16 }; // procIDs
enum {
    QDNoPart = 0,
    QDInButton = 10,
    QDInCheckBox = 11,
    QDInUpButton = 20,
    QDInDownButton = 21,
    QDInPageUp = 22,
    QDInPageDown = 23,
    QDInThumb = 129
};
enum { QDScrollArrow = 16 }; // arrow button size of a vertical scroll bar

QDControlList *QDNewControlList(void);
void QDDisposeControlList(QDControlList *list);
QDControl *QDNewControl(QDControlList *list, const QDRect *bounds, const char *title, bool visible, int32_t value,
                        int32_t min, int32_t max, int procID, void *refCon);
void QDDisposeControl(QDControl *c);
void QDSetControlValue(QDControl *c, int32_t value); // clamped to min...max
int32_t QDGetControlValue(const QDControl *c);
void QDSetControlRange(QDControl *c, int32_t min, int32_t max);
void QDSetControlBounds(QDControl *c, const QDRect *bounds); // SetControlBounds: moves and resizes
void QDGetControlBounds(const QDControl *c, QDRect *bounds);
void QDHiliteControl(QDControl *c, int part); // 255 dims the control
void QDShowControl(QDControl *c);
void QDHideControl(QDControl *c);
void *QDGetControlRefCon(const QDControl *c);
int QDTestControl(const QDControl *c, QDPoint where);
int QDFindControl(QDControlList *list, QDPoint where, QDControl **found); // the topmost visible, enabled one hit
// Simulates a completed click: toggles check boxes, selects the radio button (clearing its siblings) and
// moves scroll bars by their arrow (1) or page (page) steps. Returns whether the control's value changed.
bool QDClickControl(QDControlList *list, QDControl *c, int part, int32_t page);
#endif
