#ifndef RLEAF140_H
#define RLEAF140_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-fortieth batch: a stream seek with error reporting, a hit-test toggle, a two-entry enable refresh and a
 * callback-backed stream open. Stack locals are scratch guest addresses. */

typedef int64_t (*RSeek64_140)(uint32_t fd, int64_t off, uint32_t whence);

/* FUN_002249a6: vcall slot 0x18 (open check) false sets the error 0x286f via setErr and returns -1; otherwise
 * setErr(0), whence 0 (current) first queries lseek(fd, 0, 1) and returns the offset when it already matches, then
 * seeks with whence 0 -> 0, 1 -> 1, 2 -> 2, other -> 4; -1 sets setErr(errCode()). fd is word p1 + 4. */
int64_t RStreamSeek140(const RGuest70 *g, uint32_t p1, int64_t off, int32_t whence, RVcall75 vcall, RCall8 setErr,
                       RCall8 errCode, RSeek64_140 lseekf);
/* FUN_000fc4be: with word p1 + 8 and word p2 + 0x14 (flags) set: the point (truncated floats at p3: x high, y low) is
 * made local to the front window (front(), port(scratch, wnd), swap when byte scratch + 4, toLocal(scratch + 8)); the
 * first rectangle (words p1 + 0x5c + 8 * i, count word p1 + 0xa8) hit by ptIn(point, rect) toggles the byte flags +
 * 0x58 + i and vcall slot 0x28 (p1, p2). */
void RToggleHitFlag(const RGuest70 *g, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t scratch, RCall8 front,
                    RCall8 port, RCall8 toLocal, RCall8 swap, RCall8 ptIn, RVcall75 vcall);
/* FUN_00084f22: for the two entries (1, text-state id) and (3, other id) of the pair table the id is compared with
 * short (word (word obj + 0x10)) + 0x10; the entry is disabled (0) when it matches and the short +0xe of dee() is zero,
 * else enabled: set(word p1 + 0xbc, entry, enabled). */
void RRefreshTwoEntries(const RGuest70 *g, uint32_t p1, RCall8 obj, RCall8 dee, RCall8 idA, RCall8 idB, RCall8 set);
/* FUN_001d30d8: for a stream p1 with begin != end (words +0 / +4) and a buffer word +16, with the callbacks and out
 * set: l18 = make(p4, word p1 + 16) at scratch, funopen(scratch) gives a file handed to attach(p1, file); a null file
 * or failed attach releases (p4, l18, size) and zeroes l18; word p5 = l18; returns the attach result (0 elsewhere). */
int32_t ROpenCallbackStream(const RGuest70 *g, uint32_t p1, RCall8 make, RCall8 release, uint32_t p4, uint32_t p5,
                            uint32_t scratch, RCall8 funopen, RCall8 attach);
#endif
