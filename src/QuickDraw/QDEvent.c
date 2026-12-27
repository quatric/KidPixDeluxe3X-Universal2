#include "QDEvent.h"
#include <string.h>

#define QUEUE 64
static QDEventRecord queue[QUEUE];
static int head, count;

static bool matches(uint16_t what, uint16_t mask)
{
    return what < 16 && (mask & (1u << what));
}

void QDPostEvent(uint16_t what, uint32_t message, QDPoint where, uint16_t modifiers, uint32_t when)
{
    if (count == QUEUE) {
        head = (head + 1) % QUEUE;
        count--;
    } // the oldest event is dropped when the queue is full
    queue[(head + count++) % QUEUE] = (QDEventRecord){what, message, when, where, modifiers};
}

static bool find(uint16_t mask, QDEventRecord *event, int *index)
{
    for (int i = 0; i < count; i++) {
        QDEventRecord *e = &queue[(head + i) % QUEUE];
        if (matches(e->what, mask)) {
            if (event) *event = *e;
            if (index) *index = i;
            return true;
        }
    }
    if (event) memset(event, 0, sizeof *event);
    return false;
}

bool QDEventAvail(uint16_t mask, QDEventRecord *event)
{
    return find(mask, event, NULL);
}

bool QDGetNextEvent(uint16_t mask, QDEventRecord *event)
{
    int i;
    if (!find(mask, event, &i)) return false;
    for (; i + 1 < count; i++)
        queue[(head + i) % QUEUE] = queue[(head + i + 1) % QUEUE];
    count--;
    return true;
}

void QDFlushEvents(uint16_t whichMask, uint16_t stopMask)
{
    QDEventRecord kept[QUEUE];
    int n = 0;
    bool stopped = false;
    for (int i = 0; i < count; i++) {
        QDEventRecord e = queue[(head + i) % QUEUE];
        if (!stopped && matches(e.what, stopMask)) stopped = true;
        if (stopped || !matches(e.what, whichMask)) kept[n++] = e;
    }
    head = 0;
    count = n;
    memcpy(queue, kept, n * sizeof(QDEventRecord));
}
