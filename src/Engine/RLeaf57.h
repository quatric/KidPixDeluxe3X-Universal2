#ifndef RLEAF57_H
#define RLEAF57_H
#include <stdint.h>
#include <stddef.h>

/* Fifty-seventh batch: hand-ported flag toggles, failure logs and field-forwarding calls; callees are passed in and
 * guest fields use memcpy at the original offsets. */

/* FUN_000a57bc: for mask bit 1 the short at +0x32 becomes 0xffff when it was zero and 0 otherwise; the same for bit 2
 * and +0x34; then mark(word at +0x4c) and apply(word at +0x3e) run. */
void RToggleFlags(uint8_t *blk, uint32_t mask, void (*mark)(uint32_t h), void (*apply)(uint32_t h));
/* FUN_000d6816 (AddBuffer), FUN_000d6940 (Prepare): the status is non-zero; log(message, "Rembrandt", 4) runs for a
 * failure; returns status != 0. */
int RLogIfFail(int16_t status, const char *message, void (*log)(const char *msg, const char *tag, int level));
/* FUN_0012acb8: runs call(), then clears the short at +0x160. */
void RCallThenClear160(uint8_t *obj, void (*call)(void));
/* FUN_00120aae: stores the short 1 at +0x1e6 and returns call(). */
uint32_t RSetFlag1e6Call(uint8_t *obj, uint32_t (*call)(void));
/* FUN_0012583c: runs call() and stores make() at +0x19c; returns 0x378. */
int RCallMakeStore(uint8_t *obj, void (*call)(void), uint32_t (*make)(void));
/* FUN_00129184 (short at +0x186), FUN_00122744 (word at +0x19c): lookup(0, field) == 0. */
int RLookupIsZero(const uint8_t *obj, size_t off, int shortField, int (*lookup)(int a, int b));
/* FUN_00107f40: call(obj, short at +0xfa4c, v). */
void RCallWithShortFa4c(uint8_t *obj, uint32_t v, void (*call)(uint8_t *obj, int s, uint32_t v));
/* FUN_0011820c: call(obj, 0, short at +0xfa48). */
void RCallWithShortFa48(uint8_t *obj, void (*call)(uint8_t *obj, int z, int s));
/* FUN_0011d132: when the short at +0x13c is zero runs call() and stores the packed shorts of v (low, high) as floats at
 * +0x120 and +0x124. */
void RStorePackedFloats(uint8_t *obj, uint32_t v, void (*call)(void));
/* FUN_000c20b4: when the short at +0x5a differs from v it is stored and, with the word at +0x40 set and get() non-zero,
 * apply(got, word40, v) runs. */
void RSetShort5aApply(uint8_t *obj, int16_t v, uint32_t (*get)(void), void (*apply)(uint32_t g, uint32_t h, int s));
/* FUN_000b0dcc: nonzero(a, b) and then equal(a, b, word at +4, word at +8) of the block. */
int RPairNonZeroEqual(const uint8_t *blk, const uint32_t *ab, int (*nonzero)(uint32_t a, uint32_t b),
                      int (*equal)(uint32_t a, uint32_t b, uint32_t c, uint32_t d));
#endif
