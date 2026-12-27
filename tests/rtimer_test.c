#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/Engine/RTimer.h"
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            exit(1);                                                                                                   \
        }                                                                                                              \
    } while (0)
static long src(void)
{
    static long n = 1000000000;
    n += 123456789;
    return n & 0x7fffffff;
}
int main(void)
{
    RTimer t;
    memset(&t, 0, sizeof t);
    CHECK(RTimerStart(&t, 100, 50, 7, 8, 9) == 1 && t.deadline == 150 && t.interval == 50);
    CHECK(RTimerStart(&t, 100, 60, 0, 0, 0) == 0 && t.message == 7 && t.argShort == 9);
    t.armed = 1;
    t.flags = 2;
    CHECK(RTimerTick(&t, 150) == RTimerNothing);
    CHECK(RTimerTick(&t, 160) == RTimerFired && t.deadline == 220);
    t.flags = 1;
    CHECK(RTimerTick(&t, 300) == RTimerFiredAndStop);
    t.flags = 0;
    CHECK(RTimerTick(&t, 300) == RTimerFired && t.deadline == 220);
    RTimerSetEnabled(&t, 400, 0);
    CHECK(!t.armed && t.pausedAt == 400);
    RTimerSetEnabled(&t, 450, 1);
    CHECK(t.armed && t.deadline == 270);
    CHECK(RTimerTick(&t, 5000) == RTimerFired);
    RTimerStop(&t);
    CHECK(RTimerTick(&t, 9000) == RTimerNothing);
    float store[64];
    RRandomPool p;
    RRandomPoolInit(&p, store, 64);
    p.source = src;
    RRandomTimerSetRange(&t, 1000, 3000);
    CHECK(t.randMin == 10 && t.randMax == 30);
    uint32_t d0 = t.deadline;
    RRandomTimerAdvance(&t, &p);
    CHECK(t.deadline - d0 >= 1000 && t.deadline - d0 <= 3000 && (t.deadline - d0) % 100 == 0);
    printf("rtimer ok\n");
    return 0;
}
