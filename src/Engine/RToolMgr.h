// Reconstruction of the engine's tool manager message handler (FUN_0013e5d8, vtable of RToolMgr).
// The engine is message driven: the page hands the manager a message whose code is a four-character
// constant at +8 and whose data pointer is at +0x1c. Fields are named after what the handler does with
// them; offsets in the original i386 layout are noted.
#ifndef RTOOLMGR_H
#define RTOOLMGR_H
#include <stdint.h>
#include <stdbool.h>

enum {
    kMsgChange = 'chng',  // 5 words copied into the manager's settings (+0x24...+0x34)
    kMsgBorn = 'born',    // a tool was created: kill the old one, make this one current (+0x20)
    kMsgKild = 'kild',    // the current tool went away
    kMsgAccount = 'acct', // activate (also codes 0x535)
    kMsgActivate = 0x535,
    kMsgDeactivate = 'dact', // deactivate (also code 0x10a)
    kMsgDeactivate2 = 0x10a,
    kMsgToolClick = 'tclk',   // forward to the current tool's click handler (vtable +0x70)
    kMsgToolUnclick = 'tulk', // forward to the current tool's release handler (vtable +0x74)
    kMsgToolFirst = 'tfst',   // first click: refresh the display from the tool's rect (vtable +0x38) twice
};

typedef struct RTool RTool;
struct RTool {
    void (*click)(RTool *self, const void *message);   // vtable +0x70
    void (*unclick)(RTool *self, const void *message); // vtable +0x74
    const int32_t *(*rect)(RTool *self);               // vtable +0x38: the tool's current bounds (4 words)
    void *userData;
    // The calls the mouse handlers make on the tool, vtable offsets in the original (all optional, a missing one does
    // nothing):
    bool (*wantsStroke)(RTool *self); // +0x84 (slot 33): the base class answers 1
    void (*prepare)(RTool *self);     // +0x68 (slot 26): empty in the base class
    void (*begin)(RTool *self, int32_t point, void *port, const int32_t settings[5]); // +0x20 (slot 8): starts a stroke
    void (*startSound)(RTool *self, int32_t point);                                   // +0x58 (slot 22)
    bool (*end)(RTool *self, int32_t point, void *port);    // +0x28 (slot 10): nonzero when the stroke is over
    void (*stopSound)(RTool *self, int32_t point);          // +0x5c (slot 23)
    void (*afterEnd)(RTool *self);                          // +0x88 (slot 34)
    void (*updateSound)(RTool *self, int32_t point);        // +0x60 (slot 24)
    void (*moved)(RTool *self, int32_t point, void *port);  // +0x30 (slot 12)
    void (*cancel)(RTool *self, int32_t point, void *port); // +0x2c (slot 11)
    bool (*lingering)(RTool *self); // a timer tool whose work goes on after the release (the particle emitter, the
                                    // touchless brushes): idle keeps coming while this says yes
    void (*idle)(RTool *self);      // a tool that works on the page's timer, not on mouse moves (spiral, particles)
};

typedef struct {
    uint32_t reserved0, reserved1;
    uint32_t code; // +8
    uint32_t reserved3, reserved4, reserved5, reserved6;
    const void *data; // +0x1c
} RMessage;

typedef struct RToolMgr RToolMgr;
struct RToolMgr {
    // virtual calls the handler makes on itself and on the page (vtable +0x10, +0x14)
    void (*invalidate)(RToolMgr *self, int32_t kind, const int32_t *rect, int32_t extra, int32_t flag);
    void (*refresh)(RToolMgr *self, int32_t kind, const int32_t *rect);
    void (*releaseTool)(RToolMgr *self); // FUN_0013dfdc: drop the current tool
    RTool *tool;                         // +0x20
    int32_t settings[5];                 // +0x24...+0x34
    int16_t hasStroke;                   // +0x1c (index 7): something has been drawn since activation
    int16_t active;                      // +0x5c (index 0x17)
    int16_t *pageActive;                 // the page's own "tool active" flag (FUN_0000fb2c), may be NULL
    void *userData;
    // the mouse handlers' state (slots 4 to 9)
    int16_t area[4]; // +0x50, +0x52, +0x54, +0x56: left, top, right, bottom of the drawing area a press must land in
    void *port;      // +0x4c (index 0x13): what the tool draws into
    uint32_t flags;  // +0x34 (index 0xd): bit 0 is the modifier flag of the press
    int32_t capture; // +0x58 (index 0x16): the mouse capture taken at a press, 0 when none
    // the page and application calls the handlers make
    int32_t (*takeCapture)(RToolMgr *self); // FUN_0000ddcc's object, vtable +0x30: starts tracking the mouse
    void (*releaseCapture)(RToolMgr *self, int32_t capture); // vtable +0xac
    void (*commit)(RToolMgr *self); // the page's vtable +0x34 (FUN_00226f5d before it): ends the undo record
    void (*notify)(RToolMgr *self,
                   int32_t code);        // posts an event to the application (0x37 stroke over, 0x15ce, 0x15d1)
    void (*refreshRect)(RToolMgr *self); // FUN_0024a38e / FUN_00162ecd: the tool's rectangle is redrawn
};

void RToolMgr_HandleMessage(RToolMgr *mgr, const RMessage *msg);

// slot 4 (FUN_0013e356): a mouse press at `point` (x in the low 16 bits, y in the high). Returns 0 when the event is
// not the manager's (no tool or not active), else 1. A press outside the drawing area is passed on to the manager's
// refresh; inside it the first press asks the tool whether it wants a stroke (and prepares it), starts the stroke with
// the settings and the press's modifier flag, starts the tool's sound and takes the mouse capture.
int RToolMgr_MouseDown(RToolMgr *m, int32_t point, int modifier);
// slot 7 (FUN_0013e512): the mouse moved during a stroke: the tool's sound is updated and the point goes to the tool.
void RToolMgr_MouseDragged(RToolMgr *m, int32_t point);
// slot 5 (FUN_0013e98a): the mouse was released: the tool is asked to end; when it has, the stroke is committed, the
// sounds stop, the capture is released and the application is told. Returns 0 when there is no stroke, else 1.
int RToolMgr_MouseUp(RToolMgr *m, int32_t point);
// slot 9 (FUN_0013e7d4): a key press. Not active: 1 and nothing else. Active: Escape (0x1b) with a tool cancels the
// stroke (the tool's cancel, the commit, the sound stop, the capture released, a redraw) and gives 1; any other key, or
// no tool, gives 0.
int RToolMgr_KeyDown(RToolMgr *m, int32_t point, char key);
// The page's timer tick: while a stroke is in progress the tool is told (`idle`), and the tool's rectangle is redrawn.
// The original's timer tools get their ticks from the page's idle events; the message that carries them was not traced,
// so this is the shell's tick.
void RToolMgr_Idle(RToolMgr *m);
// slot 8 (FUN_0013dfd0): whether a stroke is in progress.
static inline int RToolMgr_StrokeInProgress(const RToolMgr *m)
{
    return m->hasStroke;
}
// slot 6 (FUN_0013e176) sets the mouse area from the page's rectangle (the caller's four values).
static inline void RToolMgr_SetArea(RToolMgr *m, int16_t l, int16_t t, int16_t r, int16_t b)
{
    m->area[0] = l;
    m->area[1] = t;
    m->area[2] = r;
    m->area[3] = b;
}

#endif
