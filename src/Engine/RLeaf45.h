#ifndef RLEAF45_H
#define RLEAF45_H
#include <stdint.h>
#include <stddef.h>

/* Forty-fifth batch: hand-ported small predicates, getters and probe loops; callees are passed in. */

/* FUN_001f7664: lock(); reads a and b; unlock() when lock returned non-zero; returns a != b. */
int RLockedNotEqual(uint32_t a, uint32_t b, uint8_t (*lock)(void), void (*unlock)(void));
/* FUN_001f945e: for i below count() calls get(i, &a, &b, &c, &d) with all four cleared and, for the first i whose c is
 * c0 and d is d0, stores a and b to *outA and *outB and stops. */
void RFindByPairIndex(uint32_t count, void (*get)(uint32_t i, uint32_t *a, uint32_t *b, uint32_t *c, uint32_t *d),
                      uint32_t c0, uint32_t d0, uint32_t *outA, uint32_t *outB);
/* FUN_001fa638: 0 for a null object, else call(a, b, c, d) (vtable slot 0x68). */
uint32_t RCallOrZero(const void *obj, uint32_t (*call)(uint32_t a, uint32_t b, uint32_t c, uint32_t d), uint32_t a,
                     uint32_t b, uint32_t c, uint32_t d);
/* FUN_001ff144: ok = probe(); when set runs step() until the word at +0x54 equals target; returns ok. */
char RStepUntilWord(const uint8_t *obj, uint32_t target, char (*probe)(void), void (*step)(void));
/* FUN_00203186: *dst = *src; *src -= 4. */
void RPopWordPtr(uint32_t *dst, uint32_t *src);
/* FUN_0020561c: the word at +0x1c, or the word at +0x18 when it is zero. */
uint32_t RWordOrFallback(const uint8_t *obj);
/* FUN_00207b2c: 0 when both words are 3, else 1. */
int RNotBothThree(uint32_t a, uint32_t b);
/* FUN_0020e140: calls fn(p2[1], b, c, p2[0], d) with the pair swapped to the front and back. */
void RCallPairSwapped(const uint32_t *pair, uint32_t b, uint32_t c, uint32_t d,
                      void (*fn)(uint32_t second, uint32_t b, uint32_t c, uint32_t first, uint32_t d));
/* FUN_00214598: when the signed word at +0x5c is non-negative requires probe() non-zero (else returns) and runs act();
 * then ORs 2 into the word at +0x60. */
void RMarkFlag2(uint8_t *obj, char (*probe)(void), void (*act)(void));
/* FUN_002169b8: the result of call(found) for a non-null found object, else 0 (vtable slot 0x24). */
uint32_t RFoundCallOrZero(const void *found, uint32_t (*call)(const void *obj));
/* FUN_0021da7b: first(second() + 0xc). */
void RComposeOffset12(uint32_t (*second)(void), void (*first)(uint32_t h));
/* Pair call: FUN_001f63e4: runs fn(obj, &{a, b}) with the two words packed. */
void RCallWithPairObj(void *obj, uint32_t a, uint32_t b, void (*fn)(void *obj, uint32_t *pair));
#endif
