#ifndef RLEAF135_H
#define RLEAF135_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-thirty-fifth batch: an AIFF header builder, a sorted-table search with a per-entry callback and a
 * control-state switch. */

typedef uint32_t (*RCbPair135)(uint32_t entry, uint32_t arg);

/* FUN_00156972: builds the big-endian 'FORM' 'AIFF' 'COMM' header at out from the data (word *srcp, length *lenp), the
 * bits per sample, the channels and the rate id; the name chunk 'SSND' follows (optional 0x4400-style chunks for rate
 * ids in the three 1999-wide windows starting at 0x2711, 0x5209 and 0xa7f9); when the whole file (length + 0x2e) fits
 * cap the data is copied behind the header and the form length is stored; returns 0, else 8. */
uint32_t RBuildAiffHeader(const RGuest70 *g, uint32_t srcp, uint32_t lenp, uint32_t out, uint32_t cap, uint16_t bits,
                          uint16_t channels, int32_t rate);
/* FUN_00266019: binary search of the eight-byte records (key word at +4 + 8 * i, list offset short at +8 + 8 * i, from
 * the table at word local24 after open(p1, scratch, scratch + 4) with the count short at +2 of it) for key; the
 * matching list (count short, then four-byte entries) is walked with cb(entry + 2, arg) until a result is non-zero;
 * close(p1, word scratch) and errno = 0. A null handle or callback returns 9 with errno 9. */
uint32_t RSearchTable(const RGuest70 *g, uint32_t p1, uint32_t key, RCbPair135 cb, uint32_t arg, uint32_t scratch,
                      RCall8 open, RCall8 close, RCall8 errnoPtr);
/* FUN_0010057e: refresh(p, word w + 0x54); s = short p + 100 (or measure(p) + 1 when zero); top = limit(); the kind
 * word w + 0x54 sets the bounds: 4 and 7 disable the control (word w + 0x40) with state 2 / 1, 5, 6 and 8 (+5, +3, +1)
 * enable it with state 2 - (word p + 0x2c == 0); then vcall(p, 0x1c, w, a, 1) and vcall(p, 0x20, w, b, 1). */
void RControlStateSwitch(const RGuest70 *g, uint32_t p, uint32_t w, RCall8 refresh, RCall8 measure, RCall8 limit,
                         RCall8 enable, RCall8 disable, RVcall75 vcall);
#endif
