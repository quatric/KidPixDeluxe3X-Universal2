#ifndef RLEAF157_H
#define RLEAF157_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-fifty-seventh batch: a menu entry removal and four counted parameter-object invocations (siblings of
 * RInvokeWithParam). Stack locals are scratch guest addresses. */

/* FUN_0023a6f2: find(p1, p2, scratch, scratch + 4) fills the entry (word scratch) and menu (word scratch + 4) of
 * command p2; found: a zero low short of p2 removes the whole menu (menuObj(p1, p2) is released with vcall slot 4 when
 * set, DeleteMenu(GetMenuID(word menu + 8))), else the menu's vcall slot 0x7c (p2) result is freed with destroy(item)
 * and free(item) after DeleteMenuItem(word menu + 8, short entry + 0x12 + 1 or 0); then drawBar(). */
void RDeleteMenuEntry(const RGuest70 *g, uint32_t p1, uint32_t p2, uint32_t scratch, RCall8 find, RCall8 menuObj,
                      RVcall75 vcall, RCall8 getMenuId, RCall8 deleteMenu, RCall8 deleteItem, RCall8 destroy,
                      RCall8 freeFn, RCall8 drawBar);
/* FUN_000966d0 (target word (word p1 + 0xc) + 4, slot 0x14): as RInvokeWithParam with the string conv(scratch + 24, p3)
 * passed as the second argument (released with dropStr after), vt1 / vt2 given; returns the call's low byte. */
uint32_t RInvokeWithStr(const RGuest70 *g, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t vt1, uint32_t vt2,
                        uint32_t gAddr, uint32_t scratch, RCall8 conv, RCall8 alloc, RCall8 reg, RVcall75 vcall,
                        RCall8 dropStr, RCall8 cleanup);
/* FUN_0009623e (target word (word p2 + 0xc) + 0x10, slot 0x10): the 16-byte object is built with ctor(o, scratch + 24
 * [holding p4], 1), takes vt, word +12 = p3 and count + 1; no registration. */
uint32_t RInvokeWithNew(const RGuest70 *g, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t vt,
                        uint32_t gAddr, uint32_t scratch, RCall8 alloc, RCall8 ctor, RVcall75 vcall, RCall8 cleanup);
/* FUN_0009a318: the object o = alloc(12) (vtbl vt1, count 1, registered through reg when word gAddr is set, then vt2,
 * word +8 = 1, count + 1) is passed with 1 to vcall slot 0x10 of p1 into the record scratch; a record that
 * check(scratch) accepts is sent with send(scratch, short word shortAddr, word wordA, word wordB); dropRec(scratch);
 * returns the send result or 0. */
uint32_t RInvokeLocalRecord(const RGuest70 *g, uint32_t p1, uint32_t vt1, uint32_t vt2, uint32_t gAddr,
                            uint32_t shortAddr, uint32_t wordA, uint32_t wordB, uint32_t scratch, RCall8 alloc,
                            RCall8 reg, RVcall75 vcall, RCall8 check, RCall8 send, RCall8 dropRec);
#endif
