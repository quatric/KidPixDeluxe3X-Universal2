#ifndef RLEAF184_H
#define RLEAF184_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf113.h"
#include "RLeaf151.h"

/* Hundred-and-eighty-fourth batch: a composite chunk lookup, a window object swap, a clamped sample position set and an
 * audio format record fill. */

typedef uint32_t (*RPosTry184)(uint32_t p, double v, uint32_t flag);
typedef void (*RPosSet184)(uint32_t p, double v);

/* FUN_001cde8e (KPResource compositeChunkForIdentifier:; _compositeChunks +16, _chunksLock +24, _loadingContainer +32):
 * a 16-bit intValue of 0 gives 0; otherwise under the lock chunk = msg(composites, "chunkForIdentifier:", id), and when
 * missing with a loading container the composites' type (pair) feeds chunkOfType(container, lo, hi, identifier): a
 * composite result is stored with "setChunk:forIdentifier:". Returns the chunk. */
uint32_t RCompositeChunkFor(const RGuest70 *g, uint32_t self, uint32_t identifier, RMsg113 msg, RCallPair151 typeOf,
                            RCall8 chunkOfType);
/* FUN_001ac134: with record words +8 (window id) and short +0xc: the window found by lookup(word (getInst() + 8), id,
 * short +0xc, scratch) is entered (enter(owner)), its slot 0x30 result s read, short +0x3a set to 1, its words +0x20 /
 * +0x24 (a, b) saved, layout(window, word p + 0xe, word p + 0x12) applied, the record words +0xe / +0x12 take a / b,
 * slot 0x2c gets (short p + 0x16, 0), short p + 0x16 = s, short +0x3a cleared and leave(owner) called. owner =
 * cast(getObj()) (0 when none). */
void RSwapWindowState(const RGuest70 *g, uint32_t p, uint32_t scratch, RCall8 getObj, RCall8 cast, RCall8 getInst,
                      RCall8 lookup, RCall8 enter, RCall8 layout, RCall8 leave, RVcall75 vcall);
/* FUN_001ea6c0: lock = p + 0x16c (slot 8 held, 0xc release); unless tryPos(p, pos, 1) succeeds the position is clamped
 * to 0..4294967295, truncated and masked to a multiple of 16 and setPos(p, that); finish(p) always runs. */
void RSetClampedPosition(const RGuest70 *g, uint32_t p, double pos, RVcall75 vcall, RPosTry184 tryPos,
                         RPosSet184 setPos, RCall8 finish);
/* FUN_0021aee4 (register arguments eax = header, ecx = bits, edx = out, param flag): header words (ushort format,
 * ushort channels, word rate); out (ten words) cleared; format 1 gives word out + 8 = 'lpcm' (0x6c70636d), word out +
 * 0xc = 4 when bits > 8; any other format goes in word out + 8; the flag ors 2 into word out + 0xc; double out + 0 =
 * rate; word +0x1c = channels, +0x20 = bits, +0x18 = +0x10 = (bits >> 3) * channels, +0x14 = 1. */
void RFillAudioFormat(const RGuest70 *g, uint32_t header, uint32_t bits, uint32_t out, int16_t flag);
#endif
