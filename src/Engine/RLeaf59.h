#ifndef RLEAF59_H
#define RLEAF59_H
#include <stdint.h>
#include <stddef.h>

/* Fifty-ninth batch: hand-ported property sizes, range tests, one-shot flags and conditional dispatch; callees are
 * passed in and guest fields use memcpy at the original offsets. */

/* FUN_001f4e28: selector 0x1a gives *size = 4; 64000 gives 0 unless kind is 1 (then *size = 8); any other runs
 * fallback(); *flag is set to 1 for the two handled selectors. */
uint32_t RPropSize4or8(int sel, uint32_t kind, uint32_t *size, uint32_t *flag, uint32_t (*fallback)(void));
/* FUN_001f4e0e: base + 0xf0 for selector 1, else fallback(). */
uint32_t RAddrOrFallback(uint32_t base, int sel, uint32_t (*fallback)(void));
/* FUN_001f6800, FUN_002451c8, FUN_0024d6ac: runs call() when the condition holds (kind 2 and the handle set), else
 * other() when given. */
void RCallWhen(int cond, void (*call)(void), void (*other)(void));
/* FUN_002039ac: v within [r[0], r[1]] and not empty(r). */
int RInRangeNotEmpty(const double *r, double v, int (*empty)(const double *r));
/* FUN_00205132: 1 when the word is non-zero or bit 4 of the flags word is set, else 0. */
int RSetOrFlag10(uint32_t w, uint32_t flags);
/* FUN_002068b4: 1 when the word at +0x188 is 2 and the word at +0x1e0 is 1, else 0. */
int RStateTwoModeOne(const uint8_t *obj);
/* FUN_0020769e: u = produce(); when u is below n runs fill(u). */
void RFillRemainder(uint32_t n, uint32_t (*produce)(void), void (*fill)(uint32_t u));
/* FUN_0020fbac: p3 defaults to the word at +0x44; run(obj, p2, p3, p4, 1). */
void RDefaultThirdRun(const uint8_t *obj, uint32_t p2, uint32_t p3, uint32_t p4,
                      void (*run)(const uint8_t *obj, uint32_t p2, uint32_t p3, uint32_t p4, int one));
/* FUN_0021b902: 0x29cc when the short result is zero, else 0. */
uint32_t RErrIfZeroShort(int16_t s);
/* FUN_0021dc81, FUN_0021dd35: runs call(h, v) when v is set; returns 0. */
int RCallIfArgReturnZero(uint32_t h, uint32_t v, void (*call)(uint32_t h, uint32_t v));
/* FUN_002222e6: call(0); returns p. */
uint32_t RCallZeroReturnArg(uint32_t p, void (*call)(int z));
/* FUN_0022b455 (header 0x180: skip 10 shorts) and FUN_0022b971 (kind 0x4349: only that block). */
const int16_t *RSkipHeader180(const int16_t *p);
const int16_t *RIfKind4349(const int16_t *p);
/* FUN_00238654: err when the handle or the word is zero, else add(h, w) and 0. */
uint32_t RGuardedAddCode(uint32_t handle, const uint32_t *p, uint32_t err, void (*add)(uint32_t h, uint32_t w));
/* FUN_0023d07c: when the byte at +0x16c is clear it is set and first(), second() run. */
void RSetFlag16cOnce(uint8_t *obj, void (*first)(void), void (*second)(void));
/* FUN_0023f574: ((end - begin) >> 2) - 1 as a 16-bit value. */
uint32_t RCountMinusOne16(uint32_t begin, uint32_t end);
/* FUN_0025673e: when the short at +0x24 is zero it is set to 1 and self is returned, else 0. */
uint32_t RClaimFlag24(uint8_t *obj, uint32_t self);
/* FUN_0026d5a4: decrements the short at +4 when it is non-zero. */
void RDecShort4(uint8_t *obj);
/* FUN_0026d726: when the words at +8 and +0x14 are both zero, +8 becomes alloc(word at +0xc); returns the word at +8.
 */
uint32_t RLazyBuffer8(uint8_t *obj, uint32_t (*alloc)(uint32_t size));
/* FUN_0026e0ba, FUN_00271eb6: runs call() unless find() equals the end word at +8. */
void RCallUnlessEnd(const uint8_t *obj, uint32_t (*find)(void), void (*call)(void));
/* FUN_0026b5c8: when bit 0 of flags is set runs first(); and, with h set, second(); returns 0. */
int RFlaggedTwoCalls(uint32_t flags, uint32_t h, void (*first)(void), void (*second)(void));
#endif
