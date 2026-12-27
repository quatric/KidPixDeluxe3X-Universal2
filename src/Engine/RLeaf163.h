#ifndef RLEAF163_H
#define RLEAF163_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-sixty-third batch: a bounds update that moves one edge of an object's rectangle and redraws the union.
 * Stack locals are scratch guest addresses. */

/* FUN_00069134: o = word p1 + 200; the rectangle r (4 shorts) = vcall slot 0x30 (o) is changed according to the vcall
 * slot 0x6c (o) edge kind: 0 sets short 0 = short p1 + 0x60 and short 1 = short p1 + 0x62, 1 sets short 0 and short 3,
 * 2 sets short 2 and short 1, 3 sets short 2 and short 3; the old rectangle at words o + 0x100 / + 0x104 inflated by
 * one pixel (first two shorts - 1, the last two + 1) is merged into the new one with union(r, old), the new one is
 * stored at o + 0x100 and handed to apply(p2, r), the global pair (word gAddr, + 4) to setPair(p2, pair), byte p1 +
 * 0x70 = 1, finish(p1, p2). r lives at scratch, the inflated old rectangle at scratch + 8 and the pair at scratch + 16.
 */
void RMoveBoundsEdge(const RGuest70 *g, uint32_t p1, uint32_t p2, uint32_t gAddr, uint32_t scratch, RVcall75 vcall,
                     RCall8 unionFn, RCall8 apply, RCall8 setPair, RCall8 finish);
#endif
