#ifndef RLEAF198_H
#define RLEAF198_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-ninety-eighth batch: background name tables, a counted-reference dispatch and a range query. Callees are
 * RCall8; the pointer tables are guest arrays given by address. */

/* FUN_00097aae: the file-name table entry for a background object (obj = word at *param_2, already dynamic-cast by
 * cast, which returns 0 on failure and then reports badCast()): word +8 == 1 picks userTab, otherwise commonTab,
 * indexed by word +12. Returns the table word (a string address). */
uint32_t RBackgroundFileName(const RGuest70 *g, uint32_t arg, uint32_t userTab, uint32_t commonTab, RCall8 cast,
                             RCall8 badCast);
/* FUN_00097de2: the directory-name table entry: kind (word +8) 1 -> userTab; -1 or -3 -> nonLocalTab; others commonTab;
 * indexed by word +12. */
uint32_t RBackgroundDirName(const RGuest70 *g, uint32_t arg, uint32_t userTab, uint32_t commonTab, uint32_t nonLocalTab,
                            RCall8 cast, RCall8 badCast);
/* FUN_0009a26e: casts the object at *arg; when its word +8 is below 4 returns 0. Otherwise the count word (+4) is
 * incremented, send(param_1, objSlot, param_3) runs on the scratch cell objSlot holding the object, the count is
 * decremented and a count of 0 calls the vtable slot +4 of the object. Returns 1. */
uint32_t RDispatchCounted(const RGuest70 *g, uint32_t self, uint32_t arg, uint32_t extra, uint32_t objSlot, RCall8 cast,
                          RCall8 badCast, RCall8 send, RVcall75 vc);
/* FUN_0014d812: when out (stack word 5) is not 0 it is preset to the 8 bytes at defaultAddr; query(local) fills the
 * pair (lo|hi) and the error word at errSlot; the pair is stored at self + 4 and, when errSlot holds 0 and out is not
 * 0, to out. Returns the error word. */
uint32_t RQueryRange(const RGuest70 *g, uint32_t self, uint32_t out, uint32_t defaultAddr, uint32_t errSlot,
                     uint64_t (*query)(uint32_t errSlot));
#endif
