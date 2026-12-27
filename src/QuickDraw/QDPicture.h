// QuickDraw pictures: OpenPicture records the drawing calls made on a recording port, ClosePicture ends the
// recording, DrawPicture replays them scaled from the picture frame into a destination rectangle.
// Recorded: fore colour changes, pen size, lines, paint and frame of rects and ovals, paint polygons.
#ifndef QDPICTURE_H
#define QDPICTURE_H
#include "QDGWorld.h"
#include "QDText.h"

typedef struct QDPicture QDPicture;

QDPicture *QDOpenPicture(const QDRect *frame);
void QDPicForeColor(QDPicture *pic, uint32_t color);
void QDPicPenSize(QDPicture *pic, int16_t h, int16_t v);
void QDPicLine(QDPicture *pic, QDPoint from, QDPoint to);
void QDPicPaintRect(QDPicture *pic, const QDRect *r);
void QDPicFrameRect(QDPicture *pic, const QDRect *r);
void QDPicPaintOval(QDPicture *pic, const QDRect *r);
void QDPicPaintPoly(QDPicture *pic, const QDPoint *pts, size_t count);
void QDPicDrawString(QDPicture *pic, QDPoint at, const char *macRoman, const char *font, double size);
void QDPicCopyBits(QDPicture *pic, const QDPixMap *src, const QDRect *srcRect, const QDRect *dstRect,
                   int mode); // keeps a copy of the pixels
void QDClosePicture(QDPicture *pic);
void QDDrawPicture(const QDPicture *pic, QDGrafPort *port, const QDRect *dest);
void QDGetPictureFrame(const QDPicture *pic, QDRect *frame);
size_t QDPictureOpCount(const QDPicture *pic);
void QDKillPicture(QDPicture *pic);
#endif
