#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "../src/QuickDraw/QDTextEdit.h"
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
static int inkIn(QDPixMap *pm, int l, int t, int r, int b)
{
    int n = 0;
    for (int v = t; v < b; v++)
        for (int h = l; h < r; h++)
            n += *QDPixelAddr(pm, h, v) != 0xffffffff;
    return n;
}
int main(void)
{
    QDRect bounds;
    QDSetRect(&bounds, 0, 0, 200, 120);
    QDPixMap pm;
    QDGrafPort port;
    QDNewPixMap(&pm, &bounds);
    QDOpenPort(&port, &pm);
    QDEraseRect(&port, &bounds);
    QDTextSize(16);
    QDRect dest;
    QDSetRect(&dest, 10, 10, 110, 110);
    QDTERec *te = QDTENew(&port, &dest);
    CHECK(te->length == 0 && te->lineCount == 1 && te->lineHeight > 10);
    // typing
    for (const char *c = "Kid Pix"; *c; c++)
        QDTEKey(te, *c);
    int len;
    CHECK(strcmp(QDTEGetText(te, &len), "Kid Pix") == 0 && len == 7 && te->selStart == 7 && te->selEnd == 7);
    QDTEKey(te, 8);
    CHECK(strcmp(te->text, "Kid Pi") == 0);
    QDTEKey(te, 28);
    QDTEKey(te, 127); // left, then forward delete the "i"
    CHECK(strcmp(te->text, "Kid P") == 0 && te->selEnd == 5);
    QDTEKey(te, 13);
    CHECK(te->lineCount == 2 && te->text[5] == '\r');
    QDTEKey(te, 8);
    CHECK(te->lineCount == 1);
    // selection and replace
    QDTESetSelect(te, 0, 3);
    QDTEInsert(te, "Big", 3);
    CHECK(strcmp(te->text, "Big P") == 0 && te->selStart == 3);
    QDTESetSelect(te, 2, 0);
    CHECK(te->selStart == 0 && te->selEnd == 2);
    // word wrap: a long text breaks at spaces inside the 100 pixel width
    QDTESetText(te, "one two three four five six seven eight");
    CHECK(te->lineCount >= 3);
    for (int i = 0; i < te->lineCount; i++) {
        int s = te->lineStarts[i], e = te->lineStarts[i + 1];
        CHECK(e > s);
        char tmp[100];
        memcpy(tmp, te->text + s, e - s);
        tmp[e - s] = 0;
        while (e - s > 0 && tmp[e - s - 1] == ' ')
            tmp[--e] = 0;
        CHECK(QDStringWidth(tmp) <= 100);
    }
    CHECK(te->lineStarts[te->lineCount] == te->length && QDTEGetHeight(te) == te->lineCount * te->lineHeight);
    // a word longer than the box breaks inside the word
    QDTESetText(te, "Supercalifragilisticexpialidocious");
    CHECK(te->lineCount >= 2);
    // click and points
    QDTESetText(te, "hello world");
    QDPoint end = QDTEGetPoint(te, 11), start = QDTEGetPoint(te, 0);
    CHECK(start.h == 10 && end.h > start.h && end.v == start.v && start.v == 10 + QDFontAscent());
    QDPoint mid = QDTEGetPoint(te, 5);
    QDPoint click;
    click.h = mid.h + 1;
    click.v = (int16_t)(start.v - 2);
    CHECK(QDTEGetOffset(te, click) == 5);
    click.h = 0;
    CHECK(QDTEGetOffset(te, click) == 0);
    click.h = 190;
    CHECK(QDTEGetOffset(te, click) == 11);
    QDTEClick(te, click, 0);
    CHECK(te->selStart == 11 && te->selEnd == 11);
    click.h = start.h;
    QDTEClick(te, click, 1);
    CHECK(te->selStart == 0 && te->selEnd == 11);
    // second line is found by y
    QDTESetText(te, "ab\rcd");
    QDPoint second;
    second.h = 12;
    second.v = (int16_t)(10 + te->lineHeight + 3);
    CHECK(QDTEGetOffset(te, second) >= 3 && te->lineCount == 2);
    QDTEKey(te, 30);
    CHECK(te->selEnd <= 2); // up from the end of line 2
    // justification
    QDTESetText(te, "ab");
    int l0 = QDTEGetPoint(te, 0).h;
    QDTESetJust(te, QDTEJustRight);
    int r0 = QDTEGetPoint(te, 0).h;
    QDTESetJust(te, QDTEJustCenter);
    int c0 = QDTEGetPoint(te, 0).h;
    CHECK(r0 > c0 && c0 > l0);
    QDTESetJust(te, QDTEJustRight);
    CHECK(QDTEGetPoint(te, 2).h == 110);
    QDTESetJust(te, QDTEJustCenter);
    {
        int gl = QDTEGetPoint(te, 0).h - 10, gr = 110 - QDTEGetPoint(te, 2).h;
        CHECK(gl - gr <= 1 && gr - gl <= 1);
    }
    QDTESetJust(te, QDTEJustLeft);
    // style runs: a bigger range makes its line taller, widens the text and survives typing and deleting
    QDTESetText(te, "ab cd");
    int h0 = te->lineHeight, w0 = QDTEGetPoint(te, 5).h;
    QDTESetRunStyle(te, 3, 5, "Helvetica", 32);
    CHECK(te->runCount == 2 && te->runStarts[1] == 3 && te->runSizes[1] == 32);
    CHECK(te->lineHeight > h0 + 5 && QDTEGetPoint(te, 5).h > w0 + 10);
    CHECK(QDTERunAt(te, 2) == 0 && QDTERunAt(te, 3) == 1 && QDTERunAt(te, 5) == 1);
    QDTESetSelect(te, 5, 5);
    QDTEKey(te, 'e'); // typed after the big text: big
    CHECK(te->runCount == 2 && te->runSizes[1] == 32 && te->length == 6);
    QDTESetSelect(te, 2, 2);
    QDTEKey(te, 'x'); // typed in the small text: small, the big run moves right
    CHECK(te->runCount == 2 && te->runStarts[1] == 4 && te->runSizes[0] == 0);
    QDTESetSelect(te, 4, 7);
    QDTEDelete(te); // the whole big run goes
    CHECK(te->runCount == 1 && te->lineHeight == h0);
    QDTESetText(te, "ab cd");
    QDTESetRunStyle(te, 0, 2, "Helvetica", 32); // a big first run: at the start typing joins it
    QDTESetSelect(te, 0, 0);
    QDTEKey(te, 'q');
    CHECK(te->runCount == 2 && te->runStarts[1] == 3);
    // drawing: ink only inside the box, the selection inverts
    QDEraseRect(&port, &bounds);
    QDTESetText(te, "Kid Pix 3D");
    QDTEUpdate(te);
    CHECK(inkIn(&pm, 10, 10, 110, 40) > 50 && inkIn(&pm, 0, 0, 200, 8) == 0 && inkIn(&pm, 112, 0, 200, 120) == 0);
    { // a red run and an underlined run draw their colour and line, and the port's colour comes back
        QDEraseRect(&port, &bounds);
        QDTESetRunFace(te, 0, 3, 4, 0xffff0000u);
        QDTEUpdate(te);
        int red = 0, other = 0;
        for (int v = 0; v < 120; v++)
            for (int h = 0; h < 200; h++) {
                uint32_t px = *QDPixelAddr(&pm, h, v);
                if (px == 0xffff0000u)
                    red++;
                else if (px != 0xffffffffu)
                    other++;
            }
        CHECK(red > 20 && other > 20 && port.foreColor == 0xff000000u); // red for "Kid", black for the rest
        int rows = 0; // the underline: a full row of red under the first word
        for (int v = 0; v < 120; v++) {
            int run = 0;
            for (int h = 10; h < 24; h++)
                run += *QDPixelAddr(&pm, h, v) == 0xffff0000u;
            if (run >= 14) rows++;
        }
        CHECK(rows >= 1);
        QDTESetRunFace(te, 0, 3, 0, 0);
    }
    QDEraseRect(&port, &bounds);
    QDTESetSelect(te, 0, 3);
    QDTEUpdate(te);
    CHECK(inkIn(&pm, 10, 10, 30, 10 + te->lineHeight) > 100); // the inverted block is mostly ink
    // the tSTL container: count, then 48 byte records, exactly
    {
        uint8_t blob[2 + 3 * 48] = {0, 3};
        const uint8_t *rec = NULL;
        CHECK(QDTEParseStyleBlob(blob, sizeof blob, &rec) == 3 && rec == blob + 2);
        CHECK(QDTEParseStyleBlob(blob, sizeof blob - 1, NULL) == 0 && QDTEParseStyleBlob(blob, 2, NULL) == 0);
        blob[0] = 0;
        blob[1] = 0;
        CHECK(QDTEParseStyleBlob(blob, sizeof blob, NULL) == 0);
        blob[1] = 2;
        CHECK(QDTEParseStyleBlob(blob, sizeof blob, NULL) == 0);
        // the record fields: two runs, the second at character 7 in Chalkboard 24 bold + underline, a purple colour
        uint8_t two[2 + 2 * 48] = {0, 2};
        uint8_t *r1 = two + 2 + 48;
        r1[2] = 0;
        r1[3] = 0;
        r1[4] = 0;
        r1[5] = 7;
        strcpy((char *)r1 + 6, "Chalkboard");
        r1[0x26] = 5;
        r1[0x28] = 0;
        r1[0x29] = 24;
        r1[0x2a] = 0x01;
        r1[0x2b] = 0x80;
        r1[0x2c] = 0x10;
        r1[0x2e] = 0xfe;
        r1[0x2f] = 0xff; // little-endian words
        QDTEStyleRun run;
        CHECK(QDTEGetStyleRun(two, sizeof two, 1, &run) && run.offset == 7 && strcmp(run.font, "Chalkboard") == 0 &&
              run.face == 5 && run.size == 24);
        CHECK(run.red == 0x8001 && run.green == 0x0010 && run.blue == 0xfffe);
        CHECK(QDTEGetStyleRun(two, sizeof two, 0, &run) && run.offset == 0 && run.font[0] == 0 && run.size == 0);
        { // applied to a text: the second run (from 7) gets its font and size, the first stays on the base style
            QDTESetText(te, "Kid Pix 3D");
            CHECK(QDTESetStyleBlob(te, two, sizeof two) ==
                  2); // both runs apply; run 0 (0 to 7) is the base style (empty font, size 0)
            int r = QDTERunAt(te, 8);
            CHECK(te->runSizes[r] == 24 && strcmp(te->runFonts[r], "Chalkboard") == 0 &&
                  QDTERunAt(te, 8) != QDTERunAt(te, 2));
            CHECK(QDTESetStyleBlob(te, two, sizeof two - 1) == 0 && QDTESetStyleBlob(NULL, two, sizeof two) == 0);
            QDTESetText(te, "Kid"); // the second run starts past the end: only the first applies
            CHECK(QDTESetStyleBlob(te, two, sizeof two) == 1);
        }
        { // the run's face and colour: the second run is bold underlined and purple (0x8001 0x0010 0xfffe -> 0x80,
          // 0x00, 0xff)
            QDTESetText(te, "Kid Pix 3D");
            QDTESetStyleBlob(te, two, sizeof two);
            int r = QDTERunAt(te, 8);
            CHECK(te->runFaces[r] == 5 && te->runColors[r] == 0xff8000ffu && te->runFaces[QDTERunAt(te, 2)] == 0 &&
                  te->runColors[QDTERunAt(te, 2)] == 0);
            QDTESetRunFace(te, 0, 3, 2, 0xffff0000u); // a range: italic red
            CHECK(te->runFaces[QDTERunAt(te, 1)] == 2 && te->runColors[QDTERunAt(te, 1)] == 0xffff0000u &&
                  te->runFaces[QDTERunAt(te, 4)] == 0);
            QDTESetStyle(te, "Helvetica", 12); // one style again: face and colour reset
            CHECK(te->runCount == 1 && te->runFaces[0] == 0 && te->runColors[0] == 0);
        }
        { // the reverse: a text with two runs writes a blob that reads back the same, and applies to a fresh record
            QDTESetStyle(te, "Helvetica", 12);
            QDTESetText(te, "Kid Pix 3D");
            QDTESetRunStyle(te, 4, 7, "Chalkboard", 30);
            QDTESetRunFace(te, 4, 7, 3, 0xff1020c0u);
            size_t len = 0;
            uint8_t *out = QDTEGetStyleBlob(te, &len);
            CHECK(out && len == 2 + 3 * 48 && QDTEParseStyleBlob(out, len, NULL) == 3);
            CHECK(out && QDTEGetStyleRun(out, len, 1, &run) && run.offset == 4 && strcmp(run.font, "Chalkboard") == 0 &&
                  run.size == 30 && run.face == 3);
            CHECK(out && run.red == 0x1010 && run.green == 0x2020 && run.blue == 0xc0c0);
            CHECK(out && QDTEGetStyleRun(out, len, 0, &run) && run.offset == 0 && run.size == 12 && run.face == 0);
            QDTESetStyle(te, "Helvetica", 12);
            CHECK(out && QDTESetStyleBlob(te, out, len) == 3 && te->runFaces[QDTERunAt(te, 5)] == 3 &&
                  te->runColors[QDTERunAt(te, 5)] == 0xff1020c0u);
            free(out);
            QDTESetText(te, "");
            CHECK(QDTEGetStyleBlob(te, &len) == NULL && QDTEGetStyleBlob(NULL, &len) == NULL);
        }
        CHECK(!QDTEGetStyleRun(two, sizeof two, 2, &run) && !QDTEGetStyleRun(two, sizeof two, -1, &run) &&
              !QDTEGetStyleRun(two, sizeof two - 1, 0, &run));
    }
    QDTEDispose(te);
    QDDisposePixMap(&pm);
    printf(fails ? "%d failures\n" : "all passed\n", fails);
    return fails != 0;
}
