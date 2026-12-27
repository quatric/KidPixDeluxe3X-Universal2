#ifndef RLEAF84_H
#define RLEAF84_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"

/* Eighty-fourth batch: small scalar readers. Guest objects are addresses read through RGuest70; a "global" argument is
 * the guest address the decompiled code's data pointer holds. */

/* FUN_00040a62: returns its second argument. */
int16_t RSecondShort(uint32_t a, int16_t b);
/* FUN_000a0f94: the quadword at p + 0x10. FUN_001b9a50: the quadword at the global. */
uint64_t RQword10(const RGuest70 *g, uint32_t p);
uint64_t RQwordAt(const RGuest70 *g, uint32_t global);
/* FUN_000e2266 / FUN_000e2274: the short at the global. */
int RShortAt(const RGuest70 *g, uint32_t global);
/* FUN_0012649c / FUN_001264ba: the short at +0x628 as a real. */
double RShort628(const RGuest70 *g, uint32_t obj);
/* FUN_0012d0f2 / FUN_0012d118: the short at +0x5c4 / +0x5c6 over 100, computed in single precision. */
double RPercent5c4(const RGuest70 *g, uint32_t obj);
double RPercent5c6(const RGuest70 *g, uint32_t obj);
/* FUN_001895a6: ((word +8 - word +4) >> 2) * -0x55555555 * k, 32-bit. */
int32_t RThirdsTimes(const RGuest70 *g, uint32_t obj, int32_t k);
/* FUN_001aee4e: the word at p. FUN_0024e10e / FUN_0026b6fe / FUN_0026b734: the word at the global. */
uint32_t RWordAt(const RGuest70 *g, uint32_t p);
/* FUN_001b1ccd: 112.0. FUN_001ef86e: 0. */
double RConst112(void);
double RZero(void);
/* FUN_001b35b0: the float at p + 4. */
double RFloat4(const RGuest70 *g, uint32_t p);
/* FUN_001e9be2: the double at p + 0x1c. */
double RDouble1c(const RGuest70 *g, uint32_t p);
/* FUN_001fa29c: the float at (word +0x11c) + 0x60. */
double RFloatOwner60(const RGuest70 *g, uint32_t obj);
/* FUN_00203160: x cubed. */
double RCube(float x);
/* FUN_00204318: p[1] - p[0] of the doubles at p. */
double RSpan(const RGuest70 *g, uint32_t p);
/* FUN_00204a42: *b <= *a. */
int RULessEq(const RGuest70 *g, uint32_t a, uint32_t b);
/* FUN_00226b73: (float)v * 1.5258789e-05 (1/65536). */
double RFixedToReal(int32_t v);
/* FUN_002391ec: (((word +8 - word +4) >> 2) - 1) & 0xffff of the object at the global. */
uint32_t RLastIndex(const RGuest70 *g, uint32_t global);
/* FUN_0008f748: slot 0x98 of the word at +0x54 with (s, c); returns 1. */
uint32_t RForwardSlot98(const RGuest70 *g, uint32_t obj, int16_t s, uint32_t c, RVcall75 vc);
/* FUN_000d7850: slot 0x74 with the word at +0x3a0 (word index 0xe8). */
void RSlot74WithWord(const RGuest70 *g, uint32_t obj, RVcall75 vc);
#endif
