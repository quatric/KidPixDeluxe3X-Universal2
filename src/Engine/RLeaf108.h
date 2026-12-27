#ifndef RLEAF108_H
#define RLEAF108_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-eighth batch: an accumulator that nudges a point, global rectangle set-up, palette colour application,
 * thread policy setters, a path join, a pict header and array-slot helpers. */
typedef int (*RPolicy108)(uint32_t thread, uint32_t flavor, const int32_t *values, uint32_t count);
typedef uint32_t (*RThread108)(uint32_t pthread);

/* FUN_0023c6d0: word p + 0x148 += n; above 0x400: word p + 0x148 = 0, i = node(p): the floats of the pair at word i +
 * 0xc plus floats p + 0x140 and p + 0x144 stored at buf, set(node(p), buf), refresh(p). */
void RAccumulateNudge(const RGuest70 *g, uint32_t p, int32_t n, uint32_t buf, RCall8 node, RCall8 set, RCall8 refresh);
/* FUN_00009cd2: a == 1 and b == 0xffff: the eight words at gb (0, 0, 0x44480000, 0x44160000, 0xbf800000, 0xbf800000,
 * 0x40000000, 0x40000000), n = alloc(0x10), word gptr = n, n words 0..3 = the first four of them. */
void RInitGlobalRect(const RGuest70 *g, uint32_t a, uint32_t b, uint32_t gb, uint32_t gptr, RCall8 alloc);
/* FUN_00076e14: o = word p + 200 set and index = short o + 0x6e2 < 0x15: the three bytes at table + 0x17 * index and a
 * zero byte stored at buf, mk(out, buf), apply(p + 0xa0, word out, 0). */
void RApplyPaletteColor(const RGuest70 *g, uint32_t p, uint32_t table, uint32_t buf, uint32_t out, RCall8 mk,
                        RCall8 apply);
/* FUN_001adce0: word p + 0xc = word q + 8; short p + 0x10 = short q + 0xc; u = f1(word p + 8, q); old = word p + 0x14:
 * when set rel(old), del(old); word p + 0x14 = f3(u); word p + 0x18 = the halves-averaged corner (words q + 0x20 and q
 * + 0x24: high and low shorts averaged). */
void RCopyCenter(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f1, RCall8 rel, RCall8 del, RCall8 f3);
/* FUN_000301b8: index >= 0 and below (word p + 0x264 - word p + 0x260) >> 2: old = slot; del(old) when set; slot = word
 * word v; refresh(word p + 0xb50, 0, 0, 0) when set. */
void RSetArraySlot(const RGuest70 *g, uint32_t p, uint32_t v, int16_t index, RCall8 del, RCall8 refresh);
/* FUN_00119ed6: flag as FUN_00119e48; local = 0; hook word null or a == 0: 0; else hook(a, b, c, d, e, scratch) with
 * the local at scratch; out set: word out = local. */
uint32_t RGuardedHookOut(const RGuest70 *g, uint32_t flagAddr, uint32_t hookAddr, uint32_t a, uint32_t b, uint32_t c,
                         uint32_t d, uint32_t e, uint32_t scratch, uint32_t out, RCall8 init, RCall8 hook);
/* FUN_001fe928: byte p + 0x25 = 0, word p + 0x14 = v, byte p + 0x26 = flag; thread (word p + 4) set: flag: policy(thr,
 * 1, {0}, 1); policy(thr, 3, {word p + 0x14 - word p + 8}, 1). */
void RSetThreadDeadline(const RGuest70 *g, uint32_t p, uint32_t v, uint8_t flag, RThread108 thr, RPolicy108 policy);
/* FUN_001fe9ba: words p + 0x18, 0x1c, 0x20 = a, b, c; byte p + 0x24 = d; byte p + 0x25 = 1; thread set: policy(thr, 2,
 * {a, b, c, d}, 4). */
void RSetThreadTimeConstraint(const RGuest70 *g, uint32_t p, int32_t a, uint32_t b, uint32_t c, uint8_t d,
                              RThread108 thr, RPolicy108 policy);
/* FUN_00224661: base and tail both set: a malloc'd "base/tail"; otherwise NULL. */
char *RJoinPath(const char *base, const char *tail);
/* FUN_000638e6: m1 = (short p + 0x108 + short p + 0x10c) / 2, m2 = (short p + 0x10a + short p + 0x10e) / 2; f(buf, word
 * p + 0x130, 0); then for i = 1, 2: f(buf, word p + 0x130 + 4 * i, m2 << 16 | m1). */
void RCenterEach(const RGuest70 *g, uint32_t p, uint32_t buf, RCall8 f);
/* FUN_001423e0: h = clear(0x56); set: block = word h: word +0 = 0x56, +4 = b, +0x14 = 0x6170706c, +0x18 = +0x1c =
 * 0x200, short +0x20 = c, +0x22 = d, words +0x24 and +0x28 = 0x480000, short +0x30 = 1, +0x52 = 0, +0x54 = 0xffff;
 * returns h or 0. */
uint32_t RMakePictHandle(const RGuest70 *g, uint32_t b, int16_t c, int16_t d, RCall8 clear);
#endif
