#ifndef RLEAF53_H
#define RLEAF53_H
#include <stdint.h>
#include <stddef.h>

/* Fifty-third batch: nib and window name getters, small predicates, arithmetic one-liners and record initialisers;
 * guest fields use memcpy at the original offsets and callees are passed in. */

/* Name getters that only return the address of a constant CFString: FUN_0011c0ea (RChooseFileDialogWindow),
 * FUN_001a0dee (VideoRecordingWindow), FUN_001a6e17 (YouTubePublishWindow), FUN_001b06ca (MovieFrameWindow),
 * FUN_001b93fb (SlideShowControlsWindow), FUN_001bcad1 (KPXPrefPanelNib), FUN_001c0de3, FUN_001c0ded, FUN_001c16e6,
 * FUN_001c1ab0, FUN_001c1c97 (RPreferences Drawing, General, Help, SlideShow, Update Page), FUN_001e08ed
 * (ExportAccessoryView), FUN_001e1509 (ImportFromGarageBandAccessoryView), FUN_001e17d0 (ImportGraphicAccessoryView),
 * FUN_001e262a (ImportSoundAccessoryView), FUN_001e2c18 (SaveAsTemplateAccesseryView). RNameFor returns the name for
 * the address or NULL. */
const char *RNameFor(uint32_t addr);

/* FUN_001f2fa2: the word at +0x78 is 2. */
int RWord78IsTwo(const uint8_t *obj);
/* FUN_001f3dea: the byte at +0xd is zero. FUN_001efa76: 0xffffd59f when it is zero, else 0 (the byte at +0xd of the
 * argument is the same field). */
int RByteDIsZero(const uint8_t *obj);
uint32_t RByteDErr(const uint8_t *obj);
/* FUN_0021447a: bit 0 of the byte at +0x60. */
int RBit0At60(const uint8_t *obj);
/* FUN_0021fb9e: (ushort at +0x54 & mask) == mask. */
int RMaskedEquals54(const uint8_t *obj, uint16_t mask);
/* FUN_0023843a: the word at +0xcc is not -1. */
int RWordCcSet(const uint8_t *obj);
/* FUN_00203990: the double *p equals p[1]. */
int RFirstEqualsSecond(const double *p);
/* FUN_00267152: b == d. FUN_0026717e: b != 0. */
int RSecondEqualsFourth(uint32_t a, uint32_t b, uint32_t c, uint32_t d);
int RSecondNonZero(uint32_t a, uint32_t b);
/* FUN_0022473a: the top bit of the word at +4 inverted. */
int RTopBitClear4(const uint8_t *obj);
/* FUN_0022c97a: 0x2a75 when the short at +0xc is zero, else 0. */
uint32_t RShortCErr(const uint8_t *obj);
/* FUN_00204334: (int)a * b. FUN_002032c8: *p - 4. FUN_00213f06: *p + 8 (word arithmetic). */
int32_t RMul(double a, int32_t b);
uint32_t RWordMinus4(const uint32_t *p);
uint32_t RWordPlus8(const uint32_t *p);
/* FUN_0020e9d4: (*a - *b) * -0x55555555 (an exact division of the difference by 3, used on word-scaled pointer
 * differences). */
uint32_t RDiffDiv24(const uint32_t *a, const uint32_t *b);
/* FUN_002683dc: byte swap of the 16-bit value read through the guest pointer. */
uint16_t RByteSwapDeref(uint16_t v);
/* FUN_002540cc: (int)(a / b * 65536.0). */
int RRatio16(int a, int b);
/* FUN_00254a74: decrements the word at +4 (byte offset). */
void RDecWord4(uint8_t *obj);
/* FUN_00255b80: (int)(0x3e80000 / d) + v stored at +0x30. */
void RStoreDivPlus(uint8_t *obj, int32_t d, int32_t v);
/* FUN_001b6762: zeroes ten words then runs init(words, p). */
void RZeroTenThen(uint32_t *words, uint32_t p, void (*init)(uint32_t *words, uint32_t p));
/* FUN_00203bcc: stores v rounded up to a multiple of 16 at +0xc then runs call(). */
void RStoreAligned16(uint8_t *obj, uint32_t v, void (*call)(void));
/* FUN_0023cdb2: copies the ten words of src to +0x68 then runs call(). */
void RCopyTenToThen(uint8_t *obj, const uint32_t *src, void (*call)(void));
/* FUN_001f6a52 and FUN_001f6a70: stores the byte v at +0x10 (word index 4) and runs call(). */
void RSetByte10Then(uint8_t *obj, uint8_t v, void (*call)(void));
/* FUN_0024ade0: stores (short at +0xd4 != 0) as a short at +0x22 and zeroes the shorts at +0xe2, +0xe0 and +0x24. */
void RResetShortsAde0(uint8_t *obj);
/* FUN_0026624d: increments the short at +0x2c, runs fn(a, word at +4 of blk, word at +8 of blk, d), decrements it. */
void RBracketedCount(uint8_t *obj, void (*fn)(uint32_t a, uint32_t b, uint32_t c, uint32_t d), uint32_t a,
                     const uint8_t *blk, uint32_t d);
#endif
