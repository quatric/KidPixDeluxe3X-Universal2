#include "RLeaf143.h"

void RRecordingStarted(const RGuest70 *g, uint32_t self)
{
    g->wr32(self + 184, g->rd32(self + 184) | 1);
}

void RCountDownEnded(const RGuest70 *g, uint32_t self, uint32_t timerSel, uint32_t nowLo, uint32_t nowHi, RMsg113 msg,
                     RMsg3_127 msg3)
{
    if ((uint8_t)msg(g->rd32(self + 136), "isRunning", 0, 0) == 0) {
        g->wr32(self + 184, g->rd32(self + 184) & 0xfffffff7);
        return;
    }
    msg(g->rd32(self + 148), "setDelegate:", self, 0);
    g->wr32(self + 184, g->rd32(self + 184) & 0xfffffffc);
    msg(g->rd32(self + 148), "recordToOutputFileURL:bufferDestination:", g->rd32(self + 164), 1);
    msg(g->rd32(self + 68), "setImage:", g->rd32(self + 76), 0);
    msg(g->rd32(self + 68), "setEnabled:", 1, 0);
    uint32_t win = msg(self, "window", 0, 0);
    msg(win, "makeFirstResponder:", g->rd32(self + 68), 0);
    g->wr32(self + 152, nowLo);
    g->wr32(self + 156, nowHi);
    msg3(self, "RVideoRecordingWindowController_setTimeInterval:forTextField:", 0, 0, g->rd32(self + 96));
    msg(self, "RVideoRecordingWindowController_installTimeUpdateTimerWithSelector:", timerSel, 0);
    g->wr32(self + 184, g->rd32(self + 184) | 8);
}
