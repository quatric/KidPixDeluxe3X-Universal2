#ifndef RLEAF218_H
#define RLEAF218_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Two-hundred-and-eighteenth batch: the movie controller action filter and the two-level range table lookup of the
 * resource map. */

typedef struct {
    RCall8 doAction;            /* MCDoAction(mc, code, arg) */
    RCall8 getCurrentTime;      /* MCGetCurrentTime(mc, 0) */
    RCall8 getWindowPort;       /* GetWindowPort(window) */
    RCall8 setPort;             /* SetPort(port) */
    RCall8 invalWindowRect;     /* InvalWindowRect(window, rectAddr) */
    RCall8 getControllerBounds; /* MCGetControllerBoundsRect(mc, rectAddr) */
    RCall8 notify;              /* the player callback: (player, eventShortAddr, refcon) */
} RMovieControllerOps;
/* FUN_0023ddf5: filters the movie controller action (action id in param_2, argument pointer param_3) for the player
 * record at obj; the nesting short at obj + 0x60 makes re-entrant calls do nothing. Action 8 (play) with no rate takes
 * MCDoAction(0x2a) result into obj + 0x30 (when non-zero), plays, stores the time at +0x24 and notifies with event 2 (5
 * when the time moved), short +0x70 = 0; with a rate it stores it at +0x30 (event 4) and short +0x70 = 1 and returns 1.
 * 0xc stores the time (+0x24) and notifies 3; 0xe the volume (>> 8) at short +0x34; 0x1a invalidates the window rect at
 * +0x4c before and after refreshing it from the controller bounds and notifies 1; 0x1d stores word +0x28; 0x1e stores
 * word +0x2c and sends MCDoAction(mc(obj + 0x5c), 0x22, nonzero). Returns 1 only for action 8, else 0. evtScratch /
 * outScratch are guest scratch words. */
uint32_t RMovieControllerAction(const RGuest70 *g, uint32_t mc, int16_t action, uint32_t param3, uint32_t obj,
                                uint32_t evtScratch, uint32_t outScratch, const RMovieControllerOps *ops);
/* FUN_00265eb8: finds the entry for (key, sub) by two binary searches over a table: the table handle chain starts at
 * start (or word +0xc of errBase(0) when start is 0, and follows word +4 of each map while start was 0); each map's
 * index (handle at word +0x20 of deref(map)) holds count (ushort +2) entries of 8 bytes at +4 with the key in the first
 * word and a ushort offset at +8, pointing at a sub-table whose count (ushort 0) entries of 4 bytes from +2 hold (sub
 * id, value). A match returns found(map, value) and error 0, otherwise 0x28a3 and the default 8 bytes at defaultAddr.
 * setErr receives the error. */
uint64_t RTwoLevelLookup(const RGuest70 *g, uint32_t key, uint16_t sub, uint32_t start, uint32_t firstMap,
                         uint32_t defaultAddr, RCall8 deref, RCall8 found, void (*setErr)(uint32_t code));
#endif
