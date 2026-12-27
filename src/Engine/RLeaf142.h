#ifndef RLEAF142_H
#define RLEAF142_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-forty-second batch: a carriage-return insertion into a text control and the creation of a floating
 * indicator window. Stack locals are scratch guest addresses. */

/* FUN_00154bdc: replaces the selection of the text control with a carriage return (13): scratch + 0 / + 4 hold buffer
 * record two (pointer at +4), scratch + 8 / + 12 record one, scratch + 16 the text length, scratch + 20 the selection
 * (start short, end short); sizeOf(ctl, 5, tag, addr), alloc(record, size), getData(ctl, 5, tag, len, addr, scratch +
 * 16), setData(ctl, 5, tag, len, ptr), release(record); the selection becomes the caret after the inserted character.
 */
void RInsertReturn(const RGuest70 *g, uint32_t ctl, uint32_t scratch, RCall8 sizeOf, RCall8 alloc, RCall8 getData,
                   RCall8 setData, RCall8 release);
/* FUN_0002ea0e: disposes the window word at p + 0xb58 (clearing bit 13 of word +0x5c, byte +0xd4 = 1), creates a new
 * one with make(0x4c00000, 0x138f, 0) / lookup(id), sets the callbacks tokA / tokB at +0x1c / +0x28, owner p at +0xcc,
 * name (word word(tabAddr) + 0x60), bit 13 on, word +200 = vcall slot 0x14 + idx, the position words p + 4 * (idx * 2 +
 * 0x1d) / + 0x1e at +0xa0 / +0xa4, and shows it with show(win, scratch, 4, short word(word(tabAddr) + 0x7c), 0); the
 * counter short at counterAddr is incremented. */
void RCreateIndicatorWindow(const RGuest70 *g, uint32_t p, int16_t idx, uint32_t tabAddr, uint32_t counterAddr,
                            uint32_t tokA, uint32_t tokB, uint32_t scratch, RCall8 dispose, RCall8 make, RCall8 lookup,
                            RCall8 setName, RVcall75 vcall, RCall8 curObj, RCall8 hide, RCall8 show, RCall8 after1,
                            RCall8 after2);
#endif
