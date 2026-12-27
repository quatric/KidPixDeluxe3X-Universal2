#include <stdio.h>
#include "../src/QuickDraw/QDEventHandler.h"
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
#define FOURCC(a, b, c, d) (((uint32_t)(a) << 24) | ((b) << 16) | ((c) << 8) | (d))
static int calls[3];
static int32_t takes(void *ref, QDEventRef *e, void *user)
{
    (void)ref;
    (void)e;
    calls[(long)user]++;
    return QDNoErr;
}
static int32_t declines(void *ref, QDEventRef *e, void *user)
{
    (void)ref;
    (void)e;
    calls[(long)user]++;
    return QDEventNotHandled;
}
int main(void)
{
    void *app = QDGetApplicationEventTarget();
    CHECK(app && app == QDGetApplicationEventTarget() && QDEventHandlerCount(app) == 0);
    QDEventTypeSpec types[2] = {{FOURCC('a', 'p', 'p', 'l'), 1},
                                {FOURCC('a', 'p', 'p', 'a'), FOURCC('a', 'i', 'a', 'c')}};
    QDEventHandlerRef *old, *newer, *other;
    CHECK(QDInstallEventHandler(app, takes, 2, types, (void *)0, &old) == QDNoErr);
    CHECK(QDInstallEventHandler(app, declines, 1, types, (void *)1, &newer) == QDNoErr);
    char elsewhere;
    CHECK(QDInstallEventHandler(&elsewhere, takes, 1, types, (void *)2, &other) == QDNoErr);
    CHECK(QDEventHandlerCount(app) == 2 && QDEventHandlerCount(&elsewhere) == 1);
    QDEventRef *e = QDCreateEvent(FOURCC('a', 'p', 'p', 'l'), 1);
    CHECK(QDGetEventClass(e) == FOURCC('a', 'p', 'p', 'l') && QDGetEventKind(e) == 1);
    CHECK(QDSetEventParameter(e, FOURCC('c', 'm', 'd', ' '), 42) == QDNoErr &&
          QDSetEventParameter(e, FOURCC('c', 'm', 'd', ' '), 43) == QDNoErr);
    int32_t v = 0;
    CHECK(QDGetEventParameter(e, FOURCC('c', 'm', 'd', ' '), &v) == QDNoErr && v == 43);
    CHECK(QDGetEventParameter(e, FOURCC('x', 'x', 'x', 'x'), &v) == -9870);
    // the newest handler is offered first; it declines, the older one takes it; the other target's handler is not asked
    CHECK(QDSendEventToEventTarget(e, app) == QDNoErr);
    CHECK(calls[1] == 1 && calls[0] == 1 && calls[2] == 0);
    // an event of a kind nobody listens for is not handled
    QDEventRef *unknown = QDCreateEvent(FOURCC('a', 'p', 'p', 'l'), 99);
    CHECK(QDSendEventToEventTarget(unknown, app) == QDEventNotHandled);
    QDReleaseEvent(unknown);
    // removing the older one leaves only the declining handler
    CHECK(QDRemoveEventHandler(old) == QDNoErr && QDEventHandlerCount(app) == 1);
    CHECK(QDSendEventToEventTarget(e, app) == QDEventNotHandled && calls[1] == 2 && calls[0] == 1);
    CHECK(QDRemoveEventHandler(newer) == QDNoErr && QDRemoveEventHandler(other) == QDNoErr &&
          QDEventHandlerCount(app) == 0);
    CHECK(QDInstallEventHandler(NULL, takes, 0, NULL, NULL, NULL) != QDNoErr);
    for (int i = 0; i < 9; i++)
        QDSetEventParameter(e, i + 1, i);
    CHECK(QDSetEventParameter(e, 1000, 1) != QDNoErr); // only 8 parameters
    QDReleaseEvent(e);
    printf(fails ? "%d failures\n" : "all passed\n", fails);
    return fails != 0;
}
