// The gradient fill's table (RGradientFill, FUN_001311be): the 'grad' resource 21300 of Data/Tools/Tp.MHK (the swatches
// are the 'tBMP' resources 21300 + index, FUN_001316b0 maps a swatch id minus 0x5334 to the table index). It is a list
// of gradients, each u16 type, u16 stop count and then per stop u16 position (0...100) and the colour as red, green,
// blue, alpha bytes (all big endian). Type 2 runs left to right over the picture, type 1 top to bottom, type 0 is
// radial (rings round the picture's centre that the pointer pulls toward itself). For the linear ones the pointer's
// place moves the middle of the gradient (FUN_001312b0): with f the pointer's fraction across the picture, a stop at p
// <= 50 goes to p * 2 f and one above 50 to p * (2 - 2 f) + (4 f - 2) * 50, the run ending at the first stop that falls
// past 100.
#ifndef KPGRADIENT_H
#define KPGRADIENT_H
#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define KPGRADIENT_MAX_STOPS 16

typedef struct {
    int type; // 0 radial, 1 vertical, 2 horizontal
    int stops;
    int position[KPGRADIENT_MAX_STOPS];     // 0...100
    uint8_t color[KPGRADIENT_MAX_STOPS][4]; // red, green, blue, alpha
} KPGradient;

// Reads gradient number `index` out of the resource's bytes; returns 0 on success, -1 when the data has no such
// gradient.
int KPGradientRead(const uint8_t *data, size_t length, int index, KPGradient *out);

// The stop positions of a linear gradient after the pointer fraction f (0...1) moved its middle, as 0...100 floats, cut
// where the run passes 100 (that stop is moved to exactly 100). Returns the number of stops left; positions and colours
// are in `out`.
int KPGradientWarp(const KPGradient *gradient, double f, double positions[KPGRADIENT_MAX_STOPS],
                   int sources[KPGRADIENT_MAX_STOPS]);

#ifdef __cplusplus
}
#endif
#endif
