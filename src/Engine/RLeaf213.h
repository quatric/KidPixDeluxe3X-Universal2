#ifndef RLEAF213_H
#define RLEAF213_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Two-hundred-and-thirteenth batch: a gain ramp applied to an audio buffer list and a region handle transform. */

/* FUN_001e4660: bufs is the buffer list (word 0 = channel count; one channel: word +4 = frame stride, word +12 = float
 * data, which is multiplied over frames * stride elements by successive gains; otherwise 3-word records from +4 whose
 * third word is the float data pointer, each multiplied over the first n gains). The gains are the float table at word
 * +0x28 of self (word +0x34 when useAlt) starting at element offset; n = min(count, word(self + 0x44) - offset)
 * (unsigned). A zero channel count throws 0xffffd58c and a negative available count throws -1 through fail(code). */
void RApplyGains(const RGuest70 *g, uint32_t self, uint32_t bufs, uint32_t count, uint32_t offset, uint32_t useAlt,
                 void (*fail)(int32_t code));
/* FUN_00165148: every sub-region of the region handle h (only walked when isRegion(h) is non-zero, the handle is not 0,
 * the master pointer is not 0 and the region's short +0xe, its point count, is non-zero; otherwise failBadRegion() is
 * called) has its rectangles mapped through xform(self, rectAddr, outAddr): the first rectangle (4 shorts at +0x10)
 * replaces +0x10/+0x14 and the bounding box at +4/+8; each further rectangle k (8 bytes at +0x10 + 8 k) replaces itself
 * and joins the bounding box with unionRect(base + 4, rect). The next sub-region starts 0x10 + 8 * count bytes on,
 * until the handle size (size(h)) is consumed. */
void RTransformRegion(const RGuest70 *g, uint32_t self, uint32_t h, uint32_t scratchIn, uint32_t scratchOut,
                      RCall8 isRegion, RCall8 master, RCall8 lock, RCall8 size, RCall8 xform, RCall8 unionRect,
                      RCall8 unlock, void (*failBadRegion)(void));
#endif
