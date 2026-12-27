#ifndef RLEAF52_H
#define RLEAF52_H
#include <stdint.h>
#include <stddef.h>

/* Fifty-second batch: field getters and setters, output zeroing and short post-processing; guest fields use memcpy at
 * the original offsets and callees are passed in. */

/* Word setters: FUN_00034010 (+0x7c), FUN_0007edfe (+0x54), FUN_000b6fa4 (+0x80): store v at the offset. */
void RSetWordAt(uint8_t *obj, size_t off, uint32_t v);
/* FUN_0000db5e: the word at +0xc4. */
uint32_t RGetWordC4(const uint8_t *obj);
/* FUN_0001e1ea: 10 when the byte at +0x1b is non-zero, else 0. */
int RByteToTen(const uint8_t *obj);
/* FUN_0007ee0e: (word at +0x5c - word at +0x58) >> 4 as a short. */
int RSpanShort16(const uint8_t *obj);
/* FUN_00081ff0: stores v as a short at +0x20e and runs call(). */
void RSetShortThenCall(uint8_t *obj, uint16_t v, void (*call)(void));
/* FUN_000b2718: 0 < the short at +0x2c. */
int RShortPositive2c(const uint8_t *obj);
/* FUN_000e29e2: the word at +8 of the message equals code (0x74545854). */
int RMessageIs(const uint8_t *msg, uint32_t code);
/* FUN_00128648: *a = *b = *c = 0. FUN_00128660: the same with 0xff. */
void RZeroThree(uint32_t *a, uint32_t *b, uint32_t *c);
void RFFThree(uint32_t *a, uint32_t *b, uint32_t *c);
/* FUN_00128832 (+0x122, +0x126) and FUN_00128854 (+0x120, +0x124): copy two shorts out. */
void RTwoShortsOut(const uint8_t *obj, size_t offA, size_t offB, uint16_t *a, uint16_t *b);
/* FUN_00130692 (+0x5c, +0xdf9) and FUN_0018201a (+4, -1): (short)(short at off + k). */
int RShortPlusConst(const uint8_t *obj, size_t off, int k);
/* FUN_00132a0e: (word at +8 != 0x1e) + 0xdca. */
int RChooseId1e(const uint8_t *obj);
/* FUN_00141b1c: clears the shorts at +0xfa4, +0xfac, +0xfaa, +0xfa8, +0xfa6. */
void RClearFiveShorts(uint8_t *obj);
/* FUN_0014d348: runs call() then clears the word at +4. */
void RCallThenClearWord4(uint8_t *obj, void (*call)(void));
/* FUN_0014ce1c: runs release(word at +4) then clears it. */
void RReleaseWord4(uint8_t *obj, void (*release)(uint32_t h));
/* FUN_00162dbf, FUN_00162de3: sign-extended short of fn(a, b, k) with k 0 and 1. */
int RShortResultK(int16_t (*fn)(int a, uint32_t b, int k), int a, uint32_t b, int k);
/* FUN_0014e959, FUN_0014e997: fn(a, c, 0, 0, 1, 1). */
uint32_t RCallAlertArgs(uint32_t (*fn)(uint32_t a, int c, int z1, int z2, int o1, int o2), uint32_t a, int c);
/* FUN_001306a4: runs call(), then doubles the shorts at +0x3c, +0x3e and +0x40. */
void RDoubleThreeShorts(uint8_t *obj, void (*call)(void));
/* FUN_001306c8, FUN_0013af7a: after call() stores the short 2 at +0x30 (first) and the word 0x14 (or 0x32) at +0xf0. */
void RSetModeAfter(uint8_t *obj, void (*call)(void), int setShort30, uint32_t word0xf0);
/* FUN_00131e2a, FUN_001322a2: stores the float of the short at +0x3a at +0xf8 (the first runs call() before). */
void RFloatFromShort3a(uint8_t *obj, void (*call)(void));
/* FUN_00182a24: stores the word at +4 + idx * 4 at +0x10. */
void RSelectWord(uint8_t *obj, int idx);
/* FUN_001288b2: derives the float scales at +0x164..+0x174 from the shorts at +0x18c, +0x18a, +0x196, +0x19a. */
void RUpdateScales(uint8_t *obj);
#endif
