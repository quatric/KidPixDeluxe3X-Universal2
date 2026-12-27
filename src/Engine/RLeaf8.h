#ifndef RLEAF8_H
#define RLEAF8_H
#include <stdint.h>

/* Eighth batch: plain accessors and small initialisers (from the call-free scan, FUN_ addresses in each comment). */

/* FUN_0001adb2 / FUN_0001adce: read two shorts of a record (+0x6e,+0x72) and (+0x6c,+0x70). */
typedef struct RBoxShorts {
    int16_t pad[0x36];
    int16_t left, top2, right, bottom;
} RBoxShorts;
void RGetRightBottom(const RBoxShorts *b, int16_t *a, int16_t *c);
void RGetLeftTop(const RBoxShorts *b, int16_t *a, int16_t *c);
/* FUN_00031c7e / FUN_0017c7e8 / FUN_0017e60c: two unaligned 32 bit stores at fixed offsets (0x216/0x21a, 0x9a/0x9e,
 * 6/10). */
void RStorePair32(uint8_t *base, int off1, int off2, uint32_t a, uint32_t b);
/* FUN_000720c2: copies a short from a source (+0x38) to dst (+0x1a0) and stores v at +0x1a2. */
void RCopyShortAndSet(uint8_t *dst, const uint8_t *src, int16_t v);
/* FUN_00081e7c: copies the short at +0x6a to +0x20c, sets +0x210 to 1. */
void RLatchShort(uint8_t *obj);
/* FUN_000a565a / FUN_000b0ff2: stores two words at +8 and +0xc. */
void RSetWords8c(uint32_t *obj, uint32_t a, uint32_t b);
/* FUN_000b7232 / FUN_000b7248: a word at +0x1c and a byte at +0x20, set and get. */
void RSetWordByte(uint8_t *obj, uint32_t w, uint8_t b);
void RGetWordByte(const uint8_t *obj, uint32_t *w, uint8_t *b);
/* FUN_000b729a: clears the byte at +6 and sets the short at +8 to 0xffff. */
void RClearByteSetFF(uint8_t *obj);
/* FUN_0016e3b6 / FUN_0016e3ca: copies words +8 to +0xc and +0x18 to +0x1c. */
void RResetCursors(uint32_t *obj);
/* FUN_001aea1c / FUN_001aea30 / FUN_001e8802: a short or word pair cleared or set. */
void RClearShortPair(int16_t p[2]);
void RSetShortPair(int16_t p[2], int16_t a, int16_t b);
void RClearWordPair(uint32_t p[2]);
/* FUN_00202d20 / FUN_00202f26: a word plus byte, set or reset to (0, 1). */
void RSetWordFlag(uint32_t *p, uint32_t w, uint8_t f);
void RResetWordFlag(uint32_t *p);
/* FUN_001c2930: CGImageAlphaInfo 1..4 (premultiplied or not, first or last) count as having alpha. */
int RAlphaInfoHasAlpha(int alphaInfo);
/* FUN_001c4d9d: hash of a chunk key: identifier hash xor type. */
uint32_t RChunkKeyHash(uint32_t identifierHash, uint32_t type);
/* FUN_001ceaa3: after clearing a chunk table the next free identifier is 1. */
uint32_t RChunkNextFreeAfterClear(void);
/* FUN_001d34c4: a string compare turned into a "less than" flag (the sign bit). */
int RCompareIsLess(int cmp);
/* FUN_00169591: a CFString compare turned into a "less than" flag (== -1). */
int RCFCompareIsLess(int cmp);
/* FUN_001b336f: a formatter that accepts any string as its value. */
int RFormatterAccepts(void **objOut, void *str);
/* FUN_001bd115 / FUN_001be868: a toolbar item or button is enabled when the pane is not in update mode. */
int REnabledUnlessUpdating(int inUpdateMode);
/* FUN_001e20e6: a checkbox counts as on when its state is exactly 1. */
int RCheckboxOn(int state);
#endif
