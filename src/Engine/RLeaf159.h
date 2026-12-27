#ifndef RLEAF159_H
#define RLEAF159_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-fifty-ninth batch: the clipped region blit shared by two bitmap copiers. Stack locals are scratch guest
 * addresses. */

/* FUN_002304f8 and FUN_0023074a (differing only in the copier): the destination rectangle (p7, p8, p7 + p2, p8 + p3) is
 * clipped against the port window rectangle of p1 (shorts +0x24 .. +0x32) and then against every rectangle of the clip
 * region get(word p1 + 0x10) (count short +0xe, rectangles of four shorts from +8, walked from the last); each
 * non-empty piece maps its corner through mapPt(p1, scratch + 28, scratch + 24) and calls copy(base + y * depth + x,
 * src + (top - p8) * p4 + p6 + (left - p7), depth, p4, width, height), base = pixBase(portPixMap(word p1 + 4)) and
 * depth = the pixel map's low 15 bits of short +4. The rectangles live at scratch (dest), + 8 (piece) and + 16 (clip).
 */
void RBlitClipped(const RGuest70 *g, uint32_t p1, int16_t p2, int16_t p3, int16_t p4, uint32_t p6, int16_t p7,
                  int16_t p8, uint32_t scratch, RCall8 get, RCall8 mapPt, RCall8 portPixMap, RCall8 pixBase,
                  RCall8 copy);
#endif
