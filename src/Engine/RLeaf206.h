#ifndef RLEAF206_H
#define RLEAF206_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Two-hundred-and-sixth batch: the PackBits expansion of a packed pixmap record. */

/* FUN_001b72f5: src is the byte address of a packed pixmap (rows = ushort +2, row bytes = short +4, flags byte +6 with
 * bit 3 meaning a ushort +8 holds an extra header length). alloc(size) makes the zeroed destination (0 = failure,
 * returns 0). The header (8 + extra bytes) is copied with the ushort at +6 masked with 0xf0; each row is a ushort byte
 * count followed by PackBits runs (control byte < 0x80: copy control + 1 literal bytes; otherwise repeat the next byte
 * (control & 0x7f) + 1 times) expanded into consecutive rows of row-bytes pitch. Returns what alloc returned. */
uint32_t RUnpackPackedPixmap(const RGuest70 *g, uint32_t src, RCall8 alloc);
#endif
