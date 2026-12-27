#ifndef RLEAF24_H
#define RLEAF24_H
#include <stdint.h>
#include <stddef.h>

/* Twenty-fourth batch: inflated rect copies, state toggles, offset moves and replacing setters; callees are passed in.
   Rects are two 32-bit words {top, left} and {bottom, right}, a word holding the first (low) short and the second
   (high) short. */

/* Packs two shorts into a word the way CONCAT22(hi, lo) does. */
uint32_t RPackShorts(int16_t hi, int16_t lo);
/* FUN_0002d4a6, FUN_0002fea0 and the table forms FUN_0002fd30, FUN_0002fde8: writes the rect {w0, w1} widened by 0x10
   across and 0xb down/up into dst[0], dst[1]: dst0 = pack(hi(w0) - 0xb, lo(w0) - 0x10), dst1 = pack(hi(w1) + 0xb,
   lo(w1) + 0x10). */
void RInflatedRectInto(uint32_t w0, uint32_t w1, uint32_t dst[2]);
/* FUN_0002d4a6 (dst words at +0xa0), FUN_0002fea0 (dst +0xb8): when the short at +0x180 of the source is non-zero
 * resolves it with get(id) and writes the inflated rect of the words at +0x150, +0x154 there. */
void RInflateToResolved(const uint8_t *src, size_t dstOff, uint8_t *(*get)(int id));
/* FUN_00032904: moves the rect words at +0xa0..+0xa6 (shorts) by the delta from the position word at +0xa8 to *pos,
   marks the short at +0xac, stores the position, forwards it to child(h at +0x78) and, with an owner object, stores it
   at owner + 0x1a8, sets the short at +0x1ac and notifies. */
void RMoveByDelta(uint8_t *obj, const int16_t pos[2], uint8_t *owner, void (*child)(uint32_t h, const int16_t pos[2]),
                  void (*notify)(void));
/* FUN_000329ac: copies the two rect words into +0xa0, +0xa4 and notifies when the owner word at +0x98 is non-zero. */
void RSetRectNotify(uint8_t *obj, const uint32_t rect[2], void (*notify)(void));
/* FUN_00032a22: when the short at +0x82 is non-zero runs hide(owner), show(child, 1, 0), clears that short and sets the
 * short at +0x7c to -1. */
void RHidePanel(uint8_t *obj, uint32_t owner, void (*hide)(uint32_t owner), void (*show)(uint32_t child, int a, int b));
/* FUN_00032c2e: when the short at +0x82 is zero runs a(child, 0), sets it to 1, runs b(owner) and, when flag is
 * non-zero, c(). */
void RShowPanel(uint8_t *obj, uint32_t owner, int flag, void (*a)(uint32_t child, int z), void (*b)(uint32_t owner),
                void (*c)(void));
/* FUN_00033398: stores the word at +0xb0; with a non-zero short id at +0x74 writes it at +200 of get(id) when that is
 * set; notifies when want and the owner word at +0x98 are set. */
void RStoreAndForward(uint8_t *obj, uint32_t v, int want, uint8_t *(*get)(int id), void (*notify)(void));
/* FUN_000324ce: for each of the short count at +0x6a items sets the short at +0x14a of item(first + i) to (flag != 0).
 */
void RSetAllFlags(const uint8_t *obj, int flag, int (*first)(void), uint8_t *(*item)(int index));
/* FUN_0002deba: when the word at +0xa00 is set runs on() if flag is non-zero else off(). */
void RToggleHandle(const uint8_t *obj, int flag, void (*on)(void), void (*off)(void));
/* FUN_0002e1a4: sets the short at +0xb94 to 0x47b7, calls lock(h at +0xb50, 1, 0) when set, then tail(). */
void RModeLocked(uint8_t *obj, void (*lock)(uint32_t h, int a, int b), void (*tail)(void));
/* FUN_0002e1e6: as above with 0x47b4 and unlock(h, 0). */
void RModeUnlocked(uint8_t *obj, void (*unlock)(uint32_t h, int a), void (*tail)(void));
/* FUN_0002e066: when the short at +0xb4e is non-zero runs each(obj, word) for the words at +0x9f0, +0x9f4, +0x9f8 then
 * toggle(obj, 1). FUN_0002e0c6 additionally needs the short at +0xb94 to be 0x47b4 and ends with toggle(obj, 0). */
void RForThreeWords(uint8_t *obj, int needMode, void (*each)(uint8_t *obj, uint32_t w),
                    void (*toggle)(uint8_t *obj, int on));
/* FUN_0003354a: zeroes the 0x1c byte record and sets the shorts at +8 and +0xe to 1. */
void RInitCountRecord(uint8_t rec[0x1c]);
/* FUN_0003401e: releases the retained string word at +0xb8 and stores conv(src). */
void RReplaceRetained(uint8_t *obj, uint32_t src, void (*release)(uint32_t s), uint32_t (*conv)(uint32_t src));
/* FUN_0002f880: for a valid index (0 <= idx < end - begin words) runs drop(idx), stores v at begin[idx] and refreshes
 * with refresh(h at +0xb50) when set. */
void RReplaceWordAt(uint32_t *begin, uint32_t *end, int idx, uint32_t v, uint32_t refreshHandle, void (*drop)(int idx),
                    void (*refresh)(uint32_t h));
#endif
