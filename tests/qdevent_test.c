#include <stdio.h>
#include "../src/QuickDraw/QDEvent.h"
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
int main(void)
{
    QDEventRecord e;
    CHECK(!QDGetNextEvent(QDEveryEvent, &e) && e.what == QDNullEvent);
    QDPostEvent(QDKeyDown, 'a', (QDPoint){0, 0}, 0, 1);
    QDPostEvent(QDMouseDown, 0, (QDPoint){7, 9}, 0, 2);
    QDPostEvent(QDKeyDown, 'b', (QDPoint){0, 0}, 0, 3);
    CHECK(QDEventAvail(QDMouseDownMask, &e) && e.where.h == 9 && e.where.v == 7);
    CHECK(QDGetNextEvent(QDKeyDownMask, &e) && e.message == 'a');     // first matching, in order
    CHECK(QDGetNextEvent(QDEveryEvent, &e) && e.what == QDMouseDown); // the mouse-down is next overall
    CHECK(QDGetNextEvent(QDKeyDownMask, &e) && e.message == 'b' && !QDGetNextEvent(QDEveryEvent, &e));
    // flush with a stop: events after the first stopper survive
    QDPostEvent(QDKeyDown, 'x', (QDPoint){0, 0}, 0, 4);
    QDPostEvent(QDMouseDown, 0, (QDPoint){0, 0}, 0, 5);
    QDPostEvent(QDKeyDown, 'y', (QDPoint){0, 0}, 0, 6);
    QDFlushEvents(QDKeyDownMask, QDMouseDownMask);
    CHECK(QDGetNextEvent(QDEveryEvent, &e) && e.what == QDMouseDown);
    CHECK(QDGetNextEvent(QDEveryEvent, &e) && e.message == 'y');
    // overflow drops the oldest
    for (uint32_t i = 0; i < 70; i++)
        QDPostEvent(QDKeyDown, i, (QDPoint){0, 0}, 0, i);
    CHECK(QDGetNextEvent(QDEveryEvent, &e) && e.message == 6);
    printf(fails ? "%d failures\n" : "all passed\n", fails);
    return fails != 0;
}
