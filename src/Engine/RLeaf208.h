#ifndef RLEAF208_H
#define RLEAF208_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Two-hundred-and-eighth batch: removing a list entry by key and re-selecting its neighbour. */

/* FUN_0002a8c4: the first entry of the pointer vector at word +0x248 (begin/end words, 4-byte entries) whose record
 * (recOf(entry); word +0x200 is its key) matches (match(key, recKey) is non-zero) is removed: the record is released
 * with del(rec), the entry is destroyed with vtable slot 4, eraseEntry(vecAddr, entryAddr) shortens the vector and
 * short +0x68 takes the new count. The result is the key of the neighbouring entry (the next one, or the previous when
 * it was the last; 0 when it was the only one). The area to the lower right of the last item (word +0x254, x = short at
 * +0x258 + 8 * (count - 1) + 0x14, y = high short + 0x1e) is invalidated, the selection shorts +0x232 and +0x6f2 follow
 * the removal (reset to -1 when the removed entry was selected, decremented when it lay before) and vtable slot 0xa4
 * runs; short +0x6e8 = 0. Returns 0 without removing anything when no entry matches. */
uint32_t RRemoveEntryByKey(const RGuest70 *g, uint32_t self, uint32_t key, RCall8 recOf, RCall8 match, RCall8 del,
                           RCall8 eraseEntry, RCall8 invalidate, RVcall75 vc);
#endif
