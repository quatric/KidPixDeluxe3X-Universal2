#ifndef RLEAF43_H
#define RLEAF43_H
#include <stdint.h>
#include <stddef.h>

/* Forty-third batch: hand-ported small dispatchers; guest fields are read through memcpy at the original offsets and
 * callees are passed in. */

/* FUN_00020cec: runs call() when the short at +0x84 is non-zero; returns 0. */
int RCallIfShort84(const uint8_t *obj, void (*call)(void));
/* FUN_0003170c: calls fn(a, b, c, d) and sign-extends the 16-bit result. */
int RShortResult4(int16_t (*fn)(int a, int b, int c, int d), int a, int b, int c, int d);
/* FUN_00062444: stores the low 16 bits of v at +0x94. */
void RSetU16At94(uint8_t *obj, uint32_t v);
/* FUN_0006c96e: runs call(7) on the embedded object at +0x14 (vtable slot 0x30). */
void RCallWithSeven(void (*call)(int v));
/* FUN_00081f18: out[0] = first(), out[1] = second() (vtable slots 0x14 and 0x38). */
void RFillTwoWords(uint32_t *out, uint32_t (*first)(void), uint32_t (*second)(void));
/* FUN_00072fec: for a non-empty rect (shorts top, left, bottom, right) copies its 8 bytes to +0x150, +0x154; when the
 * word at +0x14c is set runs apply(word) then finish(). */
void RSetRectIfNonEmpty(uint8_t *obj, const int16_t *rect, void (*apply)(uint32_t h), void (*finish)(void));
/* FUN_000891c6: releases the handles at +0xe0 and +0xe8 when set with release(obj, h), then clears the words at +0xdc,
 * +0xe0, +0xe8, the shorts at +0x118, +0xa6 and sets +0xa8 to 0xffff. */
void RResetPaneState(uint8_t *obj, void (*release)(uint8_t *obj, uint32_t h));
/* FUN_0009f41c: builds a pair {a, b} and runs apply(pair). */
void RCallWithPair(uint32_t a, uint32_t b, void (*apply)(uint32_t *pair));
/* FUN_000a103c: copies the two words of src and runs apply(copy). */
void RCopyPairCall(const uint32_t *src, void (*apply)(uint32_t *pair));
/* FUN_000b1c88: for a record whose short at +0x14 is zero swaps the two shorts of src into a temp, runs apply(rec, tmp)
 * and sets the short at +0x1e to 1. */
void RSwapShortsCall(uint8_t *rec, const int16_t *src, void (*apply)(uint8_t *rec, int16_t *tmp));
/* FUN_00101394: when the word at +0x34 is set runs first(word) then second(). */
void RTwoCallsIf34(const uint8_t *obj, void (*first)(uint32_t h), void (*second)(void));
/* FUN_00120da2: when the word at +8 of the message is 0x3e83 runs run(get(short at +0x20)). */
void RIfMessage3e83(const uint8_t *msg, uint32_t (*get)(int v), void (*run)(uint32_t h));
/* FUN_00131178: when the word at +0x11c is set: v = get(word); first(v); second(v); the word is cleared. */
void RReleaseWord11c(uint8_t *obj, uint32_t (*get)(uint32_t h), void (*first)(uint32_t v), void (*second)(uint32_t v));
/* FUN_0013b324: when the word at +0xcc is set runs notify(word, self). */
void RNotifyOwnerCc(const uint8_t *self, void (*notify)(uint32_t owner));
/* FUN_00169a9a: lower bound over 0x18 byte items by the word at +4: advances past items for which less(word, key)
 * holds; returns the first item that is not less. */
const uint8_t *RLowerBound24(const uint8_t *b, const uint8_t *e, uint32_t key,
                             char (*less)(uint32_t item, uint32_t key));
/* FUN_0016ff88: stores the 8 bytes of src at +0x4a and runs first(-1) then second(word at +0x44). */
void RSetPointRun(uint8_t *obj, const uint32_t *src, void (*first)(int v), void (*second)(uint32_t h));
/* FUN_000ea8b4: after sync() returns the first word of the idx-th 0x18 byte item in [b, e), or 0 when idx is past the
 * end. */
uint32_t RStride24WordAt(const uint8_t *b, const uint8_t *e, uint32_t idx, void (*sync)(void));
#endif
