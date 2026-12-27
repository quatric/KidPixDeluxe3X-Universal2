#ifndef RLEAF103_H
#define RLEAF103_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-third batch: row and cursor helpers, chunk constructors, byte-swapped record parse and write, list
 * unlinking. Callees are RCall8, virtual calls RVcall75 (slot = byte offset); vt and global values are resolved guest
 * values. */

/* FUN_0008d012: b = b or word +0x200; t = (short)f(word +500, b); h(row) via gg(word +500, t + k) for the short +0x6a
 * rows, k(row) when non-zero. */
void RShowRowsFrom(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RCall8 gg, RCall8 k);
/* FUN_001ff1da: *out = (char)slot 8(p); until word +0x54 == b or (char)slot 0x1c(p, c, d): repeat; when *out and word
 * +0x54 != b: slot 0xc(p), *out = 0; returns *out. */
uint8_t RAdvanceUntil(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t d, uint32_t out, RVcall75 vc);
/* FUN_000c1c72: word p = 0x34b8a8; f(p, 0); word +0x3c: gg(it) drained while (short)h(it), then k(it), cleared; word
 * +0x40: m(it), cleared; n(p + 0x4c); q(p); tail(). */
void RDtorQueue(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 h, RCall8 k, RCall8 m, RCall8 n, RCall8 q,
                RCall8 tail);
/* FUN_00167064: base = word at appAddr; t = (short)f(20000); i = word (base + 0x104 + t * 4); when i: the byte-swapped
 * shorts at i + word (i + 4 + s * 4) go to o1 and o2; returns i != 0. */
uint32_t RReadSwappedPair(const RGuest70 *g, uint32_t appAddr, int16_t s, uint32_t o1, uint32_t o2, RCall8 f);
/* FUN_0025bf8c: header(p, 6); word p = 0x363fe8; q = word (c + 0x28); word +0x28 = q; short q + 0x20 += 1. */
void RInitChunkShared(const RGuest70 *g, uint32_t p, uint32_t c);
/* FUN_0025c0f6: header(p, b); word p = 0x363e68; word +0x38 = 3 (b 0x20), 2 (0x16), 1 (2) or 0; words +0x3c, +0x40 = 0.
 */
void RInitChunkKind(const RGuest70 *g, uint32_t p, int16_t b);
/* FUN_00259684: header(p, b); word p = 0x363ea8; f(p + 0x30); word +0x28 = 2 (b 0x30), 1 (10) or 0; short +0x2c = 0;
 * words +0x40, +0x44, +0x48 = 0. */
void RInitChunkSized(const RGuest70 *g, uint32_t p, int16_t b, RCall8 f);
/* FUN_001fcb92: i = f(vbase p, 4); when i == b: word o1 = slot 0x5c(p), word o2 = 0, returns 1; else fb(p, o1, o2, b,
 * c, d). */
uint32_t RMatchStatusOr(const RGuest70 *g, uint32_t p, uint32_t o1, uint32_t o2, int32_t b, uint32_t c, uint32_t d,
                        RCall8 f, RCall8 fb, RVcall75 vc);
/* FUN_0014e748: word out = 0; h = f(n): 0: err(); m = lock(h): 0: e = err(), free(h), e; else memmove(m, src, n),
 * unlock(h), word out = h, 0. */
uint32_t RMakeHandle(const RGuest70 *g, uint32_t out, uint32_t src, uint32_t n, RCall8 f, RCall8 lock, RCall8 err,
                     RCall8 unlock, RCall8 freef, RCall8 movef);
/* FUN_00028a04: b == 7: slot 0xa4(p) then slot 0x114(p); else slot 0xa8(p) then slot 0x118(p). */
void RPickDispatch(uint32_t p, int16_t b, RVcall75 vc);
/* FUN_001d8e90: when words +0x50 and +0x54 differ: f(q); word +0x5c = 0 when set; gg(q, (end - begin) >> 2); h(q,
 * begin, end); word q = word +4; word +0x54 = word +0x50. */
void RMoveItems(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f, RCall8 gg, RCall8 h);
/* FUN_00185176: i = f(global); q = word +0x70: b == -1: b = (short)slot 0x90(q); j = gg(i, b + 1); when j and short j +
 * 0x10 > 0: word +0x7c = h(p, 0x58a, j). */
void RLookupAndStore103(const RGuest70 *g, uint32_t p, int16_t b, uint32_t global, RCall8 f, RCall8 gg, RCall8 h,
                        RVcall75 vc);
/* FUN_002414e2: short +0xc == b: returns p; else the first non-zero slot 0x74(it, b) over the pointers of the vector at
 * word +0x14 (words +4 .. +8); 0 when none. */
uint32_t RFindInChildren(const RGuest70 *g, uint32_t p, int16_t b, RVcall75 vc);
/* FUN_00187e20: q = word +0x58: i = slot 8(q, p): d = d or now(); r = f(word +0x4c, i, d); slot 0xc(word +0x58, r ==
 * 0); tail(). */
void RRunHandler(const RGuest70 *g, uint32_t p, uint32_t d, RCall8 now, RCall8 f, RCall8 tail, RVcall75 vc);
/* FUN_00096844: word +8 = b; word +0x20 = 0; words +0x10, +0x14 = 0; words +0x18, +0x1c = p + 0x10; word p = 0x34b428;
 * words +0x2430..+0x2444 = 0; word +0x24 = c; word +4 = c ? s2 : s1. */
void RInitDirectory(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t s1, uint32_t s2);
/* FUN_0014cf9e: word out = 0; i = word +4; 0x27a7 when null; s == 0: m = lock(i), err() when null, cp(p + 4, m, c),
 * unlock(word +4); else word out = i, slot 0x10(p). */
uint32_t RFetchHandle(const RGuest70 *g, uint32_t p, uint32_t out, uint32_t c, int16_t s, RCall8 lock, RCall8 err,
                      RCall8 cp, RCall8 unlock, RVcall75 vc);
/* FUN_0024e15c: for the nodes of the ring at word global (word at +8 is the object o): when (short)slot 0xcc(o, 0x10)
 * and (short)slot 0x58(o): a = f(o, a), slot 0xc(o); returns a. */
uint32_t RVisitObjects(const RGuest70 *g, uint32_t global, uint32_t a, RCall8 f, RVcall75 vc);
/* FUN_00214334: word p = 0x35e0e8; words +4, +0xc, +0x10, +0x18..+0x5c = 0; short +0x14 = 0x21; shorts +8, +0xa = 0;
 * word +0x60 &= ~0xf. */
void RInitRecordList(const RGuest70 *g, uint32_t p);
/* FUN_001d411e: copies the cursor state (words +0, +4, +8.., +0xc, +0x10) of p into the 0x14-byte record at word p and
 * advances the cursors by the counts of q; returns 0. */
uint32_t RAdvanceCursors(const RGuest70 *g, uint32_t p, uint32_t q);
/* FUN_0004513a: v = word +0x230: bytes o1..o4 = slot 0x2c(v, 0xca0001), 0xcb0001, 0xcc0001, 0x770001. */
void RQueryFour(const RGuest70 *g, uint32_t p, uint32_t o1, uint32_t o2, uint32_t o3, uint32_t o4, RVcall75 vc);
/* FUN_00218894: u = ushort +0xe; q = f(word (p + 2)); when q: bit 0 of u clear: slot 0xc4(q); set: word global = q,
 * slot 0xc(q). */
void RDispatchByFlag(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 f, RVcall75 vc);
/* FUN_0024a2a1: signature 0x43464748: h = f(word +4); unlink p from the chain (words +8, +0xc, head at h + 0x30); word
 * p = 0; free(p); word (get()) = 0, returns 0; else word (get()) = 0x296a. */
uint32_t RFreeChainNode(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 freef, RCall8 get);
/* FUN_0023e48a: p == 0: word (get() + 0x50) = 0x2714; else unlinks p (words +8, +0xc; head at get() + 0x64), word p =
 * 0, free(p), word (get() + 0x50) = 0; returns the code. */
uint32_t RFreeTimerNode(const RGuest70 *g, uint32_t p, RCall8 freef, RCall8 get);
/* FUN_001af068: s == 0 or n < minLen: 0; else word p + 4 = swapped word s, short p + 0xc = swapped short s + 4, short p
 * + 8 = swapped short s + 6, word p = f(s + 8, n - 8, out); word out += 8 when set; returns 1. */
uint32_t RParseSwappedRecord(const RGuest70 *g, uint32_t p, uint32_t s, uint32_t n, uint32_t out, uint32_t minLen,
                             RCall8 f);
/* FUN_001af0dc: the reverse: the swapped fields of p go to s (n >= minLen), (short)f(word p, s + 8, n - 8, out)
 * non-zero: word out += 8, returns 1; else 0. */
uint32_t RWriteSwappedRecord(const RGuest70 *g, uint32_t p, uint32_t s, uint32_t n, uint32_t out, uint32_t minLen,
                             RCall8 f);
#endif
