#ifndef RLEAF51_H
#define RLEAF51_H
#include <stdint.h>
#include <stddef.h>

/* Fifty-first batch: hand-ported list append, point mapping, bit-field reads and error stores; callees are passed in.
 */

typedef struct RNode51 {
    uint8_t pad[0x18];
    struct RNode51 *next;
} RNode51;
typedef struct {
    uint8_t pad[4];
    RNode51 *head;
} RHead51;

/* FUN_0023ce2c: appends the node to the chain at head (links through next at +0x18) and clears its next. */
void RAppendLinked(RHead51 *h, RNode51 *node);
/* FUN_0026d048: maps a point (shorts x, y) of the block: x = flagX ? scale(x - srcLeft, factorX) + dstLeft : x +
 * dstLeft - srcLeft; the same for y with the second factors. Block shorts: srcLeft +0x24, srcTop +0x26, dstLeft +0x28,
 * dstTop +0x2a, flags +0x56 and +0x58, factors at +0x5c and +0x60. */
void RMapPointScaled(const uint8_t *blk, int16_t *pt, int16_t (*scale)(int32_t v, uint32_t factor));
/* FUN_00251e2e: reads a width with read(5 bits); then four values of that width into q[0], q[2], q[1], q[3], each
 * sign-extended from its width, stopping on the first failure; returns the failure state word (0 when all were read).
 */
int32_t RReadSignedQuad(int32_t *state, int32_t (*read)(uint32_t bits, int32_t *out), int32_t *q);
/* FUN_00259bf8: after status = run(); on success finds the marker short -0x27 then the next -0x28 in the block and
 * returns the byte span through *spanOut (from the block start to the second marker); returns status. */
int RMarkerSpan(const int16_t *block, int status, uint32_t *spanOut);
/* FUN_0026660b: sets and returns 9 for a zero argument, else 0x28d5. */
int32_t RNullErr(uint32_t arg, int32_t *errOut);
/* FUN_00238238: a null object sets *errOut to 0x27a7 and returns it; otherwise *errOut = 0 and call() is returned. */
uint32_t RCallOrErr(const void *obj, uint32_t *errOut, uint32_t (*call)(void));
/* FUN_00241f6c: a null object stores 0x27a7 in *errOut and gives false; else call() != 0. */
int RCallOrErrBool(const void *obj, uint32_t *errOut, uint32_t (*call)(void));
#endif
