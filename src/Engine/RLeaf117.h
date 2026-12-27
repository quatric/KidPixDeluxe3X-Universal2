#ifndef RLEAF117_H
#define RLEAF117_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-seventeenth batch: element-run loops with a float scale, a clamped float-to-unsigned conversion, a scale
 * refresh, a scaled deque push and a tessellation callback. Float and double callees are typed callbacks. */

typedef float (*RFloat2_117)(uint32_t a, uint32_t b);
typedef void (*RRunOp117)(uint32_t at, uint32_t end, uint32_t count, float scale);
typedef void (*RSetFloat117)(uint32_t obj, float f);
typedef void (*RTessVertex117)(uint32_t ctx, double x, double y, double z, uint32_t data);

/* FUN_0026a44e (shift 3), FUN_0026a4f0 (shift 2), FUN_0026a592 (shift 1): n = word p; s = scale(a, b); each of the n
 * records (three words from p + 4: count, bytes, data) with data set and bytes >> shift non-zero: end = data + (bytes
 * >> shift) << shift; for count steps: op(data, end, count, s), both advancing by 1 << shift. */
void RForEachRun(const RGuest70 *g, uint32_t p, uint32_t a, uint32_t b, int shift, RFloat2_117 scale, RRunOp117 op);
/* FUN_002107fa: with byte p + 0xfa set: byte p + 0xfb clear runs reset(word p + 0x1c, 0, 0); f = value(word p + 0x20)
 * clamped at 0 converts to unsigned (saturating at 0xffffffff); min with the word at p + 0x100 goes to apply(word p +
 * 0x1c, it). */
void RApplyScaledLimit(const RGuest70 *g, uint32_t p, RCall8 reset, float (*value)(uint32_t a), RCall8 apply);
/* FUN_001edc18: byte at flags & 0x10 clear and word p + 0x128 = o set: a differing word p + 300 is stored at o + 20 and
 * vcall(o, 0x10, e); f = value(p, 0); a differing float at o + 4 goes to set(o, f); then run(word p + 0x128, c, d, e).
 * Returns 0. */
uint32_t RRefreshScale(const RGuest70 *g, uint32_t p, uint32_t flags, uint32_t c, uint32_t d, uint32_t e,
                       RVcall75 vcall, RFloat2_117 value, RSetFloat117 set, RCall8 run);
/* FUN_001b5fda: scaled = scale * double at back(p + 0xc) + 8; the quadword at p + 0x3c and scaled form a 16-byte entry
 * written at the word p + 0x24 (when set) with that word advancing by 0x10, unless it equals word p + 0x2c - 0x10: then
 * the entry is built at scratch and slow(p + 0xc, scratch). */
void RPushScaledEntry(const RGuest70 *g, uint32_t p, double scale, uint32_t scratch, RCall8 back, RCall8 slow);
/* FUN_0025e074: kind 4: begin(word (word q) + 0x2c); kinds 1 and 2: vertex(ctx, double word v, double word v + 4, 0,
 * v); kind 5: end(ctx); ctx = word (word q) + 0x2c, q = the fourth argument. */
void RTessEdge(const RGuest70 *g, int32_t kind, uint32_t v, uint32_t q, RCall8 begin, RTessVertex117 vertex,
               RCall8 end);
#endif
