#ifndef RLEAF9_H
#define RLEAF9_H
#include <stdint.h>
#include <stddef.h>

/* Ninth batch: small stores, copies and predicates. Identical copies are cited next to the canonical one. */

/* FUN_000200d4: stores a nonzero short at +0x60. FUN_000b1006 / FUN_000b101a store a short at +100 / +0x66 of a
 * non-null second object. */
void RSetShortIfNonZero(uint8_t *obj, int16_t v);
void RSetShortAtIfObj(uint8_t *obj, int off, int16_t v);
/* FUN_0011b20c and FUN_0012db9e (2, 10, 20), FUN_00137ec8 (0, 1, 2), FUN_00137ee2 (0x20, 0x40, 0x80), FUN_00139bf8 (1,
 * 2, 3): three shorts at +0x3c. */
void RSetThreeShorts(uint8_t *obj, int16_t a, int16_t b, int16_t c);
/* FUN_0012d0c6: three bytes read from +0x5b6. */
void RGetThreeBytes(const uint8_t *obj, uint8_t *a, uint8_t *b, uint8_t *c);
/* FUN_001421ca: byte +0x7c = 1, words +0x50 and +0x78 = 0. */
void RInitFlag7c(uint8_t *obj);
/* FUN_00189588: copies three words from +0x14. FUN_00204df8: four words from +0x14. */
void RCopy3From14(uint32_t *dst, const uint8_t *src);
void RCopy4From14(uint32_t *dst, const uint8_t *src);
/* FUN_001d618f: increments the word at +0x10 of a non-null object (a use count). */
void RRetainCount(uint8_t *obj);
/* FUN_001d63e4: word 0 = 0, short at +4 = v, word 0xc loses its low two bits. */
void RInitFlagsWord(uint32_t *obj, int16_t v);
/* FUN_001ef5fe: {0, -1.0 as a double high word, -1}; returns 0. */
int RInitMarker(uint8_t *obj);
/* FUN_001f68e4, FUN_001ab8e8, FUN_00182a70, FUN_00107952: copy three words (from p[0..2]) or two words (p[0..1]) into
 * an object at fixed offsets. */
void RCopy3To4(uint8_t *obj, const uint32_t *p);
/* FUN_00205220, FUN_00206a88, FUN_0020a3ec, FUN_0020b236, FUN_0020cc16, FUN_0020cec6, FUN_0020ea24, FUN_0021260e,
 * FUN_00213ec8: stores *src into *dst when dst is non-null (template instances). */
void RCopyWordIfDst(uint32_t *dst, const uint32_t *src);
/* FUN_0020e8ca and FUN_0020ea38: the same for a short plus a byte. */
void RCopyShortByteIfDst(uint8_t *dst, const uint8_t *src);
/* FUN_001b9f6a, FUN_00209930 (3 words) and FUN_001aee0c (four words at 0, 4, 8 and 0x10), FUN_00237922, FUN_002589de (4
 * words). */
void RZero3(uint32_t *p);
void RZero4Words(uint32_t *p);
/* FUN_002116a2: stores three words. */
void RSet3(uint32_t *p, uint32_t a, uint32_t b, uint32_t c);
/* FUN_00182a36: fills +4, +8, +0xc and +0x10 (the last takes the first value). */
void RSetCycle(uint32_t *obj, uint32_t a, uint32_t b, uint32_t c);
/* FUN_001b6d14: swaps the bytes of count/2 shorts in place. */
void RSwapShorts(uint16_t *p, int bytes);
/* FUN_0020417c: x in [lo, hi). */
int RInHalfOpen(const uint32_t range[2], uint32_t x);
/* FUN_0021eb87: offset of the first character after spaces and tabs from a start offset. */
int RSkipBlanks(const char *s, int start);
/* FUN_0022c968, FUN_0022c9c0: swap in a word (the second also clears a short at +0x1c). */
uint32_t RSwapWord(uint32_t *slot, uint32_t v);
/* FUN_0018335e: size of v 0x30 byte records plus 2, 0 for none. */
int RRecordsBytes(uint16_t n);
/* FUN_0026839e: increments the short at +8 and tests it against the limit word at +4. */
int RStepBelowLimit(uint16_t *cur, uint32_t limit);
/* FUN_00072084: four shorts at +0x178. */
void RSetFourShorts(uint8_t *obj, int16_t a, int16_t b, int16_t c, int16_t d);
#endif
