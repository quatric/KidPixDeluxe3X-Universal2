// The smear brush's step (RSmearBrush slot 19, FUN_0012ad34): finger painting. The brush carries a square of paint,
// `pen` pixels a side. At every step it first picks up the picture under its square as it was (the square is slid
// inside the picture if it hangs over an edge), then moves by (dx, dy), and lays the carried paint down under the new
// square weighted by the brush pad: out = carried * w + picture * (1 - w) per channel, with w = coverage / 127 (so a
// coverage above 127 overshoots, and the sum is rounded with + 0.5 and clamped to 0...255 as the original does). A pad
// pixel of coverage 0 leaves the picture alone. The brush does nothing at all (but still moves) while the square's top
// left corner is not inside the picture shrunk by pen + 1 on every side (the original's check, against the rectangle at
// +0x140 and +0x144 that is taken to be the picture's). The original writes alpha 0xff because its pictures are opaque;
// here alpha is blended like the colours, the same on an opaque picture. The original's pad-size square and the carried
// square share the pad's index, so they are laid over each other pixel for pixel. Unsettled from the decompiled code:
// whether the picture's right and bottom limits (+0x13c, +0x13e) are inclusive; the pick-up clamp treats them as
// inclusive and the laying down as exclusive, and this takes the picture's width and height as the exclusive limits for
// both.
#ifndef KPSMEARBRUSH_H
#define KPSMEARBRUSH_H
#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

// Fills the carried square with white (FUN_0012ac62, which the brush runs when it is set up).
void KPSmearBrushReset(uint8_t *carry, int pen);

// One step. `pixels`: a 4 byte per pixel picture, width x height, rows rowBytes apart, row 0 on top. `carry`: pen x pen
// x 4 bytes. `pad`: padWidth x padHeight coverage bytes at the top left of the square (pen = the larger of the two).
// *left and *top: the square's top left corner, moved by (dx, dy). Returns 1 when paint was laid down, 0 when the guard
// stopped it.
int KPSmearBrushStep(uint8_t *pixels, int width, int height, size_t rowBytes, uint8_t *carry, const uint8_t *pad,
                     int padWidth, int padHeight, int pen, int *left, int *top, int dx, int dy);

#ifdef __cplusplus
}
#endif
#endif
