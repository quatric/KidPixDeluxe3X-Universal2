#ifndef RLEAF138_H
#define RLEAF138_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-thirty-eighth batch: a first-nonzero-byte scan with a resolver, a doubly linked list splice by kind, an
 * ordered-tree lookup-or-insert and an id-keyed record append. */

/* FUN_001d6b76: with cb set, word p1 + 20 non-zero is returned; byte p1 + 16 clear scans the bytes from word p1 + 8 to
 * word p1 + 4 + word p1 for the first non-zero byte at offset n (counted from one past the start): h = cb(0, n), 0
 * gives 2, else r = use(p1, h, n): 0 stores h at word p2 and returns 0, otherwise r; all other cases return 2. */
uint32_t RFirstNonzeroResolve(const RGuest70 *g, uint32_t p1, uint32_t p2, RCall8 cb, RCall8 use);
/* FUN_00162a34: when the kind short +0x38 of p differs from kind, the first node of head() with that kind has p spliced
 * beside it after unlink(old kind, 0, 1): after the node for (flag zero and kind 10) or (flag non-zero and kind not 1),
 * before it otherwise (links word +0x10 next, word +0x14 previous). */
void RRelinkByKind(const RGuest70 *g, uint32_t p, int16_t flag, int16_t kind, RCall8 head, RCall8 unlink);
/* FUN_0018b6da: lower-bound search of the (word, short) key at p2 in the tree of p1 (header at +4, root word +8, nodes:
 * left +8, right +12, key word +16, key short +20); inserts through insert(p1, hint, scratch) with the key at scratch
 * (word), scratch + 4 (short) and 0 at scratch + 8 unless an equal key exists; returns the node + 0x18. */
uint32_t RTreeFindOrInsert(const RGuest70 *g, uint32_t p1, uint32_t p2, uint32_t scratch, RCall8 insert);
/* FUN_0018f70a: -1 when a record with id already exists in the pointer list at word p1 + 0x24 (count word +8), else a
 * ten-byte zeroed record from alloc(10) with id, short +2 = value for kind 0x7454484d or short +4 = value for
 * 0x74415458 is appended with push(p1 + 0x24, scratch), the count grows and short +0x20 = 1; returns 0. */
int32_t RAddIdRecord(const RGuest70 *g, uint32_t p1, int16_t id, int16_t value, uint32_t kind, uint32_t scratch,
                     RCall8 alloc, RCall8 push);
#endif
