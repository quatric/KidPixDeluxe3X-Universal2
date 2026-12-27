#ifndef RLEAF34_H
#define RLEAF34_H
#include <stdint.h>
#include <stddef.h>

/* Thirty-fourth batch: status fallbacks, flag dances, line splitting and small setters; callees are passed in. */

/* FUN_00216078: r = base(); when r is zero runs call(0, 0x3fd00000) and turns a zero result into -0x2692; returns r. */
int RRetryWhenZero(int (*base)(void), int (*call)(int zero, uint32_t timeout));
/* FUN_0021c94e: with the byte at +0x10 clear sets it and returns the byte at +8; otherwise returns 1, or whether test()
 * is zero when the byte at +8 is zero. */
int RLatchOrTest(uint8_t *obj, char (*test)(void));
/* FUN_0023c778: forces the byte at +0x168 to 1 around inner(obj) when the byte at +0x169 is set, restoring it
 * afterwards. */
void RForceFlagAround(uint8_t *obj, void (*inner)(uint8_t *obj));
/* FUN_002561ee: for each of bits 1 and 2 of mask that is also set in the word at +0x64: bit 1 clears the byte at +0x43
 * and bumps the word at +0x58, bit 2 only bumps it; then clears the mask bits. */
void RClearFlagBits(uint8_t *obj, uint32_t mask);
/* FUN_00257edc: decrements the short at +0x18. */
void RDecrementShort(uint8_t *obj);
/* FUN_0023e27e: stores v in the word at +0x40 of the block. */
void RStoreWordAt40(uint8_t *block, uint32_t v);
/* FUN_00269a30: calls call(a, rec[2], b, c, rec[0], &rec[1] copy). */
void RReorderArgsCall(uint32_t a, const uint32_t rec[3], uint32_t b, uint32_t c,
                      void (*call)(uint32_t a, uint32_t x, uint32_t b, uint32_t c, uint32_t y, const uint32_t *z));
/* FUN_00254a1c: with a target runs r = ask(...) and, when it is 0, stores end - start (words at +0x2c and +0x28) in
 * *out; returns r, or 7 without a target. */
int RAskThenSpan(const uint8_t *obj, int haveTarget, uint32_t *out, int (*ask)(void));
/* FUN_00248578: splits a text at carriage returns: for each line runs line(text, length) in turn. */
void RForEachLine(const char *text, void (*line)(const char *text, size_t length));
#endif
