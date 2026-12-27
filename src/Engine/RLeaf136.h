#ifndef RLEAF136_H
#define RLEAF136_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-thirty-sixth batch: a linked slot-table insertion with growth and a ranged action dispatcher over an
 * object list. */

/* FUN_0022bd2c: appends value to the slot table of p (count short +0, tail short +2, free-head short +4, table word +8;
 * eight-byte slots of prev short, next short, value word); a free slot is reused, else the table is grown with
 * alloc(old table or 0, bytes) (12 for a new table, (count * 3 + 3) * 4 otherwise); returns the new count (growth) or
 * the slot index + 1, or 0 when the allocation fails. */
int32_t RSlotTableAppend(const RGuest70 *g, uint32_t p, uint32_t value, RCall8 alloc);
/* FUN_0007445e: for each object word in the list between words p + 0x50 and p + 0x54 whose short at +0x166 lies in [lo,
 * hi] (hi = lo when 0; lo = -1 matches only a zero value): action 0 calls stop(word +0x160, 2), 1 calls a(word +0x160),
 * 2 flags short +0x146 = 1 (when no owner or the owner short +0x82 is set) and calls c(obj) when the word at gAddr is
 * set, 3 clears the current-object fields of p (short +0x60, short +0x6c, word +0x214) when it is obj and calls d(obj),
 * 4 calls e(p, obj) and revisits the index when short +0x164 is 5; the list bounds are re-read after every call. */
void RActOnRange(const RGuest70 *g, uint32_t p, int16_t lo, int16_t hi, uint16_t action, uint32_t gAddr, RCall8 stop,
                 RCall8 a, RCall8 c, RCall8 d, RCall8 e);
#endif
