#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "../src/QuickDraw/QDGraphics.h"
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
static uint32_t at(QDGWorld *w, int h, int v)
{
    return *QDPixelAddr(QDGetGWorldPixMap(w), (int16_t)h, (int16_t)v) & 0xffffff;
}
int main(void)
{
    const char *tmp = getenv("TMPDIR");
    char dir[1024];
    snprintf(dir, sizeof dir, "%s/qdgraphicsXXXXXX", tmp && *tmp ? tmp : "/tmp");
    if (!mkdtemp(dir)) {
        printf("qdgraphics_test: no temp folder\n");
        return 1;
    }
    char png[1100], jpg[1100], gif[1100];
    snprintf(png, sizeof png, "%s/a.png", dir);
    snprintf(jpg, sizeof jpg, "%s/a.jpg", dir);
    snprintf(gif, sizeof gif, "%s/a.gif", dir);
    // a 40 x 30 picture: red left half, blue right half, a green square at the top left
    QDRect bounds;
    QDSetRect(&bounds, 0, 0, 40, 30);
    QDGWorld *src = QDNewGWorld(&bounds);
    QDRect left, right, dot;
    QDSetRect(&left, 0, 0, 20, 30);
    QDSetRect(&right, 20, 0, 40, 30);
    QDSetRect(&dot, 2, 2, 8, 8);
    QDFillPixRect(QDGetGWorldPixMap(src), &left, 0xffff0000);
    QDFillPixRect(QDGetGWorldPixMap(src), &right, 0xff0000ff);
    QDFillPixRect(QDGetGWorldPixMap(src), &dot, 0xff00ff00);
    // export as PNG and read it back through the importer: lossless
    QDGraphicsExporter *ex = QDGraphicsExportNew();
    CHECK(QDGraphicsExportDoExport(ex, NULL) == QDGraphicsParamErr); // no input, no file
    CHECK(QDGraphicsExportSetInputGWorld(ex, src) == QDGraphicsNoErr &&
          QDGraphicsExportSetOutputFile(ex, png) == QDGraphicsNoErr);
    size_t size = 0;
    CHECK(QDGraphicsExportDoExport(ex, &size) == QDGraphicsNoErr && size > 50 && access(png, R_OK) == 0);
    CHECK(QDGraphicsExportSetOutputType(ex, QD_FOURCC('x', 'y', 'z', 'w')) == QDGraphicsParamErr);
    QDGraphicsImporter *imp = QDGraphicsImportOpenFile(png);
    CHECK(imp != NULL);
    QDRect nat;
    QDImageDescription desc;
    CHECK(QDGraphicsImportGetNaturalBounds(imp, &nat) == QDGraphicsNoErr && nat.left == 0 && nat.top == 0 &&
          nat.right == 40 && nat.bottom == 30);
    CHECK(QDGraphicsImportGetImageDescription(imp, &desc) == QDGraphicsNoErr && desc.width == 40 && desc.height == 30 &&
          desc.codecType == QD_FOURCC('P', 'N', 'G', 'f'));
    QDGWorld *dst = QDNewGWorld(&bounds);
    CHECK(QDGraphicsImportDraw(imp) == QDGraphicsParamErr); // no GWorld set
    QDGraphicsImportSetGWorld(imp, dst);
    CHECK(QDGraphicsImportDraw(imp) == QDGraphicsNoErr);
    CHECK(at(dst, 10, 15) == 0xff0000 && at(dst, 30, 15) == 0x0000ff && at(dst, 4, 4) == 0x00ff00 &&
          at(dst, 4, 4 + 10) == 0xff0000); // h, v: upright
    int same = 1;
    for (int v = 0; v < 30; v++)
        for (int h = 0; h < 40; h++)
            if (at(dst, h, v) != at(src, h, v)) same = 0;
    CHECK(same);
    // SetMatrix: scale and translate become the destination rect, rotation is refused
    CHECK(QDGraphicsImportSetMatrix(imp, 1, 0.5, 0, 1, 0, 0) == QDGraphicsParamErr &&
          QDGraphicsImportSetMatrix(imp, 0, 0, 0, 1, 0, 0) == QDGraphicsParamErr);
    QDRect mbounds;
    QDSetRect(&mbounds, 0, 0, 100, 80);
    QDGWorld *mw = QDNewGWorld(&mbounds);
    QDFillPixRect(QDGetGWorldPixMap(mw), &mbounds, 0xff808080);
    QDGraphicsImportSetGWorld(imp, mw);
    CHECK(QDGraphicsImportSetMatrix(imp, 2, 0, 0, 2, 10, 5) == QDGraphicsNoErr); // 80 x 60 at (10, 5)
    QDGraphicsImportDraw(imp);
    CHECK(at(mw, 30, 30) == 0xff0000 && at(mw, 80, 30) == 0x0000ff && at(mw, 5, 30) == 0x808080 &&
          at(mw, 50, 70) == 0x808080);
    QDDisposeGWorld(mw);
    // GetAsPicture: one CopyBits of the natural size, replayed into a port it gives the picture back
    QDPicture *pic = NULL;
    CHECK(QDGraphicsImportGetAsPicture(imp, &pic) == QDGraphicsNoErr && pic != NULL);
    QDRect frame;
    QDGetPictureFrame(pic, &frame);
    CHECK(frame.left == 0 && frame.top == 0 && frame.right == 40 && frame.bottom == 30 && QDPictureOpCount(pic) == 1);
    QDGWorld *pw = QDNewGWorld(&bounds);
    QDDrawPicture(pic, &pw->port, &bounds);
    CHECK(at(pw, 10, 15) == 0xff0000 && at(pw, 30, 15) == 0x0000ff && at(pw, 4, 4) == 0x00ff00);
    QDKillPicture(pic);
    QDDisposeGWorld(pw);
    CHECK(QDGraphicsImportGetAsPicture(NULL, &pic) == QDGraphicsParamErr);
    QDGraphicsImportClose(imp);
    // the picture drawn scaled into a destination rect of a bigger world, over what is there
    QDRect big;
    QDSetRect(&big, 0, 0, 80, 60);
    QDGWorld *world2 = QDNewGWorld(&big);
    QDFillPixRect(QDGetGWorldPixMap(world2), &big, 0xff808080);
    imp = QDGraphicsImportOpenFile(png);
    QDRect into;
    QDSetRect(&into, 20, 10, 60, 40); // 40 x 30 at (20, 10), unscaled, inside
    QDGraphicsImportSetGWorld(imp, world2);
    CHECK(QDGraphicsImportSetDestRect(imp, &into) == QDGraphicsNoErr);
    QDGraphicsImportDraw(imp);
    CHECK(at(world2, 5, 5) == 0x808080 && at(world2, 30, 20) == 0xff0000 && at(world2, 50, 20) == 0x0000ff);
    QDRect twice;
    QDSetRect(&twice, 0, 0, 80, 60); // twice the size
    QDGraphicsImportSetDestRect(imp, &twice);
    QDGraphicsImportDraw(imp);
    CHECK(at(world2, 10, 30) == 0xff0000 && at(world2, 70, 30) == 0x0000ff && at(world2, 8, 8) == 0x00ff00);
    QDRect empty;
    QDSetRect(&empty, 5, 5, 5, 9);
    CHECK(QDGraphicsImportSetDestRect(imp, &empty) == QDGraphicsParamErr); // empty
    QDGraphicsImportClose(imp);
    // JPEG: lossy but close; quality is clamped; a GIF too
    QDGraphicsExportSetOutputFile(ex, jpg);
    QDGraphicsExportSetOutputType(ex, QD_FOURCC('J', 'P', 'E', 'G'));
    CHECK(QDGraphicsExportSetCompressionQuality(ex, 5000) == QDGraphicsNoErr &&
          QDGraphicsExportDoExport(ex, &size) == QDGraphicsNoErr && size > 100);
    imp = QDGraphicsImportOpenFile(jpg);
    CHECK(imp && QDGraphicsImportGetImageDescription(imp, &desc) == QDGraphicsNoErr &&
          desc.codecType == QD_FOURCC('j', 'p', 'e', 'g') && !desc.hasAlpha);
    QDGWorld *j = QDNewGWorld(&bounds);
    QDGraphicsImportSetGWorld(imp, j);
    QDGraphicsImportDraw(imp);
    uint32_t p = at(j, 10, 15);
    CHECK(((p >> 16) & 0xff) > 0xd0 && (p & 0xff) < 0x30); // still red
    QDGraphicsImportClose(imp);
    QDDisposeGWorld(j);
    QDGraphicsExportSetOutputFile(ex, gif);
    QDGraphicsExportSetOutputType(ex, QD_FOURCC('G', 'I', 'F', 'f'));
    CHECK(QDGraphicsExportDoExport(ex, NULL) == QDGraphicsNoErr);
    // not a picture
    CHECK(QDGraphicsImportOpenData("not a picture", 13) == NULL &&
          QDGraphicsImportOpenFile("/nonexistent.png") == NULL && QDGraphicsImportOpenData(NULL, 0) == NULL);
    // from memory
    FILE *f = fopen(png, "rb");
    unsigned char buf[8192];
    size_t n = f ? fread(buf, 1, sizeof buf, f) : 0;
    if (f) fclose(f);
    imp = QDGraphicsImportOpenData(buf, n);
    CHECK(imp != NULL);
    QDGraphicsImportClose(imp);
    QDGraphicsExportClose(ex);
    QDDisposeGWorld(src);
    QDDisposeGWorld(dst);
    QDDisposeGWorld(world2);
    unlink(png);
    unlink(jpg);
    unlink(gif);
    rmdir(dir);
    if (!fails) printf("qdgraphics_test: ok\n");
    return fails;
}
