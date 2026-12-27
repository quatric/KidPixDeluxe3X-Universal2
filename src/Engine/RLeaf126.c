#include "RLeaf126.h"
#include <string.h>

static uint32_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}
static void wf(const RGuest70 *g, uint32_t a, float f)
{
    uint32_t w;
    memcpy(&w, &f, 4);
    g->wr32(a, w);
}
static int16_t shortOf(RMsg113 msg, uint32_t options, uint32_t key)
{
    return (int16_t)msg(msg(options, "objectForKey:", key, 0), "shortValue", 0, 0);
}

void RSetCanvasFromOptions(const RGuest70 *g, uint32_t self, uint32_t options, uint32_t keyW, uint32_t keyH,
                           uint32_t keyX, uint32_t keyY, uint32_t keyRef, RMsg113 msg)
{
    int16_t w = shortOf(msg, options, keyW);
    if (!(0.0f < (float)(int)w)) return;
    int16_t h = shortOf(msg, options, keyH);
    if (!(0.0f < (float)(int)h)) return;
    wf(g, self + 64, (float)(int)w);
    wf(g, self + 68, (float)(int)h);
    wf(g, self + 56, (float)(int)shortOf(msg, options, keyX));
    wf(g, self + 60, (float)(int)shortOf(msg, options, keyY));
    uint32_t bytes = msg(msg(options, "objectForKey:", keyRef, 0), "bytes", 0, 0);
    g->wr32(self + 52, g->rd32(bytes));
}

void RAudioDeviceListChanged(const RGuest70 *g, uint32_t self, uint32_t note, uint32_t keyIndex, uint32_t keyAttr,
                             RMsg113 msg)
{
    uint32_t info = msg(note, "userInfo", 0, 0);
    uint32_t idx = msg(info, "objectForKey:", keyIndex, 0);
    if (idx == 0) return;
    uint32_t v = msg(idx, "unsignedLongValue", 0, 0);
    if (v != msg(g->rd32(self + 112), "indexOfSelectedItem", 0, 0)) return;
    uint32_t dev = g->rd32(self + 132);
    if (dev == 0) {
        uint32_t d = msg(g->rd32(self + 116), "captureDeviceAtIndex:", v, 0);
        msg(self, "RVideoRecordingWindowController_setAudioCaptureDevice:", d, 0);
        return;
    }
    if ((msg(dev, "isConnected", 0, 0) & 0xff) != 0) {
        uint32_t attr = msg(dev, "attributeForKey:", keyAttr, 0);
        if ((msg(attr, "boolValue", 0, 0) & 0xff) == 0) return;
    }
    if ((rb(g, self + 184) & 8) == 0)
        msg(g->rd32(self + 100), "stopRun", 0, 0);
    else
        msg(self, "RVideoRecordingWindowController_finishRecord", 0, 0);
}

void RSignInSheetEnded(const RGuest70 *g, uint32_t self, uint32_t sheet, int32_t returnCode, uint32_t global,
                       RMsg113 msg)
{
    g->wr32(self + 152, g->rd32(self + 152) | 1);
    msg(sheet, "orderOut:", self, 0);
    g->wr32(self + 152, g->rd32(self + 152) & 0xfffffffeu);
    uint32_t err;
    if (returnCode == 0) {
        if (msg(msg(global, "username", 0, 0), "length", 0, 0) == 0) goto finish;
        err = g->rd32(self + 140);
        if (err == 0) return;
    } else {
        if (returnCode != 1) goto finish;
        err = g->rd32(self + 140);
        if (err == 0) {
            msg(g->rd32(self + 52), "setStringValue:", msg(global, "username", 0, 0), 0);
            msg(self, "RYouTubePublishWindowController_validateNextButton", 0, 0);
            return;
        }
    }
    msg(self, "presentError:", err, 0);
    msg(g->rd32(self + 140), "release", 0, 0);
    g->wr32(self + 140, 0);
finish:
    msg(self, "RYouTubePublishWindowController_finishWindowWithCode:", (uint32_t)returnCode, 0);
}

uint32_t REnumerateComposite(const RGuest70 *g, uint32_t self, uint32_t scratch, RCall8 cb, RCall8 fail, RMsg113 msg)
{
    if (cb == 0) return 0;
    uint32_t keys = msg(g->rd32(self + 4), "allKeys", 0, 0);
    for (uint32_t i = 0; i < msg(keys, "count", 0, 0); i++) {
        uint32_t k = msg(keys, "objectAtIndex:", i, 0);
        uint32_t chunk = msg(g->rd32(self + 4), "objectForKey:", k, 0);
        if (chunk == 0) return fail(3, 0, 0, 0, 0, 0, 0, 0);
        g->wr8(scratch, 0);
        uint32_t id = msg(k, "identifier", 0, 0);
        uint32_t type = msg(k, "type", 0, 0);
        cb(chunk, type, id, scratch, 0, 0, 0, 0);
        if (rb(g, scratch) != 0) return 0;
    }
    return 0;
}
