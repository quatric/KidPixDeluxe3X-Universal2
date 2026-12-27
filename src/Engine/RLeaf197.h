#ifndef RLEAF197_H
#define RLEAF197_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-ninety-seventh batch: the vector<4-byte element> range insert (one routine instantiated twice:
 * FUN_00193842 with its helpers FUN_00193694 / FUN_001936d8 / FUN_00193664 and FUN_001d9740 with FUN_001d91b8 /
 * FUN_001d94d8 / FUN_001d91da). */

/* vec words: +0 begin, +4 end, +8 capacity end. Inserts the bytes [first, last) at pos. A range larger than the free
 * space reallocates: new capacity = size + max(size, count) (clamped to 0x3fffffff; more than 0x3fffffff - size
 * elements reports lengthError()), alloc(vec, capacity, 0) gives the new buffer, the head [begin, pos) goes through
 * copyRange(src, srcEnd, dest) and returns its end, the new bytes are moved in, the tail is copied after them, the old
 * buffer is released with del(old) and the three words are replaced. Otherwise the elements after pos shift up (a range
 * shorter than the tail copies the last count elements to the end with copyRange, widens the end and runs copyBack(pos,
 * oldEnd - count, oldEnd) before the new bytes are moved in; a longer range moves its excess part to the end first) as
 * the standard library does. */
void RVectorRangeInsert(const RGuest70 *g, uint32_t vec, uint32_t pos, uint32_t first, uint32_t last, RCall8 alloc,
                        RCall8 copyRange, RCall8 copyBack, RCall8 del, RCall8 lengthError);
#endif
