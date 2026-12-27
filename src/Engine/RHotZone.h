#ifndef RHOTZONE_H
#define RHOTZONE_H
#include <stdint.h>

/* Pure parts of the RBubbleCleaner/RHotSpot-style tool objects (vtable 0x356288). */

/* Pointer hit test of FUN_0016fec6: the point is packed (v << 16 | h) and the
   window must match; the box is half open on the right and bottom. */
typedef struct {
    int16_t left, top, right, bottom;
} RHotBox;
int RHotBoxContains(const RHotBox *box, int16_t window, int16_t currentWindow, uint32_t packedPoint);

/* Idle gate of FUN_0016aa7a: fire only when more than 0.2 s passed since the last
   mouse movement and more than 0.11 s since the last fire; *lastFire is updated. */
int RIdleGate(double now, double lastMove, double *lastFire, double *elapsed);
/* RQuickTimeEraser (vtable 0x346a08) slot 0xc, FUN_00019330: resource id = state + 0xdf9. */
int16_t RQuickTimeEraserResourceId(int16_t state);
#endif
