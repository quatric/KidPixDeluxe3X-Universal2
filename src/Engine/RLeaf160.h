#ifndef RLEAF160_H
#define RLEAF160_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-sixtieth batch: the indexed-source twins of the clipped region blit. */

/* FUN_0022feb4 (copy16 = FUN_0022aaa0, copyOther = FUN_0022ab16) and FUN_002301d6 (FUN_0022a9c0, FUN_0022aa31): as
 * RBlitClipped with the source at p6 + (ushort p6) read as indexed pixels: depth short p1 + 0x4c == 16 runs prep16()
 * first and uses copy16(dst, src, depth, p4, w, h, tab16), anything else prepOther() and copyOther(.., tabOther); the
 * destination x is scaled by 2 for 16 bits, 4 for 32 and 1 otherwise. */
void RBlitClippedIndexed(const RGuest70 *g, uint32_t p1, int16_t p2, int16_t p3, int16_t p4, uint32_t p6, int16_t p7,
                         int16_t p8, uint32_t scratch, uint32_t tab16, uint32_t tabOther, RCall8 get, RCall8 mapPt,
                         RCall8 portPixMap, RCall8 pixBase, RCall8 prep16, RCall8 prepOther, RCall8 copy16,
                         RCall8 copyOther);
#endif
