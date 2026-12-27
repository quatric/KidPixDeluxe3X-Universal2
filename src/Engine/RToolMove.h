#ifndef RTOOLMOVE_H
#define RTOOLMOVE_H
#include <stdint.h>

/* FUN_00127654: moves a tool's rect and position by (dx, dy) and keeps it inside the drawing
   bounds. Used by 11 tool classes. Field offsets are those of the original object. */
typedef struct {
    int16_t posX, posY;                                       /* +0x20, +0x22 */
    int16_t left, top, right, bottom;                         /* +0x64, +0x66, +0x68, +0x6a */
    int16_t boundsLeft, boundsTop, boundsRight, boundsBottom; /* +0x138..+0x13e */
    int16_t width;                                            /* +0x3a, used by the wrap mode */
    int16_t wrap;                                             /* +0x632: 0 pins at the edge, nonzero wraps around */
    int16_t enabled;                                          /* +0x5b4 */
    int32_t moves;                                            /* +0x5bc counts calls */
    float fx, fy;                                             /* +0x5e0, +0x5e4 float copies of posX, posY */
} RToolMove;

void RToolMoveBy(RToolMove *t, int16_t dx, int16_t dy);
#endif
