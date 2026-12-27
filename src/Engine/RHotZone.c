#include "RHotZone.h"

int RHotBoxContains(const RHotBox *b, int16_t window, int16_t currentWindow, uint32_t p)
{
    int16_t h = (int16_t)p, v = (int16_t)(p >> 16);
    return window == currentWindow && b->left <= h && h < b->right && b->top <= v && v < b->bottom;
}

int RIdleGate(double now, double lastMove, double *lastFire, double *elapsed)
{
    double e = now - lastMove;
    if (elapsed) *elapsed = e;
    if (0.2 < e && 0.11 < now - *lastFire) {
        *lastFire = now;
        return 1;
    }
    return 0;
}

int16_t RQuickTimeEraserResourceId(int16_t state)
{
    return (int16_t)(state + 0xdf9);
}
