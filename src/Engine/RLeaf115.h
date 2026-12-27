#ifndef RLEAF115_H
#define RLEAF115_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-fifteenth batch: a tree-owned object clear and a context rectangle fill. */

/* FUN_000c650e: for each node from word p + 0x21c until p + 0x214 (next(node)): the object at word node + 0x10, when
 * set: fin(obj), del(obj); then erase(p + 0x210, word p + 0x218); word p + 0x21c = word p + 0x220 = p + 0x214; word p +
 * 0x218 = 0; word p + 0x224 = 0; short p + 0x20c = 0. */
void RClearOwnedTree(const RGuest70 *g, uint32_t p, RCall8 next, RCall8 fin, RCall8 del, RCall8 erase);
/* FUN_00260e8c: ctx = word p + 0x30 set and byte (word (p + 4) + 7) set: save(ctx); b = word (word (word p + 4) +
 * 0x14): x0 = word b + 0x1c, y0 = word b + 0x20, x1 = word b + 0x24, y1 = word b + 0x28; slot 0x40 of p with word (word
 * p + 4) + 4; fill(ctx, x0, y0, x1 - x0, y1 - y0) in floats (as ints here); restore(). */
void RFillBoundsRect(const RGuest70 *g, uint32_t p, RCall8 save, RVcall75 vc,
                     void (*fill)(uint32_t ctx, float x, float y, float w, float h), RCall8 restore);
#endif
