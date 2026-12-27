#ifndef RLEAF66_H
#define RLEAF66_H
#include <stdint.h>
#include <stddef.h>

/* Sixty-sixth batch: hand-ported guarded calls, result stores and field copies; callees are passed in and guest fields
 * use memcpy at the original offsets. */

/* FUN_00083826: 0 when item is 0 or the short at +0x5a already equals id; otherwise r = test(item, id), a non-zero r
 * clears id, and the short at +0x5a takes id; returns r. */
int RSetIdChecked(uint8_t *obj, int16_t id, uint32_t item, int16_t (*test)(uint32_t item, int16_t id));
/* FUN_00073eb6: swaps the owner word at +0x1b0: a previous owner gets detach(old, obj), a new one attach(new, obj, 1).
 */
void RSwapOwner(uint8_t *obj, uint32_t owner, void (*detach)(uint32_t old, uint8_t *obj),
                void (*attach)(uint32_t nw, uint8_t *obj, int a));
/* FUN_000a1cb6: returns 0 when test(s) is non-zero; otherwise cuts the string at its last '.' (if any) and returns 1.
 */
int RStripExtUnless(char *s, int (*test)(const char *s));
/* FUN_000a032c: true unless probe(+4) and probe(+0xe4) are 0 and the shorts at +0x36, +0x4e, +0x66 are 0, in which case
 * it returns whether the short at +0x7e is non-zero. */
int RAnyActive(const uint8_t *obj, int16_t (*probe)(const uint8_t *field));
/* FUN_000850ec: runs call() when item is set, *kind is 1 and bit 0 of the byte at item + 0xc0 is set. */
void RCallIfFlagBit(const int16_t *kind, const uint8_t *item, void (*call)(void));
/* FUN_00028d24: clears the short at +0x230 and runs call(word at +500, short at +0x554, 0, 3). */
void RClearShortAndCall(uint8_t *obj, void (*call)(uint32_t a, int b, int c, int d));
/* FUN_0002aa76: runs call(word +0x248, word +0x24c, word +0x564); returns 1. */
int RCallThreeWords(const uint8_t *obj, void (*call)(uint32_t a, uint32_t b, uint32_t c));
/* FUN_0002dd90: stores the short result of call(item, obj + 0x86c) at +0x9ec. */
void RStoreShortResult(uint8_t *obj, uint32_t item, int16_t (*call)(uint32_t item, uint8_t *field));
/* FUN_0004c94e: copies *p to a local and runs call(word +0x8c, short +0x90, &local). */
void RCallWithLocalCopy(const uint8_t *obj, const uint32_t *p, void (*call)(uint32_t a, int b, uint32_t *p));
/* FUN_0008baba: stores call(a, b, 0x20, 0, 0) at +0x1a0. */
void RStoreCallResult(uint8_t *obj, uint32_t a, uint32_t b,
                      uint32_t (*call)(uint32_t a, uint32_t b, int c, int d, int e));
/* FUN_000822ea: runs call(word at +100, 0, 0, 0). */
void RCallWordZeros(const uint8_t *obj, void (*call)(uint32_t a, int b, int c, int d));
/* FUN_00083394: runs base(obj) then copies the word at +0x60 to +100. */
void RRunThenCopyWord(uint8_t *obj, void (*base)(uint8_t *obj));
#endif
