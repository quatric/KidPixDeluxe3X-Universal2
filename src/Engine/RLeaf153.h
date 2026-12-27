#ifndef RLEAF153_H
#define RLEAF153_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-fifty-third batch: a typed state-object constructor and the two file-modification-time helpers. */

typedef struct RTm153 {
    int sec, min, hour, mday, mon, year;
} RTm153;
/* stat(path): 0 on success, else errno; localtimeOf(&tm): non-zero when the broken-down time is available. */
typedef int (*RStat153)(uint32_t path);
typedef int (*RLocalTime153)(RTm153 *tm);

/* FUN_0016c36c: word p = vtbl, word +8 = kind, words +16 .. +40 zeroed; kinds 1..5 allocate alloc(size) with the sizes
 * 8, 0x18, 0x18, 0x24, 0x18, construct it with ctors[kind - 1](obj) and store it at word +4. */
void RTypedStateInit(const RGuest70 *g, uint32_t p, uint32_t kind, uint32_t vtbl, RCall8 alloc, const RCall8 ctors[5]);
/* FUN_00226556: path = word (word p1) + 4 (both words non-zero): stat is retried while errno is 4; a failure other than
 * that sets errCode(); a missing localtime sets 0x2843; otherwise the six bytes at out take the second, minute, hour,
 * day, month + 1 and year - 80 (0 when not above 80); setErr(result) at the end. */
void RFileModTime(const RGuest70 *g, uint32_t p1, uint32_t out, RStat153 stat, RLocalTime153 localTime, RCall8 errCode,
                  RCall8 setErr);
/* FUN_0022646e: the same lookup compared with the six time bytes at p2 (signed chars): returns 1 when all match, 0 on a
 * mismatch, else setErr(error code) as for RFileModTime. */
uint32_t RFileModTimeEquals(const RGuest70 *g, uint32_t p1, uint32_t p2, RStat153 stat, RLocalTime153 localTime,
                            RCall8 errCode, RCall8 setErr);
#endif
