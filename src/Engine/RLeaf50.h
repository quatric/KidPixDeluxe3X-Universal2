#ifndef RLEAF50_H
#define RLEAF50_H
#include <stdint.h>
#include <stddef.h>

/* Fiftieth batch: hand-ported sums, guards and release flags; callees are passed in. */

/* FUN_001d2f6c: a() + b() + c(). */
int32_t RSumOfThree(int32_t (*a)(void), int32_t (*b)(void), int32_t (*c)(void));
/* FUN_001d76de: for a stream, t0 = tell(); n = read(n); on success t1 = tell() and, when t1 - t0 is not above n,
 * seek(t0 + n) must succeed to return 0; every failure returns 2. */
int RReadAndSeekBack(uint32_t n, int (*tell)(uint32_t *pos), int (*read)(void), int (*seek)(uint32_t pos));
/* FUN_001ef5d6: when the byte at +0xd is set runs call(); the byte is cleared. */
void RClearFlagDAfter(uint8_t *obj, void (*call)(void));
/* FUN_0020124a: -39 (0xffffffd9) when any argument is zero or the byte at +0x11c of the first is clear, else run() and
 * 0. */
int32_t RGuardedDispatch(const uint8_t *a, const void *b, const void *c, const void *d, void (*run)(void));
/* FUN_002054cc: when valid() is non-zero: d = v - base clamped to [0, 4294967295]; u = (uint32)d + word at +0x1c; when
 * u reaches the word at +0xc it is reduced by it; returns u, else 0. */
uint32_t RWrapOffset(const uint8_t *obj, int32_t base, double v, int (*valid)(void));
/* FUN_001e86f8: true when first() is non-zero and both checks are non-zero. */
int RAllThree(char (*first)(void), char (*second)(void), char (*third)(void));
/* FUN_00221546: sync(); call(); stores 1 as a short at +0x20. */
void RSyncCallMark(uint8_t *obj, void (*sync)(void), void (*call)(void));
/* FUN_001e64d8: sets the byte at +0xbc, runs notify() when the object word at +0xa8 is set, then finish(); returns 0.
 */
int RFlagNotifyFinish(uint8_t *obj, void (*notify)(uint32_t h), void (*finish)(void));
/* FUN_001f3544: true when for some index below count() item(i) is non-zero and its word at +0x30 is non-zero. */
int RAnyItemHasWord30(uint32_t (*count)(void), const uint8_t *(*item)(uint32_t i));
#endif
