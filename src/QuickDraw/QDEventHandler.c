#include <stdlib.h>
#include <string.h>
#include "QDEventHandler.h"

struct QDEventRef {
    uint32_t eventClass, eventKind;
    int count;
    uint32_t names[8];
    int32_t values[8];
};

struct QDEventHandlerRef {
    void *target;
    QDEventHandlerProc proc;
    void *userData;
    size_t numTypes;
    QDEventTypeSpec *types;
    struct QDEventHandlerRef *next; // the next older handler
};

static QDEventHandlerRef *newest; // one list for all targets, newest first
static char applicationTarget;

void *QDGetApplicationEventTarget(void)
{
    return &applicationTarget;
}

int32_t QDInstallEventHandler(void *target, QDEventHandlerProc proc, size_t numTypes, const QDEventTypeSpec *types,
                              void *userData, QDEventHandlerRef **outRef)
{
    if (!target || !proc || (numTypes && !types)) return -50; // paramErr
    QDEventHandlerRef *h = calloc(1, sizeof *h);
    h->target = target;
    h->proc = proc;
    h->userData = userData;
    h->numTypes = numTypes;
    h->types = malloc(numTypes * sizeof(QDEventTypeSpec) + 1);
    memcpy(h->types, types, numTypes * sizeof(QDEventTypeSpec));
    h->next = newest;
    newest = h;
    if (outRef) *outRef = h;
    return QDNoErr;
}

int32_t QDRemoveEventHandler(QDEventHandlerRef *ref)
{
    for (QDEventHandlerRef **p = &newest; *p; p = &(*p)->next)
        if (*p == ref) {
            *p = ref->next;
            free(ref->types);
            free(ref);
            return QDNoErr;
        }
    return -50;
}

QDEventRef *QDCreateEvent(uint32_t c, uint32_t k)
{
    QDEventRef *e = calloc(1, sizeof *e);
    e->eventClass = c;
    e->eventKind = k;
    return e;
}

void QDReleaseEvent(QDEventRef *e)
{
    free(e);
}
uint32_t QDGetEventClass(const QDEventRef *e)
{
    return e->eventClass;
}
uint32_t QDGetEventKind(const QDEventRef *e)
{
    return e->eventKind;
}

int32_t QDSetEventParameter(QDEventRef *e, uint32_t name, int32_t value)
{
    for (int i = 0; i < e->count; i++)
        if (e->names[i] == name) {
            e->values[i] = value;
            return QDNoErr;
        }
    if (e->count == 8) return -50;
    e->names[e->count] = name;
    e->values[e->count++] = value;
    return QDNoErr;
}

int32_t QDGetEventParameter(const QDEventRef *e, uint32_t name, int32_t *value)
{
    for (int i = 0; i < e->count; i++)
        if (e->names[i] == name) {
            if (value) *value = e->values[i];
            return QDNoErr;
        }
    return -9870; // eventParameterNotFoundErr
}

int32_t QDSendEventToEventTarget(QDEventRef *e, void *target)
{
    for (QDEventHandlerRef *h = newest; h; h = h->next) {
        if (h->target != target) continue;
        for (size_t i = 0; i < h->numTypes; i++)
            if (h->types[i].eventClass == e->eventClass && h->types[i].eventKind == e->eventKind) {
                if (h->proc(h, e, h->userData) == QDNoErr) return QDNoErr;
                break;
            }
    }
    return QDEventNotHandled;
}

size_t QDEventHandlerCount(void *target)
{
    size_t n = 0;
    for (QDEventHandlerRef *h = newest; h; h = h->next)
        n += h->target == target;
    return n;
}
