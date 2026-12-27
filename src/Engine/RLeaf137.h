#ifndef RLEAF137_H
#define RLEAF137_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-thirty-seventh batch: two eight-word record iterators, a Pascal-string reader loop, a ten-word buffer
 * copy and a string-resource fetch. Stack locals are scratch guest addresses. */

typedef uint32_t (*RCall10_137)(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g,
                                uint32_t h, uint32_t i, uint32_t j);
typedef uint32_t (*RCall12_137)(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g,
                                uint32_t h, uint32_t i, uint32_t j, uint32_t k, uint32_t l);

/* FUN_002088a6: cursor = first (stored at scratch); while more(scratch, scratch + 4 [holding last]) is non-zero:
 * visit(cursor, the eight words at cursor, ctx); cursor += 32. */
void RForEachRecord8(const RGuest70 *g, uint32_t first, uint32_t last, uint32_t ctx, uint32_t scratch, RCall8 more,
                     RCall10_137 visit);
/* FUN_00208cba: pre(p1, p2, cbTok); cursor walk as above, and for every record with test(cursor, p1) non-zero (low
 * byte) visit(p1, p2, cursor, the eight words, cbTok); post(p1, p2, cbTok). */
void RForEachRecordTested(const RGuest70 *g, uint32_t p1, uint32_t first, uint32_t last, uint32_t cbTok,
                          uint32_t scratch, RCall8 pre, RCall8 more, RCall8 test, RCall12_137 visit, RCall8 post);
/* FUN_002505fa: reads bytes one at a time with read(p1, 1, scratch + 1 + i) (non-zero is an error: returns word p1 + 4)
 * until a zero byte or 255 bytes; the string is handed to consume(p2, scratch + 1), and a following read restarts while
 * the byte before the terminator is non-zero; at the end word p1 + 4 = 0 and returns 0. */
uint32_t RReadStringsLoop(const RGuest70 *g, uint32_t p1, uint32_t p2, uint32_t scratch, RCall8 read, RCall8 consume);
/* FUN_0026aa9e: zero ten words at scratch, init(scratch + 0x40, scratch, 0x28, 8), fill(p1, scratch + 0x40, p3, p4),
 * copy the ten words at word scratch + 0x40 to out and release(that pointer). */
void RCopyTenWords(const RGuest70 *g, uint32_t p1, uint32_t out, uint32_t p3, uint32_t p4, uint32_t scratch,
                   RCall8 init, RCall8 fill, RCall8 release);
/* FUN_0000a2d2: the Pascal string of string resource id (handle word, length byte first) is copied to scratch as a C
 * string (null when the resource is missing) and set(p1, str, 0, 0x8000100, 1) is called; returns p1. */
uint32_t RStringFromResource(const RGuest70 *g, uint32_t p1, int16_t id, uint32_t scratch, RCall8 getString,
                             RCall8 set);
#endif
