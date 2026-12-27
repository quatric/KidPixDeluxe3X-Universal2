#ifndef RLEAF73_H
#define RLEAF73_H
#include <stdint.h>
#include <stddef.h>
#include "RLeaf70.h"

/* Seventy-third batch: hand-ported flag masks, inner-object short reads, slot initialisers and byte-swapped argument
 * forwarding over the RGuest70 accessor. */

/* FUN_0021ef0e, FUN_00222dcd, FUN_0023e291: 0x700 when the short is non-zero, else 0. */
uint32_t RMaskIfNonZero(int16_t s);
/* FUN_00245b2f: 0xffff when v is 0, else 1. */
uint32_t RZeroToMinusOne16(int v);
/* FUN_0021f5b8: the short at +0x12 takes v; send(obj, rec) gets the record {code (4 when v is 0, else 3) at +0, short
 * get(obj) at +4, 0 at +8}. */
typedef struct {
    int32_t code;
    int16_t value;
    int16_t pad;
    int32_t extra;
} RMsg73;
void RSendFlagMsg(const RGuest70 *g, uint32_t obj, int16_t v, int16_t (*get)(uint32_t obj),
                  void (*send)(uint32_t obj, const RMsg73 *rec));
/* FUN_0023a8c4: short +0x22 minus short +0x20 of the object at (word (word +0x18)). FUN_00248006: short +0x14 of the
 * object at (word (word +0x24)) plus 1. FUN_00247972: the short at +0x60 + idx * 2 of the object at (word (word
 * +0x18)). */
int RInnerExtent(const RGuest70 *g, uint32_t obj);
int RInnerShortPlus1(const RGuest70 *g, uint32_t obj);
int16_t RInnerShortAt(const RGuest70 *g, uint32_t obj, uint16_t idx);
/* FUN_0025588e: word 0 takes a; words 2, 8, 9 are cleared and words 3, 4, 5, 6 become -1; then call() runs. */
void RInitSlots(const RGuest70 *g, uint32_t rec, uint32_t a, void (*call)(void));
/* FUN_00258078: the word at +0x20 of one record becomes 1 and its +0x10 word 0, the word at +0x1c of another is
 * incremented and call() runs. */
void RBumpStates(const RGuest70 *g, uint32_t recA, uint32_t recB, void (*call)(void));
/* FUN_0022953b: the four shorts at p are byte swapped (the third as signed) and passed to call(a, b, c, d, p + 4, x, y,
 * z). */
void RCallSwapped4(const uint16_t *p, uint32_t x, uint32_t y, uint32_t z,
                   void (*call)(uint32_t a, uint32_t b, int32_t c, uint32_t d, const uint16_t *rest, uint32_t x,
                                uint32_t y, uint32_t z));
/* FUN_00237682: with base the word at +0x20 and n the new length: +0x10 and +0x14 start at base (+0x14 then adds old
 * word +8 minus word +4), +0x18 and +0xc become base + n and +4 becomes base. */
void RRebaseBuffer(const RGuest70 *g, uint32_t obj, int32_t n);
/* FUN_0023eada: the four words at src and the short after them go to +8, +0xc, +0x10, +0x14 and the short at +0x18,
 * extra to +0x1c, the shorts at *a and *b are cleared and call() runs. */
void RStoreRectAndClear(const RGuest70 *g, uint32_t obj, const uint32_t src[4], int16_t srcShort, uint32_t extra,
                        uint32_t a, uint32_t b, void (*call)(void));
/* FUN_0025de10, FUN_0025ef80: the word at +0x20 takes result and the word at +0x30 becomes 0x8057 plus (word +0x54 ==
 * 0x20). */
void RSetResultAndKind(const RGuest70 *g, uint32_t obj, uint32_t result);
/* FUN_0024f118 (kind 2, short) and FUN_0024f142 (kind 1, byte): call(kind, buf) with v stored in the first element of a
 * 12 byte buffer. */
void RSendShortVia(int16_t v, void (*call)(int kind, const void *buf));
void RSendByteVia(uint8_t v, void (*call)(int kind, const void *buf));
#endif
