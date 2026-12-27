// The geometric picture effects of the engine (Pinch, Spherize, Ripple, Whirl, Shear), ported from
// the slot 53 methods of RPinch, RSpherize, RRipple, RWhirl and RShear. They work on 32-bit pixels
// and do not care about the channel order.
#ifndef KPWarpEffects_h
#define KPWarpEffects_h

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    KPWarpPinch,
    KPWarpSpherize,
    KPWarpRipple,
    KPWarpWhirl,
    KPWarpPulse,
    KPWarpKaleidoscope,
    KPWarpWavelet,
    KPWarpBurlap,
    KPWarpBubbles,
} KPWarp;

// Moves the point (x, y), measured from the effect's centre, to where its pixel is read from.
// radius is half the larger side of the picture; strength is the engine's small integer parameter
// (ripple and whirl divide by it; zero leaves the point alone); alternate is the second mode (a
// different ripple, and a whirl that turns the other way). (0, 0) never moves.
void KPWarpPoint(KPWarp warp, int strength, int alternate, float radius, float *x, float *y);

// Fills dst (width x height words, rowWords per row, may not overlap src) with src warped around the
// centre (cx, cy): each destination pixel reads the source pixel the warped point lands on, or
// `outside` when that lies beyond the picture. As in the engine, the first row and column are never read.
void KPWarpImage(const uint32_t *src, uint32_t *dst, int width, int height, size_t rowWords, KPWarp warp, int strength,
                 int alternate, int cx, int cy, uint32_t outside);

// Flip: the picture mirrored left to right (alternate 0) or top to bottom (alternate 1).
void KPFlipImage(const uint32_t *src, uint32_t *dst, int width, int height, size_t rowWords, int alternate);

// Shear: every row is moved sideways by a random whole number of pixels between -3 * strength and
// 3 * strength (alternate: 12 * strength); the pixels pushed out are lost, the gap keeps what dst had.
// random01 returns a number in [0, 1).
void KPShearImage(const uint32_t *src, uint32_t *dst, int width, int height, size_t rowWords, int strength,
                  int alternate, double (*random01)(void));

#ifdef __cplusplus
}
#endif

#endif
