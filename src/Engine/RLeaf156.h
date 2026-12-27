#ifndef RLEAF156_H
#define RLEAF156_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf111.h"

/* Hundred-and-fifty-sixth batch: the three-segment envelope builders of a media track (x87 doubles passed in as double
 * callbacks). */

typedef void (*RSegment156)(uint32_t base, int32_t start, int32_t end, double v0, double v1);

/* FUN_001fdc40: once (byte p + 0x13c): flag byte +0x13d = doubles at +0x10c != 0 or +0x114 != 1.0; with the flag the
 * segments are built in base p + 0x11c after init(base): the range from (float)lo(p) to (float)hi(p) is split at a =
 * lo, a + ceil(hi - lo) * d1 and a + ceil(hi - lo) * d2: segment(base, lo, i1, 0, 1), (i1, i2, 1, 1) and, when i2
 * differs from hi, (i2, hi, 1, 0); the first only when lo differs from i1. */
void RBuildEnvelopeOnce(const RGuest70 *g, uint32_t p, void (*init)(uint32_t base), RDoubleCall111 lo,
                        RDoubleCall111 hi, RSegment156 segment);
/* FUN_0026a2fa: the same for base p + 300 with the doubles at p + 0x11c and p + 0x124, guarded by byte p + 0x14c (set
 * when run) and without the flag byte. */
void RBuildEnvelopeGuarded(const RGuest70 *g, uint32_t p, void (*init)(uint32_t base), RDoubleCall111 lo,
                           RDoubleCall111 hi, RSegment156 segment);
#endif
