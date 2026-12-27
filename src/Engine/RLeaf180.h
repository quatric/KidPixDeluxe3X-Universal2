#ifndef RLEAF180_H
#define RLEAF180_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf113.h"
#include "RLeaf178.h"

/* Hundred-and-eightieth batch: an XML buffer writer element / text pair, a big-endian chunk walker, a background colour
 * printer and a three-slot apply. */

/* FUN_001df67b (writeStartElementWithName:) and FUN_001df75c (writeText:) of KPXMLBufferWriter (_xmlTextWriterPtr +8,
 * _writtenBytes +12): len = msg(str, "length"), name = strndup(msg(str, "UTF8String"), len); a non-null copy is written
 * with write(word self + 8, name) (-1 is an error); a success adds the byte count to word self + 12, frees the copy and
 * returns 1; a failure frees the copy (when there was one) and raises throwErr(msg(0, "exceptionFromLastError")),
 * returning 0 after it. */
int RXmlWriteString(const RGuest70 *g, uint32_t self, uint32_t str, RMsg113 msg, RCall8 strndupF, RCall8 write,
                    RCall8 freeF, RCall8 throwErr);
/* FUN_0014c9ed (register arguments: chunk in eax, handler table in ecx, remaining in edx; p1 on the stack): while more
 * than 7 bytes remain, the table (pairs of function, tag; ended by a null function) is searched for a tag equal to the
 * byte-swapped second word of the chunk and call(fn, p1, chunk) with a non-zero low half returns it (sign-extended 16
 * bit); the chunk and remaining then step by the byte-swapped first word. Reaching the end returns 0. */
int32_t RWalkChunkTable(const RGuest70 *g, uint32_t p1, uint32_t chunk, uint32_t table, int32_t remaining, RCall8 call);
/* FUN_001d9a6e: text, "Set Background Color Action: ", dump(p1, out, 0), ", color = {" with the four channel numbers
 * separated by ", " and "}", then a line end when text was given. */
void RPrintBackgroundColor(uint32_t p1, uint32_t out, const char *text, const uint32_t ch[4], RPuts178 puts,
                           RPutNum178 putNum, RCall8 dump, RCall8 endl);
/* FUN_00063860: when word p + 0xfc is non-null and r = lookup(that word) is non-zero (stored at scratch), apply(0, word
 * (p + 0x130 + i * 4), scratch) for i = 0, 1, 2. */
void RApplyThreeSlots(const RGuest70 *g, uint32_t p, uint32_t scratch, RCall8 lookup, RCall8 apply);
#endif
