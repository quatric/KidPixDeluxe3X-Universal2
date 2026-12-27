#ifndef RLEAF215_H
#define RLEAF215_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Two-hundred-and-fifteenth batch: a backslash-separated Pascal string splitter and the vector range insert of the
 * object vector (a third twin of the batch 197 routine). */

/* FUN_0023ec7f: the Pascal string at pstr (length byte + text) is split at its first and second backslash. With no
 * backslash nothing changes. With one: pstr becomes empty (length byte 0), out2 gets the text before it and out3 the
 * text after it (C strings). With two: pstr is overwritten with the C string of the part before the first, out2 the
 * part between and out3 the part after the second. */
void RSplitBackslashString(const RGuest70 *g, uint32_t pstr, uint32_t out2, uint32_t out3);
/* FUN_001b5432: the range insert for a vector of ref-counted 4-byte objects (the object twin of RVectorRangeInsert).
 * The vector words are begin +0, end +4, capacity end +8. A range that does not fit reallocates to size + max(size,
 * count) (clamped to 0x3fffffff; larger counts report lengthError()): alloc(vec, cap, 0), moveOld(begin, pos, dest)
 * returns the new end, copyNew(first, last, dest) the end after the new elements, moveOld(pos, end, dest) the tail,
 * destroy(elem) on every old element, del(old) and the three words are replaced. Otherwise the tail is moved up in
 * place (moveOld on the last count elements, copyBack(pos, end - count, end) when the range is shorter than the tail;
 * else the surplus new part is copied past the end first) and assign(first, mid, pos) copies the head of the new range
 * over the gap. */
void RObjVectorRangeInsert(const RGuest70 *g, uint32_t vec, uint32_t pos, uint32_t first, uint32_t last, RCall8 alloc,
                           RCall8 moveOld, RCall8 copyNew, RCall8 copyBack, RCall8 assign, RCall8 destroy, RCall8 del,
                           RCall8 lengthError);
#endif
