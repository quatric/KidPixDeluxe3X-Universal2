#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "../src/Engine/RToolBase.h"
#include "../src/Effects/KPConfig.h"
#include "../src/Engine/RToolNames.h"
static int fails;
static int lastEnabledOld = -1;
static void enabledSpy(RToolBase *self, int16_t old)
{
    (void)self;
    lastEnabledOld = old;
}
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)

typedef struct {
    int n, dx[64], dy[64], saves, restores, recenters, sizeCalls, started, lastIndex;
    int32_t lastCenter;
    int drawingDuring;
    RToolBase *tool;
} Log;
static Log L;
static void segment(RToolBase *t, int16_t dx, int16_t dy, void *arg)
{
    (void)t;
    (void)arg;
    L.dx[L.n] = dx;
    L.dy[L.n] = dy;
    L.n++;
}
static void recenter(RToolBase *t, int32_t p)
{
    (void)t;
    L.recenters++;
    L.lastCenter = p;
}
static void clipSave(RToolBase *t)
{
    L.saves++;
    L.drawingDuring = t->drawing;
}
static void clipRestore(RToolBase *t)
{
    (void)t;
    L.restores++;
}
static void started(RToolBase *t)
{
    (void)t;
    L.started++;
}
static void sizeIndex(RToolBase *t, uint16_t i)
{
    (void)t;
    L.sizeCalls++;
    L.lastIndex = i;
}

static RToolBaseOps ops;
static void fresh(RToolBase *t, int spacing)
{
    memset(&L, 0, sizeof L);
    RToolBaseInit(t);
    ops = kRToolBaseOps;
    ops.segment = segment;
    ops.recenter = recenter;
    ops.clipSave = clipSave;
    ops.clipRestore = clipRestore;
    t->ops = &ops;
    t->spacing = (uint16_t)spacing;
}
static void totals(int *sx, int *sy)
{
    *sx = *sy = 0;
    for (int i = 0; i < L.n; i++) {
        *sx += L.dx[i];
        *sy += L.dy[i];
    }
}

static int made[14], madeN;
static void *makeSound(RToolBase *t, int16_t id)
{
    (void)t;
    made[madeN++] = id;
    return (void *)(intptr_t)id;
}

static void soundTests(void)
{
    // the shape of the real file's [MadonaSnd] section (KPD3.cfg)
    KPConfig *cfg = KPConfigCreateWithText(
        "[MadonaSnd]\ncontinuous\t\t= on\nlingers\t\t\t= off\nstartSoundID\t= 0\nstopSoundID\t\t= 7375\nloopSoundID\t\t= 7374\n"
        "specialFxID\t\t= 0\ndirectionNorth\t= 0\nmediumSound = 9000\nsmallSound = 70000\n"
        "[FlagsSnd]\ncontinuous = Yes please\nlingers = TRUE\n[OffSnd]\ncontinuous = 1\nlingers = no\n[OddSnd]\ncontinuous = maybe\n");
    RToolBase t;
    RToolBaseInit(&t);
    ops = kRToolBaseOps;
    ops.newSound = makeSound;
    t.ops = &ops;
    madeN = 0;
    CHECK(RToolBaseLoadSoundSettings(&t, cfg, "Madona") == 0x378);
    CHECK(t.continuous == 1 && t.lingers == 0);
    CHECK(t.soundId[0] == 0 && t.soundId[1] == 7375 && t.soundId[2] == 7374);
    CHECK(t.soundId[12] == 9000 && t.soundId[13] == 0); // 70000 does not fit 16 bits: not stored
    CHECK(madeN == 3 && made[0] == 7375 && made[1] == 7374 && made[2] == 9000);
    CHECK(t.sound[1] == (void *)(intptr_t)7375 && t.sound[0] == NULL && t.sound[12] == (void *)(intptr_t)9000);
    // yes/no words: only the beginning counts, case does not
    RToolBaseInit(&t);
    t.ops = &ops;
    RToolBaseLoadSoundSettings(&t, cfg, "Flags");
    CHECK(t.continuous == 1 && t.lingers == 1);
    RToolBaseInit(&t);
    t.ops = &ops;
    RToolBaseLoadSoundSettings(&t, cfg, "Off");
    CHECK(t.continuous == 1 && t.lingers == 0);
    RToolBaseInit(&t);
    t.ops = &ops;
    RToolBaseLoadSoundSettings(&t, cfg, "Odd");
    CHECK(t.continuous == 0 && t.lingers == 0);
    // a tool with no section keeps what it had
    RToolBaseInit(&t);
    t.ops = &ops;
    t.continuous = 1;
    t.soundId[3] = 5;
    RToolBaseLoadSoundSettings(&t, cfg, "Nothing");
    CHECK(t.continuous == 1 && t.soundId[3] == 5);
    KPConfigFree(cfg);
}

// with KP3D_CFG set (the app's KPD3.cfg): every tool name's sound section loads
static void realFileTests(void)
{
    if (!getenv("KP3D_CFG")) return;
    KPConfig *cfg = KPConfigCreateWithFile(getenv("KP3D_CFG"));
    CHECK(cfg != NULL);
    if (!cfg) return;
    int with = 0, ids = 0, continuous = 0;
    for (unsigned i = 0; i < 141; i++) {
        const char *name = RToolName(i);
        if (!name || !*name) continue;
        char section[300];
        snprintf(section, sizeof section, "%sSnd", name);
        if (!KPConfigHasSection(cfg, section)) continue;
        RToolBase t;
        RToolBaseInit(&t);
        RToolBaseLoadSoundSettings(&t, cfg, name);
        with++;
        continuous += t.continuous;
        for (int k = 0; k < 14; k++)
            ids += t.soundId[k] != 0;
    }
    CHECK(with == 128 && continuous == 22 && ids == 234);
    KPConfigFree(cfg);
}

static void moveTests(void)
{
    RToolBase t;
    // slot 12: only a point that differs from the last one becomes a segment, and is remembered
    fresh(&t, 1);
    float settings[5] = {1, 0, 0, 0, 0};
    RToolBaseBegin(&t, (int32_t)((uint16_t)10 | ((uint32_t)20 << 16)), settings);
    CHECK(t.lastX == 10 && t.lastY == 20);
    RToolBaseMoveTo(&t, (int32_t)((uint16_t)10 | ((uint32_t)20 << 16)), 0);
    CHECK(L.n == 0);
    RToolBaseMoveTo(&t, (int32_t)((uint16_t)11 | ((uint32_t)20 << 16)), 0);
    CHECK(L.n == 1 && L.dx[0] == 11 && L.dy[0] == 20 && t.lastX == 11 && t.lastY == 20);
    RToolBaseMoveTo(&t, (int32_t)((uint16_t)11 | ((uint32_t)21 << 16)), 0);
    CHECK(L.n == 2 && t.lastY == 21);
    // slot 1: maxMovement
    KPConfig *cfg = KPConfigCreateWithText(
        "[Fast]\nmaxMovement = 300\n[Huge]\nmaxMovement = 99999\n[Neg]\nmaxMovement = -5\n[Word]\nmaxMovement = lots\n");
    RToolBaseInit(&t);
    CHECK(RToolBaseLoadMaxMovement(&t, cfg, "Fast") == 0x378 && t.maxMovement == 300);
    RToolBaseLoadMaxMovement(&t, cfg, "Huge");
    CHECK(t.maxMovement == 300);
    RToolBaseLoadMaxMovement(&t, cfg, "Neg");
    CHECK(t.maxMovement == -5);
    RToolBaseLoadMaxMovement(&t, cfg, "Word");
    CHECK(t.maxMovement == -5);
    RToolBaseInit(&t);
    RToolBaseLoadMaxMovement(&t, cfg, "Absent");
    CHECK(t.maxMovement == 0);
    KPConfigFree(cfg);
}

static int prepared, settingsFor = -2;
static void prep(RToolBase *t)
{
    prepared++;
    t->prepared = 1;
}
static void load(RToolBase *t, int32_t id)
{
    (void)t;
    settingsFor = id;
}

static void regionTests(void)
{
    RToolBase t;
    QDRect r = {10, 20, 30, 50}; // top, left, bottom, right
    QDRegion *src = QDNewRgn();
    QDRectRgn(src, &r);
    // FUN_0013ba52: the region is a copy, its bounds are kept as top, left, bottom, right
    RToolBaseInit(&t);
    CHECK(!RToolBaseSetRegion(&t, src) && t.region && t.region != src);
    CHECK(t.bTop == 10 && t.bLeft == 20 && t.bBottom == 30 && t.bRight == 50);
    QDOffsetRgn(src, 100, 100); // the source moves; the tool's copy does not
    CHECK(t.bLeft == 20 && QDPtInRgn((QDPoint){15, 25}, t.region));
    // a second call replaces it
    QDRect r2 = {0, 0, 4, 4};
    QDRegion *src2 = QDNewRgn();
    QDRectRgn(src2, &r2);
    CHECK(!RToolBaseSetRegion(&t, src2) && t.bBottom == 4 && !QDPtInRgn((QDPoint){15, 25}, t.region));
    // no source region: it fails and the tool has none
    CHECK(RToolBaseSetRegion(&t, NULL) && t.region == NULL);
    // slot 7: a copy, empty when the tool has none
    QDRegion *c = RToolBaseCopyRegion(&t);
    CHECK(QDEmptyRgn(c));
    QDDisposeRgn(c);
    RToolBaseSetRegion(&t, src2);
    c = RToolBaseCopyRegion(&t);
    CHECK(QDEqualRgn(c, src2) && c != t.region);
    QDDisposeRgn(c);
    // slot 5
    RToolBaseInit(&t);
    ops = kRToolBaseOps;
    ops.prepare = prep;
    ops.loadSettings = load;
    t.ops = &ops;
    t.toolId = 12;
    prepared = 0;
    settingsFor = -2;
    CHECK(RToolBaseInitialize(&t, -1, src2) == 0x378);
    CHECK(t.owner == 0 && t.region && t.work && prepared == 1 && settingsFor == 12);
    CHECK(RToolBaseInitialize(&t, 5, src2) == 0x378 && t.owner == 5 && prepared == 1); // already prepared
    CHECK(RToolBaseInitialize(&t, 5, NULL) == 0x379 && t.region == NULL);
    // an id of -1 loads no settings
    RToolBaseInit(&t);
    t.ops = &ops;
    t.toolId = -1;
    settingsFor = -2;
    RToolBaseInitialize(&t, 0, src2);
    CHECK(settingsFor == -2);
    // slot 6: from a rectangle
    RToolBaseInit(&t);
    t.ops = &ops;
    t.toolId = 3;
    QDRect r3 = {1, 2, 11, 22};
    CHECK(RToolBaseInitializeRect(&t, 9, &r3) == 0x378);
    CHECK(t.owner == 9 && t.bTop == 1 && t.bLeft == 2 && t.bBottom == 11 && t.bRight == 22 && settingsFor == 3);
    QDDisposeRgn(src);
    QDDisposeRgn(src2);
}

typedef struct {
    int playing, plays, stops;
} Snd;
static Snd snd[14];
static int enabled;
static uint32_t clockNow;
static bool sPlaying(void *s)
{
    return ((Snd *)s)->playing;
}
static void sPlay(void *s)
{
    ((Snd *)s)->playing = 1;
    ((Snd *)s)->plays++;
}
static void sStop(void *s)
{
    ((Snd *)s)->playing = 0;
    ((Snd *)s)->stops++;
}
static int sEnabled(RToolBase *t)
{
    (void)t;
    return enabled;
}
static uint32_t sNow(void)
{
    return clockNow;
}
static int32_t pt(int x, int y)
{
    return (int32_t)((uint16_t)(int16_t)x | ((uint32_t)(uint16_t)(int16_t)y << 16));
}

static void soundDriverTests(void)
{
    RToolBase t;
    enum { kStart, kStop, kLoop, kSpecial, kN, kE, kS, kW };
    memset(snd, 0, sizeof snd);
    RToolBaseInit(&t);
    ops = kRToolBaseOps;
    ops.soundPlaying = sPlaying;
    ops.soundPlay = sPlay;
    ops.soundStop = sStop;
    ops.soundSwitch = sEnabled;
    ops.now = sNow;
    t.ops = &ops;
    for (int i = 0; i < 8; i++)
        t.sound[i] = &snd[i];
    enabled = 1;
    clockNow = 1000;
    RToolBaseResetSoundClock();

    // not continuous: the loop starts when the point moves, once
    t.lastX = 0;
    t.lastY = 0;
    RToolBaseUpdateSounds(&t, pt(5, 0));
    CHECK(snd[kLoop].plays == 1 && snd[kLoop].playing && t.soundStopped == 0);
    CHECK(t.moveDx == 5 && t.moveDy == 0);
    RToolBaseUpdateSounds(&t, pt(9, 0));
    CHECK(snd[kLoop].plays == 1); // already playing: not started again
    // east: dx > 0 and the larger step plays the east sound once, and notes it
    CHECK(snd[kE].plays == 1 && t.dirX == 5);
    // standing still for 50 ticks or less does not stop the loop; more does
    t.lastX = 9;
    t.lastY = 0;
    clockNow = 1040;
    RToolBaseUpdateSounds(&t, pt(9, 0));
    CHECK(snd[kLoop].playing && !t.soundStopped);
    clockNow = 1100;
    RToolBaseUpdateSounds(&t, pt(9, 0));
    CHECK(!snd[kLoop].playing && t.soundStopped == 1 && snd[kLoop].stops == 1);
    RToolBaseUpdateSounds(&t, pt(9, 0));
    CHECK(snd[kLoop].stops == 1); // stopped already
    // moving again starts it again and clears the flag
    RToolBaseUpdateSounds(&t, pt(12, 0));
    CHECK(snd[kLoop].plays == 2 && snd[kLoop].playing && t.soundStopped == 0);
    // west replaces east
    t.lastX = 12;
    RToolBaseUpdateSounds(&t, pt(2, 5));
    CHECK(snd[kW].plays == 1 && t.dirX == 7 && snd[kE].stops == 1 && !snd[kE].playing);
    // vertical: the larger step is dy
    t.lastX = 2;
    t.lastY = 5;
    RToolBaseUpdateSounds(&t, pt(3, 30));
    CHECK(snd[kN].plays == 1 && t.dirY == 4 && snd[kW].stops == 1);
    t.lastX = 3;
    t.lastY = 30;
    RToolBaseUpdateSounds(&t, pt(3, 20));
    CHECK(snd[kS].plays == 1 && t.dirY == 6 && snd[kN].stops == 1);
    RToolBaseUpdateSounds(&t, pt(3, 10));
    CHECK(snd[kS].plays == 1); // the same direction is not started again
    // a stop sound that is playing is stopped
    snd[kStop].playing = 1;
    RToolBaseUpdateSounds(&t, pt(3, 10));
    CHECK(!snd[kStop].playing && snd[kStop].stops == 1);

    // a start sound still playing ends the call before the step is worked out
    snd[kStart].playing = 1;
    t.moveDx = 77;
    RToolBaseUpdateSounds(&t, pt(100, 100));
    CHECK(t.moveDx == 77);
    snd[kStart].playing = 0;

    // continuous: the loop plays whether or not the point moves
    memset(snd, 0, sizeof snd);
    RToolBaseInit(&t);
    t.ops = &ops;
    for (int i = 0; i < 8; i++)
        t.sound[i] = &snd[i];
    t.continuous = 1;
    RToolBaseUpdateSounds(&t, pt(0, 0));
    CHECK(snd[kLoop].plays == 1);
    RToolBaseUpdateSounds(&t, pt(0, 0));
    CHECK(snd[kLoop].plays == 1);
    clockNow += 1000;
    RToolBaseUpdateSounds(&t, pt(0, 0));
    CHECK(snd[kLoop].playing && snd[kLoop].stops == 0); // never stopped for stillness

    // sounds switched off: nothing plays and no direction is noted
    memset(snd, 0, sizeof snd);
    RToolBaseInit(&t);
    t.ops = &ops;
    for (int i = 0; i < 8; i++)
        t.sound[i] = &snd[i];
    enabled = 0;
    RToolBaseUpdateSounds(&t, pt(20, 0));
    CHECK(snd[kLoop].plays == 0 && snd[kE].plays == 0 && t.dirX == 0 && t.moveDx == 20);
    enabled = 1;

    // no loop sound: only the step and the direction sounds
    memset(snd, 0, sizeof snd);
    RToolBaseInit(&t);
    t.ops = &ops;
    for (int i = 0; i < 8; i++)
        t.sound[i] = &snd[i];
    t.sound[kLoop] = NULL;
    RToolBaseUpdateSounds(&t, pt(0, -15));
    CHECK(t.moveDy == -15 && snd[kS].plays == 1 && t.dirY == 6);
}

static void startStopTests(void)
{
    RToolBase t;
    enum { kStart, kStop, kLoop, kSpecial };
    memset(snd, 0, sizeof snd);
    RToolBaseInit(&t);
    ops = kRToolBaseOps;
    ops.soundPlaying = sPlaying;
    ops.soundPlay = sPlay;
    ops.soundStop = sStop;
    ops.soundSwitch = sEnabled;
    ops.now = sNow;
    t.ops = &ops;
    for (int i = 0; i < 8; i++)
        t.sound[i] = &snd[i];
    enabled = 1;
    // slot 22: the loop and special sounds are quietened and the start sound plays
    snd[kLoop].playing = 1;
    snd[kSpecial].playing = 1;
    t.soundStopped = 1;
    RToolBaseStartSound(&t);
    CHECK(!snd[kLoop].playing && t.soundStopped == 0 && !snd[kSpecial].playing && snd[kStart].plays == 1 &&
          snd[kStart].playing);
    // a playing stop sound stops the start sound (which then plays again straight away)
    snd[kStop].playing = 1;
    RToolBaseStartSound(&t);
    CHECK(snd[kStart].stops == 1 && snd[kStart].plays == 2);
    // sounds off: nothing; no switch at all counts as on
    snd[kStart].plays = 0;
    enabled = 0;
    RToolBaseStartSound(&t);
    CHECK(snd[kStart].plays == 0);
    enabled = -1;
    RToolBaseStartSound(&t);
    CHECK(snd[kStart].plays == 1);
    // no start sound: nothing
    t.sound[kStart] = NULL;
    enabled = 1;
    snd[kLoop].playing = 1;
    RToolBaseStartSound(&t);
    CHECK(snd[kLoop].playing);

    // slot 23: everything stops, the stop sound plays
    memset(snd, 0, sizeof snd);
    RToolBaseInit(&t);
    t.ops = &ops;
    for (int i = 0; i < 8; i++)
        t.sound[i] = &snd[i];
    for (int i = 0; i < 8; i++)
        if (i != kStop) snd[i].playing = 1;
    RToolBaseStopSounds(&t);
    for (int i = 0; i < 8; i++)
        if (i != kStop) CHECK(!snd[i].playing);
    CHECK(snd[kStop].plays == 1);
    // the special sound is stopped even when it is not playing; others only when playing
    CHECK(snd[kSpecial].stops == 1 && snd[kStart].stops == 1);
    memset(snd, 0, sizeof snd);
    RToolBaseStopSounds(&t);
    CHECK(snd[kSpecial].stops == 1 && snd[kStart].stops == 0 && snd[kLoop].stops == 0);
    // a loop stopped for stillness: the flag is cleared and it is stopped again
    memset(snd, 0, sizeof snd);
    t.soundStopped = 1;
    RToolBaseStopSounds(&t);
    CHECK(t.soundStopped == 0 && snd[kLoop].stops == 1);
    // sounds off: no stop sound; lingering tool: nothing at all
    memset(snd, 0, sizeof snd);
    enabled = 0;
    RToolBaseStopSounds(&t);
    CHECK(snd[kStop].plays == 0);
    enabled = 1;
    t.lingers = 1;
    snd[kLoop].playing = 1;
    RToolBaseStopSounds(&t);
    CHECK(snd[kLoop].playing && snd[kStop].plays == 0);
}

int main(void)
{
    RToolBase t;
    int sx, sy;
    // slot 0: the three sizes
    RToolBaseInit(&t);
    CHECK(t.sizeSmall == 5 && t.sizeMedium == 10 && t.sizeLarge == 20 && t.ops == &kRToolBaseOps);

    // slot 20: a horizontal stroke with spacing 3 gives steps of 3 and the rest
    fresh(&t, 3);
    int16_t a[2] = {0, 0}, b[2] = {10, 0};
    RToolBaseStrokeLine(&t, a, b, 0, 0);
    totals(&sx, &sy);
    CHECK(L.n == 4 && L.dx[0] == 3 && L.dx[1] == 3 && L.dx[2] == 3 && L.dx[3] == 1);
    CHECK(sx == 10 && sy == 0);
    CHECK(L.recenters == 1 && L.lastCenter == 0);
    // the start is handed over packed, x low and y high
    fresh(&t, 5);
    int16_t c[2] = {7, -2}, d[2] = {7, -2};
    RToolBaseStrokeLine(&t, c, d, 0, 0);
    CHECK(L.n == 0 && L.lastCenter == (int32_t)((uint16_t)7 | ((uint32_t)(uint16_t)-2 << 16)));
    // a diagonal with x as the major axis arrives in full
    fresh(&t, 1);
    int16_t e[2] = {0, 0}, f[2] = {6, 3};
    RToolBaseStrokeLine(&t, e, f, 0, 0);
    totals(&sx, &sy);
    CHECK(sx == 6 && sy == 3 && L.n == 6);
    for (int i = 0; i < L.n; i++)
        CHECK(L.dx[i] == 1 && (L.dy[i] == 0 || L.dy[i] == 1));
    // backwards
    fresh(&t, 4);
    int16_t g[2] = {10, 5}, h[2] = {0, 2};
    RToolBaseStrokeLine(&t, g, h, 0, 0);
    totals(&sx, &sy);
    CHECK(sx == -10 && sy == -3 && L.dx[0] == -4);
    // y major
    fresh(&t, 1);
    int16_t i0[2] = {0, 0}, i1[2] = {2, 9};
    RToolBaseStrokeLine(&t, i0, i1, 0, 0);
    totals(&sx, &sy);
    CHECK(sx == 2 && sy == 9 && L.n == 9);
    // a stroke of no length makes no segment
    fresh(&t, 1);
    int16_t z[2] = {4, 4};
    RToolBaseStrokeLine(&t, z, z, 0, 0);
    CHECK(L.n == 0);
    // wrapping in the clip swap
    fresh(&t, 2);
    RToolBaseStrokeLine(&t, a, b, 0, 1);
    CHECK(L.saves == 1 && L.restores == 1 && L.drawingDuring == 1 && t.drawing == 0);
    fresh(&t, 2);
    RToolBaseStrokeLine(&t, a, b, 0, 0);
    CHECK(L.saves == 0 && L.restores == 0);

    // slot 8: a stroke start, once
    fresh(&t, 1);
    ops.setSizeIndex = sizeIndex;
    ops.started = started;
    float settings[5] = {3.9f, 11, 12, 13, 14};
    CHECK(RToolBaseBegin(&t, 77, settings));
    CHECK(t.active == 1 && t.lastX == 77 && t.lastY == 0 && t.params[0] == 3 && t.params[4] == 14);
    CHECK(L.sizeCalls == 1 && L.lastIndex == 2 && L.started == 1);
    CHECK(!RToolBaseBegin(&t, 1, settings) && L.started == 1 && t.lastX == 77);

    // slot 13: an index below 3 sets the pen size, others are ignored
    RToolBaseInit(&t);
    t.ops->setSizeIndex(&t, 2);
    CHECK(t.penSize == 2);
    t.ops->setSizeIndex(&t, 5);
    CHECK(t.penSize == 2);

    // slot 9: a point becomes a segment (x, y)
    fresh(&t, 1);
    t.ops->pointMoved(&t, (int32_t)((uint16_t)(int16_t)-5 | ((uint32_t)9 << 16)), 0);
    CHECK(L.n == 1 && L.dx[0] == -5 && L.dy[0] == 9);

    // slot 21: the centre moves to the point
    RToolBaseInit(&t);
    t.left = 10;
    t.top = 20;
    t.right = 30;
    t.bottom = 50; // centre (20, 35)
    RToolBaseRecenter(&t, (int32_t)((uint16_t)100 | ((uint32_t)200 << 16)));
    CHECK(t.left == 90 && t.right == 110 && t.top == 185 && t.bottom == 215);

    // slot 37: scaled pen size and its ceiling
    RToolBaseSetPenSize(&t, 7, 1.5f);
    CHECK(t.penSize == 7 && t.penScaled == 10.5f && t.penCeil == 11);

    // FUN_0013b262: the dirty rectangle grows by the tool's rectangle and a pixel
    RToolBaseInit(&t);
    t.left = 10;
    t.top = 20;
    t.right = 30;
    t.bottom = 40;
    int16_t dirty[4] = {50, 50, 0, 0};
    RToolBaseGrowDirty(&t, dirty);
    CHECK(dirty[0] == 9 && dirty[1] == 19 && dirty[2] == 31 && dirty[3] == 41);
    int16_t wide[4] = {0, 0, 100, 100};
    RToolBaseGrowDirty(&t, wide);
    CHECK(wide[0] == 0 && wide[1] == 0 && wide[2] == 100 && wide[3] == 100);

    // slots 28 to 30, 14, 15, 17, 27, 33, 47: the small accessors
    RToolBaseInit(&t);
    static RToolBaseOps spyOps;
    spyOps = kRToolBaseOps;
    spyOps.enabledChanged = enabledSpy;
    t.ops = &spyOps;
    CHECK(RToolBaseEnabled(&t) == 0);
    RToolBaseSetEnabled(&t, true);
    CHECK(RToolBaseEnabled(&t) == 1 && lastEnabledOld == 0);
    RToolBaseSetEnabled(&t, false);
    CHECK(RToolBaseEnabled(&t) == 0);
    RToolBaseSetUserData(&t, 0x12345678);
    CHECK(RToolBaseUserData(&t) == 0x12345678);
    t.field6 = -3;
    t.maxMovement = 40;
    RToolBaseSetField4(&t, 9);
    CHECK(RToolBaseField6(&t) == -3 && t.field4 == 9 && RToolBaseMaxMovement(&t) == 40 && RToolBaseSlot33() == 1);

    soundTests();
    soundDriverTests();
    startStopTests();
    regionTests();
    moveTests();
    realFileTests();

    printf(fails ? "%d failures\n" : "all passed\n", fails);
    return fails != 0;
}
