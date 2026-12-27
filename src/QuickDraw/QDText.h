// QuickDraw text over Core Text: TextFont, TextSize, DrawString, StringWidth. Strings are MacRoman Pascal-less
// C strings. The pen position is the left end of the baseline, as in QuickDraw, and moves past the text.
#ifndef QDTEXT_H
#define QDTEXT_H
#include "QDGrafPort.h"

void QDTextFont(const char *postScriptName); // default "Helvetica"
void QDTextSize(double points);              // default 12
void QDTextFace(
    int face); // TextFace: bold 1 and italic 2 change the glyphs (underline 4 is the caller's to draw); default 0
int QDTextGetFace(void);
const char *QDTextGetFont(void);
double QDTextGetSize(void);
int16_t QDStringWidth(const char *macRoman);
int16_t QDFontAscent(void);
int16_t QDFontDescent(void);
void QDDrawString(QDGrafPort *port, const char *macRoman);
#endif
