#ifndef RLEAF134_H
#define RLEAF134_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-thirty-fourth batch: a table row lookup with a swapped maximum and a resource-list parse. gAddr is the
 * address of the global holding the table object. */

typedef uint64_t (*RCall64_134)(uint32_t a);

/* FUN_0016600c: the row holding the short p1 + 6 is found among the ranges (starts at table + 0x158, counts at table +
 * 400, shorts) below the short count at table + 0x1ac; its index within the whole (sum of the earlier counts plus the
 * offset) must be non-negative; the record table word at table + 0x104 + (short table + 0x174 + 2 * row) * 4 gives the
 * largest swapped short among the first two shorts of its entries (a record's offset word at +8 + 4 * i from the record
 * table's base); that maximum goes to *out and the word at table + 0x1790 + index * 4 is returned (0 on any miss). */
uint32_t RRowLookupMax(const RGuest70 *g, uint32_t p1, uint32_t out, uint32_t gAddr);
/* FUN_001670c0: id = short p1 + 4 - 20000 (must be non-negative): the first of the first 700 table entries (words at
 * table + 0x1790) whose short +2 is 0x204e is found (an empty slot stops with 0); the record at entry + id must exist;
 * origin = make64(word p1 + 0xc) is staged at scratch and fixed with fix(scratch, record + 0x10); the items from record
 * + 0x1a are walked: type 0x10 (count at +1, then count six-byte entries after a two-byte header) runs onList(p1,
 * items), type 3 runs onItem(p1, item), a zero type ends; the step is the byte at +1; the result is done(p1). */
uint32_t RParseResourceList(const RGuest70 *g, uint32_t p1, uint32_t gAddr, uint32_t scratch, RCall64_134 make64,
                            RCall8 fix, RCall8 onList, RCall8 onItem, RCall8 done);
#endif
