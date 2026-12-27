#ifndef RLEAF71_H
#define RLEAF71_H
#include <stdint.h>
#include <stddef.h>
#include "RLeaf70.h"

/* Seventy-first batch: hand-ported list links, handle swaps and default-callback installers over the RGuest70 accessor;
 * callees are passed in. */

/* FUN_001a9eb6: the handle at (word +0x14) + 0x54 is swapped with the word at +0x20 when they differ: release(old),
 * store, retain(new), +0x20 takes old. */
void RSwapHeld(const RGuest70 *g, uint32_t obj, void (*release)(uint32_t h), void (*retain)(uint32_t h));
/* FUN_001ea39e: with the word at +4 set the byte at +0x218 is cleared, +0x2c takes the word at +0xc, copy(obj + 0x34,
 * word +4 + 0x34, word +0xc) and done() run. */
void RSyncFromOwner(const RGuest70 *g, uint32_t obj, void (*copy)(uint32_t dst, uint32_t src, uint32_t n),
                    void (*done)(void));
/* FUN_00257e98: with item 0 the owner's (word +8) link at +0x48 is cleared when it points at obj; else a set word at
 * +0x14 makes item's +0x48 point at obj; then call() runs. */
void RLinkOwner(const RGuest70 *g, uint32_t obj, uint32_t item, void (*call)(void));
/* FUN_00258e88: when read(item, obj + 0x1c) fails (non-zero) fail() is returned; otherwise obj becomes the head of its
 * owner's (word +8) chain at +0x44 (old head linked through +0x14 / +0x18) and the short at +0x2c copies the owner's
 * short at +0x32; returns 0. */
uint32_t RPushOwnerChain(const RGuest70 *g, uint32_t obj, uint32_t item, uint32_t (*read)(uint32_t item, uint32_t dst),
                         uint32_t (*fail)(void));
/* FUN_001d9494: with the record at +0x20 holding a non-zero word at +4 and a non-zero byte at +0x18 the record is
 * replaced by make(obj, its +0x10, its +0x14); returns the current record. */
uint32_t RRefreshRecord(const RGuest70 *g, uint32_t obj, uint32_t (*make)(uint32_t obj, uint32_t a, uint32_t b));
/* FUN_002560fc: appends a 3 word node {a, 0, b} allocated by alloc() to the list whose tail is at +0x70 and head at
 * +0x6c. */
void RAppendNode(const RGuest70 *g, uint32_t obj, uint32_t a, uint32_t b, uint32_t (*alloc)(void));
/* FUN_0021453e: increments the word at +0x5c; reaching 0 runs plain() unless both bits of the word at +0x60 are set,
 * then both(). */
void RIncRefAtZero(const RGuest70 *g, uint32_t obj, void (*plain)(void), void (*both)(void));
/* FUN_00215bb2: when base(obj) holds, zero words at +100, +0x6c and +0x74 get the default callbacks a, b and c; returns
 * that result. FUN_002165ce: when base(obj) and sub(obj + 100) hold, a zero word at +0x70 gets d; returns that result.
 */
int RInstallDefaults3(const RGuest70 *g, uint32_t obj, int (*base)(uint32_t obj), uint32_t a, uint32_t b, uint32_t c);
int RInstallDefault1(const RGuest70 *g, uint32_t obj, int (*base)(uint32_t obj), int (*sub)(uint32_t f), uint32_t d);
/* FUN_0021dad4: v is a held process id: true when v + 1 is above 1 (not 0 or -1) and v differs from pid. */
int RForeignPid(int32_t v, int32_t pid);
/* FUN_002004c2: copies the ten words of src to dst and runs refresh(dst); a differing word p replaces dst[10] and
 * refresh() runs again. */
void RCopyRecord10(uint32_t *dst, const uint32_t *src, uint32_t p, void (*refresh)(uint32_t *dst));
/* FUN_00204948: zeroes the words at +0, +4, +8, +0xc, +0x14, stores size at +0x1c and runs grow() when want is
 * non-zero. */
void RInitSpan(uint8_t *s, int want, uint32_t size, void (*grow)(void));
#endif
