// The Event Manager's queue: PostEvent, GetNextEvent, EventAvail, FlushEvents, with event masks and the
// original 20-entry-style ordering (first in, first out). The host shell feeds it from NSEvent.
#ifndef QDEVENT_H
#define QDEVENT_H
#include "QDRect.h"

enum {
    QDNullEvent = 0,
    QDMouseDown = 1,
    QDMouseUp = 2,
    QDKeyDown = 3,
    QDKeyUp = 4,
    QDAutoKey = 5,
    QDUpdateEvt = 6,
    QDActivateEvt = 8,
    QDOSEvt = 15
};
enum {
    QDMouseDownMask = 1 << 1,
    QDMouseUpMask = 1 << 2,
    QDKeyDownMask = 1 << 3,
    QDKeyUpMask = 1 << 4,
    QDAutoKeyMask = 1 << 5,
    QDUpdateMask = 1 << 6,
    QDEveryEvent = 0xffff
};

typedef struct {
    uint16_t what;
    uint32_t message;
    uint32_t when; // ticks (1/60 s)
    QDPoint where;
    uint16_t modifiers;
} QDEventRecord;

void QDPostEvent(uint16_t what, uint32_t message, QDPoint where, uint16_t modifiers, uint32_t when);
bool QDGetNextEvent(uint16_t mask,
                    QDEventRecord *event); // removes the first matching event; false and a null event if none
bool QDEventAvail(uint16_t mask, QDEventRecord *event); // the same without removing it
void QDFlushEvents(uint16_t whichMask,
                   uint16_t stopMask); // drops matching events, stopping at the first stopMask match
#endif
