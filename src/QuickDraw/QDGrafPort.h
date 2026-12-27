// A GrafPort over a pixel map: fore and back colours, a clip region, a pen (position, size, mode) and the
// rectangle and oval primitives built on them. The pen is a rectangle of penSize dragged along the line, as in
// QuickDraw, so a pen of 1x1 draws one-pixel lines and Frame calls draw inside the rect.
#ifndef QDGRAFPORT_H
#define QDGRAFPORT_H
#include "QDPixMap.h"

typedef struct {
    QDPixMap *pixMap;
    QDRegion *clip; // NULL means everything
    uint32_t foreColor, backColor;
    QDPoint penLoc;
    int16_t penH, penV; // pen width and height
    int penMode;        // QDSrcCopy, QDSrcXor ... (the pen colour is the "source")
} QDGrafPort;

void QDOpenPort(QDGrafPort *port, QDPixMap *pm);
void QDSetPortClip(QDGrafPort *port, QDRegion *clip);
void QDPenSize(QDGrafPort *port, int16_t h, int16_t v);
void QDMoveTo(QDGrafPort *port, int16_t h, int16_t v);
void QDLineTo(QDGrafPort *port, int16_t h, int16_t v);
void QDPaintRect(QDGrafPort *port, const QDRect *r);
void QDEraseRect(QDGrafPort *port, const QDRect *r);
void QDInvertRect(QDGrafPort *port, const QDRect *r);
void QDFrameRect(QDGrafPort *port, const QDRect *r);
void QDPaintOval(QDGrafPort *port, const QDRect *r);
void QDEraseOval(QDGrafPort *port, const QDRect *r);
void QDFrameOval(QDGrafPort *port, const QDRect *r);
#endif
