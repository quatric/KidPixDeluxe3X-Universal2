#include "RToolMgr.h"
#include <stddef.h>

void RToolMgr_HandleMessage(RToolMgr *m, const RMessage *msg)
{
    switch (msg->code) {
    case kMsgChange: {
        const int32_t *s = msg->data;
        for (int i = 0; i < 5; i++)
            m->settings[i] = s[i];
        return;
    }
    case kMsgBorn:
        m->releaseTool(m);
        m->tool = (RTool *)msg->data;
        return;
    case kMsgKild:
        m->releaseTool(m);
        return;
    case kMsgAccount:
    case kMsgActivate:
        if (!m->active) {
            m->active = 1;
            if (m->pageActive) *m->pageActive = 1;
        }
        return;
    case kMsgToolClick:
        if (m->tool) m->tool->click(m->tool, msg);
        return;
    case kMsgToolUnclick:
        if (m->tool) m->tool->unclick(m->tool, msg);
        return;
    case kMsgToolFirst: {
        // The handler asks the tool for its rect, invalidates it, then asks again and refreshes: the
        // original calls through the tool without a null check here.
        const int32_t *r = m->tool->rect(m->tool);
        m->invalidate(m, 0, r, 0, 0);
        m->refresh(m, 0, m->tool->rect(m->tool));
        return;
    }
    case kMsgDeactivate:
    case kMsgDeactivate2:
        if (m->active) {
            if (m->hasStroke) m->refresh(m, 0, NULL); // the page's own rect in the original (FUN_0000f212)
            m->active = 0;
            if (m->pageActive) *m->pageActive = 0;
        }
        return;
    default:
        return;
    }
}

static int16_t px(int32_t point)
{
    return (int16_t)point;
}
static int16_t py(int32_t point)
{
    return (int16_t)((uint32_t)point >> 16);
}

int RToolMgr_MouseDown(RToolMgr *m, int32_t point, int modifier)
{
    if (!m->active || !m->tool) return 0;
    RTool *t = m->tool;
    if (px(point) < m->area[0] || px(point) >= m->area[2] || py(point) < m->area[1] || py(point) >= m->area[3]) {
        m->refresh(m, 0, NULL); // the original passes the event to its own vtable +0x14
    } else {
        if (!m->hasStroke) {
            // a fresh stroke: the tool is asked whether it wants one, and prepares it
            if (t->wantsStroke && t->wantsStroke(t)) {
                if (t->prepare) t->prepare(t);
                if (m->refreshRect) m->refreshRect(m);
            }
        }
        m->flags = modifier ? (m->flags | 1u) : (m->flags & ~1u);
        if (t->begin) t->begin(t, point, m->port, m->settings);
        if (t->startSound) t->startSound(t, point);
        if (m->refreshRect) m->refreshRect(m);
        m->hasStroke = 1;
    }
    if (m->takeCapture) m->capture = m->takeCapture(m);
    return 1;
}

void RToolMgr_MouseDragged(RToolMgr *m, int32_t point)
{
    if (!m->tool || !m->hasStroke || !m->active) return;
    RTool *t = m->tool;
    if (t->updateSound) t->updateSound(t, point);
    if (t->moved) t->moved(t, point, m->port);
    if (m->refreshRect) m->refreshRect(m);
}

static void endStroke(RToolMgr *m, int32_t point)
{
    RTool *t = m->tool;
    m->hasStroke = 0;
    if (m->commit) m->commit(m);
    if (t->stopSound) t->stopSound(t, point);
    if (m->capture && m->releaseCapture) m->releaseCapture(m, m->capture);
    m->capture = 0;
}

int RToolMgr_MouseUp(RToolMgr *m, int32_t point)
{
    if (!m->active || !m->tool || !m->hasStroke) return 0;
    RTool *t = m->tool;
    if (t->end && t->end(t, point, m->port)) {
        if (m->notify) m->notify(m, 0x37);
        endStroke(m, point);
    }
    if (m->refreshRect) m->refreshRect(m);
    if (m->notify) m->notify(m, 0x15ce);
    if (t->afterEnd) t->afterEnd(t);
    return 1;
}

int RToolMgr_KeyDown(RToolMgr *m, int32_t point, char key)
{
    if (!m->active) return 1;
    if (key != 0x1b || !m->tool) return 0;
    RTool *t = m->tool;
    if (t->cancel) t->cancel(t, point, m->port);
    if (m->notify) m->notify(m, 0x37);
    endStroke(m, point);
    if (m->refreshRect) m->refreshRect(m);
    return 1;
}

void RToolMgr_Idle(RToolMgr *m)
{
    if (!m->active || !m->tool) return;
    if (!m->hasStroke && !(m->tool->lingering && m->tool->lingering(m->tool))) return;
    if (m->tool->idle) m->tool->idle(m->tool);
    if (m->refreshRect) m->refreshRect(m);
}
