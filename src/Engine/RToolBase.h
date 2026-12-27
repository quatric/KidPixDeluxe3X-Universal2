// Reconstruction of the engine's tool base class (Rembrandt::RTool, vtable 0x3550c8, 48 slots), the root of every brush
// and drawing tool. Only the slots whose decompiled code was read in full are here; each names its function and the
// original i386 offsets. Virtual calls are function pointers in RToolBaseOps, filled with the base class's own slot
// by RToolBaseInit; a tool class overrides the ones it needs, as the engine's subclasses override vtable slots.
//
// Points are two int16 (x, then y) as the engine passes them: packed in one 32-bit word, x in the low half.
#ifndef RTOOLBASE_H
#define RTOOLBASE_H
#include <stdint.h>
#include <stdbool.h>
#include "../QuickDraw/QDRect.h"
#include "../QuickDraw/QDRegion.h"

typedef struct RToolBase RToolBase;

typedef struct {
    // slot 9, +0x24 (FUN_0013b0f8): a point arrived; the base class turns it into a segment (x, y, arg)
    void (*pointMoved)(RToolBase *self, int32_t packedPoint, void *arg);
    // slot 13, +0x34 (FUN_0013b1e0): chooses a pen size by index; the base class forwards an index below 3 to slot 37
    void (*setSizeIndex)(RToolBase *self, uint16_t index);
    // slot 19, +0x4c (FUN_0013b0f2): one segment of a stroke, a step (dx, dy) from the last one; empty in the base
    // class
    void (*segment)(RToolBase *self, int16_t dx, int16_t dy, void *arg);
    // slot 21, +0x54 (FUN_0013df30): moves the tool's rectangle so that its centre is at the point
    void (*recenter)(RToolBase *self, int32_t packedPoint);
    // slot 35, +0x8c (FUN_0013b1ba): called at the end of a stroke start; empty in the base class
    void (*started)(RToolBase *self);
    // slot 37, +0x94 (FUN_0013b66e): sets the pen size
    void (*setPenSize)(RToolBase *self, int16_t size);
    // slot 18, +0x48 (FUN_0013b936): gets the tool ready (loads its settings by name); the visible effect is prepared =
    // 1
    void (*prepare)(RToolBase *self);
    // slots 25 and 1 as slot 5 calls them for the tool's own id: the sound settings and the movement limit
    void (*loadSettings)(RToolBase *self, int32_t toolId);
    // the sound objects: vtable +0x14 plays one (argument 0), +0x18 stops it, +0xc is its playing flag
    bool (*soundPlaying)(void *sound);
    void (*soundPlay)(void *sound);
    void (*soundStop)(void *sound);
    // the application's sound switch (FUN_0000dee2's object, its flag at +4): -1 when there is no such object, 0 off, 1
    // on; and its tick clock (FUN_0023e2ac)
    int (*soundSwitch)(RToolBase *self);
    uint32_t (*now)(void);
    // FUN_00101d4c: makes the sound object for a sound id (0x44 bytes in the original), then slot 2 of it runs
    void *(*newSound)(RToolBase *self, int16_t id);
    // FUN_00228a8a / FUN_002283c9 / FUN_0022813b: the clip save and restore a stroke wraps itself in (a region swap)
    void (*clipSave)(RToolBase *self);
    void (*clipRestore)(RToolBase *self);
    // slot 31, +0x7c (FUN_0013b25c): told that the enabled flag was set (slots 28 and 29), with its old value; empty in
    // the base class
    void (*enabledChanged)(RToolBase *self, int16_t old);
} RToolBaseOps;

struct RToolBase {
    const RToolBaseOps *ops;
    int32_t toolId;                           // +8
    int16_t prepared;                         // +0xc
    int16_t sizeSmall, sizeMedium, sizeLarge; // +0x3c, +0x3e, +0x40: 5, 10 and 20 (slot 0, FUN_0013b1c6)
    float displayScale; // what FUN_0011f308 returns, the display's scale factor (1 when nothing says otherwise)
    float penScaled;    // +0x34: the pen size times the display scale
    int16_t penCeil;    // +0x38: that, rounded up
    int16_t penSize;    // +0x3a
    int32_t params[5];  // +0x44...+0x54: the five settings a stroke start receives
    int16_t active;     // +0x58: a stroke is in progress
    uint16_t spacing;   // +0x60: how far a stroke travels between segments
    int16_t drawing;    // +0x62: set while a stroke is wrapped in the clip swap
    int16_t left, top, right, bottom; // +0x64, +0x66, +0x68, +0x6a: the tool's rectangle
    int16_t lastX, lastY; // +0x20, +0x22: the last point the tool was given (slot 8 sets it, slot 12 compares with it)
    int16_t maxMovement;  // +0x24: [<Tool>] maxMovement, 0 when the section does not say (slot 1)
    int32_t owner;        // +0x10: what slot 5 was given (0 for -1)
    QDRegion *region;     // +0x18: the tool's region (a copy of the one it was given), NULL when it has none
    QDRegion *work;       // +0x1c: a second region the tool draws into, made by slot 5
    int16_t bTop, bLeft, bBottom,
        bRight;             // +0x6c...+0x72: the bounds of `region` (top, left, bottom, right, as QuickDraw has them)
    int16_t enabled;        // +0x74: slots 28 and 29 set it to 1 and 0, slot 30 reads it
    int32_t userData;       // +0x76: slot 15 sets it, slot 14 reads it (the page's pointer to the tool's own data)
    int16_t field4, field6; // +4 and +6: slot 47 sets the first, slot 17 reads the second (what they hold is not known)
    int16_t continuous;     // +0x80: the tool's sound plays while it paints (slot 25, [<Tool>Snd] continuous)
    int16_t lingers;        // +0x82: the sound goes on after the stroke ends ([<Tool>Snd] lingers)
    int16_t
        soundId[14]; // +0x86...: startSoundID, stopSoundID, loopSoundID, specialFxID, directionNorth/East/South/West,
                     // fastSound, cruiseSound, slowSound, bigSound, mediumSound, smallSound
    void *sound[14]; // +0xa4...: the sound objects made for the nonzero ids
    int16_t soundStopped;   // +0x84: the loop sound was stopped for lack of movement (slot 24)
    int32_t moveDx, moveDy; // +0xdc, +0xe0: the last step (slot 24; slot 8 clears them)
    int32_t dirX, dirY;     // +0xe4, +0xe8: the direction sound playing: 5 east or 7 west, 4 north or 6 south (0 none)
};

// The base class's slots, for a subclass to start from and override.
extern const RToolBaseOps kRToolBaseOps;
// slot 0 (FUN_0013b1c6) and the constructor's defaults: the three pen sizes 5, 10 and 20, the base ops, scale 1
void RToolBaseInit(RToolBase *tool);

// slot 8 (FUN_0013b12a): starts a stroke at the packed point `start` unless one is in progress: records the five
// settings, picks the pen size index params[0] - 1, clears +0xdc...+0xe8 and calls `started`. Returns false when one
// was already in progress.
bool RToolBaseBegin(RToolBase *tool, int32_t start, const float *settings);

// slot 20 (FUN_0013b6be): walks a stroke from `from` to `to` (each {x, y}) in a Bresenham line, calling `segment` with
// the distance travelled since the last call whenever it has reached `spacing` along the major axis, then once for the
// rest. `wrapClip` is the original's fifth argument: the walk is bracketed by clipSave and clipRestore.
void RToolBaseStrokeLine(RToolBase *tool, const int16_t *from, const int16_t *to, void *arg, int16_t wrapClip);

// slot 21 (FUN_0013df30): moves the rectangle so that its centre is at the point (the integer centre is kept as it was)
void RToolBaseRecenter(RToolBase *tool, int32_t packedPoint);

// slot 37 (FUN_0013b66e): the pen size, its scaled value (size * scale) and the scaled value rounded up. `scale` is
// what FUN_0011f308 returns, the display's scale factor.
void RToolBaseSetPenSize(RToolBase *tool, int16_t size, float scale);

// FUN_0013ba52: gives the tool a copy of `src` as its region (made when it has none, emptied first) and takes its
// bounds into +0x6c...+0x72. Returns true when that failed (no source region): the region is then disposed and the tool
// has none.
bool RToolBaseSetRegion(RToolBase *tool, const QDRegion *src);

// slot 7 (FUN_0013b642): a new region holding a copy of the tool's region (an empty one when the tool has none).
QDRegion *RToolBaseCopyRegion(const RToolBase *tool);

// slot 5 (FUN_0013cf48): sets the tool up: the sizes (slot 0), `owner` (0 when -1), the region (SetRegion), the second
// region if it has none, `prepare` if the tool is not prepared, and, when the tool has an id (+8, not -1), its sound
// settings and movement limit (`loadSettings`). Returns 0x378, or 0x379 when the region could not be set (the original
// returns (failed == 1) + 0x378) or the second region could not be made.
int RToolBaseInitialize(RToolBase *tool, int32_t owner, const QDRegion *region);

// slot 6 (FUN_0013bade): makes a region of the rectangle, runs slot 5 with it, disposes it
int RToolBaseInitializeRect(RToolBase *tool, int32_t owner, const QDRect *rect);

// slot 24 (FUN_0013bdc8): the sounds that go with a moving point. sound[1] (stop) is stopped if playing. Without a loop
// sound (sound[2]) only the step is worked out. A start sound (sound[0]) still playing ends the call there. A
// `continuous` tool starts its loop sound when it is not playing; otherwise the loop starts when the point moves and
// stops when it has stood still for more than 50 ticks (soundStopped says so). The step (+0xdc, +0xe0) then decides the
// direction sound: the larger axis wins, dx > 0 plays sound[5] (east), dx < 0 sound[7] (west), dy > 0 sound[4] (north),
// dy < 0 sound[6] (south), each only when it is not already the one playing (dirX, dirY) and after stopping the other
// three. Two function-local statics of the original, the tick of the last start of the loop sound and of the last call,
// are shared by every tool.
void RToolBaseUpdateSounds(RToolBase *tool, int32_t packedPoint);
// slot 22 (FUN_0013c3ee): plays the start sound, when there is one and the sounds are on (or there is no switch): first
// the loop sound is stopped if playing (and soundStopped cleared), the start sound itself is stopped if the stop sound
// is playing, and the special sound is stopped if playing.
void RToolBaseStartSound(RToolBase *tool);

// slot 23 (FUN_0013c2d6): unless the tool `lingers`, stops its sounds: west, east, north, south and the start sound if
// playing, the loop sound if playing or soundStopped (which is cleared), the special sound whether it plays or not;
// then plays the stop sound if the switch exists and is on.
void RToolBaseStopSounds(RToolBase *tool);

// forgets the two statics (for tests): the next RToolBaseUpdateSounds starts them again
void RToolBaseResetSoundClock(void);

// slot 12 (FUN_0013cb4a): a packed point arrived; when it differs from the last one it goes to slot 9 and becomes the
// last
void RToolBaseMoveTo(RToolBase *tool, int32_t packedPoint, void *arg);

// slot 1 (FUN_0013b37c): reads `maxMovement` from the tool's own section (`toolName`) into +0x24 when it is there and
// fits 16 bits (the field is left as it was otherwise). The real KPD3.cfg has no such key, so it stays 0. Returns
// 0x378.
struct KPConfig;
int RToolBaseLoadMaxMovement(RToolBase *tool, const struct KPConfig *config, const char *toolName);

// slot 25, +0x64 (FUN_0013b416): reads the tool's sound settings from the [<ToolName>Snd] section of the config (the
// tool's name is `toolName`, FUN_0013f011's string for its id; the section is that name followed by "Snd"): continuous
// and lingers (yes/no), then the 14 sound ids, each stored only when it is nonzero and fits 16 bits, and a sound object
// made for every nonzero id. `toolName` is cut at 0xf0 characters as the original's copy is. Returns 0x378 (the success
// code).
int RToolBaseLoadSoundSettings(RToolBase *tool, const struct KPConfig *config, const char *toolName);

// slots 28 and 29 (FUN_0013b20c, FUN_0013b22e): set the enabled flag (+0x74) to 1 or 0, then slot 31 is told the old
// value.
void RToolBaseSetEnabled(RToolBase *tool, bool on);
// slot 30 (FUN_0013b250): the enabled flag. Slot 27 (FUN_00015b68) reads maxMovement, slot 33 (FUN_00015b74) answers 1,
// slot 14 and 15 (FUN_00015b4e, FUN_00015b5a) read and set userData, slot 17 (FUN_0013b0e6) reads field6 and slot 47
// (FUN_0013b2e4) sets field4; slot 11 (FUN_00015b40) just calls slot 10 and slots 26, 31, 34, 36, 45 are empty in the
// base class.
static inline int16_t RToolBaseEnabled(const RToolBase *tool)
{
    return tool->enabled;
}
static inline int RToolBaseMaxMovement(const RToolBase *tool)
{
    return tool->maxMovement;
}
static inline int RToolBaseSlot33(void)
{
    return 1;
}
static inline int32_t RToolBaseUserData(const RToolBase *tool)
{
    return tool->userData;
}
static inline void RToolBaseSetUserData(RToolBase *tool, int32_t value)
{
    tool->userData = value;
}
static inline int RToolBaseField6(const RToolBase *tool)
{
    return tool->field6;
}
static inline void RToolBaseSetField4(RToolBase *tool, int16_t value)
{
    tool->field4 = value;
}

// FUN_0013b262: grows the dirty rectangle {left, top, right, bottom} (the original's +0xa0...+0xa6 of the page) to hold
// the tool's rectangle with a one pixel margin.
void RToolBaseGrowDirty(const RToolBase *tool, int16_t *dirty);

#endif
