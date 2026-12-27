#ifndef RLEAF148_H
#define RLEAF148_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf118.h"

/* Hundred-and-forty-eighth batch: a strided float scaling over record triples and a transformed point clamped to the
 * global rectangle. */

typedef double (*RRectFn148)(void);

/* FUN_00211edc: f = (float)get(a, b); each triple (count n, byte size >> 2 = m, pointer s) of p from p + 4 with m and s
 * non-zero: for each of n columns the floats from s (+ k) to s + m + k at stride n are multiplied by f (four per pass).
 */
void RScaleStridedRecords(const RGuest70 *g, uint32_t p, uint32_t a, uint32_t b, RDouble2_118 get);
/* FUN_0020c194: the point (floats at pt) is transformed by the matrix at word p + 4 (a b c d tx ty), each coordinate
 * clamped to [min, max] of the global rectangle (maxX, minX, maxY, minY) and written to scratch / scratch + 4, then
 * vcall(p, 0xc, scratch). */
void RClampTransformedPoint(const RGuest70 *g, uint32_t p, uint32_t pt, uint32_t scratch, RRectFn148 maxX,
                            RRectFn148 minX, RRectFn148 maxY, RRectFn148 minY, RVcall75 vcall);
#endif
