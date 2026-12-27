#ifndef RLEAF154_H
#define RLEAF154_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf113.h"
#include "RLeaf127.h"

/* Hundred-and-fifty-fourth batch: a color component string, the publish sheet start and a size-checked buffer open.
 * Stack locals are scratch guest addresses. */

typedef uint32_t (*RMsgFmt5_154)(uint32_t recv, const char *sel, uint32_t fmt, uint32_t a, uint32_t b, uint32_t c,
                                 uint32_t d);

/* FUN_001c3ffc (NSColor description): the four floats written at scratch by getComponents: are scaled (alpha at +12 by
 * 100, the others at +8, +4, +0 by 255), rounded and clamped to unsigned; the string is stringWithFormat: fmt with (+0,
 * +4, +8, alpha). */
uint32_t RColorComponentsString(const RGuest70 *g, uint32_t self, uint32_t cls, uint32_t fmt, uint32_t scratch,
                                RMsg113 msg, RMsgFmt5_154 msgFmt, float (*roundf_)(float));
/* FUN_001a94a4 (RYouTubePublishWindowController): no window returns -0x3e9; the title is the movie name (the string at
 * word (word obj + 8) + 0x8a, or from fill(obj2, scratch) when obj is missing and it succeeds) as a C string with
 * encoding 4, else the empty string; the title, description (+64) and tags (+68) fields get setStringValue:, bit 2 of
 * word +152 is cleared and bit 1 set, and the modal run of the window by the application object is returned. */
int32_t RRunPublishSheet(const RGuest70 *g, uint32_t self, uint32_t app, uint32_t emptyStr, uint32_t cls,
                         uint32_t scratch, RCall8 curDoc, RCall8 fallbackDoc, RCall8 fill, RMsg113 msg);
/* FUN_001d56cc: with p1 (reference-counted, word +4 count, +8 release callback, +12 its argument) and p2, make, drop
 * set: the header word 0x4d524f57 and size() above 0x2d allow data = make(p5, size) wrapped by funopen(scratch) (words
 * data, data, size) and checked by size() again (equal stores the size at p2 and keeps data); a mismatch drops (p5,
 * data, size); the count is decremented and a zero count calls release(word p1 + 12, p1, word p1 + 8); the result is
 * returned. */
uint32_t RSizedOpen(const RGuest70 *g, uint32_t p1, uint32_t p2, RCall8 make, RCall8 drop, uint32_t p5,
                    uint32_t scratch, RCall8 size, RCall8 funopen, RCall8 close, RCall8 release);
#endif
