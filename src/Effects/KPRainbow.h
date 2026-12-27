// The rainbow tool's arch (RRainbow slot 19, FUN_00136d16, with the display lists of FUN_001368a0). Dragging a
// rectangle draws an arch standing on the rectangle's bottom edge: a half ring of 61 steps from 180 to 360 degrees,
// whose outer edge is the ellipse that fills the rectangle (centre in the middle of the bottom edge) and whose inner
// edge is that ellipse scaled by `inner` (0.7, or 0.85 with the Option key; the engine builds a third list with 0.4). A
// 16 texel colour ramp (the bytes at 0x370e20 of the original) is laid across the band, the outer edge at texture
// coordinate 0.25 and the inner at 0.9375, linearly filtered: transparent, violet, purple, blue, cyan, green, lime,
// yellow, orange, red, then transparent again. It blends with the alpha of the ramp times 0.6 (1.0 with Command held,
// 0.3 with Shift).
#ifndef KPRAINBOW_H
#define KPRAINBOW_H
#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

// The ramp colour at texture coordinate u (0...1) with GL_LINEAR and clamp to edge: red, green, blue, alpha bytes as
// floats 0...255.
void KPRainbowRamp(double u, double rgba[4]);

// Draws into a premultiplied RGBA picture (row 0 on top) the arch of the rectangle left, top, right, bottom (top is the
// apex). A rectangle with no width or height draws nothing.
void KPRainbowDraw(uint8_t *pixels, int width, int height, size_t rowBytes, int left, int top, int right, int bottom,
                   double inner, double alpha);

#ifdef __cplusplus
}
#endif
#endif
