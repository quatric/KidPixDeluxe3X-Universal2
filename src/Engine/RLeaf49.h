#ifndef RLEAF49_H
#define RLEAF49_H
#include <stdint.h>
#include <stddef.h>

/* Forty-ninth batch: hand-ported sorts, tiling and release helpers; callees are passed in. */

/* FUN_0006c5c0: for key 0x1b runs post(0x573); returns 1. */
int REscapeKeyPost(uint32_t key, void (*post)(uint32_t msg));
/* FUN_0008cf92: for i below the short at +0x6a calls fn(word at +0x37c + i * 8, word at +0x380 + i * 8). */
void RForEachPairAt37c(const uint8_t *obj, void (*fn)(uint32_t a, uint32_t b));
/* FUN_0009ad20: asks ask(h, key) for every key in [b, e), returning the first non-zero answer; then for the fixed keys
 * 0x7454484d and 0x74415458, returning a non-zero answer; finally runs finish() and returns 0. */
int RAskKeysThenFixed(const uint32_t *b, const uint32_t *e, int (*ask)(uint32_t key), void (*finish)(void));
/* FUN_000a4c8b (also FUN_0002af0a and FUN_0008f3a4, the same loop over other vectors): insertion sort of words over [b,
 * e) with less(a, b); a value that sorts before the first element is moved to the front (the range before it is shifted
 * up by one). */
void RInsertionSortWords(uint32_t *b, uint32_t *e, char (*less)(uint32_t a, uint32_t b));
/* FUN_000a1ea6: (item count of [b, e) in words, or 0 when equal) plus extra, low 16 bits. */
uint32_t RCountPlusU16(const uint8_t *b, const uint8_t *e, uint16_t extra);
/* FUN_000ea82e: after sync() the short at +0xc of the idx-th 0x18 byte item in [b, e), or 0 when idx is past the end.
 */
uint32_t RStride24ShortAt(const uint8_t *b, const uint8_t *e, uint32_t idx, void (*sync)(void));
/* FUN_000a0386: runs apply(+4, v) and apply(+0xe4, v) then stores v as a short at +0x36, +0x4e, ... +0xde (step 0x18).
 */
void RSetEightShorts(uint8_t *obj, uint16_t v, void (*apply)(uint8_t *at, uint16_t v));
/* FUN_0018448c: when the word at +0x7c is the given non-zero object it is released with release(obj) and cleared. */
void RReleaseIfSame(uint8_t *obj, uint32_t h, void (*release)(uint32_t h));
/* FUN_000c18ce: when the word at +0x54 is set: if used(word) is zero runs drop(word); the word is cleared. */
void RReleaseUnlessUsed(uint8_t *obj, int16_t (*used)(uint32_t h), void (*drop)(uint32_t h));
/* FUN_001204dc: when the word at +4 is set runs first(word), second(word) and clears it. */
void RTwoCallsClear4(uint8_t *obj, void (*first)(uint32_t h), void (*second)(uint32_t h));
/* FUN_000fc2ec: after sync() the rect (shorts left, top, right, bottom at +0x14..+0x1a) is cut into cells of 1/div of
 * its size and moved to the cell given by the one-based index at +0x1c. */
void RTileRectCell(uint8_t *obj, int32_t div, void (*sync)(void));
#endif
