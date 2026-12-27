#include "RLeaf144.h"

static uint8_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}

void RVideoDeviceListChanged(const RGuest70 *g, uint32_t self, uint32_t note, uint32_t keyIndex, uint32_t keyAttr,
                             RMsg113 msg)
{
    uint32_t info = msg(note, "userInfo", 0, 0);
    uint32_t idx = msg(info, "objectForKey:", keyIndex, 0);
    if (idx == 0) return;
    uint32_t v = msg(idx, "unsignedLongValue", 0, 0);
    if (v != msg(g->rd32(self + 104), "indexOfSelectedItem", 0, 0)) return;
    uint32_t dev = g->rd32(self + 128);
    if (dev == 0) {
        uint32_t d = msg(g->rd32(self + 108), "captureDeviceAtIndex:", v, 0);
        msg(self, "RVideoRecordingWindowController_setVideoCaptureDevice:", d, 0);
        return;
    }
    if ((msg(dev, "isConnected", 0, 0) & 0xff) != 0) {
        uint32_t attr = msg(dev, "attributeForKey:", keyAttr, 0);
        if ((msg(attr, "boolValue", 0, 0) & 0xff) == 0) {
            if ((msg(g->rd32(self + 136), "isRunning", 0, 0) & 0xff) != 0) return;
            msg(self, "RVideoRecordingWindowController_startPreview", 0, 0);
            msg(self, "RVideoRecordingWindowController_validateStartRecordButton", 0, 0);
            return;
        }
    }
    if (msg(g->rd32(self + 44), "contentView", 0, 0) != g->rd32(self + 56)) return;
    if ((rb(g, self + 184) & 8) == 0)
        msg(g->rd32(self + 100), "stopRun", 0, 0);
    else
        msg(self, "RVideoRecordingWindowController_finishRecord", 0, 0);
    msg(self, "RVideoRecordingWindowController_stopPreview", 0, 0);
    msg(g->rd32(self + 44), "setContentView:", g->rd32(self + 48), 0);
    msg(g->rd32(self + 68), "setEnabled:", 0, 0);
}

static void applyOptions(const RGuest70 *g, uint32_t self, uint32_t mediaTok, uint32_t idTok, uint32_t cls, RMsg113 msg)
{
    uint32_t out = g->rd32(self + 148);
    uint32_t conns = msg(out, "connections", 0, 0);
    uint32_t n = msg(conns, "count", 0, 0);
    for (uint32_t i = 0; i != n; i++) {
        uint32_t c = msg(conns, "objectAtIndex:", i, 0);
        uint32_t mt = msg(c, "mediaType", 0, 0);
        if ((msg(mt, "isEqualToString:", mediaTok, 0) & 0xff) != 0) {
            uint32_t opt = msg(cls, "compressionOptionsWithIdentifier:", idTok, 0);
            if (opt == 0) return;
            uint32_t cur = msg(out, "compressionOptionsForConnection:", c, 0);
            if ((msg(cur, "isEqualToCompressionOptions:", opt, 0) & 0xff) != 0) return;
            msg(out, "setCompressionOptions:forConnection:", opt, c);
            return;
        }
    }
}

void RSetAudioCaptureDevice(const RGuest70 *g, uint32_t self, uint32_t dev, uint32_t mediaTok, uint32_t idTok,
                            uint32_t cls, RMsg113 msg, RMsg3_127 msg3)
{
    if (g->rd32(self + 132) == dev) return;
    if ((rb(g, self + 184) & 8) == 0) {
        msg(g->rd32(self + 100), "stopRun", 0, 0);
    } else {
        msg(self, "RVideoRecordingWindowController_finishRecord", 0, 0);
        msg(self, "RVideoRecordingWindowController_validateStartRecordButton", 0, 0);
    }
    msg(dev, "retain", 0, 0);
    msg(g->rd32(self + 132), "release", 0, 0);
    g->wr32(self + 132, dev);
    if (dev != 0 && msg(self, "RVideoRecordingWindowController_captureSession", 0, 0) != 0) {
        if (g->rd32(self + 132) != 0)
            msg(self, "RVideoRecordingWindowController_uninitializeCaptureDeviceInput:", self + 144, 0);
        msg3(self, "RVideoRecordingWindowController_initializeCaptureDeviceInput:withCaptureDevice:", self + 144,
             g->rd32(self + 132), 0);
        applyOptions(g, self, mediaTok, idTok, cls, msg);
    }
}

void RSetVideoCaptureDevice(const RGuest70 *g, uint32_t self, uint32_t dev, uint32_t mediaTok, uint32_t idTok,
                            uint32_t cls, RMsg113 msg, RMsg3_127 msg3)
{
    if (g->rd32(self + 128) == dev) return;
    if (msg(g->rd32(self + 44), "contentView", 0, 0) == g->rd32(self + 56)) {
        if ((rb(g, self + 184) & 8) == 0)
            msg(g->rd32(self + 100), "stopRun", 0, 0);
        else
            msg(self, "RVideoRecordingWindowController_finishRecord", 0, 0);
        msg(self, "RVideoRecordingWindowController_stopPreview", 0, 0);
    }
    msg(dev, "retain", 0, 0);
    msg(g->rd32(self + 128), "release", 0, 0);
    g->wr32(self + 128, dev);
    if (dev == 0) {
        msg(g->rd32(self + 44), "setContentView:", 0, 0);
    } else {
        if (msg(self, "RVideoRecordingWindowController_captureSession", 0, 0) != 0) {
            if (g->rd32(self + 140) != 0)
                msg(self, "RVideoRecordingWindowController_uninitializeCaptureDeviceInput:", self + 140, 0);
            msg3(self, "RVideoRecordingWindowController_initializeCaptureDeviceInput:withCaptureDevice:", self + 140,
                 g->rd32(self + 128), 0);
            applyOptions(g, self, mediaTok, idTok, cls, msg);
        }
        msg(self, "RVideoRecordingWindowController_startPreview", 0, 0);
    }
    msg(self, "RVideoRecordingWindowController_validateStartRecordButton", 0, 0);
}
