#include <stdio.h>
#include "../src/Engine/RToolMgr.h"
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)

static int clicks, unclicks, released, refreshes, invalidates;
static void click(RTool *t, const void *m)
{
    (void)t;
    (void)m;
    clicks++;
}
static void unclick(RTool *t, const void *m)
{
    (void)t;
    (void)m;
    unclicks++;
}
static const int32_t bounds[4] = {1, 2, 3, 4};
static const int32_t *rect(RTool *t)
{
    (void)t;
    return bounds;
}
static void invalidate(RToolMgr *m, int32_t k, const int32_t *r, int32_t e, int32_t f)
{
    (void)m;
    (void)k;
    (void)e;
    (void)f;
    invalidates += r == bounds;
}
static void refresh(RToolMgr *m, int32_t k, const int32_t *r)
{
    (void)m;
    (void)k;
    (void)r;
    refreshes++;
}
static void releaseTool(RToolMgr *m)
{
    m->tool = 0;
    released++;
}

static RMessage msg(uint32_t code, const void *data)
{
    RMessage r = {0};
    r.code = code;
    r.data = data;
    return r;
}


// mouse handlers (slots 4, 5, 7, 9)
static int begins, ends, sounds, stops, cancels, moves, updates, commits, captured, releasedCaptures, afterEnds,
    notifies, redraws, lastNotify;
static bool wants(RTool *t)
{
    (void)t;
    return true;
}
static int prepares;
static void prepare(RTool *t)
{
    (void)t;
    prepares++;
}
static void begin(RTool *t, int32_t p, void *port, const int32_t s5[5])
{
    (void)t;
    (void)p;
    (void)port;
    begins += s5[0] == 7;
}
static void startSound(RTool *t, int32_t p)
{
    (void)t;
    (void)p;
    sounds++;
}
static bool endTool(RTool *t, int32_t p, void *port)
{
    (void)t;
    (void)p;
    (void)port;
    ends++;
    return ends > 1;
}
static void stopSound(RTool *t, int32_t p)
{
    (void)t;
    (void)p;
    stops++;
}
static void afterEnd(RTool *t)
{
    (void)t;
    afterEnds++;
}
static void updateSound(RTool *t, int32_t p)
{
    (void)t;
    (void)p;
    updates++;
}
static void moved(RTool *t, int32_t p, void *port)
{
    (void)t;
    (void)p;
    (void)port;
    moves++;
}
static void cancel(RTool *t, int32_t p, void *port)
{
    (void)t;
    (void)p;
    (void)port;
    cancels++;
}
static int32_t take(RToolMgr *m)
{
    (void)m;
    captured++;
    return 99;
}
static void releaseCap(RToolMgr *m, int32_t c)
{
    (void)m;
    releasedCaptures += c == 99;
}
static void commit(RToolMgr *m)
{
    (void)m;
    commits++;
}
static void notify(RToolMgr *m, int32_t code)
{
    (void)m;
    notifies++;
    lastNotify = code;
}
static void redraw(RToolMgr *m)
{
    (void)m;
    redraws++;
}
static int32_t pt(int x, int y)
{
    return (int32_t)((uint16_t)x | ((uint32_t)y << 16));
}

static void mouseTests(void)
{
    RToolMgr m = {invalidate, refresh, releaseTool, 0};
    RTool tool = {click,      unclick, rect,      0,        wants,       prepare, begin,
                  startSound, endTool, stopSound, afterEnd, updateSound, moved,   cancel};
    m.tool = &tool;
    m.settings[0] = 7;
    m.takeCapture = take;
    m.releaseCapture = releaseCap;
    m.commit = commit;
    m.notify = notify;
    m.refreshRect = redraw;
    RToolMgr_SetArea(&m, 10, 20, 110, 220);
    // not active: nothing
    CHECK(RToolMgr_MouseDown(&m, pt(50, 50), 0) == 0 && begins == 0);
    CHECK(RToolMgr_KeyDown(&m, pt(0, 0), 'a') == 1);
    m.active = 1;
    // a press outside the area refreshes and starts nothing, but still takes the capture
    int r0 = refreshes;
    CHECK(RToolMgr_MouseDown(&m, pt(5, 50), 0) == 1 && begins == 0 && refreshes == r0 + 1 &&
          !RToolMgr_StrokeInProgress(&m));
    // inside: the stroke starts, with the settings, the sound and the flag
    CHECK(RToolMgr_MouseDown(&m, pt(50, 50), 1) == 1);
    CHECK(begins == 1 && sounds == 1 && prepares == 1 && RToolMgr_StrokeInProgress(&m) && (m.flags & 1) &&
          m.capture == 99);
    // the right and bottom edges are outside
    CHECK(m.area[2] == 110);
    // dragging updates the sound and moves the tool
    RToolMgr_MouseDragged(&m, pt(60, 60));
    CHECK(updates == 1 && moves == 1);
    // the first release does not end the stroke (the tool says no), the second does
    CHECK(RToolMgr_MouseUp(&m, pt(60, 60)) == 1 && stops == 0 && RToolMgr_StrokeInProgress(&m) && afterEnds == 1 &&
          lastNotify == 0x15ce);
    CHECK(RToolMgr_MouseUp(&m, pt(60, 60)) == 1 && stops == 1 && commits == 1 && !RToolMgr_StrokeInProgress(&m) &&
          releasedCaptures >= 1 && m.capture == 0);
    CHECK(RToolMgr_MouseUp(&m, pt(60, 60)) == 0); // no stroke any more
    // Escape cancels a stroke; other keys give 0
    RToolMgr_MouseDown(&m, pt(50, 50), 0);
    CHECK(RToolMgr_KeyDown(&m, pt(50, 50), 'x') == 0 && cancels == 0);
    CHECK(RToolMgr_KeyDown(&m, pt(50, 50), 0x1b) == 1 && cancels == 1 && !RToolMgr_StrokeInProgress(&m));
    m.tool = 0;
    CHECK(RToolMgr_KeyDown(&m, pt(0, 0), 0x1b) == 0 && RToolMgr_MouseDown(&m, pt(50, 50), 0) == 0);
}

int main(void)
{
    int16_t pageFlag = 0;
    RToolMgr m = {invalidate, refresh, releaseTool, 0, {0}, 0, 0, &pageFlag, 0};
    RTool tool = {click, unclick, rect, 0};
    // born: the old tool is released and the new one is current
    RMessage born = msg(kMsgBorn, &tool);
    RToolMgr_HandleMessage(&m, &born);
    CHECK(m.tool == &tool && released == 1);
    // clicks reach the tool; without a tool they are ignored
    RMessage c = msg(kMsgToolClick, 0), u = msg(kMsgToolUnclick, 0);
    RToolMgr_HandleMessage(&m, &c);
    RToolMgr_HandleMessage(&m, &u);
    CHECK(clicks == 1 && unclicks == 1);
    RMessage first = msg(kMsgToolFirst, 0);
    RToolMgr_HandleMessage(&m, &first);
    CHECK(invalidates == 1 && refreshes == 1);
    // chng copies five settings
    int32_t s[5] = {10, 20, 30, 40, 50};
    RMessage chng = msg(kMsgChange, s);
    RToolMgr_HandleMessage(&m, &chng);
    CHECK(m.settings[0] == 10 && m.settings[4] == 50);
    // acct activates once and raises the page flag; dact refreshes only when something was drawn
    RMessage acct = msg(kMsgAccount, 0), dact = msg(kMsgDeactivate, 0);
    RToolMgr_HandleMessage(&m, &acct);
    CHECK(m.active == 1 && pageFlag == 1);
    RToolMgr_HandleMessage(&m, &dact);
    CHECK(m.active == 0 && pageFlag == 0 && refreshes == 1);
    RToolMgr_HandleMessage(&m, &acct);
    m.hasStroke = 1;
    RToolMgr_HandleMessage(&m, &dact);
    CHECK(refreshes == 2 && m.active == 0);
    RToolMgr_HandleMessage(&m, &dact); // already inactive: nothing happens
    CHECK(refreshes == 2);
    // kild releases the tool; unknown codes do nothing
    RMessage kild = msg(kMsgKild, 0), junk = msg('zzzz', 0);
    RToolMgr_HandleMessage(&m, &kild);
    RToolMgr_HandleMessage(&m, &junk);
    CHECK(m.tool == 0 && released == 2);
    RToolMgr_HandleMessage(&m, &c);
    CHECK(clicks == 1);
    mouseTests();
    printf(fails ? "%d failures\n" : "all passed\n", fails);
    return fails != 0;
}
