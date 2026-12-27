#ifndef RLEAF195_H
#define RLEAF195_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf111.h"
#include "RLeaf113.h"
#include "RLeaf118.h"
#include "RLeaf178.h"

/* Hundred-and-ninety-fifth batch: a bit writer, a float buffer scaler, a gradient debug printer and an indexed bitmap
 * decoder. */

/* FUN_0024f9b4 (a bit-level writer w: word +4 = error, +8 = current byte index, +0xc = bit index, +0x10 = loaded byte
 * index, short +0x14 = dirty, byte +0x16 = cached byte; slot 0x10 flushes the cached byte (index, 1, +0x16), slot 8
 * gives the stream size, slot 0xc loads a byte): puts nbits of value (high bits first); returns 0 or the error word
 * after a failing slot call. */
uint32_t RPutBits(const RGuest70 *g, uint32_t w, uint32_t nbits, uint32_t value, uint32_t scratch, RVcall75 vcall);
/* FUN_0026a633: scale = (float) rate(a, b); for each of the n entries (words stride, size, data; three words each from
 * p + 4) with non-null data and size >> 2 non-zero, every float of the (size >> 2) floats is multiplied by the scale
 * (walked in the interleaved order of the original: four channel floats stride floats apart). */
void RScaleChannelBuffers(const RGuest70 *g, uint32_t p, uint32_t a, uint32_t b, RDouble2_118 rate);
/* FUN_001dc6cc: text (or "" when null), then by the type byte at p: 0x12 / 0x10 print "{radial gradient =" / "{linear
 * gradient =", a line end, per stop (count byte at word (p + 8) + 0x18, stops of five bytes from +0x19, ratio byte
 * first, colour at +0x1a) text + "\t{ratio = " n ", color = " color "}" and a line end, then text and "}"; 0 prints
 * "{solid color = " color(p + 8) "}"; 0x40 / 0x41 print "{tiled bitmap = {}}" / "{clipped bitmap = {}}"; a line end
 * follows when text was given. */
void RPrintGradient(const RGuest70 *g, uint32_t p, uint32_t out, const char *text, RPuts178 puts, RPutNum178 putNum,
                    RCall8 color, RCall8 endl);
/* FUN_0025b92e: after base(p1, p2, p3) (non-zero returns it), the header record (word pointer at word (word p1 +
 * 0x28)): byte p1 + 0x2c = depth code 3 / 4 / 5 selects (count byte / ushort / word at +5) + 1 stored at word p1 + 0x30
 * with the data at +6 / +7 / +9 and the row bytes at word (hdr + 0xc) = ushort (hdr + 8) * 1 / 2 / 4; other codes
 * return 1; byte p1 + 0x2c = 1 << code; a buffer of ushort (hdr + 10) * word (hdr + 0xc) + count * 3 bytes is allocated
 * and uncompressed from the data (length = hdr word 1 - (data - hdr word 0)); success stores it at word p1 + 0x34 and
 * returns 0, a failure frees it and returns 1. */
uint32_t RDecodeIndexedBitmap(const RGuest70 *g, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t scratch, RCall8 base,
                              RCall8 mallocF, RCall8 uncompress, RCall8 freeF);
#endif
