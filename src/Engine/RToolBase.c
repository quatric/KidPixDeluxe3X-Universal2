#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "RToolBase.h"
#include "../Effects/KPConfig.h"

static void pointMoved(RToolBase *self, int32_t packedPoint, void *arg)
{
    self->ops->segment(self, (int16_t)packedPoint, (int16_t)(packedPoint >> 16), arg);
}

static void setSizeIndex(RToolBase *self, uint16_t index)
{
    if (index < 3) self->ops->setPenSize(self, (int16_t)index);
}

static void segment(RToolBase *self, int16_t dx, int16_t dy, void *arg)
{
    (void)self;
    (void)dx;
    (void)dy;
    (void)arg;
}
static void started(RToolBase *self)
{
    (void)self;
}
static void prepare(RToolBase *self)
{
    self->prepared = 1;
}
static void loadSettings(RToolBase *self, int32_t toolId)
{
    (void)self;
    (void)toolId;
}
static void noClip(RToolBase *self)
{
    (void)self;
}
static void *newSound(RToolBase *self, int16_t id)
{
    (void)self;
    (void)id;
    return NULL;
}
static bool soundPlaying(void *sound)
{
    (void)sound;
    return false;
}
static void soundDo(void *sound)
{
    (void)sound;
}
static int soundSwitch(RToolBase *self)
{
    (void)self;
    return 0;
}
static uint32_t now(void)
{
    return 0;
}
static void enabledChanged(RToolBase *self, int16_t old)
{
    (void)self;
    (void)old;
}

static void recenter(RToolBase *self, int32_t packedPoint)
{
    RToolBaseRecenter(self, packedPoint);
}
static void setPenSize(RToolBase *self, int16_t size)
{
    RToolBaseSetPenSize(self, size, self->displayScale);
}

const RToolBaseOps kRToolBaseOps = {pointMoved, setSizeIndex, segment,      recenter, started,       setPenSize,
                                    prepare,    loadSettings, soundPlaying, soundDo,  soundDo,       soundSwitch,
                                    now,        newSound,     noClip,       noClip,   enabledChanged};

void RToolBaseInit(RToolBase *tool)
{
    memset(tool, 0, sizeof *tool);
    tool->ops = &kRToolBaseOps;
    tool->sizeSmall = 5;
    tool->sizeMedium = 10;
    tool->sizeLarge = 20;
    tool->displayScale = 1;
}

bool RToolBaseBegin(RToolBase *tool, int32_t start, const float *settings)
{
    if (tool->active) return false;
    tool->active = 1;
    for (int i = 0; i < 5; i++)
        tool->params[i] = (int32_t)settings[i];
    tool->lastX = (int16_t)start;
    tool->lastY = (int16_t)(start >> 16);
    tool->ops->setSizeIndex(tool, (uint16_t)(int16_t)((int16_t)tool->params[0] - 1));
    tool->moveDx = tool->moveDy = tool->dirX = tool->dirY = 0;
    tool->ops->started(tool);
    return true;
}

// A 16 bit absolute value as the original computes it: ((d ^ mask) - mask) with mask = d >> 15, truncated to 16 bits.
static int16_t abs16(int16_t d)
{
    int16_t mask = (int16_t)(d >> 15);
    return (int16_t)((d ^ mask) - mask);
}

void RToolBaseStrokeLine(RToolBase *tool, const int16_t *from, const int16_t *to, void *arg, int16_t wrapClip)
{
    if (wrapClip) {
        tool->drawing = 1;
        tool->ops->clipSave(tool);
    }
    int16_t x = from[0], y = from[1];
    int16_t dx = (int16_t)(to[0] - x), dy = (int16_t)(to[1] - y);
    int16_t adx = abs16(dx), ady = abs16(dy);
    int16_t major2 = (int16_t)(adx * 2), minor2 = (int16_t)(ady * 2);
    int stepX = ((int16_t)(dx >> 15)) | 1, stepY = ((int16_t)(dy >> 15)) | 1;
    tool->ops->recenter(tool, (int32_t)((uint16_t)from[0] | ((uint32_t)(uint16_t)from[1] << 16)));
    int16_t accX = 0, accY = 0;
    if (minor2 < major2) {
        // x is the major axis; the error term is stepped before every test, as the original's loop does
        int16_t err = (int16_t)(-(major2 >> 1));
        int16_t end = to[0];
        for (;; x = (int16_t)(x + stepX)) {
            err = (int16_t)(minor2 + err);
            if (x == end) break;
            if (err >= 0) {
                err = (int16_t)(err + adx * -2);
                accY = (int16_t)(accY + stepY);
            }
            accX = (int16_t)(accX + stepX);
            if ((int)tool->spacing <= stepX * accX) {
                tool->ops->segment(tool, accX, accY, arg);
                accX = accY = 0;
                end = to[0];
            }
        }
    } else {
        int16_t err = (int16_t)(-(minor2 >> 1));
        int16_t end = to[1];
        for (;; y = (int16_t)(y + stepY)) {
            err = (int16_t)(major2 + err);
            if (y == end) break;
            if (err >= 0) {
                err = (int16_t)(err + ady * -2);
                accX = (int16_t)(accX + stepX);
            }
            accY = (int16_t)(accY + stepY);
            if ((int)tool->spacing <= stepY * accY) {
                tool->ops->segment(tool, accX, accY, arg);
                accX = accY = 0;
                end = to[1];
            }
        }
    }
    if (accX != 0 || accY != 0) tool->ops->segment(tool, accX, accY, arg);
    if (wrapClip) {
        tool->ops->clipRestore(tool);
        tool->drawing = 0;
    }
}

void RToolBaseRecenter(RToolBase *tool, int32_t packedPoint)
{
    int16_t cx = (int16_t)((tool->left + tool->right) / 2);
    int16_t cy = (int16_t)((tool->top + tool->bottom) / 2);
    int16_t px = (int16_t)packedPoint, py = (int16_t)(packedPoint >> 16);
    if (cx != px || cy != py) {
        int16_t ddy = (int16_t)(py - cy), ddx = (int16_t)(px - cx);
        tool->left = (int16_t)(ddx + tool->left);
        tool->right = (int16_t)(tool->right + ddx);
        tool->top = (int16_t)(tool->top + ddy);
        tool->bottom = (int16_t)(tool->bottom + ddy);
    }
}

void RToolBaseSetPenSize(RToolBase *tool, int16_t size, float scale)
{
    tool->penSize = size;
    tool->penScaled = (float)size * scale;
    tool->penCeil = (int16_t)(int)ceilf((float)size * scale);
}

void RToolBaseGrowDirty(const RToolBase *tool, int16_t *dirty)
{
    int16_t l = (int16_t)(tool->left - 1), t = (int16_t)(tool->top - 1);
    int16_t r = (int16_t)(tool->right + 1), b = (int16_t)(tool->bottom + 1);
    if (l < dirty[0]) dirty[0] = l;
    if (t < dirty[1]) dirty[1] = t;
    if (dirty[2] < r) dirty[2] = r;
    if (dirty[3] < b) dirty[3] = b;
}

// The keys of the original's two tables (0x355190, whose third entry is a null pointer, and 0x3551a0).
static const char *const kFlagKeys[] = {"continuous", "lingers"};
static const char *const kSoundKeys[14] = {
    "startSoundID",  "stopSoundID", "loopSoundID", "specialFxID", "directionNorth", "directionEast", "directionSouth",
    "directionWest", "fastSound",   "cruiseSound", "slowSound",   "bigSound",       "mediumSound",   "smallSound"};

int RToolBaseLoadSoundSettings(RToolBase *tool, const struct KPConfig *config, const char *toolName)
{
    char section[0xf0 + 4];
    strncpy(section, toolName, 0xf0);
    section[0xf0] = 0;
    strcat(section, "Snd");
    int16_t *flags[] = {&tool->continuous, &tool->lingers};
    for (int i = 0; i < 2; i++)
        if (KPConfigGetBool(config, section, kFlagKeys[i], 0)) *flags[i] = 1;
    for (int i = 0; i < 14; i++) {
        const char *v;
        if (!KPConfigGetString(config, section, kSoundKeys[i], &v)) continue;
        char *end;
        long n = strtol(v, &end, 10);
        if (end == v || n < -32768 || n > 32767) continue;
        if (n != 0) tool->soundId[i] = (int16_t)n;
    }
    for (int i = 0; i < 14; i++)
        if (tool->soundId[i] != 0) tool->sound[i] = tool->ops->newSound(tool, tool->soundId[i]);
    return 0x378;
}

void RToolBaseMoveTo(RToolBase *tool, int32_t packedPoint, void *arg)
{
    int16_t x = (int16_t)packedPoint, y = (int16_t)(packedPoint >> 16);
    if (tool->lastX != x || tool->lastY != y) {
        tool->ops->pointMoved(tool, packedPoint, arg);
        tool->lastY = y;
        tool->lastX = x;
    }
}

int RToolBaseLoadMaxMovement(RToolBase *tool, const struct KPConfig *config, const char *toolName)
{
    const char *v;
    if (KPConfigGetString(config, toolName, "maxMovement", &v)) {
        char *end;
        long n = strtol(v, &end, 10);
        if (end != v && n >= -32768 && n <= 32767) tool->maxMovement = (int16_t)n;
    }
    return 0x378;
}

bool RToolBaseSetRegion(RToolBase *tool, const QDRegion *src)
{
    if (!tool->region) tool->region = QDNewRgn();
    QDSetEmptyRgn(tool->region);
    bool failed = src == NULL;
    if (!failed) {
        QDCopyRgn(src, tool->region);
        QDRect b;
        QDGetRgnBounds(tool->region, &b);
        tool->bTop = b.top;
        tool->bLeft = b.left;
        tool->bBottom = b.bottom;
        tool->bRight = b.right;
    } else {
        QDDisposeRgn(tool->region);
        tool->region = NULL;
    }
    return failed;
}

QDRegion *RToolBaseCopyRegion(const RToolBase *tool)
{
    QDRegion *r = QDNewRgn();
    if (tool->region) QDCopyRgn(tool->region, r);
    return r;
}

int RToolBaseInitialize(RToolBase *tool, int32_t owner, const QDRegion *region)
{
    tool->sizeSmall = 5;
    tool->sizeMedium = 10;
    tool->sizeLarge = 20;
    tool->owner = owner != -1 ? owner : 0;
    int code = (RToolBaseSetRegion(tool, region) ? 1 : 0) + 0x378;
    if (!tool->work) tool->work = QDNewRgn();
    if (tool->prepared == 0) tool->ops->prepare(tool);
    if (tool->toolId != -1) tool->ops->loadSettings(tool, tool->toolId);
    return code;
}

int RToolBaseInitializeRect(RToolBase *tool, int32_t owner, const QDRect *rect)
{
    QDRegion *r = QDNewRgn();
    QDRectRgn(r, rect);
    int code = RToolBaseInitialize(tool, owner, r);
    QDDisposeRgn(r);
    return code;
}

static bool soundsOn(RToolBase *t)
{
    return t->ops->soundSwitch(t) == 1;
}
static bool playing(RToolBase *t, int i)
{
    return t->sound[i] && t->ops->soundPlaying(t->sound[i]);
}
static void stopIfPlaying(RToolBase *t, int i)
{
    if (playing(t, i)) t->ops->soundStop(t->sound[i]);
}
static void play(RToolBase *t, int i)
{
    t->ops->soundPlay(t->sound[i]);
}

// the function-local statics of FUN_0013bdc8 (set the first time it runs)
static bool clockStarted;
static uint32_t loopTick, moveTick;

void RToolBaseUpdateSounds(RToolBase *tool, int32_t packedPoint)
{
    int16_t x = (int16_t)packedPoint, y = (int16_t)(packedPoint >> 16);
    if (!clockStarted) {
        loopTick = moveTick = tool->ops->now();
        clockStarted = true;
    }
    enum { kStart = 0, kStop = 1, kLoop = 2, kNorth = 4, kEast = 5, kSouth = 6, kWest = 7 };
    stopIfPlaying(tool, kStop);
    if (tool->sound[kLoop]) {
        if (playing(tool, kStart)) return;
        if (tool->continuous) {
            if (!playing(tool, kLoop) && soundsOn(tool)) play(tool, kLoop);
        } else if (x == tool->lastX && y == tool->lastY) {
            if (playing(tool, kLoop) && !tool->soundStopped && tool->ops->now() > loopTick + 0x32) {
                tool->ops->soundStop(tool->sound[kLoop]);
                tool->soundStopped = 1;
            }
        } else {
            bool start;
            if (tool->soundStopped) {
                start = soundsOn(tool);
            } else if (playing(tool, kLoop) || !soundsOn(tool)) {
                loopTick = tool->ops->now();
                start = false;
            } else {
                start = true;
            }
            if (start) {
                play(tool, kLoop);
                tool->soundStopped = 0;
                loopTick = tool->ops->now();
            }
        }
    }
    tool->moveDx = (int)x - tool->lastX;
    tool->moveDy = (int)y - tool->lastY;
    moveTick = tool->ops->now();
    int ax = abs(tool->moveDx), ay = abs(tool->moveDy);
    if (ay < ax) {
        if (tool->sound[kEast] && tool->moveDx > 0 && tool->dirX != 5) {
            stopIfPlaying(tool, kWest);
            stopIfPlaying(tool, kNorth);
            stopIfPlaying(tool, kSouth);
            if (soundsOn(tool)) {
                play(tool, kEast);
                tool->dirX = 5;
            }
        }
        if (tool->sound[kWest] && tool->moveDx < 0 && tool->dirX != 7) {
            stopIfPlaying(tool, kEast);
            stopIfPlaying(tool, kNorth);
            stopIfPlaying(tool, kSouth);
            if (soundsOn(tool)) {
                play(tool, kWest);
                tool->dirX = 7;
            }
        }
    } else {
        if (tool->sound[kNorth] && tool->moveDy > 0 && tool->dirY != 4) {
            stopIfPlaying(tool, kEast);
            stopIfPlaying(tool, kWest);
            stopIfPlaying(tool, kSouth);
            if (soundsOn(tool)) {
                play(tool, kNorth);
                tool->dirY = 4;
            }
        }
        if (tool->sound[kSouth] && tool->moveDy < 0 && tool->dirY != 6) {
            stopIfPlaying(tool, kEast);
            stopIfPlaying(tool, kWest);
            stopIfPlaying(tool, kNorth);
            if (soundsOn(tool)) {
                play(tool, kSouth);
                tool->dirY = 6;
            }
        }
    }
    (void)moveTick;
}

void RToolBaseResetSoundClock(void)
{
    clockStarted = false;
}

void RToolBaseStartSound(RToolBase *tool)
{
    enum { kStart = 0, kStop = 1, kLoop = 2, kSpecial = 3 };
    int sw = tool->ops->soundSwitch(tool);
    if ((sw == -1 || sw == 1) && tool->sound[kStart]) {
        if (tool->sound[kLoop] && playing(tool, kLoop)) {
            tool->ops->soundStop(tool->sound[kLoop]);
            tool->soundStopped = 0;
        }
        if (playing(tool, kStop)) tool->ops->soundStop(tool->sound[kStart]);
        stopIfPlaying(tool, kSpecial);
        tool->ops->soundPlay(tool->sound[kStart]);
    }
}

void RToolBaseStopSounds(RToolBase *tool)
{
    enum { kStart = 0, kStop = 1, kLoop = 2, kSpecial = 3, kNorth = 4, kEast = 5, kSouth = 6, kWest = 7 };
    if (tool->lingers) return;
    stopIfPlaying(tool, kWest);
    stopIfPlaying(tool, kEast);
    stopIfPlaying(tool, kNorth);
    stopIfPlaying(tool, kSouth);
    stopIfPlaying(tool, kStart);
    if (tool->sound[kLoop] && (playing(tool, kLoop) || tool->soundStopped)) {
        tool->ops->soundStop(tool->sound[kLoop]);
        tool->soundStopped = 0;
    }
    if (tool->sound[kSpecial]) tool->ops->soundStop(tool->sound[kSpecial]);
    if (tool->sound[kStop] && tool->ops->soundSwitch(tool) == 1) tool->ops->soundPlay(tool->sound[kStop]);
}

void RToolBaseSetEnabled(RToolBase *tool, bool on)
{
    int16_t old = tool->enabled;
    tool->enabled = on ? 1 : 0;
    tool->ops->enabledChanged(tool, old);
}
