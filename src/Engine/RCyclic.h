// RCyclic (vtable 0x34e4e8), the "CyclicBitmap" stamp tool: each stamp draws one bitmap of the current set and then
// picks the next one at random. Only the tool's own state and rules are reconstructed here (the drawing is the base
// classes' and the shell's). Field names say what the offsets hold:
//   +0x100 `frame`  the bitmap to stamp next, 1 up to the set's count - 1 (FUN_0011e610 starts it at 1)
//   +0x102 `set`    the bitmap set (-1 until chosen); FUN_0011e254 picks it as the position of the id at +0x106 in the
//   app's table of 14 set ids (FUN_0015b602) +0x104 `last`   the last bitmap id loaded (FUN_0011e20a copies the loaded
//   id in), added to the id of the next one loaded (FUN_0011e13c)
#ifndef RCYCLIC_H
#define RCYCLIC_H
#include "RRandom.h"

typedef struct RCyclic {
    short frame;    // +0x100
    short set;      // +0x102
    short last;     // +0x104
    short setId;    // +0x106 (the id the set is looked up by)
    short loadedId; // +0x86 (the id of the bitmap loaded)
} RCyclic;

void RCyclicInit(RCyclic *c); // FUN_0011e610
// FUN_0015b602: the position of `id` in the 14 set ids, or -1 (an id of 0 is never found).
int RSetIndexOf(const short ids[14], short id);
void RCyclicChooseSet(RCyclic *c, const short ids[14]); // FUN_0011e254: set = RSetIndexOf(ids, setId)
// FUN_0011e13c: the id to load for the next bitmap = base + last (0 means none: the old bitmap is just released).
// Stores it as the loaded id and returns it.
short RCyclicBitmapId(RCyclic *c, short base);
void RCyclicRemember(RCyclic *c); // FUN_0011e20a: after a load that gave an id, `last` = loadedId
// FUN_0011e54a: after a stamp the next bitmap is a random one from 1 to count - 1 (`count` is the first word of the
// set's record).
void RCyclicAfterStamp(RCyclic *c, short count, RRandomPool *rng);
// FUN_0011e2c0: a big endian width and height as a float size (scaled by the engine's two constants).
void RCyclicSize(unsigned short wBE, unsigned short hBE, float scaleX, float scaleY, float out[2]);
#endif
