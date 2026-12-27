#ifndef RTIMER_H
#define RTIMER_H
#include <stdint.h>
#include "RRandom.h"

/* RTimer (vtable 0x355ce8) and RandomPeriodicTimer (0x355c48). Times are the engine's tick
   counter (FUN_0023e2ac, milliseconds since start). */
typedef struct RTimer {
    uint32_t flags;           /* +0x54: 1 one-shot, 2 repeat */
    uint32_t deadline;        /* +0x58 */
    uint32_t interval;        /* +0x5c */
    uint32_t pausedAt;        /* +0x60 */
    int16_t running;          /* +0x64 registered with the scheduler */
    int16_t armed;            /* +0x66 */
    uint32_t message, arg;    /* +0x68, +0x6c */
    int16_t argShort;         /* +0x70 */
    int32_t randMin, randMax; /* +0x74, +0x78 (units of 100 ticks) */
} RTimer;

typedef enum { RTimerNothing = 0, RTimerFired = 1, RTimerFiredAndStop = 2 } RTimerResult;

/* FUN_0014dd38: sets the payload (zero values keep the old one), the first deadline and interval.
   Returns 1 when the timer has to be added to the scheduler (it was not running). */
int RTimerStart(RTimer *t, uint32_t now, uint32_t delay, uint32_t message, uint32_t arg, int16_t argShort);
/* FUN_0014e06c: called by the scheduler. When it returns Fired* the caller must send the message;
   with RTimerFiredAndStop the caller then stops the timer. A repeating timer advances itself. */
RTimerResult RTimerTick(RTimer *t, uint32_t now);
/* FUN_0014e162: stop. */
void RTimerStop(RTimer *t);
/* FUN_0014dcf4: pause (enable==0 stamps pausedAt) or resume. */
void RTimerSetEnabled(RTimer *t, uint32_t now, int enable);
/* FUN_0014dc94: moves the deadline by the time spent paused. */
void RTimerShiftToNow(RTimer *t, uint32_t now);
/* FUN_0014dca8: advance by one interval. */
void RTimerAdvance(RTimer *t);
/* FUN_0014dcb6: RandomPeriodicTimer's advance, a random number of 100-tick units. */
void RRandomTimerAdvance(RTimer *t, RRandomPool *pool);
/* FUN_0014ddac: stores the random range (in ticks, kept /100). */
void RRandomTimerSetRange(RTimer *t, uint32_t minTicks, uint32_t maxTicks);
#endif
