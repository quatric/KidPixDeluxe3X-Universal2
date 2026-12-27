#ifndef RLEAF205_H
#define RLEAF205_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Two-hundred-and-fifth batch: removing a named entry from a palette list and the transparent overlay control setup. */

/* FUN_0008e376: walks the string pointer vector at word +0x248 (begin/end words, 4-byte entries): an entry that equals
 * name (cmp(name, entry) == 0, a case-insensitive compare) is released with freeStr(entry), erased with
 * eraseEntry(vecAddr, entryAddr), short +0x68 takes the new count, the short vector at word +0x24c (begin/end at
 * +0x24c/+0x250) erases the same index through eraseShort(vecAddr, elemAddr), refresh(word +0x64) runs when that word
 * is set, all remaining shorts of the flag vector are cleared, short +0x232 = 0xffff, each of the short(+0x6a) pairs at
 * word index 0xdf + 2i is invalidated with invalidate(lo, hi), short +0x232 = 0xffff again and vtable slot 0x6c runs
 * with 7. Returns 1 when an entry was removed. The walk goes on with the same index and byte offset as the original
 * does. */
uint32_t RRemoveNamedEntry(const RGuest70 *g, uint32_t self, uint32_t name, int (*cmp)(uint32_t a, uint32_t b),
                           RCall8 freeStr, RCall8 eraseEntry, RCall8 eraseShort, RCall8 refresh, RCall8 invalidate,
                           RVcall75 vc);
/* FUN_00138e6e (transparent overlay control setup): unless the application object app, its word +0x80 and the short
 * +0xb4 of that are all set (then nothing happens), an existing control short at word index 0x3b is closed with vtable
 * slot 0x80, the bounds words 0x19/0x1a are copied to 0x42/0x43, a control of kind 0x800000 is created with
 * create(0x800000, 0, 0) (short result) and fetched with fetch(short) -> record; the record gets owner word +0xcc =
 * self, +0x5c = 0x80200b, +0x4c = 100, +0x48 = 0, handlers +0x28 / +0x1c, +200 = 0, bounds copied to +0xa0/+0xa4, word
 * at +0xb8/+0xbc = the 8 bytes at defaultRect and byte +0xc0 = 1; the centre of the bounds is passed to setup(record,
 * centre, 4, short at (word at gAppAddr) + 0x7c, rect) where rect is defaultRect grown by half of the bounds size. */
void ROverlayControlSetup(const RGuest70 *g, uint32_t self, uint32_t app, uint32_t defaultRect, uint32_t gApp,
                          uint32_t handlerA, uint32_t handlerB, uint32_t centreSlot, uint32_t rectSlot, RCall8 create,
                          RCall8 fetch, RCall8 setup, RVcall75 vc);
#endif
