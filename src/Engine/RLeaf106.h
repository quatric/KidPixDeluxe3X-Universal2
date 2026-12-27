#ifndef RLEAF106_H
#define RLEAF106_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-sixth batch: rectangle arithmetic returned as short quads, lazy singletons, ring and block deleters, a
 * table lookup by cast result and helpers that carry doubles. Rectangles are four shorts (top, left, bottom, right) at
 * a guest address. Doubles are two words at a guest address (low word first). */
typedef uint32_t (*RCallDbl106)(uint32_t a, double d, uint32_t b);
typedef uint64_t (*RCall64_106)(void);

/* FUN_00275144: the eight bytes with word +4 = a and word +0 = b zero-extended from its low short (the high short of
 * the low word is stack garbage in the original). */
uint64_t RPackShortPair(uint32_t a, uint16_t b);
/* FUN_00097292, FUN_00097a6e: cast ok (the dynamic_cast to the string-index class succeeded): word table + 4 * word
 * (obj + 8); otherwise the original throws bad_cast (returned here as 0 with *bad set). */
uint32_t RNameByIndex(const RGuest70 *g, uint32_t table, uint32_t obj, int castOk, int *bad);
/* FUN_001d78d6: p set: word (word p + 4) set: slot 8 of the vtable at word p called with (word word p, word p + 4);
 * then del(p). */
void RDeleteBlockA(const RGuest70 *g, uint32_t p, RVcall75 vc, RCall8 del);
/* FUN_001d805c: p set: word p + 0x14 set: slot 8 of the vtable at word (p + 0x10) called with (word word (p + 0x10),
 * word p + 0x14); then del(p). */
void RDeleteBlockB(const RGuest70 *g, uint32_t p, RVcall75 vc, RCall8 del);
/* FUN_0010739c: walks the ring headed at word head until it returns to head: slot 0 of the object at node + 8, then
 * del(node). */
void RDestroyRing(const RGuest70 *g, uint32_t head, RVcall75 vc, RCall8 del);
/* FUN_0000b618: when word gAddr is 0: n = alloc(0x20): word n = vt + 8, +0x18 = 0, +8 = 0, +0xc = 0, +0x10 = +0x14 = n
 * + 8, +0x1c = 0; word gAddr = n. Returns word gAddr. */
uint32_t RLazyRingHead(const RGuest70 *g, uint32_t gAddr, uint32_t vt, RCall8 alloc);
/* FUN_0000dfa0, FUN_000107ba: the rectangle at buf zeroed, f(a, b, buf). */
void RZeroRectCall(const RGuest70 *g, uint32_t buf, uint32_t a, uint32_t b, RCall8 f);
/* FUN_000668d2: i = word (p + 0x80), dh = short i + 0xae - short i + 0xaa, dw = short i + 0xac - short i + 0xa8; the
 * shorts of words at gAddr (lo0, hi0) and gAddr + 4 (lo1, hi1): out = (dw + lo0 - 1, dh + hi0 - 1, lo1 - dw + 1, hi1 -
 * dh + 1). */
void RInsetRect(const RGuest70 *g, uint32_t out, uint32_t p, uint32_t gAddr);
/* FUN_0013ac2a: the rectangle r from f(): out = (r0 - 3, r1 - 3, r2 + short q + 0xa4 - 3 - short q + 0xa0, r3 + short q
 * + 0xa6 - 3 - short q + 0xa2). */
void RGrowRect(const RGuest70 *g, uint32_t out, uint32_t q, uint64_t r);
/* FUN_00249008: w = word word word (p + 0x24), words w and w + 4 as u2, u1: out words: low = (short u2) << 16 | hi
 * short u2, high = (short u1) << 16 | (hi short u1 + 0xf when short p + 0x18). */
uint64_t RBoxCorners(const RGuest70 *g, uint32_t p);
/* FUN_00119dc2: byte flagAddr 0: byte flagAddr = 1, byte flagAddr = init(); hook word at hookAddr null or a == 0: 0;
 * else hook(a, b). */
uint32_t RGuardedHook(const RGuest70 *g, uint32_t flagAddr, uint32_t hookAddr, uint32_t a, uint32_t b, RCall8 init,
                      RCall8 hook);
/* FUN_001ff24c: r = f1(a, b, base() + (c | d << 32), e) with base() the 64-bit value of the first call (lo, hi passed
 * to f1 as two words). */
uint32_t RCallAtOffset64(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, RCall64_106 base,
                         uint32_t (*f1)(uint32_t a, uint32_t b, uint32_t lo, uint32_t hi, uint32_t e));
/* FUN_001fadf6: byte (p + 0xfa) set: mk(buf, t); f(word p + 0x1c, buf, c). */
void RCallIfFlagged(const RGuest70 *g, uint32_t p, uint32_t buf, float t, uint32_t c,
                    void (*mk)(uint32_t buf, double t), RCall8 f);
/* FUN_00205680: the doubles t and t + (double)(unsigned)n stored at buf, f(a, buf). */
uint32_t RTimePair(const RGuest70 *g, uint32_t buf, uint32_t a, double t, int32_t n, RCall8 f);
/* FUN_0021b846: o = word (p + 0x3c), b = o + word (word o - 0xc); doubles at b + 100 and b + 0x3c as x and y: float p +
 * 0x48 = x / y; float p + 0x4c = y / x. */
void RStoreRatios(const RGuest70 *g, uint32_t p);
/* FUN_0020450e: ok = f(p, t); ok: word p + 0x14 + g2(t - double p, word p + 0x1c); else 0. */
int32_t RClampedTime(const RGuest70 *g, uint32_t p, double t, uint32_t (*ok)(uint32_t p, double t),
                     int32_t (*g2)(double d, uint32_t b));
/* FUN_0016aa0c: t <= 2.0 and word (p + 0x6c) < 10: word p + 0x6c += 1, step(p, low word of t, high word of t); else
 * step(p, DAT_002954c0 = unit, 0x3f800000) and slot 0x48 of p. */
void RStepOrRestart(const RGuest70 *g, uint32_t p, double t, uint32_t unit, RCall8 step, RVcall75 vc);

double RGuestDouble(const RGuest70 *g, uint32_t a);
void RGuestPutDouble(const RGuest70 *g, uint32_t a, double v);
#endif
