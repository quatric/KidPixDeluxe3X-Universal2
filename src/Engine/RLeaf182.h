#ifndef RLEAF182_H
#define RLEAF182_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf111.h"

/* Hundred-and-eighty-second batch: a string map entry lookup, two zoom label builders, a timer toggle and a stream
 * setup. */

/* FUN_001d171a: out words 0..3 are cleared; with non-null map and key, node = find(map, key); a hit gives word out + 4
 * = word node, and a non-zero one sets word out = word node + 4 when its string (length word at str - 0xc) is non-empty
 * (else 0), word out + 8 = count(node), word out + 12 = word node + 12. */
void RLookupMapEntry(const RGuest70 *g, uint32_t out, uint32_t map, uint32_t key, RCall8 find, RCall8 count);
/* FUN_000789c4 (zoom label from a value): out words 0..2 cleared; a non-zero value runs split(value, ctl + 0x564, ctl +
 * 0x568) and builds, in a fresh 30-byte buffer, "%-2.1f" of the float at ctl + 0x564 plus a space and the unit name
 * name(ctl + 0x5a4, byte ctl + 0x568, 1) when the byte is zero, else just the name; the buffer pointer (stored at
 * scratch) goes to finish(out, scratch). */
void RZoomLabel(const RGuest70 *g, uint32_t out, uint32_t ctl, uint32_t value, uint32_t scratch, RCall8 split,
                RCall8 alloc, RCall8 name, RCall8 finish);
/* FUN_00078ad4 (zoom label of the current level): out cleared; cur = getCur(gInst) then lvl = level(cur, -1); a
 * non-zero level reads value = current() into float ctl + 0x564, byte ctl + 0x568 = 0, applies apply(lvl, value bits,
 * 0) and builds "%-2.1f " + name(ctl + 0x5a4, 0, 1) (unit name from the byte) into a fresh buffer handed to finish(out,
 * scratch). */
void RZoomLabelCurrent(const RGuest70 *g, uint32_t out, uint32_t ctl, uint32_t gInst, uint32_t scratch, RCall8 getCur,
                       RCall8 level, RDoubleCall111 current, RCall8 apply, RCall8 alloc, RCall8 name, RCall8 finish);
/* FUN_001f7c20: a clear byte p + 0x168 and no timer (word p + 0x164 == 0) creates one: obj = alloc(0x14), init(obj),
 * word +8 = p, +12 = 0, +0 = vtbl, word +16 = d where d = (int)(2.0 / rate()) when at least 2, else 1, and stores it at
 * p + 0x164; a set byte destroys with destroy(p) and clears the word. */
void RToggleTimer(const RGuest70 *g, uint32_t p, uint32_t vtbl, RCall8 alloc, RCall8 init, RDoubleCall111 rate,
                  RCall8 destroy);
/* FUN_0021cbbc: a null p2 reports throwErr(0xffffff8e); stream = vcall(p1, 0x7c, p3, flag) with flag = (short p2 + 0xd4
 * == -1 && word p1 + 0x54 == 2 && p3 == 1) is stored in word p1 + 0x3c; a buffer record at scratch is made by
 * setup(scratch, scratch + 20 [callback, p2], 8, 64000), its words +12 / +16 set to 1 / 0, attached with attach(stream,
 * scratch), its first word freed and finish(p1, p4, p2) called. */
void RSetupStream(const RGuest70 *g, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t scratch, uint32_t cb,
                  RVcall75 vcall, RCall8 setup, RCall8 attach, RCall8 freeF, RCall8 finish, RCall8 throwErr);
#endif
