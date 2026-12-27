#ifndef RLEAF199_H
#define RLEAF199_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf113.h"

/* Hundred-and-ninety-ninth batch: a frame-collection relayout, a clipped rectangle intersection and a panel redraw. */

/* FUN_001b1f06 (RFrameCollectionView layoutAndResize): layout; the frame comes back through frameRect (x, y, w, h as 4
 * words at frameRect); w,h are converted from the superview with convertSize:fromView:, fitted with adjustSizeToFit:
 * (sizes passed packed as two sends: width then height words returned by the senders at scratch), converted back with
 * convertSize:toView: and applied through the NSView setFrame: super send (superSetFrame(self, x, y, w, h)); then
 * setNeedsDisplay:1. Each size step is modelled as returning the width and writing the height to hOut. */
void RFrameCollectionRelayout(const RGuest70 *g, uint32_t self, uint32_t frameRect, uint32_t wh, RMsg113 msg,
                              void (*superSetFrame)(uint32_t self, uint32_t x, uint32_t y, uint32_t w, uint32_t h));
/* FUN_00066db2: the 8-byte value at gAddr is copied twice; the first copy (rect A) goes through clip(A, word(self +
 * 0x84) + 0xa0), the second (B) through clip(B, word(self + 0x80) + 0xa0). Result: lo word = A's first word; next short
 * = B's short +4 (or A's original short when it is 0); top short = B's short +6 (or A's original short +6 when 0).
 * Returns (lo | hi << 32). */
uint64_t RClippedBounds(const RGuest70 *g, uint32_t self, uint32_t gAddr, uint32_t scratchA, uint32_t scratchB,
                        RCall8 clip);
#endif
