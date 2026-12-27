#ifndef RLEAF175_H
#define RLEAF175_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf113.h"

/* Hundred-and-seventy-fifth batch: a bit-packed table writer and a registry parser initialiser. */

/* FUN_002513d6: writer p (word +4 error, +8 byte position, +0xc bit position); table = counted ushort list at tbl
 * (count at +0, word offsets at tbl + 4 + i * 4 to length-prefixed packed items, high nibble / low nibble = two sizes),
 * wide = word halves flag. The position advances by count * (wide ? 4 : 2) past the offset table and the bit position
 * clears; per item i: the length byte is put with emit(p, 1, scratch [byte]), the item body with pack(p, item + 1, byte
 * >> 4, byte & 15, 0), then the position (rounded up to a whole byte, kept as bytes) restarts at start + i * step and
 * the item's byte offset (relative to start; a short in the narrow form, a word in the wide form) is emitted with
 * emit(p, 2 or 4, scratch) and the position is restored to the saved end. A failing emit / pack returns word p + 4; a
 * complete table clears p + 4 and returns 0. */
uint32_t RWritePackedTable(const RGuest70 *g, uint32_t p, uint32_t tbl, int16_t wide, uint32_t scratch, RCall8 emit,
                           RCall8 pack);
/* FUN_001dfeb2 (KPLightboardRegistryParser initWithURL:builder:; ivars +0x14 url copy, +0x18 container, +0x1c resource,
 * +0x20 parser, +0x34 builder): super init; a non-nil self with validateReadingURL: true gets container =
 * initWithReadingURL: of an allocated directory container, resource = new resource and
 * loadFromContainer:chunksProcessor: (0 = ok), an NSXMLParser initWithData: of the registry chunk's data, delegate
 * self, reset, the copied URL and the builder; any failure releases self and returns 0. Class handles are the sentinels
 * 1 (container), 2 (resource), 3 (parser). */
uint32_t RInitRegistryParser(const RGuest70 *g, uint32_t self, uint32_t url, uint32_t builder, RMsg113 msg);
#endif
