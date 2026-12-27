#ifndef RLEAF162_H
#define RLEAF162_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-sixty-second batch: a cached path bounds computation and an object destructor. Stack locals are scratch
 * guest addresses. */

typedef void (*RPathBounds162)(uint32_t path, double out[4]);

/* FUN_0018d92e: with the cache short +0x14 clear: an empty or missing path (word p + 4, isEmpty(path)) zeroes the four
 * shorts +0xc .. +0x12, else bounds(path, [x y w h]) of the integral bounding box gives right = (short)(x + w) + short
 * +8 .., (the extents widened by short +0x18 * 2 + short +0x16 each side, offsets short +8 / +10 added); the cache
 * short is set; returns the 8 bytes at p + 0xc (low word first). */
uint64_t RPathBoundsCached(const RGuest70 *g, uint32_t p, RCall8 isEmpty, RPathBounds162 bounds);
/* FUN_0013d102: vtbl token set; a short word +0xc releases the named resource (name = nameOf(word +8) through
 * conv(scratch, name, 0, 0x8000100, 1), release(scratch), drop(scratch)); a held word +0x14 calls vcall slot 0x10 on
 * current() and disposes word +0x10; words +0x10, +0x18, +0x1c are freed (word +0x18 / +0x1c through freeObj); the
 * fourteen child objects from word +0xa4 on get vcall slot 0x18 (when their short +0xc is set) and slot 4; base(p),
 * word +0x7c freed with freeH, delete(p). */
void RDestroyOwner(const RGuest70 *g, uint32_t p, uint32_t vtbl, uint32_t scratch, RCall8 nameOf, RCall8 conv,
                   RCall8 release, RCall8 drop, RCall8 current, RVcall75 vcall, RCall8 disposeRes, RCall8 freeObj,
                   RCall8 base, RCall8 freeH, RCall8 deleteP);
#endif
