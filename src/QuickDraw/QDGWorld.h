// Offscreen worlds (GWorlds) and polygons. A GWorld owns a 32-bit pixel map and a port drawing into it.
#ifndef QDGWORLD_H
#define QDGWORLD_H
#include "QDGrafPort.h"

typedef struct {
    QDPixMap pixMap;
    QDGrafPort port;
} QDGWorld;

QDGWorld *QDNewGWorld(const QDRect *bounds); // NULL for an empty rect or no memory
void QDDisposeGWorld(QDGWorld *world);
QDPixMap *QDGetGWorldPixMap(QDGWorld *world);
void QDUpdateGWorld(QDGWorld *world, const QDRect *newBounds); // new bounds, old pixels kept where they overlap

// Polygons: the even-odd filled region of the closed path through the points.
void QDPaintPoly(QDGrafPort *port, const QDPoint *points, size_t count);
void QDFramePoly(QDGrafPort *port, const QDPoint *points, size_t count);
void QDPaintRoundRect(QDGrafPort *port, const QDRect *r, int16_t ovalWidth, int16_t ovalHeight);
#endif
