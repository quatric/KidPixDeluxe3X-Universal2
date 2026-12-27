// TextEdit over QDText: an editable, word-wrapped block of MacRoman text in a destination rectangle, as the original's
// text objects use the Carbon TextEdit manager (TENew, TEInsert, TEKey, TEClick, TESetSelect, TECalText, TEUpdate). One
// font and size for the whole record unless style runs are set (QDTESetRunStyle: a font and size per range, the `tSTL`
// data of the original's text object; text typed at a position takes the style of the character before it). Return (13)
// breaks a line, Backspace (8) and forward delete (127) delete, the arrow keys are the Mac control characters 28 to 31.
#ifndef QDTEXTEDIT_H
#define QDTEXTEDIT_H
#include "QDText.h"

typedef enum { QDTEJustLeft = 0, QDTEJustCenter = 1, QDTEJustRight = -1 } QDTEJust;

typedef struct QDTERec {
    QDGrafPort *port;
    QDRect destRect;
    char *text;
    int length, capacity;
    int selStart, selEnd; // the caret when equal
    int lineCount;
    int *lineStarts;  // lineCount + 1 entries, the last is the length
    int lineHeight;   // the height of the first line (all lines when one style is used)
    int *lineTops;    // lineCount + 1 entries: the top of each line from destRect.top, the last is the total height
    int *lineAscents; // per line, the tallest ascent of its runs (the baseline is lineTops + lineAscents)
    QDTEJust just;
    char baseFont[64]; // the font and size current when the record was made: what an unset run ("" and 0) means
    double baseSize;
    int runCount;
    int *runStarts;       // run i covers [runStarts[i], runStarts[i + 1]); runStarts[0] is 0
    char (*runFonts)[64]; // PostScript name; "" is the base font
    double *runSizes;     // 0 is the base size
    uint8_t *runFaces;    // bold 1, italic 2, underline 4
    uint32_t *runColors;  // 0xAARRGGBB, 0 is the port's own foreground colour
} QDTERec;

QDTERec *QDTENew(QDGrafPort *port, const QDRect *destRect);
void QDTEDispose(QDTERec *te);
void QDTESetText(QDTERec *te, const char *macRoman);
const char *QDTEGetText(const QDTERec *te, int *length);
void QDTESetStyle(QDTERec *te, const char *postScriptName,
                  double points); // one style for the whole text (drops the runs)
void QDTESetRunFace(QDTERec *te, int start, int end, int face,
                    uint32_t color); // bold 1, italic 2, underline 4; colour 0xAARRGGBB or 0 for the port's
void QDTESetRunStyle(QDTERec *te, int start, int end, const char *postScriptName, double points); // a range
int QDTERunAt(const QDTERec *te, int offset); // the index of the run holding a character (the last run at the end)
void QDTESetJust(QDTERec *te, QDTEJust just);
void QDTESetDestRect(QDTERec *te, const QDRect *destRect);
void QDTECalText(QDTERec *te); // re-wraps; called by every change
void QDTESetSelect(QDTERec *te, int start, int end);
void QDTEInsert(QDTERec *te, const char *macRoman, int length); // replaces the selection
void QDTEDelete(QDTERec *te);                                   // the selection
void QDTEKey(QDTERec *te, char c);
void QDTEClick(QDTERec *te, QDPoint where, int extend); // a click sets the caret, extend moves the end of the selection
int QDTEGetOffset(const QDTERec *te, QDPoint where);    // the character offset nearest a point
QDPoint QDTEGetPoint(const QDTERec *te, int offset);    // the pen position (baseline left) of an offset
int QDTEGetHeight(const QDTERec *te);                   // all lines
void QDTECaretRect(const QDTERec *te, int offset, QDRect *r); // the caret line of an offset: its line's top to bottom
void QDTEUpdate(QDTERec *te); // draws the lines (and the selection inverted) into the port

// The container of the original's `tSTL` style blob (FUN_00183444, which accepts a blob only when it fits): a
// big-endian u16 record count N (not 0), then N records of 48 bytes, so the size is N * 48 + 2. The fields inside a
// record were not read (no sample blob exists in the shipped resources, but `FUN_0010f016` (the style blob turned into
// ATSU runs) reads each record through accessors, which give the layout below). Returns N, or 0 when the blob does not
// fit; `records` points at the first record.
int QDTEParseStyleBlob(const uint8_t *blob, size_t length, const uint8_t **records);

// One 48 byte record: +0 u16 (not read by the accessors), +2 u32 offset of the run's first character (big-endian), +6
// font name (a C string, at most 31 characters), +0x26 face bits (1 bold, 2 italic, 4 underline), +0x28 i16 size in
// points (big-endian), +0x2a three u16 colour components. The colour is copied as it is by the original
// (`FUN_0018330e`, six bytes into an ATSU colour value); here the components are read as big-endian, the order the
// file's other numbers use, which a saved document would confirm.
typedef struct {
    uint32_t offset;
    char font[32];
    uint8_t face;
    int16_t size;
    uint16_t red, green, blue;
} QDTEStyleRun;
// The index'th run (0 up to N - 1) of a blob that fits; 0 when the blob does not fit or index is out of range, else 1.
int QDTEGetStyleRun(const uint8_t *blob, size_t length, int index, QDTEStyleRun *run);
// Applies a `tSTL` blob to the text: each run's font and size from its offset to the next run's (the last to the end);
// offsets past the text are ignored. Each run's face bits and colour are applied too (QDTESetRunFace); an all zero
// colour means the port's own, so black text stays unset. Returns the number of runs applied, 0 for a blob that does
// not fit.
int QDTESetStyleBlob(QDTERec *te, const uint8_t *blob, size_t length);
// The reverse: the text's runs as a `tSTL` blob (malloc'd, free it; `*length` is its size N * 48 + 2). An unset font or
// size is written as the record's base style; the colour components are widened from 8 bits (0xAABBCC to 0xAAAA 0xBBBB
// 0xCCCC). NULL when there is no text.
uint8_t *QDTEGetStyleBlob(const QDTERec *te, size_t *length);
#endif
