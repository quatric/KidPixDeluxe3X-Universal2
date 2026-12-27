// Per-pixel colour effects of Kid Pix's effect brushes, ported from the
// engine's pixel functions. Colours are 8-bit RGB; hue is 0-359 degrees,
// saturation and value 0-255.
#ifndef KPColorEffects_h
#define KPColorEffects_h

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void KPRGBToHSV(uint8_t r, uint8_t g, uint8_t b, int16_t *h, int16_t *s, int16_t *v);
void KPHSVToRGB(int16_t h, int16_t s, int16_t v, uint8_t *r, uint8_t *g, uint8_t *b);

typedef enum {
    KPEffectGreyscale,
    KPEffectSolarize,
    KPEffectPosterize,
    KPEffectHueShift,
    KPEffectNuclear,
    KPEffectXRay,
    KPEffectSepia,
    KPEffectLighten,
    KPEffectPointilize,
    KPEffectColorize,
    KPEffectStripColor, // RStripColor: saturation to 0, or (alternate) down by 1
} KPEffect;

// Applies an effect to one pixel. alternate is the brush's second mode: posterize
// uses 16 levels instead of 4, hue shift turns the other way (330 instead of 30 degrees),
// lighten darkens (adds 8 to each channel, or takes 8 away).
// The random numbers (in [0, 1)) of the pointilize effect come from this function, drand48 by default.
void KPSetRandom(double (*random01)(void));

// The colour the colorize effect paints with (the brush colour): pixels keep their value but take
// this colour's hue and saturation.
void KPSetBrushColor(uint8_t r, uint8_t g, uint8_t b);

void KPApplyEffect(KPEffect effect, int alternate, uint8_t *r, uint8_t *g, uint8_t *b);

// The blend of the engine's real brush (RRealBrush, FUN_0012a9cc): a brush pixel of coverage 0-255
// (255 counts as 254) is mixed into the picture with the factor coverage / denominator, the
// denominator being supplied by the brush type (airbrush: a random 1..n+1 times 255; bristle: 254 * n).
// A denominator of zero or less paints nothing. The factor may exceed 1 when the coverage is larger
// than the denominator; the channels then wrap like the engine's bytes do.
float KPBrushFactor(uint8_t coverage, float denominator);
uint8_t KPBlendBrushChannel(uint8_t brush, uint8_t dest, float factor);

typedef enum {
    KPNeighborEmboss,
    KPNeighborEdge,
} KPNeighborEffect;

// Effects that compare a pixel with the pixel two to the right and two below it
// (clamped to the picture; the caller supplies that neighbour). The result is a
// grey level written to r, g and b. Emboss gives the pixel's value plus 127 minus
// the neighbour's, clamped; edge folds that around the middle and doubles it, so
// flat areas come out light and changes dark.
void KPApplyNeighborEffect(KPNeighborEffect effect, uint8_t nr, uint8_t ng, uint8_t nb, uint8_t *r, uint8_t *g,
                           uint8_t *b);

#ifdef __cplusplus
}
#endif

#endif
