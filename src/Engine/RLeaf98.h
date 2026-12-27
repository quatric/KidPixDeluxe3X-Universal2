#ifndef RLEAF98_H
#define RLEAF98_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf92.h"

/* Ninety-eighth batch: guarded dispatchers, record copiers, buffer helpers and flag wrappers. Callees are RCall8,
 * virtual calls RVcall75 (slot = byte offset). */

/* FUN_001d8c90: i = word +0x5c; for t in words i+0x30, i+0x34 (non-zero): j = f(t); gg(j, p, b, c) when j; then word
 * i+0x38: slot 4(p, h(it), b, c). */
void RDispatchThree2(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, RCall8 f, RCall8 gg, RCall8 h, RVcall75 vc);
/* FUN_001d8bc0: as RDispatchThree2 with two more trailing args and slot 8. */
void RDispatchThree4(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t d, uint32_t e, RCall8 f, RCall8 gg,
                     RCall8 h, RVcall75 vc);
/* FUN_001e4542: walks the 12-byte entries (count word first) of tables a and b together; both buffers (word +8)
 * non-null and different: movef(dst, src, min of the sizes (word +4)). */
void RMoveOverlap(const RGuest70 *g, uint32_t a, uint32_t b, RCall8 movef);
/* FUN_001ec008: i = f(p, b, c, d, e); when 0 and b == 1: q = slot 0xb0(p, 1, 0); words +0x1e8.. = ten words of q; byte
 * +0xd set: gg(word +0xf4) and clear it when non-zero; h(p); returns i. */
int RRefreshAfterQuery(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t d, uint32_t e, RCall8 f,
                       RCall8 gg, RCall8 h, RVcall75 vc);
/* FUN_001f3d1a: q == 0: 0xffffffce; short p + 2: -3: word p + 4 + 4 < 4; -2: slot 0x10(q), slot 4(q), 0; -4: slot 8(q);
 * other: 0x80008002. */
uint32_t RStatusMessage(const RGuest70 *g, uint32_t p, uint32_t q, RVcall75 vc);
/* FUN_002154d6: stores the default routine addresses into the null function slots +0x50, +0x48, +0x18, +0x20, +0x28,
 * +0x30, +0x38, +0x40; returns 1. */
uint32_t RFillDefaultCallbacks(const RGuest70 *g, uint32_t p);
/* FUN_0026cde0: i = word +0x128; word +0x128 = byte global ? b : 0; f(p, i); slot 0xac(p) when set; gg(p, byte +0x124
 * && word +0x128); when hh(p) and the new value is 1: k(p, 0). */
void RSetTrackedValue(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t global, RCall8 f, RCall8 gg, RCall8 hh,
                      RCall8 k, RVcall75 vc);
/* FUN_00272082: word +0x14 == 0: word +0xc = b, word +8 = word +8 ? realloc(word +8, b) : 0; else: old = word +8, u =
 * word +0xc; words +8, +0x14 = 0; word +0xc = b; n = slot 0xc(p); memmove(n, old, min(b, u)). */
void RResizeBuffer(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 reallocf, RCall8 movef, RVcall75 vc);
/* FUN_00101de8, FUN_00101e6e: t = word +0x40; word t = c; d: byte t + 0xc = 0 or word t + 4 = word d, byte t + 0xc = 1;
 * e likewise with +0xd and +8; i = f(p, b, s); slot 0x50(p) when 0. s is 0 for the first. */
void RSetOptionalPair(const RGuest70 *g, uint32_t p, uint32_t b, int16_t s, uint32_t c, uint32_t d, uint32_t e,
                      RCall8 f, RVcall75 vc);
/* FUN_00143084: when p != q: f(p + 4, q + 4); for the words +8 and +0xc: gg(old) when non-zero, then 0 or h(word of q);
 * shorts +0x10, +0x12 copied; returns p. */
uint32_t RAssignRecord(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f, RCall8 gg, RCall8 h);
/* FUN_001ee23e: c in 0..6 selects strs[0..5] (4 and 5 share): f(a, str, 1); default: gg(a, b + 0xec, c); returns a. */
uint32_t RSelectNameString(uint32_t a, uint32_t b, uint32_t c, const uint32_t strs[6], RCall8 f, RCall8 gg);
/* FUN_001fb244: when byte +0xfa != b: c2 = slot 0x88(vbase p); c3 = f(vbase p); byte +0xfa = b; b == 0: gg(word +0x1c)
 * when c2; else hh(p) when c3, k(word +0x1c) when c2; when c3: m(). */
void RSetShownFlag(const RGuest70 *g, uint32_t p, uint8_t b, RCall8 f, RCall8 gg, RCall8 hh, RCall8 k, RCall8 m,
                   RVcall75 vc);
/* FUN_002181a8: o = word global: c in 0..4: slot 0x44 + 4 c (o, a, b, c); else slot 0x40(o, a, b, c); returns the short
 * result. */
int RDispatchByKind(const RGuest70 *g, uint32_t global, uint32_t a, uint32_t b, uint32_t c, RVcall75 vc);
/* FUN_0021a560: p invalid (0 or word +4 != 0x414f424a): word (get()) = 0x29ff; else when slot 0x50(p, -1) is 0: short
 * +0x2a ? (slot 0x68(p), word (get()) = 0) : word (get()) = 0x2a03; slot 0x3c(p); returns word (get()). */
uint32_t RCheckedStart(const RGuest70 *g, uint32_t p, RCall8 get, RVcall75 vc);
/* FUN_0021ac6a: invalid: word (get()) = 0x29ff, returns 0xffff; when slot 0x50(p, -1) is 0: word (get()) = 0; slot
 * 0x3c(p); returns the flag mask of shorts +0x2a, +0x26, +0x28, +0x24, +0x22 (1, 2, 4, 8, 0x10); else ushort at get().
 */
uint32_t RFlagMask(const RGuest70 *g, uint32_t p, RCall8 get, RVcall75 vc);
#endif
