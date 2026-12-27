#include <stdlib.h>
#include <string.h>
#include "QDTextEdit.h"

static void applyRun(const QDTERec *te, int run)
{
    QDTextFont(te->runFonts[run][0] ? te->runFonts[run] : te->baseFont);
    QDTextSize(te->runSizes[run] > 0 ? te->runSizes[run] : te->baseSize);
    QDTextFace(te->runFaces[run]);
}

int QDTERunAt(const QDTERec *te, int offset)
{
    int run = 0;
    while (run + 1 < te->runCount && offset >= te->runStarts[run + 1])
        run++;
    return run;
}

// the width of text[from, to): each run's part measured in its own style
static int widthOf(const QDTERec *te, int from, int to)
{
    int total = 0;
    if (to <= from) return 0;
    for (int run = QDTERunAt(te, from); run < te->runCount && te->runStarts[run] < to; run++) {
        int a = from > te->runStarts[run] ? from : te->runStarts[run];
        int end = run + 1 < te->runCount ? te->runStarts[run + 1] : te->length;
        int b = to < end ? to : end;
        if (b <= a) continue;
        char tmp[1024];
        int n = b - a > 1023 ? 1023 : b - a;
        memcpy(tmp, te->text + a, n);
        tmp[n] = 0;
        applyRun(te, run);
        total += QDStringWidth(tmp);
    }
    return total;
}

static int lineEnd(const QDTERec *te, int i)
{
    int e = te->lineStarts[i + 1];
    if (e > te->lineStarts[i] && te->text[e - 1] == '\r') e--;
    return e;
}

static int lineWidth(const QDTERec *te, int i)
{
    return widthOf(te, te->lineStarts[i], lineEnd(te, i));
}

void QDTECalText(QDTERec *te)
{
    free(te->lineStarts);
    free(te->lineTops);
    free(te->lineAscents);
    int cap = 8, n = 0;
    int *starts = malloc(cap * sizeof(int));
    int wide = te->destRect.right - te->destRect.left;
    int start = 0;
    for (;;) {
        if (n + 2 > cap) {
            cap *= 2;
            starts = realloc(starts, cap * sizeof(int));
        }
        starts[n++] = start;
        int i = start, lastSpace = -1, end = -1;
        while (i < te->length) {
            if (te->text[i] == '\r') {
                end = i + 1;
                break;
            }
            if (te->text[i] == ' ') lastSpace = i;
            if (widthOf(te, start, i + 1) > wide && i > start) {
                end = lastSpace >= start ? lastSpace + 1 : i;
                break;
            }
            i++;
        }
        if (end < 0) break; // the rest fits
        start = end;        // a trailing return leaves an empty last line, opened by the next pass
    }
    starts[n] = te->length;
    te->lineCount = n;
    te->lineStarts = starts;
    te->lineTops = malloc((n + 1) * sizeof(int));
    te->lineAscents = malloc(n * sizeof(int));
    int top = 0;
    for (int l = 0; l < n; l++) {
        int s = starts[l], e = lineEnd(te, l), asc = 0, desc = 0;
        int firstRun = QDTERunAt(te, s), lastRun = e > s ? QDTERunAt(te, e - 1) : firstRun;
        for (int run = firstRun; run <= lastRun; run++) {
            applyRun(te, run);
            if (QDFontAscent() > asc) asc = QDFontAscent();
            if (QDFontDescent() > desc) desc = QDFontDescent();
        }
        te->lineTops[l] = top;
        te->lineAscents[l] = asc;
        top += asc + desc;
    }
    te->lineTops[n] = top;
    te->lineHeight = te->lineTops[1] - te->lineTops[0];
}

QDTERec *QDTENew(QDGrafPort *port, const QDRect *destRect)
{
    QDTERec *te = calloc(1, sizeof *te);
    te->port = port;
    te->destRect = *destRect;
    te->capacity = 64;
    te->text = malloc(te->capacity);
    te->text[0] = 0;
    strncpy(te->baseFont, QDTextGetFont(), 63);
    te->baseSize = QDTextGetSize();
    te->runCount = 1;
    te->runStarts = calloc(1, sizeof(int));
    te->runFonts = calloc(1, 64);
    te->runSizes = calloc(1, sizeof(double));
    te->runFaces = calloc(1, 1);
    te->runColors = calloc(1, sizeof(uint32_t));
    QDTECalText(te);
    return te;
}

void QDTEDispose(QDTERec *te)
{
    if (!te) return;
    free(te->text);
    free(te->lineStarts);
    free(te->lineTops);
    free(te->lineAscents);
    free(te->runStarts);
    free(te->runFonts);
    free(te->runSizes);
    free(te->runFaces);
    free(te->runColors);
    free(te);
}

static void ensure(QDTERec *te, int need)
{
    if (need + 1 <= te->capacity) return;
    while (need + 1 > te->capacity)
        te->capacity *= 2;
    te->text = realloc(te->text, te->capacity);
}

static void setFont(QDTERec *te, int run, const char *font)
{
    strncpy(te->runFonts[run], font ? font : "", 63);
    te->runFonts[run][63] = 0;
}

static void dropEmptyRuns(QDTERec *te)
{
    for (int i = te->runCount - 1; i >= 1; i--) {
        int end = i + 1 < te->runCount ? te->runStarts[i + 1] : te->length;
        if (te->runStarts[i] >= end) {
            for (int j = i; j + 1 < te->runCount; j++) {
                te->runStarts[j] = te->runStarts[j + 1];
                memcpy(te->runFonts[j], te->runFonts[j + 1], 64);
                te->runSizes[j] = te->runSizes[j + 1];
                te->runFaces[j] = te->runFaces[j + 1];
                te->runColors[j] = te->runColors[j + 1];
            }
            te->runCount--;
        }
    }
}

void QDTESetText(QDTERec *te, const char *s)
{
    int n = (int)strlen(s);
    ensure(te, n);
    memcpy(te->text, s, n + 1);
    te->length = n;
    te->selStart = te->selEnd = n;
    dropEmptyRuns(te);
    QDTECalText(te);
}

const char *QDTEGetText(const QDTERec *te, int *length)
{
    if (length) *length = te->length;
    return te->text;
}

void QDTESetStyle(QDTERec *te, const char *font, double points)
{
    te->runCount = 1;
    te->runStarts[0] = 0;
    setFont(te, 0, font);
    te->runSizes[0] = points;
    te->runFaces[0] = 0;
    te->runColors[0] = 0;
    QDTECalText(te);
}

// makes sure a run starts at offset and returns its index
static int splitAt(QDTERec *te, int offset)
{
    int run = QDTERunAt(te, offset);
    if (te->runStarts[run] == offset) return run;
    te->runStarts = realloc(te->runStarts, (te->runCount + 1) * sizeof(int));
    te->runFonts = realloc(te->runFonts, (te->runCount + 1) * 64);
    te->runSizes = realloc(te->runSizes, (te->runCount + 1) * sizeof(double));
    te->runFaces = realloc(te->runFaces, te->runCount + 1);
    te->runColors = realloc(te->runColors, (te->runCount + 1) * sizeof(uint32_t));
    for (int j = te->runCount; j > run + 1; j--) {
        te->runStarts[j] = te->runStarts[j - 1];
        memcpy(te->runFonts[j], te->runFonts[j - 1], 64);
        te->runSizes[j] = te->runSizes[j - 1];
        te->runFaces[j] = te->runFaces[j - 1];
        te->runColors[j] = te->runColors[j - 1];
    }
    te->runStarts[run + 1] = offset;
    memcpy(te->runFonts[run + 1], te->runFonts[run], 64);
    te->runSizes[run + 1] = te->runSizes[run];
    te->runFaces[run + 1] = te->runFaces[run];
    te->runColors[run + 1] = te->runColors[run];
    te->runCount++;
    return run + 1;
}

void QDTESetRunStyle(QDTERec *te, int start, int end, const char *font, double points)
{
    if (start < 0) start = 0;
    if (end > te->length) end = te->length;
    if (start >= end) return;
    int first = splitAt(te, start);
    if (end < te->length) splitAt(te, end);
    first = QDTERunAt(te, start);
    for (int run = first; run < te->runCount && te->runStarts[run] < end; run++) {
        setFont(te, run, font);
        te->runSizes[run] = points;
    }
    QDTECalText(te);
}

void QDTESetRunFace(QDTERec *te, int start, int end, int face, uint32_t color)
{
    if (start < 0) start = 0;
    if (end > te->length) end = te->length;
    if (start >= end) return;
    splitAt(te, start);
    if (end < te->length) splitAt(te, end);
    for (int run = QDTERunAt(te, start); run < te->runCount && te->runStarts[run] < end; run++) {
        te->runFaces[run] = (uint8_t)(face & 7);
        te->runColors[run] = color;
    }
    QDTECalText(te);
}

void QDTESetJust(QDTERec *te, QDTEJust just)
{
    te->just = just;
}
void QDTESetDestRect(QDTERec *te, const QDRect *r)
{
    te->destRect = *r;
    QDTECalText(te);
}

void QDTESetSelect(QDTERec *te, int start, int end)
{
    if (start < 0) start = 0;
    if (end > te->length) end = te->length;
    if (start > end) {
        int t = start;
        start = end;
        end = t;
    }
    te->selStart = start;
    te->selEnd = end;
}

void QDTEDelete(QDTERec *te)
{
    int s = te->selStart, e = te->selEnd;
    if (s == e) return;
    memmove(te->text + s, te->text + e, te->length - e + 1);
    te->length -= e - s;
    for (int k = 1; k < te->runCount; k++) {
        if (te->runStarts[k] >= e)
            te->runStarts[k] -= e - s;
        else if (te->runStarts[k] > s)
            te->runStarts[k] = s;
    }
    te->selStart = te->selEnd = s;
    dropEmptyRuns(te);
    QDTECalText(te);
}

void QDTEInsert(QDTERec *te, const char *s, int n)
{
    QDTEDelete(te);
    ensure(te, te->length + n);
    int at = te->selStart;
    memmove(te->text + at + n, te->text + at, te->length - at + 1);
    memcpy(te->text + at, s, n);
    te->length += n;
    // the new text joins the run of the character before it (run 0 at the very start)
    for (int k = 1; k < te->runCount; k++)
        if (te->runStarts[k] >= at && at > 0)
            te->runStarts[k] += n;
        else if (te->runStarts[k] > at)
            te->runStarts[k] += n;
    te->selStart = te->selEnd = at + n;
    QDTECalText(te);
}

static int lineOf(const QDTERec *te, int offset)
{
    int line = 0;
    while (line + 1 < te->lineCount && offset >= te->lineStarts[line + 1])
        line++;
    return line;
}

static int lineLeft(const QDTERec *te, int line)
{
    int free = (te->destRect.right - te->destRect.left) - lineWidth(te, line);
    if (te->just == QDTEJustCenter) return te->destRect.left + free / 2;
    if (te->just == QDTEJustRight) return te->destRect.left + free;
    return te->destRect.left;
}

QDPoint QDTEGetPoint(const QDTERec *te, int offset)
{
    if (offset > te->length) offset = te->length;
    int line = lineOf(te, offset);
    QDPoint p;
    p.h = (int16_t)(lineLeft(te, line) + widthOf(te, te->lineStarts[line], offset));
    p.v = (int16_t)(te->destRect.top + te->lineTops[line] + te->lineAscents[line]);
    return p;
}

void QDTECaretRect(const QDTERec *te, int offset, QDRect *r)
{
    if (offset > te->length) offset = te->length;
    int line = lineOf(te, offset);
    QDPoint p = QDTEGetPoint(te, offset);
    QDSetRect(r, p.h, (int16_t)(te->destRect.top + te->lineTops[line]), (int16_t)(p.h + 1),
              (int16_t)(te->destRect.top + te->lineTops[line + 1]));
}

int QDTEGetOffset(const QDTERec *te, QDPoint where)
{
    int line = 0, y = where.v - te->destRect.top;
    while (line + 1 < te->lineCount && y >= te->lineTops[line + 1])
        line++;
    int s = te->lineStarts[line], e = lineEnd(te, line);
    int x = where.h - lineLeft(te, line);
    int best = s;
    for (int i = s; i <= e; i++) {
        int w = widthOf(te, s, i), wn = i < e ? widthOf(te, s, i + 1) : w;
        if (x < (w + wn) / 2 || i == e) {
            best = i;
            break;
        }
        best = i + 1;
    }
    return best;
}

void QDTEKey(QDTERec *te, char c)
{
    int p = te->selEnd;
    switch (c) {
    case 8:
        if (te->selStart == te->selEnd && te->selStart > 0) te->selStart--;
        QDTEDelete(te);
        break;
    case 127:
        if (te->selStart == te->selEnd && te->selEnd < te->length) te->selEnd++;
        QDTEDelete(te);
        break;
    case 28:
        QDTESetSelect(te, te->selStart == te->selEnd ? p - 1 : te->selStart,
                      te->selStart == te->selEnd ? p - 1 : te->selStart);
        break;
    case 29:
        QDTESetSelect(te, te->selStart == te->selEnd ? p + 1 : te->selEnd,
                      te->selStart == te->selEnd ? p + 1 : te->selEnd);
        break;
    case 30:
    case 31: {
        int line = lineOf(te, p), target = line + (c == 31 ? 1 : -1);
        if (target < 0) {
            QDTESetSelect(te, 0, 0);
            break;
        }
        if (target >= te->lineCount) {
            QDTESetSelect(te, te->length, te->length);
            break;
        }
        QDPoint at = QDTEGetPoint(te, p);
        QDPoint pt;
        pt.h = at.h;
        pt.v = (int16_t)(te->destRect.top + te->lineTops[target] + 1);
        int o = QDTEGetOffset(te, pt);
        QDTESetSelect(te, o, o);
        break;
    }
    default: {
        char ch = c == 3 ? '\r' : c;
        if ((unsigned char)ch >= 32 || ch == '\r') QDTEInsert(te, &ch, 1);
    }
    }
}

void QDTEClick(QDTERec *te, QDPoint where, int extend)
{
    int o = QDTEGetOffset(te, where);
    if (extend)
        QDTESetSelect(te, te->selStart, o);
    else
        QDTESetSelect(te, o, o);
}

int QDTEGetHeight(const QDTERec *te)
{
    return te->lineTops[te->lineCount];
}

void QDTEUpdate(QDTERec *te)
{
    for (int line = 0; line < te->lineCount; line++) {
        int s = te->lineStarts[line], e = lineEnd(te, line);
        int x = lineLeft(te, line), base = te->destRect.top + te->lineTops[line] + te->lineAscents[line];
        for (int run = QDTERunAt(te, s); e > s && run < te->runCount && te->runStarts[run] < e; run++) {
            int a = s > te->runStarts[run] ? s : te->runStarts[run];
            int end = run + 1 < te->runCount ? te->runStarts[run + 1] : te->length;
            int b = e < end ? e : end;
            if (b <= a) continue;
            char tmp[1024];
            int n = b - a > 1023 ? 1023 : b - a;
            memcpy(tmp, te->text + a, n);
            tmp[n] = 0;
            applyRun(te, run);
            QDMoveTo(te->port, x, base);
            uint32_t saved = te->port->foreColor;
            if (te->runColors[run]) te->port->foreColor = te->runColors[run];
            QDDrawString(te->port, tmp);
            int w = QDStringWidth(tmp);
            if (te->runFaces[run] &
                4) { // underline: a line a little under the baseline, as wide as the run's part of the line
                QDRect ul;
                QDSetRect(&ul, x, base + 2, x + w, base + 3);
                QDPaintRect(te->port, &ul);
            }
            te->port->foreColor = saved;
            QDTextFace(0);
            x += w;
        }
        int a = te->selStart > s ? te->selStart : s, b = te->selEnd < e ? te->selEnd : e;
        if (te->selStart != te->selEnd && a < b) {
            QDRect r;
            QDPoint pa = QDTEGetPoint(te, a), pb = QDTEGetPoint(te, b);
            QDSetRect(&r, pa.h, te->destRect.top + te->lineTops[line], pb.h, te->destRect.top + te->lineTops[line + 1]);
            QDInvertRect(te->port, &r);
        }
    }
}

int QDTEParseStyleBlob(const uint8_t *blob, size_t length, const uint8_t **records)
{
    if (!blob || length <= 2) return 0;
    unsigned n = (unsigned)blob[0] << 8 | blob[1];
    if (n == 0 || (size_t)n * 48 + 2 != length) return 0;
    if (records) *records = blob + 2;
    return (int)n;
}

int QDTEGetStyleRun(const uint8_t *blob, size_t length, int index, QDTEStyleRun *run)
{
    const uint8_t *rec;
    int n = QDTEParseStyleBlob(blob, length, &rec);
    if (!n || index < 0 || index >= n || !run) return 0;
    rec += (size_t)index * 48;
    run->offset = (uint32_t)rec[2] << 24 | (uint32_t)rec[3] << 16 | (uint32_t)rec[4] << 8 | rec[5];
    memcpy(run->font, rec + 6, 31);
    run->font[31] = 0;
    run->face = rec[0x26];
    run->size = (int16_t)((unsigned)rec[0x28] << 8 | rec[0x29]);
    // the colour words are copied raw between the record and ATSU's RGBColor (FUN_0018330e / FUN_00183336), unlike the
    // offset and size which are swapped, so the i386 original keeps them little-endian
    run->red = (uint16_t)(rec[0x2a] | rec[0x2b] << 8);
    run->green = (uint16_t)(rec[0x2c] | rec[0x2d] << 8);
    run->blue = (uint16_t)(rec[0x2e] | rec[0x2f] << 8);
    return 1;
}

int QDTESetStyleBlob(QDTERec *te, const uint8_t *blob, size_t length)
{
    int n = QDTEParseStyleBlob(blob, length, NULL), applied = 0;
    if (!te || !n) return 0;
    for (int i = 0; i < n; i++) {
        QDTEStyleRun run, next;
        QDTEGetStyleRun(blob, length, i, &run);
        int end = te->length;
        if (i + 1 < n) {
            QDTEGetStyleRun(blob, length, i + 1, &next);
            if (next.offset < (uint32_t)te->length) end = (int)next.offset;
        }
        if (run.offset >= (uint32_t)te->length || (int)run.offset >= end) continue;
        QDTESetRunStyle(te, (int)run.offset, end, run.font, run.size > 0 ? run.size : 0);
        uint32_t color = run.red | run.green | run.blue ? 0xff000000u | (uint32_t)(run.red >> 8) << 16 |
                                                              (uint32_t)(run.green >> 8) << 8 | (run.blue >> 8)
                                                        : 0;
        QDTESetRunFace(te, (int)run.offset, end, run.face, color);
        applied++;
    }
    return applied;
}

uint8_t *QDTEGetStyleBlob(const QDTERec *te, size_t *length)
{
    if (!te || te->length == 0 || te->runCount < 1) return NULL;
    size_t size = (size_t)te->runCount * 48 + 2;
    uint8_t *blob = calloc(1, size);
    blob[0] = (uint8_t)(te->runCount >> 8);
    blob[1] = (uint8_t)te->runCount;
    for (int i = 0; i < te->runCount; i++) {
        uint8_t *rec = blob + 2 + (size_t)i * 48;
        uint32_t start = (uint32_t)te->runStarts[i];
        rec[2] = start >> 24;
        rec[3] = start >> 16;
        rec[4] = start >> 8;
        rec[5] = start;
        strncpy((char *)rec + 6, te->runFonts[i][0] ? te->runFonts[i] : te->baseFont, 31);
        rec[0x26] = te->runFaces[i];
        int pts = (int)((te->runSizes[i] > 0 ? te->runSizes[i] : te->baseSize) + 0.5);
        rec[0x28] = (uint8_t)(pts >> 8);
        rec[0x29] = (uint8_t)pts;
        uint32_t c = te->runColors[i];
        uint16_t comp[3] = {(uint16_t)(((c >> 16) & 0xff) * 0x101), (uint16_t)(((c >> 8) & 0xff) * 0x101),
                            (uint16_t)((c & 0xff) * 0x101)};
        if (!c) comp[0] = comp[1] = comp[2] = 0;
        for (int k = 0; k < 3; k++) {
            rec[0x2a + 2 * k] = (uint8_t)comp[k];
            rec[0x2b + 2 * k] = comp[k] >> 8;
        }
    }
    if (length) *length = size;
    return blob;
}
