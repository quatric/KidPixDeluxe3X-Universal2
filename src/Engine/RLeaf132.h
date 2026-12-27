#ifndef RLEAF132_H
#define RLEAF132_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-thirty-second batch: a window state restore and an alert-kind string dispatch. */

typedef void (*RMakeStr132)(uint32_t out, const char *a, const char *b);
typedef void (*RLogStr132)(uint32_t str, const char *tag, uint32_t level);

/* FUN_001608f7: the rectangle words p + 0xa0, p + 0xa4 are staged at scratch and clipped by clip(scratch, view(dat));
 * when the clipped left is below its right and top below bottom (as shorts) draw(that rectangle) else draw(the original
 * words); word +0x5c = word +0x90, +0x4c = word +0x50, +0x1c = word +0x24; bit 23 of the word +0x88 cleared, its bit 11
 * runs focus(p, p + 0x72); a set bit 1 of byte +0x89 runs show(p, 1, 0); short +0x38 = short +0x86; the global table
 * word at gAddr: short +0x82 = 0, short +0x84 decremented, a non-zero short +0x7e runs finish(). */
void RRestoreWindowState(const RGuest70 *g, uint32_t p, uint32_t dat, uint32_t gAddr, uint32_t scratch, RCall8 view,
                         RCall8 clip, RCall8 draw, RCall8 focus, RCall8 show, RCall8 finish);
/* FUN_00144e26: by the word *kind: 0 shows the "fatal" content string (with an app-disk-name string created and
 * destroyed) and sets short *out = 1; 1 shows "AppName"; 2 "volLocked"; 4 "volWriteProtect"; kinds 1, 2, 3 and 4 set
 * *out = 0. Returns 0. */
uint32_t RAlertKindStrings(const RGuest70 *g, uint32_t kind, uint32_t out, uint32_t scratch, RMakeStr132 makeDisk,
                           RMakeStr132 make, RCall8 getStr, RLogStr132 logf, RCall8 destroy, RCall8 destroyDisk);
#endif
