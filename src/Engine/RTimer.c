#include "RTimer.h"

int RTimerStart(RTimer *t, uint32_t now, uint32_t delay, uint32_t message, uint32_t arg, int16_t argShort)
{
    if (message) t->message = message;
    if (arg) t->arg = arg;
    if (argShort) t->argShort = argShort;
    t->deadline = now + delay;
    t->interval = delay;
    int add = t->running == 0;
    t->running = 1;
    return add;
}

RTimerResult RTimerTick(RTimer *t, uint32_t now)
{
    if (!(t->armed && t->running && t->deadline <= now)) return RTimerNothing;
    if (t->flags & 1) return RTimerFiredAndStop;
    if (t->flags & 2) {
        RTimerAdvance(t);
        return RTimerFired;
    }
    return RTimerFired;
}

void RTimerStop(RTimer *t)
{
    t->running = 0;
}

void RTimerSetEnabled(RTimer *t, uint32_t now, int enable)
{
    if (!enable) {
        t->pausedAt = now;
        t->armed = 0;
    } else {
        RTimerShiftToNow(t, now);
        t->armed = 1;
    }
}

void RTimerShiftToNow(RTimer *t, uint32_t now)
{
    t->deadline = t->deadline - t->pausedAt + now;
}
void RTimerAdvance(RTimer *t)
{
    t->deadline += t->interval;
}

void RRandomTimerAdvance(RTimer *t, RRandomPool *pool)
{
    t->deadline += (uint32_t)RRandomRange(pool, t->randMin, t->randMax) * 100;
}

void RRandomTimerSetRange(RTimer *t, uint32_t minTicks, uint32_t maxTicks)
{
    t->randMin = (int32_t)(minTicks / 100);
    t->randMax = (int32_t)(maxTicks / 100);
}
