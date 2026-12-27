#ifndef RLEAF204_H
#define RLEAF204_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Two-hundred-and-fourth batch: the indexed-to-32-bit pixel expansion of a decoded bitmap. */

/* FUN_0025bb70: p + 0x34 = palette (3 bytes per entry), p + 0x28 = bitmap record (width short +8, height short +10,
 * format short +0x10, row bytes word +0xc, pixels word +0x1c), p + 0x2c byte = bits per pixel, p + 0x30 = first palette
 * index. When the palette exists and the record has no pixels yet, allocates height * ((width * 4 + 15) & ~15) bytes
 * with alloc(size); on success the record format becomes 0x2005 and every pixel (read as the little-endian value of its
 * bits-per-pixel / 8 bytes, going on from palette-index word p + 0x30 * 3 + palette) becomes an RGB palette entry with
 * alpha 0xff in 4 bytes; the row bytes are stored, release(palette) runs, p + 0x34 clears and the new pixels go to the
 * record. */
void RExpandIndexedPixels(const RGuest70 *g, uint32_t p, RCall8 alloc, RCall8 release);
#endif
