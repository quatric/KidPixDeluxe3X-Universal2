#ifndef RLEAF130_H
#define RLEAF130_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-thirtieth batch: a point-list emitter, a stride-0x18 equal range, a polyline stroke, a chunk search and a
 * window creation at the pointer. */

typedef struct RCgOps130 {
    void (*setStroke)(uint32_t ctx, float gray, float alpha);
    void (*setFill)(uint32_t ctx, float gray, float alpha);
    void (*lineWidth)(uint32_t ctx, float w);
    void (*moveTo)(uint32_t ctx, float x, float y);
    void (*lineTo)(uint32_t ctx, float x, float y);
    void (*drawPath)(void);
} RCgOps130;

/* FUN_002628e6: n = count (0 or above 8 becomes 8); the six words a2..a7 go to scratch + 0x40 and conv(scratch + 0x40,
 * scratch, n) fills pairs at scratch: emit(p1, pair lo, pair hi) for each. */
void REmitPairs(const RGuest70 *g, uint32_t p1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6,
                uint32_t a7, int32_t count, uint32_t scratch, RCall8 conv, RCall8 emit);
/* FUN_00169af8: equal range of the word at keyp over 0x18-byte elements [first, last) whose key is the word at +4 under
 * cmp(a, b) (low byte: a before b); out[0], out[1] come from the partition callbacks lo and hi. */
void REqualRangeStride18(const RGuest70 *g, uint32_t first, uint32_t last, uint32_t keyp, RCall8 cmp, RCall8 lo,
                         RCall8 hi, uint32_t out[2]);
/* FUN_0016c1de: with white strokes and fills of width 1: each polyline (twelve-byte entries from word p + 0x1c, ending
 * word p + 0x20; word 0 = points, word 1 = end of points, eight bytes each of two floats) is moved to its first point
 * and lined through the rest, every point mapped (x - dx, dy - y); drawPath() at the end. */
void RStrokePolylines(const RGuest70 *g, uint32_t p, uint32_t ctx, int16_t dx, int16_t dy, const RCgOps130 *cg);
/* FUN_000bb198: fetch(p, scratch, scratch + 8, '??PO') until it returns 0 (result 0); a chunk with the short +0x34 set
 * is skipped; type 'tTXT' with skipText, or 'tWAV' with skipWave and the short +0x44 clear, is skipped; otherwise
 * vcall(chunk, 0x50) non-zero returns 1. */
int16_t RFindChunk(const RGuest70 *g, uint32_t p, int16_t skipText, int16_t skipWave, uint32_t scratch, RCall8 fetch,
                   RVcall75 vcall);
/* FUN_0013a41c: pt = getPoint(dat): inside the shorts p + 100 (left), p + 0x66 (top), p + 0x68 (right), p + 0x6a
 * (bottom): the window created by create(find(short p + 0x102, that - 1 + short p + 0x104), pt at scratch) gets word
 * +0x2c = 0x13a53e, word +200 = word p + 0x10c (whose short +2 grows by one), byte +0xc0 = 1, words +0xb8, +0xbc =
 * words p + 100, p + 0x68. */
void RCreateWindowAtPoint(const RGuest70 *g, uint32_t p, uint32_t dat, uint32_t scratch, RCall8 getPoint, RCall8 find,
                          RCall8 create, RCall8 lookup);
#endif
