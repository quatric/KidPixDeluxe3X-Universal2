#ifndef RLEAF107_H
#define RLEAF107_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-seventh batch: float compare and scale loops, keyed table lookup, lazy member creation, flag
 * recomputation and guarded hooks. Floats are single words at guest addresses. */
typedef uint64_t (*RCall64_107)(uint32_t a, uint32_t b);

/* FUN_001d0943: the eight record pointers at table: the first record whose word 0 equals key gives (key, word +4);
 * none: (0, 0). */
void RFindKeyedPair(const RGuest70 *g, uint32_t table, uint32_t key, uint32_t *outKey, uint32_t *outValue);
/* FUN_001d7ae8: floats p + 8 and p + 0x10 unequal (or NaN): byte p + 0x18 = 0; else byte p + 0x18 = (float p + 0xc ==
 * float p + 0x14), and when equal slot 0xc of o called with word p + 4. */
void RSyncFlagFromFloats(const RGuest70 *g, uint32_t p, uint32_t o, RVcall75 vc);
/* FUN_001f634a: pair = word (p + 0xc); q's two floats equal to the pair's (not NaN): nothing; else f(p, q) and the pair
 * set to q's floats. */
void RStorePointIfChanged(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f);
/* FUN_002074bc: word p + 0xc != 3: i = 0xc * word p + 0xc; dst = word (i + 0xc + b) + 4 * start; src = word (i + 0xc +
 * a) + 4 * start; (count - start) floats: dst[k] = src[k] * float p + 8. */
void RScaleFloatRun(const RGuest70 *g, uint32_t p, uint32_t a, uint32_t b, int32_t count, int32_t start);
/* FUN_001ed7ac: u = f(p, a, b, count); word p + 0xc != 3 and u < count: i = 4 * (2 * u + word p + 0xc); floats pairs:
 * dst = word (b + 0xc) + i, src = word (a + 0xc) + i, (count - u) pairs: dst[2k] = src[2k] * float p + 8. */
void RScaleFloatPairs(const RGuest70 *g, uint32_t p, uint32_t a, uint32_t b, uint32_t count,
                      uint32_t (*f)(uint32_t p, uint32_t a, uint32_t b, uint32_t count));
/* FUN_0016dda8: n = (word p + 0xc - word p + 8) >> 3 records of eight bytes; n set and |t - float of the last record| >
 * float p + 0x14: push(arg, last); then t stored at buf, push(arg, buf); word p + 0xc = word p + 8. */
void RPushSample(const RGuest70 *g, uint32_t p, float t, uint32_t buf, uint32_t arg, RCall8 push);
/* FUN_001fe1ba: u = base(); (hi:lo) > u: slot 0x18 of p with the 64-bit difference (lo, hi); else 0. */
uint32_t RSubtractBase(uint32_t p, uint32_t lo, uint32_t hi, uint64_t base, RVcall75 vc);
/* FUN_000c46ca: word p + 0x3c == 0: i = word p + 0x30 or slot 0 of word p + 4; n = alloc(0x40), ctor(n, short p + 0xc,
 * 0, word i + 0x28); word p + 0x3c = n; short p + 0x16 = 1. */
void RLazyMember107(const RGuest70 *g, uint32_t p, RVcall75 vc, RCall8 alloc, RCall8 ctor);
/* FUN_0008d168: lo = short p + 0x6a < short p + 0x68 and short p + 0x20e; set(word p + 0x1f8 + 0xb8, lo | short p +
 * 0x6c); set(word p + 0x1f8, short p + 0x6a < short p + 0x68 - short p + 0x6c or lo); short p + 0x22e = 1. */
void RRecomputeScrollFlags(const RGuest70 *g, uint32_t p, RCall8 set);
/* FUN_000c0f5c: old = short p + 0x12; o = word p + 0x48: n = short o + 0x46 (0 when none), reset(o, 0) when on == 0;
 * short p + 0x12 and not short p + 0x3a: short p + 0x38 = 0; touch: short p + 0x38 = 1; short p + 0x12 = on and n.
 * Returns old. */
int16_t RToggleActive107(const RGuest70 *g, uint32_t p, int16_t on, int16_t touch, RCall8 reset);
/* FUN_00246392: r = slot 0x18 of p (64-bit); shorts p + 0x1e/0x1c = high/low of c, p + 0x1a/0x18 = high/low of b; slot
 * 0x20 of word p + 4 with the eight bytes r at buf; slot 0x70 of p with (low b << 16 | high b, c rotated by 16). */
void RSetCorners(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t buf, RCall64_107 getr, RVcall75 vc);
/* FUN_00119e48: byte flag 0: flag = 1, flag = init(); a != 0 and hook word set: hook(); else 0. */
uint32_t RGuardedHook0(const RGuest70 *g, uint32_t flagAddr, uint32_t hookAddr, uint32_t a, RCall8 init, RCall8 hook);
/* FUN_00119f94: as above; a != 0: ok = chk(p); ok and hook word set: hook(). */
void RGuardedHook1(const RGuest70 *g, uint32_t flagAddr, uint32_t hookAddr, uint32_t a, uint32_t p, RCall8 init,
                   RCall8 chk, RCall8 hook);
#endif
