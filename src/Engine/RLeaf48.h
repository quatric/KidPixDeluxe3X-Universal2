#ifndef RLEAF48_H
#define RLEAF48_H
#include <stdint.h>
#include <stddef.h>

/* Forty-eighth batch: hand-ported accumulators, guards and chain helpers; callees are passed in. */

/* FUN_0020382a: adds d to the double at +8. */
void RAddDoubleAt8(uint8_t *obj, double d);
/* FUN_00205634: u1 = word at +0x1c; u2 = word at +0x1c or, when that is zero, at +0x18; returns the word at +0x18 when
 * u2 < u1, else u2. */
uint32_t RMaxWordOrField(const uint8_t *obj);
/* FUN_00220c84: when the word at +0x6c is set runs release(word, 0); stores h and, when non-zero, runs retain(h, 1). */
void RSetRetained6c(uint8_t *obj, uint32_t h, void (*release)(uint32_t h, int v), void (*retain)(uint32_t h, int v));
/* FUN_00226f44: *errOut = v; returns v. */
int32_t RStoreErr(int32_t *errOut, int32_t v);
/* FUN_00238610: 0x284e when the handle or the word it points at is zero, else add(listAt, handle, word) and 0. */
uint32_t RGuardedAdd(uint32_t handle, const uint32_t *p, void (*add)(uint32_t h, uint32_t w));
/* FUN_0023cff0: when the byte at +0x16c is set it is cleared and first(), second() run. */
void RClearFlag16c(uint8_t *obj, void (*first)(void), void (*second)(void));
/* FUN_00241ed5: second(first(), p). */
uint32_t RComposeWith(uint32_t p, uint32_t (*first)(void), uint32_t (*second)(uint32_t v, uint32_t p));
/* FUN_0024d7ca: the last node of the chain after the given node (nodes link through next), or NULL when it has no next.
 */
typedef struct RChain48 {
    uint32_t pad;
    struct RChain48 *next;
} RChain48;
RChain48 *RLastAfter(RChain48 *node);
/* FUN_00250684: sets b[3] = 0xff; true when step(1, &b[0..2]) fails for any of the first three bytes; else false when
 * withAlpha is zero, otherwise step(1, &b[3]) != 0. */
int RStepFourBytes(uint8_t *b, int withAlpha, int (*step)(int one, uint8_t *byte));
#endif
