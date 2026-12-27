#ifndef RLEAF133_H
#define RLEAF133_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-thirty-third batch: two bit-stream record writers and a keyframe accumulator. */

/* FUN_0025129e: two sub-records at the offsets (shorts rec, rec + 2, zero meaning none) have their bit lengths (the
 * position of the highest set bit of their first short, 0 for none) staged at scratch and scratch + 1; put509(p, a,
 * extra), put4ff(p, b, extra), put9b4(p, 4, len1), put9b4(p, 4, len2) and putbb6(p, rec + short rec + 4, len1, len2,
 * extra) all returning zero complete the record (word p + 4 = 0, return 0), else word p + 4. */
uint32_t RPutPairedRecord(const RGuest70 *g, uint32_t p, uint32_t rec, uint32_t extra, uint32_t scratch, RCall8 put509,
                          RCall8 put4ff, RCall8 put9b4, RCall8 putbb6);
/* FUN_001897d8: n = twelve-byte entries between words p + 4 and p + 8; limit = min(n * k, count); used = limit / k (n
 * minus that when from the end); the first `used` entries (at least one) from word p + 4 accumulate: shorts +0 and +2
 * of each entry summed, the float at +4 multiplied (from 1), the float at +8 summed; the flag short *flag = 1 when not
 * every entry was covered (from the start) or the first of one (from the end); the sums go to out (short, short, float
 * product at +4, float sum at +8). Returns 1. */
uint32_t RAccumulateEntries(const RGuest70 *g, uint32_t p, uint32_t count, int16_t fromEnd, uint32_t out, uint32_t flag,
                            uint32_t k);
/* FUN_00253720: a paged record writer: eff8(p, scratch) positions, six zero bytes are put, then three sub-records are
 * written through f2f5e, f27fa (offsets stored as shorts relative to the position) and two single bytes through f0726
 * and f31f6, which closes the record: *out = position and word p + 4 = 0. Any failure returns word p + 4. */
uint32_t RPutPagedRecord(const RGuest70 *g, uint32_t p, uint32_t a2, uint32_t out, uint32_t a4, uint32_t scratch,
                         RCall8 eff8, RCall8 ef40, RCall8 f076, RCall8 f2f5e, RCall8 f27fa, RCall8 f0726, RCall8 f31f6);
#endif
