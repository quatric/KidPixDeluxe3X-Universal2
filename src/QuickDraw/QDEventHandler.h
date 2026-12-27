// Carbon event handlers over the shim: InstallEventHandler on the application target (or any target),
// RemoveEventHandler, and SendEventToEventTarget, which offers an event (class, kind, a few named parameters) to the
// handlers installed for its class and kind, the most recently installed first, until one handles it (returns noErr,
// 0). The original's panels install their handler on the application target ('appl' kind 1 and the 'appl'/'aiac' kinds,
// FUN_000d876e) and the shell posts events to it.
#ifndef QDEVENTHANDLER_H
#define QDEVENTHANDLER_H
#include <stdint.h>
#include <stddef.h>

enum { QDEventNotHandled = -9874, QDNoErr = 0 }; // eventNotHandledErr

typedef struct {
    uint32_t eventClass, eventKind;
} QDEventTypeSpec;
typedef struct QDEventRef QDEventRef;
typedef int32_t (*QDEventHandlerProc)(void *callRef, QDEventRef *event, void *userData);
typedef struct QDEventHandlerRef QDEventHandlerRef;

void *QDGetApplicationEventTarget(void);
int32_t QDInstallEventHandler(void *target, QDEventHandlerProc proc, size_t numTypes, const QDEventTypeSpec *types,
                              void *userData, QDEventHandlerRef **outRef);
int32_t QDRemoveEventHandler(QDEventHandlerRef *ref);

QDEventRef *QDCreateEvent(uint32_t eventClass, uint32_t eventKind);
void QDReleaseEvent(QDEventRef *event);
uint32_t QDGetEventClass(const QDEventRef *event);
uint32_t QDGetEventKind(const QDEventRef *event);
int32_t QDSetEventParameter(QDEventRef *event, uint32_t name, int32_t value); // up to 8 integer parameters
int32_t QDGetEventParameter(const QDEventRef *event, uint32_t name,
                            int32_t *value); // QDEventNotHandled-like -9870 if absent
int32_t QDSendEventToEventTarget(QDEventRef *event,
                                 void *target); // QDNoErr if a handler took it, else QDEventNotHandled
size_t QDEventHandlerCount(void *target);
#endif
