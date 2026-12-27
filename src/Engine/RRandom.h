// The engine's random source (FUN_0014eaaa, FUN_0014fbde, FUN_00164128 and FUN_00018659). A pool object (capacity
// 10000, scale 0x3e00000000200000 as a double, a hair above 2^-31) hands out floats in [0, 1): a stored value is popped
// when the pool has one (the engine pre-fills it), otherwise random() times the scale. RRandomRange is FUN_00018659: a
// number from lo to hi inclusive, (int)((hi - lo) * r + 0.5) + lo, so the end values come up half as often as the
// others.
#ifndef RRANDOM_H
#define RRANDOM_H
#include <stddef.h>

typedef struct RRandomPool {
    float *values; // stored numbers, used from the end (the binary's begin and the cursor at +4)
    size_t count;
    double scale;
    long (*source)(void); // random() of the C library when 0
} RRandomPool;

#define RRANDOM_SCALE 4.6566128752457969e-10 // the binary's double 0x3e00000000200000
void RRandomPoolInit(RRandomPool *p, float *storage, size_t count);
float RRandomNext(RRandomPool *p);                // FUN_00164128
int RRandomRange(RRandomPool *p, int lo, int hi); // FUN_00018659
#endif
