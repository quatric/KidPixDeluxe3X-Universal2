#ifndef RLEAF214_H
#define RLEAF214_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Two-hundred-and-fourteenth batch: the resource-name table lookup of the resource map and the argument list walker of
 * the call-descriptor tables. */

/* FUN_00264066: h is a resource map handle (deref(h) must begin with 'RMAP' = 0x524d4150 and the byte at +0x3d + id *
 * 0x1e must not overlap maskByte; otherwise errno 0x28d5 is returned). The name table at deref(word +0x20) maps ids:
 * its ushort +2 is the group count, group g starts at the offset ushort[g * 4 + 4] and lists count (ushort 0) pairs
 * (value, id). A match stores word(table + (g * 4 + 2) * 2) to outA and the pair's value to outB; a non-null name
 * receives the name from the second list at offset ushort[g * 4 + 5], copied with strncpy semantics for 0x20 bytes
 * (always terminated) at the offset the matching entry gives plus the table's first ushort. Returns 0 when found, else
 * 0x28a3; the result is also written with setErr. */
uint32_t RResourceNameLookup(const RGuest70 *g, uint32_t id, uint32_t h, uint32_t outA, uint32_t outB, uint32_t name,
                             uint8_t maskByte, RCall8 deref, void (*setErr)(uint32_t code));
/* FUN_002733c4: walks the chain of descriptor nodes (word +8 of the list is the first; each node: next word +0, kind
 * word +8, count word +12, entries from +16 when kind is 1 else from +12 * count + 4, 12 * kind bytes apart; each entry
 * starts with a ushort tag and has its value at +4). The first entry ever seen is passed as (3, xlat'd value, 3) after
 * a (1, same, 1) call when its tag is 3, otherwise as (1, value address, 1); later entries with tags 1 and 2 are passed
 * as (2, value address, 1), tag 3 translates the value with xlat(param1, value, buf, kind) and goes as (3, buf, 3), tag
 * 0 is skipped. cb(a, b, c, ctx). */
void RWalkDescriptors(const RGuest70 *g, uint32_t param1, RCall8 cb, uint32_t list, uint32_t ctx, uint32_t buf,
                      RCall8 xlat);
#endif
