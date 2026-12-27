#ifndef RLEAF46_H
#define RLEAF46_H
#include <stdint.h>
#include <stddef.h>

/* Forty-sixth batch: hand-ported fills, guards and state setters; callees are passed in. */

typedef struct {
    uint8_t *begin;
    uint8_t *end;
    uint8_t *cap;
} RVec46;

/* FUN_00062016: init(v, n) then fills n 16-bit items with *src and sets end = begin + n * 2. */
void RVecFill2(RVec46 *v, size_t n, const uint16_t *src, void (*init)(RVec46 *v, size_t n));
/* FUN_0007edd4: copies the word at +0x54 to +0x50, runs call() and returns 1. */
int RAdvanceState(uint8_t *obj, void (*call)(void));
/* FUN_00121b86: call(0, v) == 0 for the short v. */
int RCallIsZero(int16_t v, int (*call)(int a, int b));
/* FUN_00150579 (and FUN_00028890, the four-argument form): calls fn(a, b, c, d, d) and sign-extends the 16-bit result.
 */
int RShortResultDup(int16_t (*fn)(int a, int b, int c, int d, int e), int a, int b, int c, int d);
/* FUN_00153f0c: returns 0 when the short is zero and the key is 0x2d, else fallback(). */
uint32_t RGuardKey2d(int16_t flag, uint32_t key, uint32_t (*fallback)(void));
/* FUN_0018337c: when *slot is set runs release(*slot) and clears the slot. */
void RReleaseAndClear(uint32_t *slot, void (*release)(uint32_t h));
/* FUN_00167710: stores the byte at +0x34; when it is non-zero and the byte at +0x36 is clear sets it and runs first(),
 * then second(). */
void RSetFlagOnce(uint8_t *obj, uint8_t v, void (*first)(void), void (*second)(void));
/* FUN_001014a6: 0 when the word at +0x34 is zero; else the status from get(word) shifted by 4 and masked to a bit
 * unless err() is non-zero (then 0). */
uint32_t RStatusBit4(const uint8_t *obj, uint32_t (*get)(uint32_t h), int (*err)(void));
/* FUN_000b70b4: repeats step(out) while it returns non-zero, the produced object is set and its short at +0x34 is
 * non-zero; returns the last step result, 0 when step returns 0. */
int RStepUntilNoRetry(int (*step)(uint8_t **out), uint8_t **out);
#endif
